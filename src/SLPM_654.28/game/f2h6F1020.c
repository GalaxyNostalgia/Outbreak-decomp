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
#include "job.h"
#include "jobs.h"
#include "jobtasks.h"
#include "leech.h"
#include "npc.h"
#include "thanatos.h"
#include "thing.h"
s32 func_00551550(u8 n, Thing *t, f32 *pos, s32 *rot, s32 x);

Obj250L *func_00620DB0(Mat44 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
extern Ctrl D_003063E0;
extern Ctrl D_003063F8;
extern Mat44 D_00470BB0[];
extern f32 D_00239CD0;
extern f32 D_00239D20;
extern f32 D_00239D4C;
extern f32 D_00239D7C;
extern f32 D_00239E48;
extern f32 F2_D_0024923C;
extern f32 F2_D_00249240;
extern f32 F2_D_0024928C;
extern f32 F2_D_00249324;
extern f32 F2_D_0074ED30[];
extern f32 F2_D_0074ED34[];
extern f32 F2_D_0074ED38[];
extern s32 D_0048AD94;
extern s32 F2_D_0024A3E4[];
extern s32 F2_D_0024A3E8[];
extern s32 F2_D_0024A3F4;
extern s32 F2_D_0024A3F8;
extern s32 F2_D_0024A408[];
extern s32 F2_D_0024A410[];
extern s32 F2_D_0048FE80;
extern s32 F2_D_0048FFF8;
extern s32 F2_D_00491270;
extern s32 F2_D_00491278;
extern s32 F2_D_00735104;
extern s32 F2_D_0074E9E0[];
extern s32 F2_D_0074EC20[];
extern s32 F2_D_0074EC50[];
extern s32 F2_D_0074EC88[];
extern s32 F2_D_0074ECB0[];
extern s32 F2_D_0074ECD0[];
extern s32 F2_D_0074EE20[];
extern s32 F2_D_0074EFB0[];
extern s32 F2_D_0074FD30[];
extern s64 F2_D_0024A420;
extern s8 D_0048BF50[];
extern u8 *D_0023BDDC;
extern u8 D_003AEF75[];
extern u8 D_0070E2A4[];
extern u8 D_0071A052[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 D_0071A073[];
extern u8 D_0071A074[][0x60];
extern u8 D_0071A075[];
extern u8 F2_D_0024A400[];
extern u8 F2_D_0024A414;
extern u8 F2_D_0024A415;
extern u8 F2_D_0024A418;
extern u8 F2_D_0024A419;
extern u8 F2_D_0024B2A8;
extern u8 F2_D_0071F5D2;
extern u8 F2_D_0074E948[];
extern u8 F2_D_0074E958[];
extern u8 F2_D_0074E9C8[];
extern u8 F2_D_0074EC10[];
extern u8 F2_D_0074EC98[];
extern u8 F2_D_0074ECE0[];
extern u8 F2_D_0074ED10[];
extern u8 F2_D_0074ED50[];
extern u8 F2_D_0074EDA0[];
extern u8 F2_D_0074EE70[];
extern u8 F2_D_0074EEB0[];
extern u8 F2_D_0074EF00[];
extern u8 F2_D_0074EF10[];
extern u8 F2_D_0074EF30[];
extern u8 F2_D_0074EF40[];
extern u8 F2_D_0074EF60[];
extern u8 F2_D_00753180[];
void F2_func_006F76F0(u8 *arg0);
f32 func_003400C0(s16 a);
f32 func_00340100(s16 a);
f32 func_00634380(DrawObjFull *o, f32 *pos);
s16 func_006033A0(u8 n);
s16 func_00603990(Thing *t, u8 *o);
s32 F2_func_00610380(f32 *arg0, s8 arg1);
s32 F2_func_00610390(f32 *arg0, s8 arg1, s16 arg2);
s32 F2_func_006F1DD0(Thing *arg0);
s32 F2_func_006F2270(u8 *arg0, u8 *arg1);
s32 F2_func_006F23F0(EnemySet *arg0, u8 *arg1);
s32 F2_func_006F71B0(Thing *arg0);
s32 F2_func_006F78F0(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3, f32 fparg0);
s32 F2_func_006FA680(u8 *arg0, u8 *arg1);
s32 func_001AF4D0(void);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
s32 func_005780F0(Thing *t);
s32 func_005889D0(DrawObjFull *o, s32 id);
s32 func_00589C20(void);
s32 func_00589C90(void);
s32 func_005CD0B0(s8 a, s8 b);
s32 func_005F4080(Npc *n);
s32 func_00603640(Thing *t, void *o, s32 a, f32 r, u8 n);
s32 func_00620530(Obj250L *p);
s32 func_0064FD50(s32 type, s32 id);
s32 func_00652AC0(s32 i, s32 scenario);
s32 func_0068B0A0(Npc *n);
s32 func_0068B130(Npc *n, DrawObjFull *p);
s32 func_0068B1B0(Npc *n);
s32 func_0069C9C0(void *e, void *m, s32 a, s32 b);
s32 func_006A2330(void *e, void *m);
s32 func_006A23D0(void *e, void *m);
s32 F2_func_005DA960(s32 arg0, s32 arg1);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
s8 func_00574F30(Job *j, s8 yes, s8 no);
s8 func_005CD130(f32 *out, s8 a, s8 b, s8 c, s8 d);
s8 func_005CD370(f32 *out, s8 a, s8 b);
s8 func_005CD380(f32 *pos, s8 a, s8 b, s8 c);
s8 func_006A1F80(s8 room, s8 *list);
u16 func_00340140(const f32 *a, const f32 *b);
u8 *F2_func_005ABAA0(s32 arg0);
u8 func_00551690(u8 model);
u8 func_0068AF60(Npc *n);
void *memset(void *p, s32 c, u32 n);
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);
void F2_func_005AAE20(u8 *arg0);
void F2_func_005B0DC0(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_005B29C0(u8 *arg0);
void F2_func_00615C90(u8 *arg0);
void F2_func_006F1020(Thing *arg0);
void F2_func_006F1500(Thing *arg0);
void F2_func_006F18C0(u8 *arg0);
void F2_func_006F1910(Thing *arg0);
void F2_func_006F1A10(u8 *arg0);
void F2_func_006F1A40(Thing *arg0);
void F2_func_006F1AA0(Thing *arg0);
void F2_func_006F1C10(u8 *arg0);
void F2_func_006F1CB0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_006F1D00(u8 *arg0);
void F2_func_006F1D20(u8 *arg0);
void F2_func_006F1F50(DrawObjFull *arg0, s32 arg1);
void F2_func_006F1FE0(u8 *arg0);
void F2_func_006F2010(u8 *arg0);
void F2_func_006F20D0(u8 *arg0);
void F2_func_006F21E0(DrawObjFull *arg0, s32 arg1);
void F2_func_006F2810(Thing *arg0, f32 fparg0);
void F2_func_006F2B70(Thing *arg0);
void F2_func_006F2D10(Thing *arg0);
void F2_func_006F3020(Thing *arg0);
void F2_func_006F3080(Thing *arg0);
void F2_func_006F3200(Thing *arg0);
void F2_func_006F3350(Thing *arg0);
void F2_func_006F34A0(Thing *arg0);
void F2_func_006F3600(Thing *arg0);
void F2_func_006F3760(Thing *arg0);
void F2_func_006F38F0(Thing *arg0);
void F2_func_006F3A70(Thing *arg0);
void F2_func_006F3B10(Thing *arg0);
void F2_func_006F4130(Thing *arg0);
void F2_func_006F42C0(Thing *arg0);
void F2_func_006F4440(Thing *arg0);
void F2_func_006F45C0(Thing *arg0);
void F2_func_006F4B70(Thing *arg0);
void F2_func_006F4D00(u8 *arg0);
void F2_func_006F4D40(u8 *arg0);
void F2_func_006F4DE0(Thing *arg0);
void F2_func_006F4E50(Thing *arg0);
void F2_func_006F4F30(Thing *arg0);
void F2_func_006F50A0(Thing *arg0);
void F2_func_006F5200(u8 *arg0);
void F2_func_006F52C0(Thing *arg0);
void F2_func_006F5390(Thing *arg0);
void F2_func_006F5440(u8 *arg0);
void F2_func_006F5500(u8 *arg0);
void F2_func_006F55A0(Thing *arg0);
void F2_func_006F58A0(u8 *arg0);
void F2_func_006F5A10(u8 *arg0);
void F2_func_006F5A60(Thing *arg0);
void F2_func_006F5B10(Thing *arg0);
void F2_func_006F5C50(Thing *arg0);
void F2_func_006F5DE0(Thing *arg0);
void F2_func_006F6060(Thing *arg0);
void F2_func_006F61C0(Thing *arg0);
void F2_func_006F64C0(u8 *arg0);
void F2_func_006F6510(u8 *arg0);
void F2_func_006F6550(Thing *arg0);
void F2_func_006F65F0(Thing *arg0);
void F2_func_006F6830(u8 *arg0);
void F2_func_006F6850(Thing *arg0);
void F2_func_006F6940(Thing *arg0);
void F2_func_006F6B80(u8 *arg0);
void F2_func_006F6BE0(u8 *arg0);
void F2_func_006F6C00(Thing *arg0);
void F2_func_006F6CE0(u8 *arg0);
void F2_func_006F6E50(u8 *arg0);
void F2_func_006F6F10(Thing *arg0);
void F2_func_006F7030(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_006F70A0(u8 *arg0);
void F2_func_006F70D0(u8 *arg0);
void F2_func_006F7430(u8 *arg0, s32 arg1);
void F2_func_006F74C0(u8 *arg0);
void F2_func_006F7500(DrawObjFull *arg0, s32 arg1, f32 fparg0);
void F2_func_006F75E0(u8 *arg0);
void F2_func_006F76E0(u8 *arg0, f32 fparg0, f32 fparg1, f32 fparg2);
void F2_func_006F77F0(u8 *arg0);
void F2_func_006F7A10(u8 *arg0);
void F2_func_006F7B90(u8 *arg0);
void F2_func_006F7F80(u8 *arg0);
void F2_func_006F8060(u8 *arg0);
void F2_func_006F80B0(Npc *arg0);
void F2_func_006F8340(Npc *arg0);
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
void F2_func_006F9420(DrawObjFull *arg0, u8 *arg1);
void F2_func_006F9E30(Obj250L *arg0);
void F2_func_006FA100(Obj250L *arg0);
void F2_func_006FA230(u8 *arg0);
void F2_func_006FA250(Job *arg0);
void F2_func_006FA6E0(u8 *arg0, s32 arg1, s8 arg2, s32 arg3);
void F2_func_006FA8A0(u8 *arg0);
void F2_func_006FA960(Job *arg0);
void F2_func_006FABB0(Job *arg0);
void F2_func_006FADD0(Job *arg0);
void F2_func_006FB020(Job *arg0);
void F2_func_006FB080(Job *arg0);
void F2_func_006FB410(Job *arg0);
void F2_func_006FB7B0(Job *arg0);
void F2_func_006FB9F0(Job *arg0);
void F2_func_006FBAE0(Job *arg0);
void F2_func_006FBEC0(Job *arg0);
void F2_func_006FC020(u8 *arg0);
void F2_func_006FC0C0(u8 *arg0, DrawObjFull *arg1);
void F2_func_006FC0F0(u8 *arg0, DrawObjFull *arg1);
void F2_func_006FC1D0(Job *arg0, DrawObjFull *arg1);
void F2_func_006FC230(Job *arg0, u8 *arg1);
void F2_func_006FC2D0(Job *arg0);
void F2_func_006FC580(void *arg0, s32 arg1);
void F2_func_006FD9D0(void *arg0);
void func_00190040(f32 rx, f32 ry, f32 rz, f32 *m);
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_001B6FD0(f32 *pos, s32 id);
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_00340FC0(f32 s, const f32 *dir, const f32 *p, f32 *out);
void func_00347240(f32 *pos, u16 heading, f32 dist);
void func_005400E0(s32 id, s32 timer);
void func_00574C00(s32 id, s32 timer);
void func_00574C10(s32 id, s32 timer);
void func_00574D30(char **text, s32 timer, s32 n, s32 x, s32 y);
void func_00574ED0(Job *j, s8 first);
void func_00576CC0(void *e, f32 *pos);
void func_00576DA0(void *e, u8 n);
void func_005774D0(void *e, f32 *pos, u8 a, u8 n);
void func_005775E0(void *e, u8 room, f32 *pos, u8 door);
void func_00577CA0(Thing *t, u8 motion);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_00579A40(Thing *t, void *target);
void func_00584090(DrawObjFull *o, u16 id);
void func_005842A0(DrawObjFull *o, u16 id);
void func_00588E30(Job *j);
void func_0058DD50(Npc *n);
void func_0058EB70(u8 a, u16 b);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_005AD5B0(Thing *t, s32 how);
void func_005B48F0(s32 rx, s32 ry, s32 rz, f32 *m);
void func_005E5AF0(void *o, f32 *p, s32 want);
void func_005F41F0(Npc *n, NpcCycle *b);
void func_005F46A0(Npc *n);
void func_005F4B30(u8 slot);
void func_005F4B70(u8 slot, u8 room, u8 door);
void func_005F4BD0(Npc *n, u8 kind);
void func_005F4BE0(Npc *n);
void func_005F4C10(Npc *n);
void func_00622660(Obj250L *p);
void func_0062F740(DrawObjFull *o, u8 b, f32 *out);
void func_00639CE0(DrawObjFull *o);
void func_00652B50(Npc *o, u8 kind);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
void func_00689F40(Npc *n);
void func_00689FE0(Npc *n);
void func_0068A0A0(Npc *n);
void func_0068A0C0(Npc *n);
void func_0068A0D0(Npc *n);
void func_0068A0E0(Npc *n);
void func_0068A0F0(Npc *n);
void func_0068A6E0(Npc *n);
void func_0068A780(Npc *n);
void func_0068AE50(Npc *n, f32 *to);
void func_0068B150(Npc *n);
void func_006A1FE0(EnemySet *e, s8 *route);
void func_006A2D30(void *e, s8 *route, s8 n, s8 *out);

void F2_func_006F18C0(u8 *arg0) {
    u8 *temp_a1;

    u8 temp_a2;

    temp_a2 = FIELD(arg0, u8, 0xBB0);
    temp_a1 = D_0071A075 + (temp_a2 * 0x60);
    *temp_a1 |= 0x10;
    ((s16 (*)(void *, u8 *, u8)) F2_D_0024A3E4[FIELD(arg0, u8, 9)])(arg0, temp_a1, temp_a2);
}


void F2_func_006F1910(Thing *arg0) {
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->parts[0x21] |= 1;
        F2_func_006F1F50((DrawObjFull *) arg0, 1);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if (!(arg0->layers[0].unk0 < 16.0f)) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        arg0->pos[1] -= 5.0f;
        if (arg0->pos[1] <= arg0->unk170) {
            arg0->pos[1] = arg0->unk170;
            F2_func_006F1CB0((u8 *)arg0, 4, 1);
        }
        break;
    }
}


void F2_func_006F1A10(u8 *arg0) {
    s32 temp_a1;

    temp_a1 = FIELD(arg0, s32, 0xCB0) | 0x209;
    FIELD(arg0, s32, 0xCB0) = temp_a1;
    FIELD(arg0, s8, 0x32) = 0xFF;
    ((s16 (*)(void *, s32)) F2_D_0024A3E8[FIELD(arg0, u8, 9)])(arg0, temp_a1);
}


void F2_func_006F1A40(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F1F50((DrawObjFull *) arg0, 2);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F1AA0(Thing *arg0) {
    u8 frame[0x30];
    u8 temp_a2;
    u8 temp_v1;
    u8 temp_v1_2;

    u8 var_v1;

    temp_a2 = arg0->act[2];
    switch (temp_a2) {
    case 0:
        arg0->act[2] = temp_a2 + 1;
        F2_func_006F1F50((DrawObjFull *) arg0, 2);
        break;
    case 1:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
        }
        break;
    case 2:
        temp_v1 = arg0->color[0];
        if ((s32)temp_v1 < 8) {
            var_v1 = 0xFF;
            arg0->act[2] = temp_a2 + 1;
            arg0->color[0] = 0;
            arg0->visible = 0;
        } else {
            var_v1 = temp_v1 - 8;
        }
        arg0->color[0] = var_v1;
        temp_v1_2 = arg0->color[0];
        arg0->color[2] = temp_v1_2;
        arg0->color[1] = temp_v1_2;
        arg0->color[3] = temp_v1_2;
        break;
    case 3:
        FIELD((frame + 0x20), s64, 0) = (s64)FIELD(F2_D_0074E9C8, s64, 0);
        FIELD((frame + 0x20), f32, 8) = (f32)FIELD(F2_D_0074E9C8, f32, 8);
        arg0->visible = 1;
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 0;
        arg0->pos[0] = FIELD((frame + 0x20), f32, 0);
        arg0->pos[1] = FIELD((frame + 0x20), f32, 4);
        arg0->pos[2] = FIELD((frame + 0x20), f32, 8);
        arg0->hp = arg0->maxHp;
        arg0->unk10 = 0;
        F2_func_006F1C10((u8 *)arg0);
        break;
    case 5:
        arg0->act[2] = 3;
        arg0->visible = 0;
        F2_func_006F1F50((DrawObjFull *) arg0, 2);
        break;
    }
}


void F2_func_006F1C10(u8 *arg0) {
    u8 var_v0;

    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    if (F2_D_0048FFF8 & 0x200000) {
        var_v0 = 2;
        goto block_5;
    }
    if (F2_func_00615C30(F2_D_0074E948, (u8 *)(u8 *)arg0 + 0x38, 70.0f) != 0) {
        FIELD(arg0, u8, 9) = 0;
    } else {
        var_v0 = 1;
block_5:
        FIELD(arg0, u8, 9) = var_v0;
    }
    FIELD(arg0, u8, 8) = 1;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_006F1D20(arg0);
    FIELD(arg0, s8, 0xC54) = 1;
}


void F2_func_006F1CB0(u8 *arg0, u8 arg1, u8 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_006F1D20(arg0);
    FIELD(arg0, s8, 0xC54) = 1;
}


void F2_func_006F1D00(u8 *arg0) {
    if (FIELD(arg0, s32, 0x24) != 0) {
    }
}


void F2_func_006F1D20(u8 *arg0) {
    FIELD(arg0, s16, 0xE) = 0;
    FIELD(arg0, s16, 0xC) = 0;
    switch (FIELD(arg0, u8, 8)) {
    case 4:
        break;
    case 1:
        switch (FIELD(arg0, u8, 9)) {
        case 0:
            FIELD(arg0, s16, 0xE) = func_00603480();
            break;
        case 1:
            FIELD(arg0, s16, 0xE) = 0x5A;
            break;
        }
    case 2:
    case 3:
    case 5:
        break;
    }
    F2_func_006F1D00(arg0);
}


s32 F2_func_006F1DD0(Thing *arg0) {
    DrawObjFull *temp_v0;
    s32 var_a1;

    u8 temp_v0_2;

    temp_v0 = func_00605D80(arg0);
    arg0->unk11C = temp_v0;
    if (arg0->unkB1E == 1) {
        arg0->unkB1E = 0;
        if ((temp_v0 != NULL) && ((temp_v0_2 = temp_v0->type, (temp_v0_2 == 0)) || (temp_v0_2 == 1))) {
            temp_v0->unkB1E = 6;
        }
    }
    if (temp_v0 != NULL) {
        arg0->unkB1F = (u8)((u32)((((((s16)(func_00346C50(arg0->pos, temp_v0->unk38))) - arg0->rot[1]) & 0xFFFF) + 0x4000) & 0xFFFF) >> 0xF);
    } else {
        arg0->unkB1F = 0;
    }
    if (FIELD(arg0, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    var_a1 = func_0060F0C0(arg0, temp_v0, 0x3E8) & 0xFF;
    if (var_a1 == 2) {
        var_a1 = 0;
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    if ((arg0->act[0] != 3) && (arg0->act[0] != 4)) {
        arg0->act[0] = 3;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
    }
    if ((var_a1 & 0xFF) == 1) {
        func_00577CA0(arg0, 0);
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
        func_001B79B0(arg0, 7, 0);
    } else {
        func_001B79B0(arg0, 6, 0);
    }
    return 1;
}


void F2_func_006F1F50(DrawObjFull *arg0, s32 arg1) {
    f32 var_f0;

    f32 var_f13;

    if ((s32)D_0023BF7C >= 0) {
        var_f0 = (f32)D_0023BF7C;
    } else {
        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    var_f13 = 10.0f * var_f0;
    if (arg0->unk520 != arg1) {
        if (arg0->act[0] == 0) {
            var_f13 = 0.0f;
        }
        F2_func_0057CB50(arg0, (s16)(arg1), 0.0f, var_f13);
        return;
    }
    func_0055C030((Thing *) arg0, 1.0f);
}


void F2_func_006F1FE0(u8 *arg0) {
    FIELD(arg0, s16, 0x546) = 1;
    FIELD(arg0, s32, 0xCB0) = 0x209;
    ((s16 (*)(u8 *)) F2_D_0074E9E0[FIELD(arg0, u8, 8)])(arg0);
}


void F2_func_006F2010(u8 *arg0) {
    func_00340310(FIELD(arg0, s16, 0x90), FIELD(arg0, s16, 0x92), FIELD(arg0, s16, 0x94), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    FIELD(arg0, s8, 1) = 1;
    FIELD(arg0, s8, 0xC9C) = 0;
    FIELD(arg0, s16, 0x520) = -1;
    FIELD(arg0, s32, 0x1A8) = 0;
    FIELD(arg0, s32, 0x1D8) = 0;
    memset((u8 *)(u8 *)arg0 + 0xBFC, 0, 4);
    memset((u8 *)(u8 *)arg0 + 0xC, 0, 8);
    F2_func_006F21E0((DrawObjFull *) arg0, 0);
    if (F2_D_0048FFF8 & 0x200000) {
        FIELD(arg0, s8, 8) = 4;
        FIELD(arg0, s8, 9) = 0;
        FIELD(arg0, s8, 0xA) = 0;
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 1) = 0;
        return;
    }
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
}


void F2_func_006F20D0(u8 *arg0) {
    u8 temp_a3;

    u8 temp_v1;

    temp_a3 = FIELD(arg0, u8, 0xA);
    switch (temp_a3) {
    case 0:
        FIELD(arg0, u8, 0xA) = (u8)(temp_a3 + 1);
        F2_func_006F21E0((DrawObjFull *) arg0, 0);
        break;
    case 1:
        if (F2_D_0048FFF8 & 0x200000) {
            FIELD(arg0, u8, 0xA) = (u8)(temp_a3 + 1);
            F2_func_006F21E0((DrawObjFull *) arg0, 1);
            F2_func_005B29C0(arg0);
        }
        break;
    case 2:
        if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
            FIELD(arg0, u8, 0xA) += 1;
        }
        break;
    case 3:
        temp_v1 = FIELD(arg0, u8, 0xCE7);
        if ((s32)temp_v1 < 8) {
            FIELD(arg0, u8, 0xCE7) = 0xFF;
            FIELD(arg0, s8, 1) = 0;
            FIELD(arg0, s8, 8) = 4;
            FIELD(arg0, s8, 9) = 0;
            FIELD(arg0, u8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
            return;
        }
        FIELD(arg0, u8, 0xCE7) = (u8)(temp_v1 - 8);
        break;
    }
}


void F2_func_006F21E0(DrawObjFull *arg0, s32 arg1) {
    f32 var_f0;

    f32 var_f13;

    if ((s32)D_0023BF7C >= 0) {
        var_f0 = (f32)D_0023BF7C;
    } else {
        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    var_f13 = 10.0f * var_f0;
    if (arg0->unk520 != arg1) {
        if (arg0->act[0] == 0) {
            var_f13 = 0.0f;
        }
        F2_func_0057CB50(arg0, (s16)(arg1), 0.0f, var_f13);
        return;
    }
    func_0055C030((Thing *) arg0, 1.0f);
}


s32 F2_func_006F2270(u8 *arg0, u8 *arg1) {
    u8 frame[0x70];
    Vec3 v;

    s64 var_s3;

    if (FIELD(arg0, u8, 0x45) & 1) {
    } else {
        FIELD(arg1, s16, 0x14) = (s16)((D_00306590.unkC == 0) ? 0x12C : 0x96);
        var_s3 = (s8)(func_006A1F80(FIELD(arg0, s8, 0x22), (s8 *) F2_D_00753180));
        if (var_s3 < 0) {
            FIELD(arg0, u8, 0x40) = 0xFF;
            func_00576DA0(arg0, FIELD(arg0, u8, 0x40));
        } else {
            func_006A2D30(arg0, (s8 *) F2_D_00753180, (s8)FIELD(arg0, u8, 0x40), (s8 *)(frame + 0x6C));
            if ((u8)FIELD(arg0, s8, 0x22) == FIELD(frame, s8, 0x6D)) {
                var_s3 = (s64)(s8)FIELD(arg0, u8, 0x40);
            }
            func_006A2D30(arg0, (s8 *) F2_D_00753180, (s8)var_s3, (s8 *)(frame + 0x6C));
            v.x = (f32)FIELD(arg0, s32, 0x10);
            v.y = (f32)FIELD(arg0, s32, 0x14);
            v.z = (f32)FIELD(arg0, s32, 0x18);
            FIELD(arg1, s16, 0x10) = (s16)((s8)(func_005CD380(&v.x, FIELD(frame, s8, 0x6D), FIELD(frame, s8, 0x6E), FIELD(frame, s8, 0x6C))));
            FIELD(arg1, s16, 0x16) = (s16)((s8)(func_005CD130(&v.x, FIELD(frame, s8, 0x6D), FIELD(frame, s8, 0x6E), FIELD(frame, s8, 0x6C), (s8)FIELD(arg1, s8, 0x10))));
            func_005774D0(arg0, &v.x, 0, var_s3 & 0xFF);
            FIELD(arg1, s8, 0x18) = 0;
        }
    }
    return 0;
}


s32 F2_func_006F23F0(EnemySet *arg0, u8 *arg1) {
    u8 frame[0x90];
    s16 temp_v0;
    s32 temp_s6;
    s64 temp_a1;
    s64 temp_s2;
    s64 var_a1;
    s8 var_s0;
    s8 var_s3;
    u8 var_a3;

    u8 var_v0;

    if (arg0->room != 4) {
        arg0->unk20 = 1;
    }
    if (D_0048BF60.unk28 != 0) {
        return 0;
    }
    if (arg0->unk2E == 0) {
        return 0;
    }
    if (arg0->leg == 0xFF) {
        return 0;
    }
    if (arg0->unk45 & 1) {
        return 0;
    }
    if ((D_0048AD94 & 0x400000) && !(D_0048AD94 & 0x800000)) {
        return 0;
    }
    temp_v0 = FIELD(arg1, s16, 0x14) - 1;
    FIELD(arg1, s16, 0x14) = temp_v0;
    if (((s16)(temp_v0)) > 0) {
        return 0;
    }
    func_006A2D30(arg0, (s8 *) F2_D_00753180, (s8)arg0->leg, (s8 *)(frame + 0x8C));
    FIELD(arg1, s16, 0x14) = (s16)((D_00306590.unkC == 0) ? 0x12C : 0x96);
    if (FIELD(arg1, s16, 0x16) == 0) {
        FIELD(arg1, u16, 0x10) += 1;
        FIELD(arg1, s16, 0x16) = (s16)((s8)(func_005CD130((f32 *)(frame + 0x80), FIELD(frame, s8, 0x8D), FIELD(frame, s8, 0x8E), FIELD(frame, s8, 0x8C), (s8)FIELD(arg1, s8, 0x10))));
        if (FIELD(arg1, s16, 0x16) >= 0) {
            func_00576CC0(arg0, (f32 *)(frame + 0x80));
        }
        return 0;
    }
    var_s3 = FIELD(frame, s8, 0x8E);
    if ((arg0->room == 4) && (((s8)(var_s3)) != 6)) {
        arg0->leg = 0;
        var_s3 = (s8)((s8)(6));
        goto block_30;
    }
    if (arg0->room == 6) {
        if (((s8)(var_s3)) != 5) {
            var_v0 = 1;
            var_s3 = (s8)((s8)(5));
            goto block_29;
        }
        goto block_26;
    }
block_26:
    var_a1 = (s64)(s64)var_s3 << 0x38;
    if (arg0->room == 0xC) {
        if (((s8)(var_s3)) != 5) {
            var_v0 = 3;
            var_s3 = (s8)((s8)(5));
block_29:
            arg0->leg = var_v0;
        }
block_30:
        var_a1 = (s64)(s64)var_s3 << 0x38;
    }
    temp_a1 = var_a1 >> 0x38;
    if (temp_a1 <= 0) {
        return 0;
    }
    FIELD(arg1, s16, 0x14) = (s16)((D_00306590.unkC == 0) ? 0x12C : 0x96);
    temp_s6 = var_s3 & 0xFF;
    if (arg0->room == temp_a1) {
        return 0;
    }
    temp_s2 = (s8)(F2_func_005DA960((s32)arg0->room, temp_s6));
    if (temp_s2 >= 0) {
        func_006A1FE0(arg0, (s8 *) F2_D_00753180);
        FIELD(arg1, s16, 0x16) = (s16)((s8)(func_005CD370((f32 *)(frame + 0x80), var_s3, (s8)arg0->room)));
        var_a3 = temp_s2 & 0xFF;
        if (FIELD(arg1, s16, 0x16) >= 0) {
            var_s0 = FIELD(&F2_D_00753180[arg0->leg], s8, 1);
            if (var_s0 < 0) {
                var_s0 = (s8) *F2_D_00753180;
            }
            FIELD(arg1, u16, 0x10) = (u16)((s8)(func_005CD380((f32 *)(frame + 0x80), var_s3, var_s0, (s8)arg0->room)));
            FIELD(arg1, s16, 0x16) = (s16)((s8)(func_005CD130((f32 *)(frame + 0x80), var_s3, var_s0, (s8)arg0->room, (s8)FIELD(arg1, s8, 0x10))));
            var_a3 = temp_s2 & 0xFF;
        }
        func_005775E0(arg0, (u8)temp_s6, (f32 *)(frame + 0x80), var_a3);
        func_00576DA0(arg0, arg0->leg);
        return 1;
    }
    return 0;
}


void F2_func_006F2810(Thing *arg0, f32 fparg0) {
    u8 frame[0x40];
    Vec3 v;

    switch (((u16)arg0->layers[0].frame)) {
    case 0x69:
        func_00578DB0(6, arg0, 8, 2, fparg0);
        func_00578DB0(0x2C, arg0, 8, 0, fparg0);
        break;
    case 0x96:
        func_00578DB0(4, arg0, 1, 0, fparg0);
        func_00578DB0(0x21, arg0, 1, 0, fparg0);
        func_00578DB0(0x3E, arg0, 1, 0, fparg0);
        break;
    case 0x97:
        func_00578DB0(4, arg0, 1, 0, fparg0);
        func_00578DB0(0xE, arg0, 1, 0, fparg0);
        func_00578DB0(0x1C, arg0, 1, 0, fparg0);
        func_00578DB0(0x26, arg0, 2, 0, fparg0);
        break;
    case 0xFA:
        func_00578DB0(4, arg0, 0, 0, fparg0);
        func_00578DB0(0x18, arg0, 0, 0, fparg0);
        break;
    case 0xFB:
        func_00578DB0(0, arg0, 0, 0, fparg0);
        break;
    case 0xFC:
        func_00578DB0(4, arg0, 0, 0, fparg0);
        break;
    case 0xFD:
        func_00578DB0(0xA, arg0, 1, 0, fparg0);
        func_00578DB0(0x26, arg0, 1, 0, fparg0);
        break;
    case 0x12C:
    case 0x12D:
    case 0x12E:
        func_00578DB0(0, arg0, 6, 0, fparg0);
        break;
    case 0x130:
        FIELD(&v.x, f32, 0) = arg0->pos[0];
        FIELD(&v.x, f32, 4) = (f32)arg0->pos[1];
        FIELD(&v.x, f32, 8) = (f32)arg0->pos[2];
        v.y += 200.0f;
        func_005E5B40(&v.x, (frame + 0x3F), 0x81);
        if (FIELD(frame, u8, 0x3F) == 0x81) {
            func_00578DB0(2, arg0, 0xD, 0, fparg0);
            return;
        }
        func_00578DB0(2, arg0, 4, 0, fparg0);
        break;
    case 0x132:
        func_00578DB0(0x26, arg0, 0, 0, fparg0);
        break;
    case 0x15E:
        func_00578DB0(2, arg0, 0xA, 0, fparg0);
        func_00578DB0(6, arg0, 0xC, 0, fparg0);
        break;
    case 0x15F:
        func_00578DB0(4, arg0, 1, 0, fparg0);
        func_00578DB0(0x1E, arg0, 1, 0, fparg0);
        break;
    }
}


void F2_func_006F2B70(Thing *arg0) {
    s32 temp_a1;

    s32 var_v0;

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
    if (arg0->unk5 != 0) {
        arg0->unk54A |= 0x21;
    }
    func_00579A40(arg0, arg0->target);
    func_0060EB00(arg0);
    if ((arg0->unk13F != 0) && (F2_func_006F71B0(arg0) != 0)) {
        F2_func_006F70D0((u8 *)arg0);
        func_00576690(arg0, 2);
    }
    arg0->unkC29 = arg0->unkBA3;
    FIELD(arg0, f32, 0xD28) = (f32)arg0->unk170;
    if (arg0->hp <= 0) {
        var_v0 = arg0->unkC94 | 0x201;
    } else {
        arg0->unkC94 &= ~1;
        var_v0 = arg0->unkC94 & ~0x200;
    }
    arg0->unkC94 = var_v0;
    temp_a1 = arg0->unkC94;
    arg0->unkC94 = temp_a1 & ~8;
    arg0->unkC94 |= 0x40;
    ((s16 (*)(Thing *, s32)) F2_D_0074EC20[arg0->act[0]])(arg0, temp_a1);
    F2_func_006F75E0((u8 *)arg0);
    if (arg0->unkC82 == 0) {
        func_0062CA30(arg0);
    }
    func_006031B0(arg0);
    func_00577870(arg0, F2_D_0074EC10, &arg0->padCD0[8]);
    F2_func_006F77F0((u8 *)arg0);
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_006F2D10(Thing *arg0) {
    u8 frame[0x30];

    u8 *temp_v1;

    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 1;
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    arg0->unkBA5 = 1;
    arg0->unkC94 |= 0x201;
    arg0->unk1A8 = NULL;
    arg0->unk1D8 = (u8 *) F2_D_0024A3F8;
    temp_v1 = FIELD(F2_D_00735104, u8 *, 0);
    arg0->unkC70.v[0] = FIELD(temp_v1, f32, 0);
    arg0->unkC70.v[1] = FIELD(temp_v1, f32, 4);
    arg0->unkC70.v[2] = FIELD(temp_v1, f32, 8);
    arg0->unkC70.v[3] = FIELD(temp_v1, f32, 0xC);
    arg0->unk1AC.v[0] = arg0->unkC70.v[0];
    arg0->unk1AC.v[1] = arg0->unkC70.v[1];
    arg0->unk1AC.v[2] = arg0->unkC70.v[2];
    arg0->unk1AC.v[3] = arg0->unkC70.v[3];
    arg0->unk1BC.v[0] = arg0->unk1AC.v[0];
    arg0->unk1BC.v[1] = arg0->unk1AC.v[1];
    arg0->unk1BC.v[2] = arg0->unk1AC.v[2];
    arg0->unk1BC.v[3] = arg0->unk1AC.v[3];
    arg0->unkC94 |= 4;
    arg0->unk190 = 0x20FFFF;
    arg0->unk194 = 0;
    arg0->padCD0[0x18] = 0;
    arg0->pushA.unk2[2] = 0;
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    arg0->unkD1C[0xB] = 1;
    arg0->unk552 = 0xA;
    arg0->unk551 = 2;
    arg0->unk12 = 0;
    func_005E5AF0(arg0, arg0->pos, 0xFF);
    if (arg0->unk174 == 1) {
        arg0->unk170 = func_005E5B40(arg0->pos, (frame + 0x2F), 1);
    }
    FIELD(arg0, f32, 0xD28) = (f32)arg0->unk170;
    if (FIELD((D_0071A075 + (arg0->set * 0x60)), u8, 0) & 3) {
        F2_func_006F7500((DrawObjFull *) arg0, 0x15, 0.0f);
        arg0->act[0] = 4;
        arg0->act[1] = arg0->unkB9E;
        arg0->act[2] = 5;
        arg0->act[3] = 0;
        arg0->hp = 0;
        if (arg0->unk174 != 0xFF) {
            arg0->pos[1] = arg0->unk170;
        } else {
            arg0->pos[1] = -4000.0f;
        }
        F2_func_006F70D0((u8 *)arg0);
        arg0->unkC36 = 1;
        return;
    }
    FIELD(arg0, f32, 0xD30) = (f32)arg0->pos[0];
    FIELD(arg0, f32, 0xD34) = (f32)arg0->pos[1];
    FIELD(arg0, f32, 0xD38) = (f32)arg0->pos[2];
    if (arg0->unkC2B == 0) {
        if (arg0->unk174 != 0xFF) {
            if (!(arg0->pos[1] < (1.0f + arg0->unk170))) {
                goto block_11;
            }
            arg0->unkBA5 = 0;
        } else {
block_11:
            arg0->unkBA5 = 1;
        }
        if (arg0->unkBA5 != 0) {
            F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
            func_0055C4E0(arg0);
            arg0->act[0] = 1;
            arg0->act[1] = 8;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
        } else {
            F2_func_006F7500((DrawObjFull *) arg0, 0, 0.0f);
            func_0055C4E0(arg0);
            arg0->act[0] = 1;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
        }
        F2_func_006F70D0((u8 *)arg0);
        arg0->unkC36 = 1;
        return;
    }
    arg0->act[0] = 5;
    arg0->act[1] = arg0->unkC2B;
    arg0->act[2] = 0;
    arg0->act[3] = 0;
    F2_func_006F7500((DrawObjFull *) arg0, 0, 0.0f);
    arg0->unkD1C[0xB] = 0;
}


void F2_func_006F3020(Thing *arg0) {
    func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0xA);
    ((s16 (*)(Thing *)) F2_D_0074EC50[arg0->act[1]])(arg0);
}


void F2_func_006F3080(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->unkE = func_00603480();
        F2_func_006F7500((DrawObjFull *) arg0, 0, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
            return;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) == 2) {
            arg0->unkE--;
            if (((s16)(arg0->unkE)) < 0) {
                F2_func_006F6CE0((u8 *)arg0);
                return;
            }
        } else {
            if (func_00604000(arg0, 0xFA) != 0) {
                arg0->act[2] += 1;
                arg0->unkC = func_006033A0(arg0->unkC86);
            }
        }
        break;
    case 2:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
        } else {
            arg0->unkC--;
            if (((s16)(arg0->unkC)) < 0) {
                if (func_00604000(arg0, 0xFA) != 0) {
                    F2_func_006F6E50((u8 *)arg0);
                } else {
                    arg0->act[2] = 1;
                }
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F3200(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F7500((DrawObjFull *) arg0, 1, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
            return;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) == 2) {
            F2_func_006F6CE0((u8 *)arg0);
            return;
        }
        if (func_00604000(arg0, 0xFA) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = func_006033A0(arg0->unkC86);
        }
        break;
    case 2:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
        } else {
            arg0->unkC--;
            if (((s16)(arg0->unkC)) < 0) {
                if (func_00604000(arg0, 0xFA) != 0) {
                    F2_func_006F6E50((u8 *)arg0);
                } else {
                    arg0->act[2] = 1;
                }
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F3350(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F7500((DrawObjFull *) arg0, 2, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
            return;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) == 2) {
            F2_func_006F6CE0((u8 *)arg0);
            return;
        }
        if (func_00604000(arg0, 0xFA) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = func_006033A0(arg0->unkC86);
        }
        break;
    case 2:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
        } else {
            arg0->unkC--;
            if (((s16)(arg0->unkC)) < 0) {
                if (func_00604000(arg0, 0xFA) != 0) {
                    F2_func_006F6E50((u8 *)arg0);
                } else {
                    arg0->act[2] = 1;
                }
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F34A0(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        F2_func_006F7500((DrawObjFull *) arg0, 3, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
            return;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) == 2) {
            F2_func_006F6CE0((u8 *)arg0);
            return;
        }
        if (func_00604000(arg0, 0xFA) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = func_006033A0(arg0->unkC86);
        }
        break;
    case 2:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
        } else {
            arg0->unkC--;
            if (((s16)(arg0->unkC)) < 0) {
                if (func_00604000(arg0, 0xFA) != 0) {
                    F2_func_006F6E50((u8 *)arg0);
                } else {
                    arg0->act[2] = 1;
                }
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F3600(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        F2_func_006F7500((DrawObjFull *) arg0, 4, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
            return;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) == 2) {
            F2_func_006F6CE0((u8 *)arg0);
            return;
        }
        if (func_00604000(arg0, 0xFA) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = func_006033A0(arg0->unkC86);
        }
        break;
    case 2:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
        } else {
            arg0->unkC--;
            if (((s16)(arg0->unkC)) < 0) {
                if (func_00604000(arg0, 0xFA) != 0) {
                    F2_func_006F6E50((u8 *)arg0);
                } else {
                    arg0->act[2] = 1;
                }
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F3760(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        if (func_001ADEF0(1) & 0xFFFF & 1) {
            F2_func_006F7500((DrawObjFull *) arg0, 5, 0.0f);
        } else {
            F2_func_006F7500((DrawObjFull *) arg0, 0x1B, 0.0f);
        }
        func_0055C4E0(arg0);
        break;
    case 1:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
            return;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) == 2) {
            F2_func_006F6CE0((u8 *)arg0);
            return;
        }
        if (func_00604000(arg0, 0xFA) != 0) {
            arg0->act[2] += 1;
            arg0->unkC = func_006033A0(arg0->unkC86);
        }
        break;
    case 2:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
        } else {
            arg0->unkC--;
            if (((s16)(arg0->unkC)) < 0) {
                if (func_00604000(arg0, 0xFA) != 0) {
                    F2_func_006F6E50((u8 *)arg0);
                } else {
                    arg0->act[2] = 1;
                }
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F38F0(Thing *arg0) {
    u8 temp_a1;

    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->unkE = func_00603480();
        F2_func_006F7500((DrawObjFull *) arg0, 6, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
            return;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) == 2) {
            arg0->unkE--;
            if (((s16)(arg0->unkE)) < 0) {
                F2_func_006F6CE0((u8 *)arg0);
                return;
            }
        } else {
            if (func_00604000(arg0, 0xFA) != 0) {
                arg0->act[2] += 1;
                arg0->unkC = func_006033A0(arg0->unkC86);
            }
        }
        break;
    case 2:
        if (arg0->unk12 != 0) {
            F2_func_006F6E50((u8 *)arg0);
        } else {
            arg0->unkC--;
            if (((s16)(arg0->unkC)) < 0) {
                if (func_00604000(arg0, 0xFA) != 0) {
                    F2_func_006F6E50((u8 *)arg0);
                } else {
                    arg0->act[2] = 1;
                }
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F3A70(Thing *arg0) {
    arg0->unkC82 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F7500((DrawObjFull *) arg0, 7, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if (!(arg0->layers[0].unk0 < 20.0f)) {
            arg0->unkC82 = 0;
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        break;
    }
}


void F2_func_006F3B10(Thing *arg0) {
    u8 frame[0x90];
    f32 *temp_a0_2;
    f32 *temp_a0_3;
    f32 *temp_a0_4;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 var_f0;
    f32 var_f20;
    f32 var_f4;
    s32 temp_a0;
    s32 temp_v0;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_v1;
    s32 var_s0_2;
    s64 temp_v1_5;
    s64 var_a0;
    s64 var_s0;
    s32 temp_v1;
    u8 *temp_s1;

    temp_s1 = arg0->target;
    func_0055C030(arg0, 1.0f);
    if (func_00604000(arg0, 0xFA) != 0) {
        arg0->unkD1C[0xB] = 0;
    } else {
        if (arg0->unkD1C[0xB] == 0) {
            FIELD(arg0, f32, 0xD30) = (f32) arg0->pos[0];
            FIELD(arg0, f32, 0xD34) = (f32) arg0->pos[1];
            FIELD(arg0, f32, 0xD38) = (f32) arg0->pos[2];
        }
        arg0->unkD1C[0xB] = 1;
    }
    temp_v1 = arg0->act[2];
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            return;
        }
        arg0->act[2] = temp_v1 + 1;
        arg0->unkBA5 = 1;
        arg0->unkCC = 0.0f;
        arg0->unkD4 = 0.0f;
        arg0->unkD0 = 3.5f;
        arg0->unk10 = 0xB4;
        arg0->unkC = 0x5A;
        if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 8)) {
            FIELD(arg0, s16, 0x9C) = 0;
            FIELD(arg0, s16, 0xD3C) = 0;
        }
        F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
        func_0055C4E0(arg0);
        goto block_12;
    }
block_12:
    temp_v0 = arg0->unkC - 1;
    arg0->unkC = temp_v0;
    if (((s16)(temp_v0)) <= 0) {
        arg0->unkC = 0x5A;
        func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 8, 0);
    }
    arg0->unkC82 = 1;
    F2_func_006F76F0((u8 *)arg0);
    arg0->unk9A = 0;
    temp_v1_2 = FIELD(arg0, s16, 0xD3C);
    var_s0 = 0;
    if (temp_v1_2 > 0) {
        temp_v1_3 = temp_v1_2 - 1;
        FIELD(arg0, s16, 0xD3C) = temp_v1_3;
        if (((s16)(temp_v1_3)) <= 0) {
            FIELD(arg0, s16, 0xD3C) = 0;
        }
        arg0->unk9A = FIELD(arg0, s16, 0x9C);
    } else if (F2_func_006F78F0((u8 *)arg0, (frame + 0x60), (frame + 0x80), 0, 100.0f) != 0) {
        temp_v1_4 = FIELD(arg0, s16, 0x9C);
        if (temp_v1_4 != 0) {
            if (((s16)(temp_v1_4)) >= 0) {
                var_v1 = D_0023BF7C << 0xA;
            } else {
                var_v1 = (s32) D_0023BF7C * -0x400;
            }
        } else {
            func_003405D0(300.0f, (f32 *)(frame + 0x70), (const f32 *)(frame + 0x60));
            func_003404F0((f32 *)((Vec3 *) (frame + 0x70)), (const f32 *)((Vec3 *) (frame + 0x70)), (const f32 *)(frame + 0x80));
            if (((s16)((((s16)(func_00346C50(arg0->pos, (const f32 *)(frame + 0x70)))) - arg0->rot[1]))) >= 0) {
                var_v1 = D_0023BF7C << 0xA;
            } else {
                var_v1 = (s32) D_0023BF7C * -0x400;
            }
        }
        arg0->unk9A = var_v1;
        FIELD(arg0, s16, 0xD3C) = (s16) (4 / (s32) D_0023BF7C);
    } else {
        if (arg0->unkD1C[0xB] != 0) {
            temp_f2 = FIELD(arg0, f32, 0xD30) - arg0->pos[0];
            temp_f0 = FIELD(arg0, f32, 0xD38) - arg0->pos[2];
            var_f20 = func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0));
            var_a0 = (s16)((((s16)(func_00346C50(arg0->pos, (f32 *) &arg0->pushB.unk2[0xC]))) - arg0->rot[1]));
        } else {
            var_f20 = arg0->unkBD4;
            var_a0 = (s64) arg0->unkBD8;
        }
        if (!(var_f20 <= 125.0f) && ((temp_v1_5 = (s16)(var_a0), ((temp_v1_5 < 0x38F) == 0)) || (temp_v1_5 < -0x38E))) {
            arg0->unk9A = func_006034E0((s16) var_a0, arg0->unkBDC);
        }
        FIELD(arg0, s16, 0xD3C) = 0;
    }
    temp_a0 = arg0->unk9A;
    if (temp_a0 > 0) {
        var_s0 = 2;
    } else if (temp_a0 < 0) {
        var_s0 = 1;
    }
    arg0->rot[1] += temp_a0;
    FIELD(arg0, s16, 0x9C) = (s16) arg0->unk9A;
    if (var_s0 != 0) {
        if (((s8)(var_s0)) == 1) {
            temp_v1_6 = arg0->rot[2] + 0x400;
            arg0->rot[2] = temp_v1_6;
            if (((s16)(temp_v1_6)) >= 0x2000) {
                arg0->rot[2] = 0x2000;
            }
        } else {
            temp_v1_7 = arg0->rot[2] - 0x400;
            arg0->rot[2] = temp_v1_7;
            if (((s16)(temp_v1_7)) < -0x1FFF) {
                arg0->rot[2] = -0x2000;
            }
        }
    } else {
        temp_v1_8 = arg0->rot[2];
        if (temp_v1_8 > 0) {
            temp_v1_9 = temp_v1_8 - 0x400;
            arg0->rot[2] = temp_v1_9;
            if (((s16)(temp_v1_9)) <= 0) {
                goto block_49;
            }
        } else {
            temp_v1_10 = temp_v1_8 + 0x400;
            arg0->rot[2] = temp_v1_10;
            if (((s16)(temp_v1_10)) >= 0) {
block_49:
                arg0->rot[2] = 0;
            }
        }
    }
    var_s0_2 = 0;
    if (arg0->unk4 != 0) {
        temp_f2_2 = arg0->pos[1];
        if (!((*D_0047092C - 100.0f) <= temp_f2_2)) {
            temp_a0_2 = arg0->pos;
            func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) &arg0->unkCC));
            var_s0_2 = 1;
        } else {
            temp_a0_3 = arg0->pos;
            if ((*D_0047092C - 20.0f) < temp_f2_2) {
                func_00340560(temp_a0_3, temp_a0_3, &arg0->unkCC);
            }
        }
    } else {
        FIELD((frame + 0x50), f32, 0) = arg0->pos[0];
        FIELD((frame + 0x50), f32, 4) = (f32) arg0->pos[1];
        FIELD((frame + 0x50), f32, 8) = (f32) arg0->pos[2];
        FIELD(frame, f32, 0x54) += 500.0f;
        var_f0 = func_005E5B40((const f32 *)(frame + 0x50), (frame + 0x8F), 0x81);
        if (FIELD(frame, u8, 0x8F) != 0x81) {
            var_f0 = FIELD(arg0, f32, 0xD28);
        }
        var_f4 = var_f0;
        if (arg0->unkD1C[0xB] != 0) {

        } else {
            var_f4 = FIELD(temp_s1, f32, 0x3C);
        }
        temp_f3 = arg0->pos[1];
        if ((200.0f + var_f0) <= temp_f3) {
            if (!((200.0f + var_f4) < temp_f3)) {
                goto block_63;
            }
            temp_a0_4 = arg0->pos;
            if ((250.0f + var_f0) <= temp_f3) {
                func_00340560(temp_a0_4, temp_a0_4, &arg0->unkCC);
            }
        } else {
block_63:
            func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
            var_s0_2 = 1;
        }
    }
    if (var_s0_2 != 0) {
        temp_v1_11 = arg0->rot[0] - 0x400;
        arg0->rot[0] = temp_v1_11;
        if (((s16)(temp_v1_11)) < -0xFFF) {
            arg0->rot[0] = -0x1000;
        }
    } else {
        temp_v1_12 = arg0->rot[0] + 0x400;
        arg0->rot[0] = temp_v1_12;
        if (((s16)(temp_v1_12)) >= 0) {
            arg0->rot[0] = 0;
        }
    }
    temp_v1_13 = arg0->unk10 - 1;
    arg0->unk10 = temp_v1_13;
    if (((s16)(temp_v1_13)) <= 0) {
        arg0->unk10 = 0xB4;
        if (func_001ADEF0(1) & 0xFFFF & 0xF) {
            func_005AD5B0(arg0, 2);
        }
    }
    temp_v1_14 = arg0->unkE - 1;
    arg0->unkE = temp_v1_14;
    if (((s16)(temp_v1_14)) <= 0) {
        F2_func_006F6F10(arg0);
    }
}


void F2_func_006F4130(Thing *arg0) {
    u8 frame[0x30];
    f32 temp_f0;

    s16 temp_v1;

    temp_v1 = arg0->rot[2];
    if (temp_v1 > 0) {
        arg0->rot[2] = temp_v1 - 0x400;
        if (((s16)(arg0->rot[2])) <= 0) {
            goto block_4;
        }
    } else {
        arg0->rot[2] = temp_v1 + 0x400;
        if (((s16)(arg0->rot[2])) >= 0) {
block_4:
            arg0->rot[2] = 0;
        }
    }
    arg0->rot[0] = 0;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F76E0((u8 *)&arg0->unkCC, 0.0f, -4.5f, 0.0f);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
        if (!((22.5f + func_005E5B40(arg0->pos, (frame + 0x2F), 0xFF)) < arg0->pos[1])) {
            arg0->act[2] += 1;
            F2_func_006F7500((DrawObjFull *) arg0, 8, 0.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 2:
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
        temp_f0 = func_005E5B40(arg0->pos, (frame + 0x2F), 0xFF);
        if (!(temp_f0 < arg0->pos[1])) {
            arg0->pos[1] = temp_f0;
            arg0->unkBA5 = 0;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) == 1) {
            F2_func_006F7030((u8 *)arg0, 1, 0);
        }
        break;
    }
}


void F2_func_006F42C0(Thing *arg0) {
    s16 temp_v0_3;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkBA5 = 1;
        arg0->unkCC = 0.0f;
        arg0->unkD4 = 0.0f;
        arg0->unkD0 = 2.5f;
        break;
    case 1:
        arg0->unkC82 = 1;
        if (!(arg0->pos[1] < ((f32)0x5DC + FIELD(arg0, f32, 0xD28)))) {
            arg0->act[0] = 5;
            arg0->act[1] = 3;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            return;
        }
        F2_func_006F76F0((u8 *)arg0);
        if (((f32)0x6A4 + FIELD(arg0, f32, 0xD28)) != 0.0f) {
            arg0->pos[1] += arg0->unkD0;
            arg0->rot[0] -= 0x400;
            if (((s16)(arg0->rot[0])) < -0xFFF) {
                arg0->rot[0] = -0x1000;
            }
        } else {
            arg0->rot[0] += 0x400;
            if (((s16)(arg0->rot[0])) >= 0) {
                arg0->rot[0] = 0;
            }
        }
        temp_v0_3 = arg0->rot[2];
        if (temp_v0_3 > 0) {
            arg0->rot[2] = temp_v0_3 - 0x400;
            if (((s16)(arg0->rot[2])) <= 0) {
                goto block_15;
            }
        } else {
            arg0->rot[2] = temp_v0_3 + 0x400;
            if (((s16)(arg0->rot[2])) >= 0) {
block_15:
                arg0->rot[2] = 0;
            }
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F4440(Thing *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkD0 = D_00239D4C;
        arg0->unkCC = 0.0f;
        arg0->unkD4 = 0.0f;
        F2_func_006F7500((DrawObjFull *) arg0, 0x1A, 20.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        arg0->pos[1] += FIELD(arg0, f32, 0xD1C);
        FIELD(arg0, f32, 0xD1C) += arg0->unkD0;
        temp_f1 = FIELD(arg0, f32, 0xD28);
        if (arg0->pos[1] <= temp_f1) {
            arg0->pos[1] = temp_f1;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) == 1) {
            arg0->act[2] += 1;
            F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
            func_0055C4E0(arg0);
        }
        break;
    case 2:
        arg0->pos[1] += FIELD(arg0, f32, 0xD1C);
        FIELD(arg0, f32, 0xD1C) += arg0->unkD0;
        temp_f1_2 = FIELD(arg0, f32, 0xD28);
        if (arg0->pos[1] <= temp_f1_2) {
            arg0->pos[1] = temp_f1_2;
        }
        if (!(FIELD(arg0, f32, 0xD1C) < 1.0f)) {
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        func_0055C030(arg0, 1.0f);
        break;
    }
}


void F2_func_006F45C0(Thing *arg0) {
    u8 frame[0x70];
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f3;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v0_4;
    s16 temp_v0_7;
    s16 var_v0;
    s32 var_s0_2;
    s64 var_s0;
    u8 *temp_s1;

    temp_s1 = arg0->target;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkBA5 = 1;
        arg0->unkCC = 0.0f;
        arg0->unkD4 = 0.0f;
        arg0->unkD0 = 3.5f;
        arg0->unk10 = 0xB4;
        arg0->unkC = 0x5A;
        if ((arg0->unkBE8[0] != 1) || (arg0->unkBE8[1] != 0xC)) {
            FIELD(arg0, s16, 0x9C) = 0;
            FIELD(arg0, s16, 0xD3C) = 0;
        }
        F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
        func_0055C4E0(arg0);
        arg0->unkC9B = func_006022A0(arg0->pos, -1);
        arg0->unkC9A = (s8)arg0->unkC9B;
        arg0->unkC9B = func_00602480(arg0->unkC44, arg0->pos, arg0->unkC9A, 0, -1, arg0->rot[1]);
    case 1:
        arg0->unkC--;
        if (((s16)(arg0->unkC)) <= 0) {
            arg0->unkC = 0x5A;
            func_001B79B0(arg0, (func_001ADEF0(1) & 0xFFFF & 1) + 8, 0);
        }
        arg0->unkC82 = 1;
        F2_func_006F76F0((u8 *)arg0);
        arg0->unk9A = 0;
        temp_v0_2 = FIELD(arg0, s16, 0xD3C);
        var_s0 = 0;
        if (temp_v0_2 > 0) {
            temp_v0_3 = temp_v0_2 - 1;
            FIELD(arg0, s16, 0xD3C) = temp_v0_3;
            if (((s16)(temp_v0_3)) <= 0) {
                FIELD(arg0, s16, 0xD3C) = 0;
            }
            arg0->unk9A = FIELD(arg0, s16, 0x9C);
        } else if (F2_func_006F78F0((u8 *)arg0, (frame + 0x40), (frame + 0x60), 0, 100.0f) != 0) {
            temp_v0_4 = FIELD(arg0, s16, 0x9C);
            if (temp_v0_4 != 0) {
                if (((s16)(temp_v0_4)) >= 0) {
                    var_v0 = D_0023BF7C * 0x555;
                } else {
                    var_v0 = D_0023BF7C * -0x555;
                }
            } else {
                func_003405D0(300.0f, (f32 *)(frame + 0x50), (const f32 *)(frame + 0x40));
                func_003404F0((f32 *)((Vec3 *) (frame + 0x50)), (const f32 *)((Vec3 *) (frame + 0x50)), (const f32 *)(frame + 0x60));
                if (((s16)((((s16)(func_00346C50(arg0->pos, (const f32 *)(frame + 0x50)))) - arg0->rot[1]))) >= 0) {
                    var_v0 = D_0023BF7C * 0x555;
                } else {
                    var_v0 = D_0023BF7C * -0x555;
                }
            }
            arg0->unk9A = var_v0;
            FIELD(arg0, s16, 0xD3C) = (s16)(4 / (s32)D_0023BF7C);
        } else {
            temp_f2 = arg0->unkC44[0] - arg0->pos[0];
            temp_f0 = arg0->unkC44[2] - arg0->pos[2];
            if (func_00341860((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) <= 125.0f) {
                arg0->unkC9A = (s8)arg0->unkC9B;
                arg0->unkC9B = func_00602480(arg0->unkC44, arg0->pos, arg0->unkC9A, 0, -1, arg0->rot[1]);
            }
            arg0->unk9A = func_006034E0((s16)((s16)(func_00346C50(arg0->pos, arg0->unkC44))), arg0->unkBDC);
            FIELD(arg0, s16, 0xD3C) = 0;
        }
        if (arg0->unk9A > 0) {
            var_s0 = 2;
        } else if (arg0->unk9A < 0) {
            var_s0 = 1;
        }
        arg0->rot[1] += arg0->unk9A;
        FIELD(arg0, s16, 0x9C) = (s16)arg0->unk9A;
        if (var_s0 != 0) {
            if (((s8)(var_s0)) == 1) {
                arg0->rot[2] += 0x400;
                if (((s16)(arg0->rot[2])) >= 0x2000) {
                    arg0->rot[2] = 0x2000;
                }
            } else {
                arg0->rot[2] -= 0x400;
                if (((s16)(arg0->rot[2])) < -0x1FFF) {
                    arg0->rot[2] = -0x2000;
                }
            }
        } else {
            temp_v0_7 = arg0->rot[2];
            if (temp_v0_7 > 0) {
                arg0->rot[2] = temp_v0_7 - 0x400;
                if (((s16)(arg0->rot[2])) <= 0) {
                    goto block_39;
                }
            } else {
                arg0->rot[2] = temp_v0_7 + 0x400;
                if (((s16)(arg0->rot[2])) >= 0) {
block_39:
                    arg0->rot[2] = 0;
                }
            }
        }
        var_s0_2 = 0;
        if (arg0->unk4 != 0) {
            temp_f2_2 = arg0->pos[1];
            if (!((*D_0047092C - 100.0f) <= temp_f2_2)) {
                func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
                var_s0_2 = 1;
            } else if ((*D_0047092C - 20.0f) < temp_f2_2) {
                func_00340560(arg0->pos, arg0->pos, &arg0->unkCC);
            }
        } else {
            temp_f2_3 = FIELD(arg0, f32, 0xD28);
            temp_f3 = arg0->pos[1];
            if ((200.0f + temp_f2_3) <= temp_f3) {
                if (!((200.0f + FIELD(temp_s1, f32, 0x3C)) < temp_f3)) {
                    goto block_49;
                }
                if ((250.0f + temp_f2_3) <= temp_f3) {
                    func_00340560(arg0->pos, arg0->pos, &arg0->unkCC);
                }
            } else {
block_49:
                func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
                var_s0_2 = 1;
            }
        }
        if (var_s0_2 != 0) {
            arg0->rot[0] -= 0x400;
            if (((s16)(arg0->rot[0])) < -0xFFF) {
                arg0->rot[0] = -0x1000;
            }
        } else {
            arg0->rot[0] += 0x400;
            if (((s16)(arg0->rot[0])) >= 0) {
                arg0->rot[0] = 0;
            }
        }
        func_0055C030(arg0, 1.0f);
        arg0->unk10--;
        if (((s16)(arg0->unk10)) <= 0) {
            arg0->unk10 = 0xB4;
            if (func_001ADEF0(1) & 0xFFFF & 0xF) {
                func_005AD5B0(arg0, 2);
            }
        }
        if (func_00604000(arg0, 0xFA) != 0) {
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        break;
    }
}


void F2_func_006F4B70(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unkC82 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->pull.time = 0x14;
        arg0->pull.step[0] /= (f32)arg0->pull.time;
        arg0->pull.step[1] /= (f32)arg0->pull.time;
        arg0->pull.step[2] /= (f32)arg0->pull.time;
        arg0->pull.turn = (s16)((s16)arg0->pull.turn / (s16)arg0->pull.time);
        F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pull.step), (const f32 *)((Vec3 *) arg0->pos));
        arg0->rot[1] += arg0->pull.turn;
        arg0->pull.time--;
        if (((s16)(arg0->pull.time)) <= 0) {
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
        break;
    }
}


void F2_func_006F4D00(u8 *arg0) {
    if (FIELD(arg0, s32, 0x24) != 0) {
        ((s16 (*)(u8 *)) F2_D_0074EC88[FIELD(arg0, u8, 9)])(arg0);
    }
}


void F2_func_006F4D40(u8 *arg0) {
    switch (FIELD(arg0, u8, 0xA)) {
    case 0:
        F2_func_006F4DE0((Thing *) arg0);
        break;
    case 1:
        F2_func_006F4E50((Thing *) arg0);
        break;
    case 2:
        F2_func_006F4F30((Thing *) arg0);
        break;
    case 3:
        F2_func_006F50A0((Thing *) arg0);
        break;
    case 4:
        F2_func_006F52C0((Thing *) arg0);
        break;
    case 5:
        F2_func_006F5390((Thing *) arg0);
        break;
    }
}


void F2_func_006F4DE0(Thing *arg0) {
    arg0->act[2] += 1;
    arg0->rot[2] = 0;
    arg0->rot[0] = 0;
    arg0->unkE = (s16)(0x1E / (s32)D_0023BF7C);
    arg0->unkD0 = 4.0f;
    F2_func_006F7500((DrawObjFull *) arg0, 9, 0.0f);
    func_0055C4E0(arg0);
}


void F2_func_006F4E50(Thing *arg0) {
    f32 temp_f1;

    arg0->unkC82 = 1;
    arg0->pos[1] += arg0->unkD0;
    if (arg0->unk4 != 0) {
        temp_f1 = *D_0047092C - 20.0f;
        if (temp_f1 <= arg0->pos[1]) {
            arg0->pos[1] = temp_f1;
        }
    }
    arg0->rot[1] += func_006034E0(arg0->unkBD8, arg0->unkBDC);
    func_0055C030(arg0, 1.0f);
    arg0->unkE--;
    if (((s16)(arg0->unkE)) < 0) {
        arg0->act[2] += 1;
        F2_func_006F7500((DrawObjFull *) arg0, 0xA, 0.0f);
        func_0055C4E0(arg0);
        func_001B79B0(arg0, 8, 0);
    }
}


void F2_func_006F4F30(Thing *arg0) {
    u8 frame[0x50];
    Vec3 v;
    u8 *temp_s0;

    u8 *temp_v0;

    temp_s0 = arg0->target;
    if (((s8)(func_0055C030(arg0, 1.0f))) == 1) {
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
        F2_func_006F7500((DrawObjFull *) arg0, 0xB, 0.0f);
        func_0055C4E0(arg0);
        arg0->parts[0x21] &= 0xFE;
        switch (arg0->act[1]) {
        case 0:
            func_005A9960(arg0, 0xCE, 1);
            return;
        case 1:
            arg0->unkB1E = 0;
            func_005A9960(arg0, 0xCF, 1);
            break;
        }
    }
}


void F2_func_006F50A0(Thing *arg0) {
    u8 frame[0x50];

    u8 *temp_s1;

    temp_s1 = arg0->target;
    func_0055C030(arg0, 1.0f);
    func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
    F2_func_006F5440((u8 *) arg0);
    switch (arg0->act[1]) {
    case 0:
        if (func_005780F0(arg0) != 0) {
            F2_func_006F5200((u8 *)arg0);
            return;
        }
    default:
block_8:
        if (!(arg0->pos[1] <= FIELD(FIELD(FIELD(temp_s1, u8 *, 0x34), u8 *, 0x84C), f32, 0x34))) {
            if ((F2_func_006F78F0((u8 *)arg0, (frame + 0x40), (frame + 0x30), 0, 70.0f) != 0) || ((arg0->unk174 != 0xFF) && !((25.0f + arg0->unk170) < arg0->pos[1]))) {
                goto block_13;
            }
        } else {
block_13:
            F2_func_006F5200((u8 *)arg0);
            F2_func_006F7500((DrawObjFull *) arg0, 0xD, 0.0f);
            func_0055C4E0(arg0);
        }
        break;
    case 1:
        if ((arg0->unkB1E == 1) && (func_00579C10(arg0) != 0)) {
            F2_func_006F7030((u8 *)arg0, 2, 2);
            arg0->unkC94 |= 0x2000;
            return;
        }
        goto block_8;
        break;
    }
}


void F2_func_006F5200(u8 *arg0) {
    FIELD(arg0, u8, 0xA) += 1;
    FIELD(arg0, u8, 0x115) = (u8)(FIELD(arg0, u8, 0x115) | 1);
    FIELD(arg0, s16, 0xE) = (s16)(0xA / (s32)D_0023BF7C);
    func_003405D0(1.0f / (f32)(FIELD(arg0, s16, 0xE) + 1), (f32 *)((u8 *)(u8 *)arg0 + 0xCC), (const f32 *)((u8 *)(u8 *)arg0 + 0xD18));
    FIELD(arg0, s16, 0x98) = (s16)(s32)((f32) -FIELD(arg0, s16, 0x90) / (f32)FIELD(arg0, s16, 0xE));
}


void F2_func_006F52C0(Thing *arg0) {
    u8 *temp_a0_2;

    func_0055C030(arg0, 1.0f);
    func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
    temp_a0_2 = &arg0->pushA.unk2[6];
    func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) &arg0->unkCC));
    F2_func_006F5440((u8 *) arg0);
    arg0->rot[0] += FIELD(arg0, s16, 0x98);
    arg0->unkE--;
    if (((s16)(arg0->unkE)) <= 0) {
        arg0->act[2] += 1;
        arg0->rot[0] = 0;
        F2_func_006F76E0((u8 *)&arg0->unkCC, 0.0f, D_00239D7C, 0.0f);
        F2_func_006F76E0(&arg0->pushA.unk2[6], 0.0f, 0.0f, 0.0f);
        F2_func_006F7500((DrawObjFull *) arg0, 0xC, 0.0f);
        func_0055C4E0(arg0);
    }
}


void F2_func_006F5390(Thing *arg0) {
    u8 *temp_a0_2;

    func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
    temp_a0_2 = &arg0->pushA.unk2[6];
    func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) &arg0->unkCC));
    F2_func_006F5440((u8 *) arg0);
    if (((s8)(func_0055C030(arg0, 1.0f))) == 1) {
        arg0->rot[1] = arg0->rot[1] + 0x8000;
        F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
        func_0055C4E0(arg0);
        F2_func_006F7030((u8 *)arg0, 1, 8);
    }
}


void F2_func_006F5440(u8 *arg0) {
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


void F2_func_006F5500(u8 *arg0) {
    switch (FIELD(arg0, u8, 0xA)) {
    case 0:
        F2_func_006F4DE0((Thing *) arg0);
        break;
    case 1:
        F2_func_006F4E50((Thing *) arg0);
        break;
    case 2:
        F2_func_006F4F30((Thing *) arg0);
        break;
    case 3:
        F2_func_006F50A0((Thing *) arg0);
        break;
    case 4:
        F2_func_006F52C0((Thing *) arg0);
        break;
    case 5:
        F2_func_006F5390((Thing *) arg0);
        break;
    }
}


void F2_func_006F55A0(Thing *arg0) {
    u8 temp_a3;

    u8 *temp_s0;

    temp_s0 = arg0->target;
    arg0->unkC94 |= 0x2000;
    if (FIELD(temp_s0, u8, 0x54B) != 0xB0) {
        if ((arg0->act[2] >= 2) && (arg0->act[2] < 4)) {
            F2_func_006F7030((u8 *)arg0, 1, 8);
            arg0->unkC94 &= ~0x2000;
        }
    }
    temp_a3 = arg0->act[2];
    switch (temp_a3) {
    case 0:
        arg0->act[2] = temp_a3 + 1;
        arg0->unk10 = (s16)(0x3C / (s32)D_0023BF7C);
        break;
    case 1:
        if (FIELD(temp_s0, u8, 0x54B) == 0xB0) {
            arg0->act[2] = temp_a3 + 1;
            arg0->unkC = 3;
            F2_func_006F58A0((u8 *)arg0);
            arg0->rot[0] = 0;
            arg0->unkE = 2;
            F2_func_006F7500((DrawObjFull *) arg0, 0xE, 0.0f);
            func_0055C4E0(arg0);
            func_005AD5B0(arg0, 1);
            return;
        }
        arg0->unk10--;
        if (((s16)(arg0->unk10)) <= 0) {
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        break;
    case 2:
        F2_func_006F58A0((u8 *)arg0);
        if (((s8)(func_0055C030(arg0, 1.0f))) == 1) {
            arg0->unkE--;
            if (((s16)(arg0->unkE)) <= 0) {
                arg0->unkC -= 1;
                if ((arg0->unkC <= 0) || ((arg0->unkC < 2) && (arg0->unkB1E == 4))) {
                    arg0->act[2] += 2;
                    FIELD(temp_s0, s8, 0xB36) = 0x63;
                    F2_func_006F7500((DrawObjFull *) arg0, 0xF, 0.0f);
                    func_0055C4E0(arg0);
                    return;
                }
                arg0->act[2] += 1;
                F2_func_006F7500((DrawObjFull *) arg0, 9, 0.0f);
                func_0055C4E0(arg0);
                func_005AD5B0(arg0, 1);
            }
        }
        break;
    case 3:
        F2_func_006F58A0((u8 *)arg0);
        if (((s8)(func_0055C030(arg0, 1.0f))) == 1) {
            arg0->act[2] = 2;
            arg0->unkE = 2;
            F2_func_006F7500((DrawObjFull *) arg0, 0xE, 0.0f);
            func_0055C4E0(arg0);
        }
        break;
    case 4:
        if (((s8)(func_0055C030(arg0, 1.0f))) == 1) {
            F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
            func_0055C4E0(arg0);
            F2_func_006F7030((u8 *)arg0, 1, 8);
            arg0->unkC94 &= ~0x2000;
        }
        break;
    }
}


void F2_func_006F58A0(u8 *arg0) {
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 *temp_a1;
    f32 temp_f0;

    f32 temp_f2;

    FIELD(&v3.x, s64, 0) = (s64)FIELD(F2_D_0074EC98, s64, 0);
    FIELD(&v3.x, f32, 8) = (f32)FIELD(F2_D_0074EC98, f32, 8);
    func_0062F740(FIELD(arg0, DrawObjFull *, 0x24), 0x15, &v2.x);
    func_00191590(&v3.x, (F2_D_0024928C * (f32)FIELD(arg0, u16, 0x92)) / 65536.0f);
    v2.x += v3.x;
    v2.z += v3.z;
    v2.y += 32.0f;
    v.x = v2.x - FIELD(arg0, f32, 0x38);
    v.y = v2.y - FIELD(arg0, f32, 0x3C);
    v.z = v2.z - FIELD(arg0, f32, 0x40);
    temp_f0 = v.y;
    temp_f2 = v.z;
    temp_a1 = (f32 *)((u8 *)(u8 *)arg0 + 0x38);
    if (!(func_00341860((v.x * v.x) + (temp_f0 * temp_f0) + (temp_f2 * temp_f2)) <= 5.0f)) {
        func_00340FC0(5.0f, &v.x, temp_a1, temp_a1);
        return;
    }
    FIELD(arg0, f32, 0x38) = v2.x;
    FIELD(arg0, f32, 0x3C) = (f32)v2.y;
    FIELD(arg0, f32, 0x40) = (f32)v2.z;
}


void F2_func_006F5A10(u8 *arg0) {
    u8 *temp_a1;

    u8 temp_a2;

    temp_a2 = FIELD(arg0, u8, 0xBB0);
    temp_a1 = D_0071A075 + (temp_a2 * 0x60);
    *temp_a1 |= 0x10;
    ((s16 (*)(void *, u8 *, u8)) F2_D_0074ECB0[FIELD(arg0, u8, 9)])(arg0, temp_a1, temp_a2);
}


void F2_func_006F5A60(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F7500((DrawObjFull *) arg0, 0x10, 0.0f);
        break;
    case 1:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
            func_0055C4E0(arg0);
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        break;
    }
}


void F2_func_006F5B10(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F7500((DrawObjFull *) arg0, 0x18, 0.0f);
        break;
    case 1:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            F2_func_006F7500((DrawObjFull *) arg0, 0x14, 0.0f);
        }
        break;
    case 2:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            F2_func_006F7500((DrawObjFull *) arg0, 0x16, 0.0f);
        }
        break;
    case 3:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
            func_0055C4E0(arg0);
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        break;
    }
}


void F2_func_006F5C50(Thing *arg0) {
    f32 var_f0;
    f32 var_f0_2;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        if ((s32)D_0023BF7C >= 0) {
            var_f0 = (f32)D_0023BF7C;
        } else {
            var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
        }
        FIELD(arg0, f32, 0xD18) = (f32)(1.5f * var_f0);
        F2_func_006F7500((DrawObjFull *) arg0, 0x12, 0.0f);
        break;
    case 1:
        arg0->pos[0] += FIELD(arg0, f32, 0xD18) * func_003400C0(FIELD(arg0, s16, 0xD24));
        arg0->pos[2] += FIELD(arg0, f32, 0xD18) * func_00340100(FIELD(arg0, s16, 0xD24));
        if (!(arg0->layers[0].unk0 < (arg0->layers[0].unk4 / 2.0f))) {
            if ((s32)D_0023BF7C >= 0) {
                var_f0_2 = (f32)D_0023BF7C;
            } else {
                var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
            }
            FIELD(arg0, f32, 0xD18) = (f32)(-1.5f * var_f0_2);
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
            func_0055C4E0(arg0);
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        break;
    }
}


void F2_func_006F5DE0(Thing *arg0) {
    f32 temp_f20;
    u8 *temp_a0_2;
    u8 *temp_a0_4;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F7500((DrawObjFull *) arg0, 0x19, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if (!(arg0->layers[0].unk0 < 16.0f)) {
            arg0->act[2] += 1;
            F2_func_006F76E0(&arg0->pushA.unk2[6], 0.0f, -8.0f, 0.0f);
            F2_func_006F76E0((u8 *)&arg0->unkCC, 0.0f, D_00239E48, 0.0f);
            arg0->unkE = (s16)(0x1E / (s32)D_0023BF7C);
        }
        break;
    case 2:
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        temp_a0_2 = &arg0->pushA.unk2[6];
        func_003404F0((f32 *)temp_a0_2, (const f32 *)temp_a0_2, (const f32 *)((Vec3 *) &arg0->unkCC));
        func_0055C030(arg0, 1.0f);
        if (!((17.0f + FIELD(arg0, f32, 0xD28)) < arg0->pos[1])) {
            arg0->act[2] += 1;
            F2_func_006F7500((DrawObjFull *) arg0, 0x14, 0.0f);
            return;
        }
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            F2_func_006F7030((u8 *)arg0, 1, 0xB);
        }
        break;
    case 3:
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        temp_a0_4 = &arg0->pushA.unk2[6];
        func_003404F0((f32 *)temp_a0_4, (const f32 *)temp_a0_4, (const f32 *)((Vec3 *) &arg0->unkCC));
        temp_f20 = FIELD(arg0, f32, 0xD28);
        if (!(temp_f20 <= arg0->pos[1])) {
            arg0->pos[1] = temp_f20;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            arg0->unkBA5 = 0;
            arg0->pos[1] = temp_f20;
            F2_func_006F7500((DrawObjFull *) arg0, 0x16, 0.0f);
        }
        break;
    case 4:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
            func_0055C4E0(arg0);
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        break;
    }
}


void F2_func_006F6060(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F7500((DrawObjFull *) arg0, 0x11, 0.0f);
        break;
    case 1:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            F2_func_006F7500((DrawObjFull *) arg0, 0x14, 0.0f);
        }
        break;
    case 2:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            F2_func_006F7500((DrawObjFull *) arg0, 0x17, 0.0f);
        }
        break;
    case 3:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            if (*D_0071A074[arg0->set] == 1) {
                F2_func_006F7030((u8 *)arg0, 4, 1);
                return;
            }
            F2_func_006F7030((u8 *)arg0, 4, 0);
        }
        break;
    }
}


void F2_func_006F61C0(Thing *arg0) {
    u8 frame[0x30];
    Vec3 v;
    f32 temp_f1;

    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F7500((DrawObjFull *) arg0, 0x13, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if (!(arg0->layers[0].unk0 < 16.0f)) {
            arg0->act[2] += 1;
            F2_func_006F76E0(&arg0->pushA.unk2[6], 0.0f, D_00239E48, 0.0f);
            F2_func_006F76E0((u8 *)&arg0->unkCC, 0.0f, -8.0f, 0.0f);
            arg0->unkC = 0;
            if (arg0->unk174 != 0xFF) {
                FIELD(arg0, f32, 0xD2C) = (f32)FIELD(arg0, f32, 0xD28);
                arg0->unkE = 1;
                FIELD(&v.x, f32, 0) = arg0->pos[0];
                FIELD(&v.x, f32, 4) = (f32)arg0->pos[1];
                FIELD(&v.x, f32, 8) = (f32)arg0->pos[2];
                v.y += 500.0f;
                FIELD(arg0, f32, 0xD40) = func_005E5B40(&v.x, (frame + 0x2F), 0x81);
                if (FIELD(frame, u8, 0x2F) == 0x81) {
                    arg0->unkC = 1;
                    return;
                }
            } else {
                FIELD(arg0, f32, 0xD2C) = (f32)(FIELD(arg0, f32, 0xD28) - 2000.0f);
                arg0->unkE = 0;
                return;
            }
        } else {
        }
        break;
    case 2:
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
        func_003404F0((f32 *)((Vec3 *) &arg0->unkCC), (const f32 *)((Vec3 *) &arg0->unkCC), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        if (!((17.0f + FIELD(arg0, f32, 0xD2C)) < arg0->pos[1])) {
            arg0->act[2] += 1;
            F2_func_006F7500((DrawObjFull *) arg0, 0x14, 0.0f);
        }
        func_0055C030(arg0, 1.0f);
        F2_func_006F64C0((u8 *) arg0);
        break;
    case 3:
        func_003404F0((f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) arg0->pos), (const f32 *)((Vec3 *) &arg0->unkCC));
        func_003404F0((f32 *)((Vec3 *) &arg0->unkCC), (const f32 *)((Vec3 *) &arg0->unkCC), (const f32 *)((Vec3 *) &arg0->pushA.unk2[6]));
        temp_f1 = FIELD(arg0, f32, 0xD2C);
        if (!(temp_f1 <= arg0->pos[1])) {
            arg0->pos[1] = temp_f1;
        }
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            arg0->act[2] += 1;
            arg0->unkBA5 = 0;
            arg0->pos[1] = FIELD(arg0, f32, 0xD2C);
            F2_func_006F7500((DrawObjFull *) arg0, 0x17, 0.0f);
        }
        F2_func_006F64C0((u8 *) arg0);
        break;
    case 4:
        if (((s8)(func_0055C030(arg0, 1.0f))) > 0) {
            if (*D_0071A074[arg0->set] == 1) {
                F2_func_006F7030((u8 *)arg0, 4, 1);
                return;
            }
            F2_func_006F7030((u8 *)arg0, 4, 0);
        }
        break;
    }
}


void F2_func_006F64C0(u8 *arg0) {
    if ((FIELD(arg0, s16, 0xC) != 0) && (FIELD(arg0, f32, 0x3C) <= FIELD(arg0, f32, 0xD40))) {
        F2_func_005B29C0(arg0);
        FIELD(arg0, s16, 0xC) = 0;
    }
}


void F2_func_006F6510(u8 *arg0) {
    u16 temp_a1;

    temp_a1 = FIELD(arg0, u16, 0x546) | 4;
    FIELD(arg0, u16, 0x546) = temp_a1;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x201);
    ((s16 (*)(void *, u16)) F2_D_0024A408[FIELD(arg0, u8, 9)])(arg0, temp_a1);
}


void F2_func_006F6550(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        F2_func_006F7500((DrawObjFull *) arg0, 0x15, 0.0f);
        func_0055C4E0(arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        break;
    case 5:
        arg0->act[2] = 1;
        F2_func_006F7500((DrawObjFull *) arg0, 0x15, 0.0f);
        func_0055C4E0(arg0);
        break;
    }
}


void F2_func_006F6830(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0074ECD0[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006F6850(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unkBA5 = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->visible = 0;
        if (FIELD((D_0071A05E + (arg0->set * 0x60)), u8, 0) != 0) {
            arg0->act[2] += 1;
            arg0->visible = 1;
            F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
            func_0055C4E0(arg0);
        }
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->rot[1] += (s16)(((s8)arg0->unkBAC[5] << 8));
        break;
    }
}


void F2_func_006F6940(Thing *arg0) {
    arg0->unk54A = 5;
    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x201;
    arg0->unkC94 |= 8;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 0;
        F2_func_006F7500((DrawObjFull *) arg0, 0, 0.0f);
        break;
    case 1:
        arg0->unkC82 = 1;
        arg0->visible = 0;
        if (FIELD((D_0071A05E + (arg0->set * 0x60)), u8, 0) != 0) {
            arg0->act[2] += 1;
            arg0->unkE = (s16)((s32)(((s16)(FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0))) * 0x3C) / (s32)D_0023BF7C);
            arg0->visible = 1;
        }
        func_0055C030(arg0, 0.0f);
        break;
    case 2:
        arg0->unkC82 = 1;
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            arg0->act[2] += 1;
            arg0->visible = 1;
            arg0->unkE = 0xA;
            if (!(D_0048AD90[(s32)arg0->unkBAC[5] >> 5] & (1 << (arg0->unkBAC[5] & 0x1F)))) {
                func_005403E0((s32)arg0->unkBAC[5], 1);
            }
            F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
            func_0055C4E0(arg0);
            arg0->unkC2B = 0;
            func_00602250(arg0->unkC44, func_006022A0(arg0->pos, -1) & 0xFF);
            func_00576690(arg0, 0x1E);
        }
        break;
    case 3:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        break;
    }
}


void F2_func_006F6B80(u8 *arg0) {
    FIELD(arg0, s8, 1) = 0;
    FIELD(arg0, s16, 0x546) = 0x1F;
    FIELD(arg0, s8, 0x32) = 0xFF;
    FIELD(arg0, s8, 0xBBD) = 1;
    FIELD(arg0, s32, 0xCB0) = (s32)(FIELD(arg0, s32, 0xCB0) | 0x209);
    FIELD(arg0, s8, 0xC48) = 3;
    FIELD((D_0071A05A + (FIELD(arg0, u8, 0xBB0) * 0x60)), s8, 0) = 3;
}


void F2_func_006F6BE0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0024A410[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_006F6C00(Thing *arg0) {
    arg0->unkBA5 = 1;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x209;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->visible = 1;
        arg0->unkE = arg0->unkBAC[8] * 0xA;
        arg0->unkD1C[0xB] = 0;
        F2_func_006F7500((DrawObjFull *) arg0, 7, 20.0f);
        func_0055C4E0(arg0);
        F2_func_00615C90((u8 *) arg0);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (((s16)(arg0->unkE)) <= 0) {
            F2_func_006F7030((u8 *)arg0, 1, 8);
        }
        break;
    }
}


void F2_func_006F6CE0(u8 *arg0) {
    s32 temp_v1;
    s32 var_v0_2;
    s32 var_v0_3;
    s64 temp_a1;
    s64 var_s0;
    s8 var_v0;

    u8 temp_a0;

    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    temp_a0 = FIELD(arg0, u8, 9);
    var_v0 = 9;
    if ((s32)temp_a0 < 7) {
        temp_v1 = FIELD(arg0, u8, 0xBB7) & 3;
        var_v0_2 = temp_v1 * 2;
        switch (temp_v1) {
        case 0:
        case 1:
        case 2:
            var_v0_2 = temp_v1 * 2;
        case 3:
            var_s0 = 0;
loop_10:
            temp_a1 = (s8)(var_s0);
            if (temp_a1 >= 3) {
                var_v0_3 = temp_a1 < 3;
            } else {
                var_v0_3 = temp_a1 < 3;
                if (temp_a0 != (s8)(&F2_D_0074ECE0[var_v0_2 + temp_v1])[temp_a1]) {
                    var_s0 = (s8)((var_s0 + 1));
                    goto loop_10;
                }
            }
            if (var_v0_3 == 0) {
                var_s0 = 2;
            }
            var_v0 = FIELD((((s8)(((s32)(((s8)(var_s0)) + (func_001ADEF0(1) & 0xFFFF & 1) + 1) % 3))) + (F2_D_0074ECE0 + ((FIELD(arg0, u8, 0xBB7) & 3) * 3))), s8, 0);
            goto block_15;
        }
    } else {
block_15:
        FIELD(arg0, s8, 0xBB8) = var_v0;
    }
    FIELD(arg0, u8, 8) = 1;
    FIELD(arg0, u8, 9) = (u8)FIELD(arg0, s8, 0xBB8);
    F2_func_006F70D0(arg0);
    FIELD(arg0, s8, 0xC54) = 1;
}


void F2_func_006F6E50(u8 *arg0) {
    u8 temp_a1;

    if (FIELD(arg0, s32, 0x24) != 0) {
        FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
        FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
        if (FIELD(arg0, s16, 0x12) == 0) {
            temp_a1 = FIELD(arg0, u8, 0xC42);
            if (FIELD(((FIELD(arg0, u8, 0xC43) * 2) + ((temp_a1 * 0x14) + (u8 *)arg0)), s16, 0xC00) < 0xFA) {
                F2_func_006F6CE0(arg0);
                return;
            }
            goto block_5;
        }
block_5:
        FIELD(arg0, u8, 0xBB8) = 7;
        FIELD(arg0, u8, 8) = 1;
        FIELD(arg0, u8, 9) = (u8)FIELD(arg0, u8, 0xBB8);
        FIELD(arg0, s8, 0xB) = 0;
        FIELD(arg0, s8, 0xA) = 0;
        F2_func_006F70D0(arg0);
        FIELD(arg0, s8, 0xC54) = 1;
    }
}


void F2_func_006F6F10(Thing *arg0) {
    u8 var_v0;

    u8 *temp_a1;

    temp_a1 = arg0->target;
    if (temp_a1 != NULL) {
        arg0->unkBE8[0] = arg0->act[0];
        arg0->unkBE8[1] = arg0->act[1];
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        if (arg0->unk12 != 0) {
            var_v0 = 0xA;
            arg0->act[0] = 1;
            goto block_11;
        }
        if ((FIELD(((arg0->unkC26 * 2) + (((u8)arg0->unkC25 * 0x14) + (u8 *)arg0)), s16, 0xC00) < 0xFA) || (FIELD(temp_a1, s32, 0xBB8) & 0x8DC8)) {
            var_v0 = 8;
            arg0->act[0] = 1;
            goto block_11;
        }
        if (func_00603640(arg0, temp_a1, 0x10000, 800.0f, 0xA) == 0) {
            var_v0 = 8;
            arg0->act[0] = 1;
            goto block_11;
        }
        if ((func_001ADEF0(1) & 0xFFFF & 0xF) < 0xA) {
            arg0->act[0] = 2;
            arg0->act[1] = 0;
        } else {
            var_v0 = 1;
            arg0->act[0] = 2;
block_11:
            arg0->act[1] = var_v0;
        }
        F2_func_006F70D0((u8 *)arg0);
        arg0->unkC36 = 1;
    }
}


void F2_func_006F7030(u8 *arg0, u8 arg1, u8 arg2) {
    FIELD(arg0, u8, 0xBFC) = (u8)FIELD(arg0, u8, 8);
    FIELD(arg0, u8, 0xBFD) = (u8)FIELD(arg0, u8, 9);
    FIELD(arg0, u8, 8) = arg1;
    FIELD(arg0, u8, 9) = arg2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    F2_func_006F70D0(arg0);
    FIELD(arg0, s8, 0xC54) = ((arg1 & 0xFF) == 0xA) ? 0x20 : 1;
}


void F2_func_006F70A0(u8 *arg0) {
    if ((FIELD(arg0, s32, 0x24) != 0) && (FIELD(arg0, u8, 8) == 1)) {
    }
}


void F2_func_006F70D0(u8 *arg0) {
    FIELD(arg0, s16, 0xE) = 0;
    FIELD(arg0, s16, 0xC) = 0;
    switch (FIELD(arg0, u8, 8)) {
    case 3:
        break;
    case 1:
        switch (FIELD(arg0, u8, 9)) {
        case 0:
            FIELD(arg0, s16, 0xE) = func_00603480();
            break;
        case 8:
            FIELD(arg0, s16, 0xE) = (s16)((s32)((((s32)(func_001ADEF0(1) & 0xFFFF) % 9) + 2) * 0x3C) / (s32)D_0023BF7C);
            break;
        }
    case 2:
    case 4:
        break;
    }
    F2_func_006F70A0(arg0);
}


s32 F2_func_006F71B0(Thing *arg0) {
    DrawObjFull *temp_v0;
    s32 var_s0;

    u8 temp_v0_2;

    temp_v0 = func_00605D80(arg0);
    arg0->unk11C = temp_v0;
    if (arg0->unkB1E == 1) {
        arg0->unkB1E = 0;
        if ((temp_v0 != NULL) && ((temp_v0_2 = temp_v0->type, (temp_v0_2 == 0)) || (temp_v0_2 == 1))) {
            temp_v0->unkB1E = 6;
        }
    }
    FIELD(arg0, s32, 0xD24) = func_00603990(arg0, (u8 *) temp_v0);
    D_006F74F0[arg0->pad140[1]](arg0, 0x31);
    if (FIELD(arg0, s32, 0x138) > 0) {
        func_006352F0(temp_v0);
    }
    var_s0 = func_0060F0C0(arg0, temp_v0, 0x64) & 0xFF;
    if (var_s0 == 2) {
        var_s0 = 0;
    }
    arg0->unkBE8[0] = arg0->act[0];
    arg0->unkBE8[1] = arg0->act[1];
    arg0->unk1A8 = (u8 *) F2_D_0024A3F4;
    arg0->rot[2] = 0;
    arg0->rot[0] = 0;
    func_005AD5B0(arg0, 0);
    switch (arg0->act[0]) {
    case 2:
        if (arg0->unkB24 != NULL) {
            FIELD(arg0->unkB24, s8, 0xB36) = 6;
        }
        func_00635610(arg0);
        arg0->parts[0x21] |= 1;
        if (var_s0 != 0) {
            F2_func_006F74C0((u8 *)arg0);
        } else {
            F2_func_006F7430((u8 *)arg0, (s32)arg0->pad140[0]);
        }
        break;
    case 3:
        if (var_s0 != 0) {
            if ((arg0->act[1] == 6) || (arg0->act[1] == 7)) {
                func_005777B0(F2_D_0024A400, &arg0->padCD0[8]);
            } else {
                F2_func_006F74C0((u8 *)arg0);
            }
        } else {
            func_005777B0(F2_D_0024A400, &arg0->padCD0[8]);
        }
        break;
    case 4:
        func_005777B0(F2_D_0024A400, &arg0->padCD0[8]);
        break;
    default:
        if (var_s0 != 0) {
            F2_func_006F74C0((u8 *)arg0);
        } else {
            F2_func_006F7430((u8 *)arg0, (s32)arg0->pad140[0]);
        }
        break;
    }
    if ((var_s0 & 0xFF) == 1) {
        func_001B79B0(arg0, 7, 0);
        func_00577CA0(arg0, *D_0071A074[arg0->set] == 1);
        FIELD((D_0071A075 + (arg0->set * 0x60)), s8, 0) = 1;
    }
    return 1;
}


void F2_func_006F7430(u8 *arg0, s32 arg1) {
    s32 temp_v1;

    s8 var_a1;

    temp_v1 = arg1 & 0xFF;
    FIELD(arg0, s8, 8) = 3;
    var_a1 = 2;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    if (temp_v1 != 2) {
        var_a1 = 1;
        switch (temp_v1) {
        case 0:
            if (FIELD(arg0, u8, 0xBBD) != 0) {
                FIELD(arg0, s8, 9) = 3;
                return;
            }
            FIELD(arg0, s8, 9) = 0;
            return;
        case 1:
            if (FIELD(arg0, u8, 0xBBD) != 0) {
                FIELD(arg0, s8, 9) = 4;
                return;
            }
            goto block_12;
        }
    } else {
        if (FIELD(arg0, u8, 0xBBD) != 0) {
            FIELD(arg0, s8, 9) = 5;
            return;
        }
block_12:
        FIELD(arg0, s8, 9) = var_a1;
    }
}


void F2_func_006F74C0(u8 *arg0) {
    FIELD(arg0, s8, 8) = 3;
    FIELD(arg0, s8, 0xA) = 0;
    FIELD(arg0, s8, 0xB) = 0;
    FIELD(arg0, s8, 9) = (FIELD(arg0, u8, 0xBBD) != 0) ? 7 : 6;
}


void F2_func_006F7500(DrawObjFull *arg0, s32 arg1, f32 fparg0) {
    f32 var_f0;
    f32 var_f0_2;

    f32 var_f13;

    var_f13 = 0.0f;
    if (arg0->unk520 != arg1) {
        switch (arg0->act[0]) {
        case 0:
            break;
        case 1:
            if (arg0->act[1] == 0xB) {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0 = (f32)D_0023BF7C;
                } else {
                    var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                var_f13 = -5.0f * var_f0;
            } else {
                if ((s32)D_0023BF7C >= 0) {
                    var_f0_2 = (f32)D_0023BF7C;
                } else {
                    var_f0_2 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
                }
                var_f13 = 5.0f * var_f0_2;
            }
            break;
        }
        F2_func_0057CB50(arg0, (s16)(arg1), fparg0, var_f13);
    }
}


void F2_func_006F75E0(u8 *arg0) {
    switch (FIELD(arg0, u16, 0x1F2)) {
    case 0x96:
        if (FIELD(arg0, f32, 0x1E4) < 10.0f) {
            FIELD(arg0, s8, 0xF4) = 0;
            FIELD(arg0, s8, 0xF5) = 1;
            return;
        }
        FIELD(arg0, s8, 0xF4) = 1;
        FIELD(arg0, s8, 0xF5) = 0;
        break;
    case 0x12C:
    case 0x12D:
        if (FIELD(arg0, f32, 0x1E4) < 1.0f) {
            FIELD(arg0, s8, 0xF4) = 0;
            FIELD(arg0, s8, 0xF5) = 1;
            return;
        }
        FIELD(arg0, s8, 0xF4) = 1;
        FIELD(arg0, s8, 0xF5) = 0;
        break;
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
        FIELD(arg0, s8, 0xF4) = 0;
        FIELD(arg0, s8, 0xF5) = 1;
        break;
    default:
        FIELD(arg0, s8, 0xF4) = 1;
        FIELD(arg0, s8, 0xF5) = 0;
        break;
    }
}


void F2_func_006F76E0(u8 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    FIELD(arg0, f32, 0) = fparg0;
    FIELD(arg0, f32, 4) = fparg1;
    FIELD(arg0, f32, 8) = fparg2;
}


void F2_func_006F77F0(u8 *arg0) {
    Vec3 v;

    f32 *temp_s0;

    temp_s0 = (f32 *)((u8 *)(u8 *)arg0 + 0x50);
    func_0018F7C0(temp_s0);
    if (FIELD(arg0, u8, 8) == 2) {
        func_00340210((s32)FIELD(arg0, s16, 0x90), (s32)FIELD(arg0, s16, 0x92), (s32)FIELD(arg0, s16, 0x94), (Mat44 *) temp_s0);
    } else {
        func_005B48F0((s32)FIELD(arg0, s16, 0x90), (s32)FIELD(arg0, s16, 0x92), (s32)FIELD(arg0, s16, 0x94), temp_s0);
    }
    func_001913A0(&v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0xD8), temp_s0);
    FIELD(arg0, f32, 0x38) += (v.x + FIELD(arg0, f32, 0xE4));
    FIELD(arg0, f32, 0x3C) += (v.y + FIELD(arg0, f32, 0xE8));
    FIELD(arg0, f32, 0x40) += (v.z + FIELD(arg0, f32, 0xEC));
    FIELD(arg0, s32, 0xE0) = 0;
    FIELD(arg0, s32, 0xDC) = 0;
    FIELD(arg0, s32, 0xD8) = 0;
    FIELD(arg0, f32, 0xEC) = 0.0f;
    FIELD(arg0, f32, 0xE8) = 0.0f;
    FIELD(arg0, f32, 0xE4) = 0.0f;
    FIELD(temp_s0, f32, 0x30) = (f32)FIELD(arg0, f32, 0x38);
    FIELD(temp_s0, f32, 0x34) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(temp_s0, f32, 0x38) = (f32)FIELD(arg0, f32, 0x40);
}


s32 F2_func_006F78F0(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3, f32 fparg0) {
    u8 frame[0xD0];
    s16 temp_s0;

    s64 temp_s4;

    temp_s0 = FIELD(arg0, s16, 0x90);
    FIELD(frame, f32, 0xB8) = fparg0;
    temp_s4 = (s16)((FIELD(arg0, s16, 0x92) + ((s16)(arg3))));
    FIELD(frame, s32, 0xB4) = 0;
    FIELD(frame, f32, 0xB0) = 0.0f;
    func_0018F7C0((f32 *)(frame + 0x60));
    func_00340210((s32)((s16)(temp_s0)), (s32)((s16)(temp_s4)), 0, (Mat44 *) (frame + 0x60));
    func_001913A0((f32 *)(frame + 0xA0), (const f32 *)(frame + 0xB0), (const f32 *)(frame + 0x60));
    func_003404F0((f32 *)((Vec3 *) (frame + 0xA0)), (const f32 *)((Vec3 *) (frame + 0xA0)), (const f32 *)((u8 *)(u8 *)arg0 + 0x38));
    if (func_005494C0((const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(frame + 0xA0), (f32 *)(frame + 0xC0), (f32 *)(frame + 0xB0), 0x20FFFF, 0, (s32 *)(frame + 0xCC)) != 0) {
        FIELD(arg1, f32, 0) = (f32)FIELD((frame + 0xB0), f32, 0);
        FIELD(arg1, f32, 4) = (f32)FIELD((frame + 0xB0), f32, 4);
        FIELD(arg1, f32, 8) = (f32)FIELD((frame + 0xB0), f32, 8);
        FIELD(arg2, f32, 0) = (f32)FIELD((frame + 0xC0), f32, 0);
        FIELD(arg2, f32, 4) = (f32)FIELD((frame + 0xC0), f32, 4);
        FIELD(arg2, f32, 8) = (f32)FIELD((frame + 0xC0), f32, 8);
        return 1;
    }
    return 0;
}


void F2_func_006F7A10(u8 *arg0) {
    f32 temp_f1;
    s16 temp_v1_2;
    s32 var_a2;
    s32 var_a3;
    s32 var_s2;
    s32 var_v1;
    u8 **temp_v1;
    u8 *temp_v0;
    u8 temp_a0;
    u8 *temp_a4;

    u8 *temp_s0;

    temp_a0 = FIELD(arg0, u8, 8);
    temp_s0 = (u8 *)(u8 *)arg0 + 0x30;
    switch (temp_a0) {
    case 0:
        FIELD(arg0, u8, 8) = 1;
        FIELD(arg0, s16, 0xC) = 0x1E;
        FIELD(arg0, f32, 0x70) = (f32)F2_D_00249240;
        if (FIELD(arg0, u8, 4) == 1) {
            FIELD(arg0, s16, 0xC) = 0;
            FIELD(arg0, f32, 0x70) = -1.0f;
        }
        var_s2 = 0;
        if (FIELD(arg0, u8, 5) == 1) {
            FIELD(arg0, f32, 0x70) = (f32) -FIELD(arg0, f32, 0x70);
            var_s2 = 0;
        }
        do {
            temp_v0 = F2_func_005ABAA0(var_s2 & 0xFF);
            temp_v1 = (u8 **)((u8 *)temp_s0 + (var_s2 * 4));
            var_s2 += 1;
            *temp_v1 = temp_v0;
        } while (var_s2 < 0xB);
    case 1:
        var_a3 = 0;
        var_a2 = 0;
        var_v1 = 0 * 4;
        do {
            temp_a4 = FIELD(((u8 *)temp_s0 + var_v1), u8 *, 0);
            if (temp_a4 != NULL) {
                if ((1 << var_a2) & 0x61E) {
                    FIELD(temp_a4, s32, 0x214) = 0x3F800000;
                }
                temp_f1 = FIELD(temp_a4, f32, 0x198) + FIELD(arg0, f32, 0x70);
                FIELD(temp_a4, f32, 0x198) = temp_f1;
                if (temp_f1 < 0.0f) {
                    FIELD(temp_a4, f32, 0x198) = 0.0f;
                    var_a3 -= 1;
                }
                if (!(FIELD(temp_a4, f32, 0x198) <= 1.0f)) {
                    FIELD(temp_a4, f32, 0x198) = 1.0f;
                    var_a3 += 1;
                }
            }
            var_a2 += 1;
            var_v1 = var_a2 * 4;
        } while (var_a2 < 0xB);
        temp_v1_2 = FIELD(arg0, s16, 0xC) - 1;
        FIELD(arg0, s16, 0xC) = temp_v1_2;
        if (((s16)(temp_v1_2)) >= 0) {
            if ((var_a3 * var_a3) == 0x79) {
                goto block_20;
            }
        } else {
block_20:
            func_005436F0(arg0);
        }
        break;
    }
}


void F2_func_006F7B90(u8 *arg0) {
    u8 frame[0x110];
    Vec3 v;
    Mat44 *var_a2_2;
    Mat44 *var_a3;
    f32 *var_a0;
    f32 temp_f3;
    f32 temp_v0;
    f32 temp_v1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v1_2;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_s3;
    s32 var_v1;
    s64 var_s2;
    u8 *temp_s0;
    u8 *var_s4;
    u8 *var_v0;
    u8 temp_a0;
    u8 *var_a1_2;

    u8 *var_a2;

    var_v1 = 0x28;
    var_a0 = &v.x;
    var_s2 = 0;
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    if (*D_003AEF75 != 4) {
        FIELD(arg0, u8, 8) = (u8)((FIELD(arg0, u8, 8) != 0) ? 2 : 3);
    }
    temp_a0 = FIELD(arg0, u8, 8);
    switch (temp_a0) {
    case 0:
        FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
        FIELD(arg0, s16, 0xC) = 0;
        temp_s0 = D_00306590.script + 0x8000;
        FIELD(arg0, u8, 6) = (u8)FIELD((FIELD(D_00306590.script, s32, 0x8004) + FIELD(arg0, u8, 4)), u8, 0);
        func_005A79E0(FIELD(arg0, u8, 6), (Mat44 *)((u8 *)(u8 *)arg0 + 0x30));
        var_a2 = (u8 *)(u8 *)arg0 + 0x30;
        var_a1 = 8;
        FIELD(arg0, u8 *, 0x24) = &temp_s0[FIELD((FIELD(temp_s0, s32, 0x10) + (FIELD(arg0, u8, 5) * 4)), s32, 0)];
        var_a3 = &D_00470BB0[FIELD(arg0, u8, 6)];
        do {
            var_a1 -= 1;
            temp_v1 = var_a3->m[0][1];
            FIELD(var_a2, f32, 0) = (f32)var_a3->m[0][0];
            var_a3 = (Mat44 *)((u8 *)var_a3 + 8);
            FIELD(var_a2, f32, 4) = temp_v1;
            var_a2 = (u8 *)((u8 *)var_a2 + 8);
        } while (var_a1 > 0);
    case 1:
        var_s4 = FIELD(arg0, u8 *, 0x24);
        var_s3 = 0;
        do {
            temp_v1_2 = FIELD(var_s4, s32, 0);
            if (temp_v1_2 == 0) {
                var_s2 = (s8)((var_s2 + 1));
            } else {
                var_v0 = &(D_00306590.script + 0x8000)[temp_v1_2];
loop_15:
                temp_a3 = FIELD(var_v0, s32, 0xC);
                if (temp_a3 != -1) {
                    if (FIELD(arg0, s16, 0xC) >= temp_a3) {
                        var_v0 += 8;
                        goto loop_15;
                    }
                }
                if (temp_a3 == -1) {
                    var_s2 = (s8)((var_s2 + 1));
                    FIELD(((var_s3 * 4) + (s32)frame), f32, 0xA0) = (f32)FIELD(var_v0, f32, 0);
                } else {
                    temp_a2 = FIELD(var_v0, s32, 4);
                    temp_f3 = FIELD(var_v0, f32, 0);
                    FIELD(((var_s3 * 4) + (s32)frame), f32, 0xA0) = (f32)((((FIELD(var_v0, f32, 8) - temp_f3) * (f32)(FIELD(arg0, s16, 0xC) - temp_a2)) / (f32)(temp_a3 - temp_a2)) + temp_f3);
                }
                if ((var_s3 == 9) && (FIELD(arg0, s16, 0xC) == FIELD(var_v0, s32, 4))) {
                    func_001B6FD0((f32 *)((u8 *)(u8 *)arg0 + 0x60), (s32)FIELD(frame, f32, 0xC4));
                }
                FIELD(arg0, s16, 0xC) += 1;
                func_0018F7C0((f32 *)(frame + 0xD0));
                func_00190040(v.x, v.y, v.z, (f32 *)(frame + 0xD0));
                func_0018F7C0((f32 *)((u8 *)(u8 *)arg0 + 0x30));
                func_00190D50((f32 *)((u8 *)(u8 *)arg0 + 0x30), (const f32 *)(frame + 0xD0), D_00470090.partMtx[FIELD(arg0, u8, 6)].m[0]);
                FIELD(arg0, f32, 0x60) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][0] + FIELD(frame, f32, 0xAC));
                FIELD(arg0, f32, 0x64) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][1] + FIELD(frame, f32, 0xB0));
                FIELD(arg0, f32, 0x68) = (f32)(D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][2] + FIELD(frame, f32, 0xB4));
                FIELD(arg0, f32, 0x6C) = (f32)D_00470090.partMtx[FIELD(arg0, u8, 6)].m[3][3];
                if (((s8)(var_s2)) == 0xA) {
                    FIELD(arg0, u8, 8) = 2;
                }
            }
            var_s3 += 1;
            var_s4 += 8;
        } while (var_s3 < 0xA);
        break;
    case 2:
        if (FIELD(FIELD(arg0, u8 *, 0x24), s32, 4) != 0) {
            var_a1_2 = (u8 *)(u8 *)arg0 + 0x30;
            var_a0_2 = 8;
            var_a2_2 = &D_00470BB0[FIELD(arg0, u8, 6)];
            do {
                var_a0_2 -= 1;
                temp_v0 = FIELD(var_a1_2, f32, 4);
                var_a2_2->m[0][0] = FIELD(var_a1_2, f32, 0);
                var_a1_2 = (u8 *)((u8 *)var_a1_2 + 8);
                var_a2_2->m[0][1] = temp_v0;
                var_a2_2 = (Mat44 *)((u8 *)var_a2_2 + 8);
            } while (var_a0_2 > 0);
        }
        func_005A7A60(FIELD(arg0, u8, 6));
    case 3:
        func_005436F0(arg0);
        break;
    }
}


void F2_func_006F7F80(u8 *arg0) {
    s16 temp_v1_2;
    u8 *temp_v0;
    u8 *temp_v1;

    u8 temp_a0;

    temp_a0 = FIELD(arg0, u8, 5);
    if (temp_a0 == 0xFF) {
        temp_v0 = F2_func_005ABAA0((s32)FIELD(arg0, u8, 4));
        if (temp_v0 != NULL) {
            FIELD(temp_v0, s32, 0x48) = 0xC3480000;
            FIELD(temp_v0, s32, 0x3C) = 0xC3480000;
        }
        func_005436F0(arg0);
        return;
    }
    if (FIELD(arg0, u8, 8) == 0) {
        if (temp_a0 != 0) {
            FIELD(arg0, u8, 5) = (u8)(temp_a0 - 1);
            return;
        }
        FIELD(arg0, u8, 8) = 1;
        FIELD(arg0, s16, 0xC) = 0x3C;
        FIELD(arg0, f32, 0x74) = (f32)F2_D_0024923C;
        FIELD(arg0, u8 *, 0x24) = F2_func_005ABAA0((s32)FIELD(arg0, u8, 4));
        goto block_8;
    }
block_8:
    temp_v1 = FIELD(arg0, u8 *, 0x24);
    if (temp_v1 != NULL) {
        FIELD(temp_v1, f32, 0x3C) += FIELD(arg0, f32, 0x74);
    }
    temp_v1_2 = FIELD(arg0, s16, 0xC) - 1;
    FIELD(arg0, s16, 0xC) = temp_v1_2;
    if (((s16)(temp_v1_2)) < 0) {
        func_005436F0(arg0);
    }
}


void F2_func_006F8060(u8 *arg0) {
    if (D_00306590.unk1C == 6) {
        F2_func_005AAE20(F2_D_0074ED10);
    }
    func_005436F0(arg0);
}


void F2_func_006F80B0(Npc *arg0) {
    switch (arg0->unkFCF) {
    case 0:
        func_00689F40(arg0);
        break;
    case 1:
        func_00689FE0(arg0);
        break;
    case 2:
        func_0068A0F0(arg0);
        break;
    case 3:
        func_0068A0C0(arg0);
        break;
    case 5:
        func_0068A0A0(arg0);
        break;
    case 6:
        F2_func_006F8340(arg0);
        break;
    case 7:
        func_0068A0D0(arg0);
        break;
    case 4:
        func_0068A0E0(arg0);
        break;
    }
    func_00639CE0((DrawObjFull *) arg0);
    func_005F4BE0(arg0);
    func_0058DD50(arg0);
    func_005F4C10(arg0);
}


void F2_func_006F8340(Npc *arg0) {
    func_005F46A0(arg0);
}


void F2_func_006F8750(Npc *arg0) {
    if ((arg0->unk1E2 == 0x3F) || (arg0->unk1E2 == 0x41)) {
        func_0068A6E0(arg0);
        func_00652B50(arg0, 1);
    }
    if (arg0->unk1E2 == 0x41) {
        arg0->unkBA0 |= 0x4000;
    }
}


void F2_func_006F89F0(Npc *arg0) {
    s32 temp_a2;

    s32 var_a0;

    var_a0 = 0;
    if (arg0->unk1E2 == 0x41) {
        var_a0 = 1;
        arg0->unkBA0 |= 0x4000;
    }
    temp_a2 = (var_a0 & 0xFFFF) * 0xC;
    arg0->goal[0] = FIELD(((u8 *)F2_D_0074ED30 + temp_a2), f32, 0);
    arg0->goal[1] = FIELD(((u8 *)F2_D_0074ED34 + temp_a2), f32, 0);
    arg0->goal[2] = FIELD(((u8 *)F2_D_0074ED38 + temp_a2), f32, 0);
    func_0068AE50(arg0, arg0->goal);
    if (!(arg0->unkBA0 & 0x08000000)) {
        if (arg0->unkFB7 != 1) {
            arg0->act[0] = 0;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->unkFB8[0] = 0;
        }
        arg0->unkFB7 = 1;
        arg0->visible = 1;
    }
    if (arg0->unkBA0 & 0x08000000) {
        arg0->unkFB7 = 0;
    }
}


void F2_func_006F8AF0(Npc *arg0) {
    if ((arg0->unk1E2 == 0x3F) && (D_0048AD94 & 0x400)) {
        func_0068A6E0(arg0);
        arg0->unk1150 = 0xA;
        arg0->unk1020 = 0;
        func_00652B50(arg0, 1);
        return;
    }
    if (func_00634380((DrawObjFull *) arg0, arg0->goal) < 20.0f) {
        if (arg0->unk1E2 == 0x41) {
            arg0->unkFF4 = 0x4000;
            arg0->unkFCC = 1;
            if (!(arg0->unkBA0 & 0x08000000)) {
                if (arg0->unkFB7 != 0xD) {
                    arg0->act[0] = 0;
                    arg0->act[1] = 0;
                    arg0->act[2] = 0;
                    arg0->act[3] = 0;
                    arg0->unkFB8[0] = 0;
                }
                arg0->unkFB7 = 0xD;
                arg0->visible = 1;
            }
            func_0068A6E0(arg0);
        }
        func_0068A6E0(arg0);
        func_00652B50(arg0, 1);
    }
}


void F2_func_006F8C00(Npc *arg0) {
    if ((s8)arg0->unkFCC == 0) {
        arg0->unkC = 8;
        if (!(arg0->unkBA0 & 0x08000000)) {
            if (arg0->unkFB7 != 0) {
                arg0->act[0] = 0;
                arg0->act[1] = 0;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                arg0->unkFB8[0] = 0;
            }
            arg0->unkFB7 = 0;
            arg0->visible = 1;
        }
        func_0068A6E0(arg0);
        func_00652B50(arg0, 1);
    }
}


void F2_func_006F8C80(Npc *arg0) {
    arg0->unkC--;
    if (((s16)(arg0->unkC)) < 0) {
        func_005403E0(0x5D, 1);
        arg0->unkFD4 = 0x65C;
        FIELD(arg0, s16, 0xFF2) = 0;
        arg0->unk113D[0x12] = 1;
        arg0->unkFCC = 1;
        arg0->unkFB7 = 0xFF;
        if (!(arg0->unkBA0 & 0x08000000)) {
            if (arg0->unkFB7 != 8) {
                arg0->act[0] = 0;
                arg0->act[1] = 0;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                arg0->unkFB8[0] = 0;
            }
            arg0->unkFB7 = 8;
            arg0->visible = 1;
        }
        func_0068A6E0(arg0);
        func_00652B50(arg0, 1);
    }
}


void F2_func_006F8D40(u8 *arg0) {
    FIELD(arg0, u16, 0x546) = (u16)(FIELD(arg0, u16, 0x546) | 1);
    if (FIELD(arg0, s8, 0xFE8) == 0) {
        FIELD(arg0, s16, 0xFF0) = 0x654;
        FIELD(arg0, s16, 0xFF2) = 0;
        FIELD(arg0, s8, 0x1167) = 1;
        FIELD(arg0, s8, 0xFE8) = 1;
        FIELD(arg0, u8, 0xFD3) = 0xFF;
        FIELD(arg0, f32, 0x38) = (f32)0x3661;
        FIELD(arg0, f32, 0x40) = (f32)F2_D_00249324;
        if (!(FIELD(arg0, s32, 0xBB8) & 0x08000000)) {
            if (FIELD(arg0, u8, 0xFD3) != 8) {
                FIELD(arg0, s8, 8) = 0;
                FIELD(arg0, s8, 9) = 0;
                FIELD(arg0, s8, 0xA) = 0;
                FIELD(arg0, s8, 0xB) = 0;
                FIELD(arg0, s8, 0xFD4) = 0;
            }
            FIELD(arg0, u8, 0xFD3) = 8;
            FIELD(arg0, s8, 1) = 1;
        }
    }
}


void F2_func_006F8DE0(u8 *arg0) {
    FIELD(arg0, u16, 0x546) = (u16)(FIELD(arg0, u16, 0x546) | 1);
}


void F2_func_006F8DF0(DrawObjFull *arg0) {
    s32 sp5C[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f20;
    f32 var_f20_2;
    s16 temp_v0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_v1;
    s32 var_v1_2;
    u8 temp_a0_2;
    u8 *temp_a0;
    u8 *temp_v0_2;

    u8 *temp_v1;

    if (!(F2_D_0048FE80 & 0x10)) {
        if (!(arg0->unk38[2] <= (f32)0x189C)) {
            F2_D_0048FE80 |= 0x10;
        }
        if (arg0->unkBA0 & 0x08000000) {
            arg0->way = 0;
        }
    } else {
        arg0->unkBA0 |= 0x4000;
        if (arg0->unkBA0 & 0x08000000) {
            arg0->act[0] = 1;
            arg0->act[1] = 0xAD;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
        }
    }
    if (!(arg0->unkBA0 & 0x08000000)) {
        if (arg0->way != 1) {
            arg0->act[0] = 0;
            arg0->act[1] = 0;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
            arg0->wayStep = 0;
        }
        arg0->way = 1;
        arg0->visible = 1;
    }
    temp_v0 = FIELD(arg0, s16, 0xFD8);
    if (temp_v0 == 0) {
        temp_v0_2 = F2_D_0074ED50 + (FIELD(arg0, u8, 0x103E) * 0xC);
        arg0->unkFDC[0] = FIELD(temp_v0_2, f32, 0);
        arg0->unkFDC[1] = FIELD(temp_v0_2, f32, 4);
        arg0->unkFDC[2] = FIELD(temp_v0_2, f32, 8);
        if ((func_00549860(arg0->unk38, arg0->unkFDC, 0x4FFFF, 0, sp5C) == 1) || (arg0->unkF4[0x78] & 1)) {
            if ((s32)FIELD(arg0, u8, 0x103E) >= 2) {
                var_s0 = 0;
                var_s1 = 0;
                var_f20 = (f32)0x2710;
                var_v1 = 0 * 2;
                do {
                    temp_f0 = func_00634380(arg0, (f32 *)(F2_D_0074ED50 + ((var_v1 + var_s1) * 4)));
                    if (!(var_f20 <= temp_f0)) {
                        var_f20 = temp_f0;
                        var_s0 = var_s1;
                    }
                    var_s1 += 1;
                    var_v1 = var_s1 * 2;
                } while (var_s1 < 6);
                temp_a0 = F2_D_0074ED50 + (var_s0 * 0xC);
                arg0->unkFDC[0] = FIELD(temp_a0, f32, 0);
                arg0->unkFDC[1] = FIELD(temp_a0, f32, 4);
                arg0->unkFDC[2] = FIELD(temp_a0, f32, 8);
                FIELD(arg0, s16, 0xFD8) = 0x3C;
                FIELD(arg0, u8, 0x103E) = (u8)var_s0;
                return;
            }
            goto block_21;
        }
block_21:
        if (func_00634380(arg0, arg0->unkFDC) < 20.0f) {
            FIELD(arg0, u8, 0x103E) += 1;
            temp_a0_2 = FIELD(arg0, u8, 0x103E);
            if ((s32)temp_a0_2 >= 6) {
                func_0068A6E0((Npc *) arg0);
                FIELD(arg0, s32, 0x1168) = 0xC;
                func_00652B50((Npc *) arg0, 1);
                return;
            }
            arg0->unkFF8 = func_00340140(arg0->unk38, (const f32 *)(F2_D_0074ED50 + (temp_a0_2 * 0xC)));
            if (func_00191A70((f32)(arg0->unkFF8 - arg0->unk92)) < 1024.0f) {
                arg0->unkFCC = 1;
                if (!(arg0->unkBA0 & 0x08000000)) {
                    if (arg0->way != 0xD) {
                        arg0->act[0] = 0;
                        arg0->act[1] = 0;
                        arg0->act[2] = 0;
                        arg0->act[3] = 0;
                        arg0->wayStep = 0;
                    }
                    arg0->way = 0xD;
                    arg0->visible = 1;
                }
                func_0068A6E0((Npc *) arg0);
                func_00652B50((Npc *) arg0, 1);
            }
        } else {
            var_f20_2 = func_00634380(arg0, arg0->unkFDC);
            var_s1_2 = 0;
            var_s0_2 = 0;
            var_v1_2 = 0 * 2;
            do {
                temp_f0_2 = func_00634380(arg0, (f32 *)(F2_D_0074ED50 + ((var_v1_2 + var_s0_2) * 4)));
                if (!(var_f20_2 <= temp_f0_2)) {
                    var_f20_2 = temp_f0_2;
                    var_s1_2 = var_s0_2;
                }
                var_s0_2 += 1;
                var_v1_2 = var_s0_2 * 2;
            } while (var_s0_2 < 6);
            if ((s32)FIELD(arg0, u8, 0x103E) < var_s1_2) {
                temp_v1 = F2_D_0074ED50 + (var_s1_2 * 0xC);
                arg0->unkFDC[0] = FIELD(temp_v1, f32, 0);
                arg0->unkFDC[1] = FIELD(temp_v1, f32, 4);
                arg0->unkFDC[2] = FIELD(temp_v1, f32, 8);
                FIELD(arg0, u8, 0x103E) = (u8)var_s1_2;
            }
        }
    } else {
        FIELD(arg0, s16, 0xFD8) = (s16)(temp_v0 - 1);
        if (func_00634380(arg0, arg0->unkFDC) < 20.0f) {
            FIELD(arg0, s16, 0xFD8) = 0;
        }
    }
}


void F2_func_006F91F0(Npc *arg0) {
    if (!(F2_D_0048FE80 & 0x10)) {
        if (!(arg0->unk38[2] <= (f32)0x189C)) {
            F2_D_0048FE80 |= 0x10;
        }
        if (arg0->unkBA0 & 0x08000000) {
            arg0->unkFB7 = 0;
        }
    } else {
        arg0->unkBA0 |= 0x4000;
        if (arg0->unkBA0 & 0x08000000) {
            arg0->act[0] = 1;
            arg0->act[1] = 0xAD;
            arg0->act[2] = 0;
            arg0->act[3] = 0;
        }
    }
    if ((s8)arg0->unkFCC == 0) {
        if (!(arg0->unkBA0 & 0x08000000)) {
            if (arg0->unkFB7 != 1) {
                arg0->act[0] = 0;
                arg0->act[1] = 0;
                arg0->act[2] = 0;
                arg0->act[3] = 0;
                arg0->unkFB8[0] = 0;
            }
            arg0->unkFB7 = 1;
            arg0->visible = 1;
        }
        func_0068A6E0(arg0);
        arg0->unk1150 = 0xA;
        func_00652B50(arg0, 1);
    }
}


void F2_func_006F92F0(u8 *arg0) {
    if (!(F2_D_0048FE80 & 0x10)) {
        if (!(FIELD(arg0, f32, 0x40) <= (f32)0x189C)) {
            F2_D_0048FE80 |= 0x10;
        }
        if (FIELD(arg0, s32, 0xBB8) & 0x08000000) {
            FIELD(arg0, u8, 0xFD3) = 0;
        }
    } else {
        FIELD(arg0, s32, 0xBB8) = (s32)(FIELD(arg0, s32, 0xBB8) | 0x4000);
        if (FIELD(arg0, s32, 0xBB8) & 0x08000000) {
            FIELD(arg0, s8, 8) = 1;
            FIELD(arg0, s8, 9) = 0xAD;
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
        }
    }
    if (!(FIELD(arg0, s32, 0xBB8) & 0x08000000)) {
        if (FIELD(arg0, u8, 0xFD3) != 0) {
            FIELD(arg0, s8, 8) = 0;
            FIELD(arg0, s8, 9) = 0;
            FIELD(arg0, s8, 0xA) = 0;
            FIELD(arg0, s8, 0xB) = 0;
            FIELD(arg0, s8, 0xFD4) = 0;
        }
        FIELD(arg0, u8, 0xFD3) = 0;
        FIELD(arg0, s8, 1) = 1;
    }
}


void F2_func_006F93C0(DrawObjFull *arg0) {
    if (!(func_00634380(arg0, (f32 *)((u8 *)arg0 + 0x113C)) <= 40.0f)) {
        func_0068A6E0((Npc *) arg0);
        FIELD(arg0, s32, 0x1168) = 1;
        func_00652B50((Npc *) arg0, 1);
    }
}


void F2_func_006F9420(DrawObjFull *arg0, u8 *arg1) {
    s32 sp3C[0x10];         /* (what is known: its address is handed on) */

    switch (arg0->unkFCD[6]) {
    case 0:
        arg0->unkFDC[0] = FIELD(arg1, f32, 0x38);
        arg0->unkFDC[1] = FIELD(arg1, f32, 0x3C);
        arg0->unkFDC[2] = FIELD(arg1, f32, 0x40);
        if ((func_00549860(arg0->unk38, arg0->unkFDC, 0x4FFFF, 0, sp3C) == 1) || (arg0->unkF4[0x78] & 1)) {
            arg0->unkFCD[6] = 1;
            func_00602250(arg0->unkFDC, (u8)((s8)(F2_func_00610390(arg0->unk38, -1, (s16)((s16)(func_00340140(arg0->unk38, (const f32 *)((u8 *)(u8 *)arg1 + 0x38))))))));
            if (func_00549860(arg0->unk38, arg0->unkFDC, 0x4FFFF, 0, sp3C) == 1) {
                func_00602250(arg0->unkFDC, (u8)((s8)(F2_func_00610380(arg0->unk38, -1))));
                if (func_00549860(arg0->unk38, arg0->unkFDC, 0x4FFFF, 0, sp3C) == 1) {
                    arg0->unkFCD[6] = 0;
                    if (!(arg0->unkBA0 & 0x08000000)) {
                        if (arg0->way != 0) {
                            arg0->act[0] = 0;
                            arg0->act[1] = 0;
                            arg0->act[2] = 0;
                            arg0->act[3] = 0;
                            arg0->wayStep = 0;
                        }
                        arg0->way = 0;
                        arg0->visible = 1;
                        return;
                    }
                } else {
                    goto block_12;
                }
            } else {
block_12:
                FIELD(arg0, s16, 0xFD8) = 0x14;
                if (!(arg0->unkBA0 & 0x08000000)) {
                    arg0->way = 0xFF;
                    if (!(arg0->unkBA0 & 0x08000000)) {
                        if (arg0->way != 1) {
                            arg0->act[0] = 0;
                            arg0->act[1] = 0;
                            arg0->act[2] = 0;
                            arg0->act[3] = 0;
                            arg0->wayStep = 0;
                        }
                        arg0->way = 1;
                        arg0->visible = 1;
                        return;
                    }
                }
            }
        } else {
        }
        break;
    case 1:
        if ((func_00549860(arg0->unk38, arg0->unkFDC, 0x4FFFF, 0, sp3C) == 1) || (arg0->unkF4[0x78] & 1)) {
            arg0->unkFCD[6] = 0;
        }
        if (func_00634380(arg0, arg0->unkFDC) < 20.0f) {
            arg0->unkFCD[6] = 0;
            FIELD(arg0, s16, 0xFD8) = 0;
        }
        break;
    }
}


void F2_func_006F9E30(Obj250L *arg0) {
    Vec3 v;
    Obj250L *temp_v0_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 var_f20;
    s16 *temp_s3;
    s32 var_a2;
    s32 var_s0;
    s32 var_s2;
    s8 temp_v1_2;
    u8 *var_s4;
    u8 *temp_a1;
    u8 *temp_s5;
    u8 *temp_v0;
    u8 *temp_v1;

    u8 *temp_v1_3;

    temp_s5 = arg0->target;
    temp_s3 = arg0->partIds;
    if ((temp_s5 == NULL) || (FIELD(temp_s5, s8, 0) == 0) || (D_00306590.unk1C != FIELD((D_0071A052 + (FIELD(temp_s5, u8, 0xBB0) * 0x60)), u8, 0))) {
        FIELD(temp_s5, u8, 0xD30) -= 1;
        func_00620530(arg0);
        return;
    }
    if (FIELD(temp_s5, s8, 1) != 0) {
        if (arg0->unk8[0] == 0) {
            var_a2 = 0;
            do {
                FIELD(((u8 *)temp_s3 + var_a2), s8, 0x41) = 1;
                var_a2 += 1;
            } while (var_a2 < 5);
            arg0->unk8[0] = 1;
        }
        var_s0 = 0;
        var_s4 = F2_D_0074EDA0;
        do {
            temp_v1 = (u8 *)temp_s3 + var_s0;
            temp_a1 = FIELD((FIELD(temp_s5, s32, 0x34) + (FIELD(var_s4, s32, 0) * 4)), u8 *, 0x820);
            FIELD(&v.x, f32, 0) = FIELD(temp_a1, f32, 0x30);
            FIELD(&v.x, f32, 4) = (f32)FIELD(temp_a1, f32, 0x34);
            FIELD(&v.x, f32, 8) = (f32)FIELD(temp_a1, f32, 0x38);
            temp_v1_2 = FIELD(temp_v1, s8, 0x41);
            temp_f2 = FIELD(var_s4, f32, 8);
            var_s2 = 0;
            if (temp_v1_2 >= 0) {
                FIELD(temp_v1, s8, 0x41) = (s8)(temp_v1_2 - 1);
            } else {
                temp_f0 = v.y;
                if (temp_f0 < temp_f2) {
                    temp_v0 = (u8 *)temp_s3 + (var_s0 * 0xC);
                    temp_f1 = FIELD(temp_v0, f32, 4);
                    if (!(temp_f1 < temp_f2)) {
                        var_s2 = 1;
                    }
                    temp_f20 = temp_f0 - temp_f1;
                    temp_f2_2 = v.x - FIELD(temp_v0, f32, 0);
                    temp_f0_2 = v.z - FIELD(temp_v0, f32, 8);
                    var_f20 = func_00341860((temp_f2_2 * temp_f2_2) + (temp_f0_2 * temp_f0_2) + (temp_f20 * temp_f20));
                    if (!(var_f20 <= 10.0f)) {
                        var_f20 = 10.0f;
                    }
                    if (!(var_f20 < 8.0f) && (v.y <= FIELD(temp_v0, f32, 4))) {
                        var_s2 = 1;
                    }
                }
            }
            temp_v1_3 = (u8 *)temp_s3 + (var_s0 * 0xC);
            FIELD(temp_v1_3, f32, 0) = (f32)FIELD(&v.x, f32, 0);
            FIELD(temp_v1_3, f32, 4) = (f32)FIELD(&v.x, f32, 4);
            FIELD(temp_v1_3, f32, 8) = (f32)FIELD(&v.x, f32, 8);
            if (var_s2 != 0) {
                v.y = 3.0f;
                temp_v0_2 = func_00620DB0(NULL, &v.x, (s32)F2_D_0071F5D2, 0x92, 0, 0x1A193, func_00622660);
                if (temp_v0_2 != NULL) {
                    temp_v0_2->unkB4[0] = FIELD(var_s4, f32, 0xC);
                    temp_v0_2->unkB4[1] = FIELD(var_s4, f32, 0x10);
                    temp_v0_2->unkB4[2] = FIELD(var_s4, f32, 0x14);
                    temp_v0_2->unkA8 = var_f20 / 20.0f;
                    temp_v0_2->unk23E = 0x104;
                    FIELD(temp_v1, s8, 0x41) = 0x1E;
                }
            }
            var_s0 += 1;
            var_s4 += 0x18;
        } while (var_s0 < 5);
    }
}


void F2_func_006FA100(Obj250L *arg0) {
    if (arg0->unk8[0] == 0) {
        arg0->unk8[0] = 1;
        arg0->unk1 = 1;
        arg0->acc[1] = D_00239D20;
        arg0->unkC = 0x14;
        arg0->unkE = 0xA;
    }
    arg0->pos.x += arg0->vel[0];
    arg0->pos.y += arg0->vel[1];
    arg0->pos.z += arg0->vel[2];
    arg0->ofs[0] = arg0->pos.x;
    arg0->ofs[1] = arg0->pos.y;
    arg0->ofs[2] = arg0->pos.z;
    arg0->vel[1] += arg0->acc[1];
    arg0->rot[0] += FIELD(arg0, s16, 0x98);
    arg0->rot[1] += FIELD(arg0, s16, 0x9A);
    arg0->rot[2] += FIELD(arg0, s16, 0x9C);
    arg0->unkC--;
    if (((s16)(arg0->unkC)) < 0) {
        arg0->colour[3] = D_00239CD0 * (f32)arg0->unkE;
        arg0->unkE--;
        if (((s16)(arg0->unkE)) < 0) {
            arg0->unk1 = 0;
            func_00620530(arg0);
        }
    }
}


void F2_func_006FA230(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0074EE20[FIELD(arg0, u8, 2)])(arg0);
}


void F2_func_006FA250(Job *arg0) {
    if (func_00589C20() != 0) {
        arg0->step = 4;
        arg0->unk5 = 0;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        arg0->step = 4;
        arg0->unk5 = 0;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        arg0->unk5 = 0;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        func_0058EB70(FIELD(arg0, u8, 0x6C), 0xFFFF);
        if ((1 << (arg0->args[2] & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[2] >> 5) * 4)), s32, 0)) {
            func_00574ED0(arg0, 1);
            FIELD(arg0, s16, 0x1A) = 0;
            FIELD(arg0, s16, 0x18) = 0;
            FIELD(arg0, s16, 0x16) = 0;
            FIELD(arg0, s16, 0x14) = 0;
            FIELD(arg0, s16, 0x12) = 0;
            F2_func_006FA8A0((u8 *)arg0);
            func_00574C10(arg0->args[4] + 1, 1);
            return;
        }
        arg0->step = 5;
        arg0->unk9[1] = 0x3C;
        func_00574C00(4, 0x3C);
        break;
    case 1:
        if (((s8)(func_00574F30(arg0, 2, 4))) == 2) {
            func_00574C00(arg0->args[4] + 2, 1);
            func_00574D30((char **)D_0070E2A4, 1, 1, 0x50, 0x198);
            return;
        }
        func_00574C10(arg0->args[4] + 1, 1);
        break;
    case 2:
        F2_func_006FA6E0((u8 *)arg0, 9, 4, arg0->args[4] + 2);
        break;
    case 3:
        if (F2_func_006FA680((u8 *)arg0, F2_D_0074EE70 + (((s32)(func_001ADEF0(0) & 0xFFFF) % 16) * 4)) == 1) {
            if (!(D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F)))) {
                arg0->step = 5;
                arg0->unk9[1] = 0x3C;
                arg0->unk5 = 1;
                func_005403E0(arg0->args[0], 1);
                func_005405F0(0x80, 1, arg0->player);
                func_001B6FD0(NULL, 0x66);
                return;
            }
            func_005405F0((u32)arg0->args[1], 0, arg0->player);
            if (*D_003AEF55 == arg0->args[3]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
            return;
        }
        func_005400E0((arg0->args[4] + 3) & 0xFFFF, 0x3C);
    case 4:
        func_005405F0((u32)arg0->args[1], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[3]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    case 5:
        arg0->unk9[1] = (s8)arg0->unk9[1] - 1;
        if (((s8)(arg0->unk9[1])) == 0) {
            func_005405F0((u32)arg0->args[1], 0, arg0->player);
            if (*D_003AEF55 == arg0->args[3]) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            if ((s8)arg0->unk5 != 0) {
                func_005400E0(0x27, 0x3C);
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


s32 F2_func_006FA680(u8 *arg0, u8 *arg1) {
    if ((FIELD(arg1, u8, 0) == FIELD(arg0, u8, 0x14)) && ((FIELD(arg1, u8, 1) == FIELD(arg0, u8, 0x16)) && (FIELD(arg1, u8, 2) == FIELD(arg0, u8, 0x18)) && (FIELD(arg1, u8, 3) == FIELD(arg0, u8, 0x1A)))) {
        return 1;
    }
    return 0;
}


void F2_func_006FA6E0(u8 *arg0, s32 arg1, s8 arg2, s32 arg3) {
    s16 temp_v1_2;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    u8 *temp_v0;

    u8 *temp_v1;

    if ((D_003063F8.pressed & 3) || (D_003063E0.pressed & 0xC)) {
        func_001B6FD0(NULL, 0x65);
    }
    if (D_003063F8.pressed & 1) {
        temp_v1 = (FIELD(arg0, s16, 0x12) * 2) + (u8 *)arg0;
        temp_v1_2 = FIELD(temp_v1, s16, 0x14);
        FIELD(temp_v1, s16, 0x14) = (temp_v1_2 >= ((s16)(arg1))) ? 0 : temp_v1_2 + 1;
        goto block_23;
    }
    if (D_003063F8.pressed & 2) {
        temp_v0 = (FIELD(arg0, s16, 0x12) * 2) + (u8 *)arg0;
        temp_v1_3 = FIELD(temp_v0, s16, 0x14);
        FIELD(temp_v0, s16, 0x14) = (s16)((temp_v1_3 <= 0) ? (s16)(arg1) : temp_v1_3 - 1);
        goto block_23;
    }
    if (D_003063E0.pressed & 4) {
        temp_v1_4 = FIELD(arg0, s16, 0x12);
        FIELD(arg0, s16, 0x12) = (temp_v1_4 <= 0) ? 0 : temp_v1_4 - 1;
        goto block_23;
    }
    if (D_003063E0.pressed & 8) {
        temp_v1_5 = FIELD(arg0, s16, 0x12);
        FIELD(arg0, s16, 0x12) = (temp_v1_5 >= 3) ? 3 : temp_v1_5 + 1;
        goto block_23;
    }
    if (D_0048BF60.unkC0 & 0x20) {
        FIELD(arg0, s8, 4) = (s8)(FIELD(arg0, s8, 4) + 1);
        func_001B6FD0(NULL, 0x64);
        return;
    }
    if (D_0048BF60.unkC0 & 0x10) {
        FIELD(arg0, s8, 4) = arg2;
block_23:;
    }
    F2_func_006FA8A0(arg0);
    func_00574C00(arg3, 1);
    func_00574D30((char **)D_0070E2A4, 1, 1, 0x50, 0x198);
}


void F2_func_006FA8A0(u8 *arg0) {
    s32 temp_a3;
    s32 var_a2;
    s32 var_a3;
    s32 temp_a5;
    s32 var_a4;
    u8 *temp_v1;

    var_a2 = 0;
    do {
        var_a4 = 0x37;
        if (var_a2 == FIELD(arg0, s16, 0x12)) {
            var_a4 = 0x31;
        }
        temp_v1 = (u8 *)(FIELD(D_0070E2A4, s32, 0) + (var_a2 * 6));
        FIELD(temp_v1, s8, 8) = var_a4;
        temp_a3 = FIELD(((u8 *)(u8 *)arg0 + (var_a2 * 2)), s16, 0x14);
        if (temp_a3 < 0xA) {
            var_a3 = ((((F2_D_0024A414 << 8) & 0xFFFF) | F2_D_0024A415) & 0xFFFF) + (temp_a3 & 0xFF);
        } else {
            var_a3 = ((((F2_D_0024A418 << 8) & 0xFFFF) | F2_D_0024A419) & 0xFFFF) + ((temp_a3 - 0xA) & 0xFF);
        }
        temp_a5 = var_a3 & 0xFFFF & 0xFFFF;
        var_a2 += 1;
        FIELD(temp_v1, s8, 0xA) = (s8) (temp_a5 >> 8);
        FIELD(temp_v1, s8, 0xB) = temp_a5;
    } while (var_a2 < 4);
}


void F2_func_006FA960(Job *arg0) {
    s8 temp_a0_2;

    if (func_00589C20() != 0) {
        arg0->step = 3;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        arg0->step = 3;
    }
    temp_a0_2 = arg0->step;
    switch (temp_a0_2) {
    case 0:
        arg0->step = temp_a0_2 + 1;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        func_0058EB70(FIELD(arg0, u8, 0x6C), 0xFFFF);
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[4], 1);
        break;
    case 1:
        if (((s8)(func_00574F30(arg0, 2, 3))) == 2) {
            if (!(D_0048AD90[(u32)arg0->args[0] >> 5] & (1 << (arg0->args[0] & 0x1F)))) {
                func_005403E0(arg0->args[0], 1);
                func_005405F0((u32)arg0->args[2], 1, arg0->player);
                func_001B6FD0(NULL, 0x5B);
            }
        }
        func_00574C10(arg0->args[4], 1);
        break;
    case 2:
        arg0->step = temp_a0_2 + 1;
        func_005400E0((arg0->args[4] + 1) & 0xFFFF, 0x3C);
    case 3:
        func_005405F0((u32)arg0->args[1], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[3]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006FABB0(Job *arg0) {
    u16 temp_v1_2;

    if (FIELD(((u8 *)&D_00476DD0->unkBA0 + (D_0048BF60.unk1D * 0x1100)), s32, 0) & 0x04000000) {
        arg0->step = 2;
    }
    if ((arg0->args[1] != 0xFF) && (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F)))) {
        arg0->step = 2;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        if (arg0->args[4] != 0xFF) {
            func_00574C00(arg0->args[4], 0x3C);
        }
        FIELD(arg0, u16, 0x78) = 0x3C;
        break;
    case 1:
        temp_v1_2 = FIELD(arg0, u16, 0x78) - 1;
        FIELD(arg0, u16, 0x78) = temp_v1_2;
        if (!(temp_v1_2 & 0xFFFF)) {
            arg0->step += 1;
        }
        break;
    case 2:
        if (arg0->args[0] != 0xFF) {
            func_005405F0((u32)arg0->args[0], 0, arg0->player);
        }
        if (*D_003AEF55 == arg0->args[2]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006FADD0(Job *arg0) {
    f32 temp_f1;
    f32 var_f3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a4_2;
    s32 var_a5;
    s8 temp_a1;
    u8 *temp_v1;
    u8 *var_a3;
    u8 *var_a4;
    u8 temp_a2_2;
    u8 *temp_a3;

    u8 *temp_a6;

    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    var_a3 = F2_D_0074EEB0;
loop_6:
    temp_a1 = (s8)FIELD(var_a3, u8, 0);
    if (D_00306590.unk1C == temp_a1) {
        temp_v1 = arg0->unk20;
        if (arg0->step != 2) {
            var_a5 = 0;
            switch (arg0->step) {
            case 0:
                arg0->step = 1;
                arg0->wait = 0x3C;
                FIELD(arg0, f32, 0x30) = (f32)(1.0f / (f32)arg0->wait);
                FIELD(arg0, u8 *, 0x2C) = NULL;
                FIELD(arg0, u8 *, 0x28) = NULL;
                FIELD(arg0, u8 *, 0x24) = NULL;
                FIELD(arg0, u8 *, 0x20) = NULL;
                var_a4 = D_0023BDDC;
                while (var_a4 != NULL) {
                    temp_a2_2 = FIELD(var_a4, u8, 0x30);
                    if (temp_a2_2 == FIELD(var_a3, s8, 1)) {
                        FIELD(arg0, u8 *, 0x20) = var_a4;
                    } else if (temp_a2_2 == FIELD(var_a3, s8, 2)) {
                        FIELD(arg0, u8 *, 0x24) = var_a4;
                    } else if (temp_a2_2 == FIELD(var_a3, s8, 3)) {
                        FIELD(arg0, u8 *, 0x28) = var_a4;
                    } else if (temp_a2_2 == FIELD(var_a3, s8, 4)) {
                        FIELD(arg0, u8 *, 0x2C) = var_a4;
                    }
                    var_a4 = FIELD(var_a4, u8 *, 0x1C);
                }
                var_a4_2 = 0;
                var_a1 = 0 * 4;
                do {
                    temp_a3 = FIELD(&temp_v1[var_a1], u8 *, 0);
                    if (temp_a3 != NULL) {
                        if (arg0->args[0] != 0) {
                            FIELD(temp_a3, s32, 0x198) = 0x3F800000;
                        } else {
                            FIELD(temp_a3, s32, 0x198) = 0;
                        }
                    }
                    var_a4_2 += 1;
                    var_a1 = var_a4_2 * 4;
                } while (var_a4_2 < 4);
                return;
            case 1:
                var_a1_2 = 0 * 4;
                do {
                    temp_a6 = FIELD(&temp_v1[var_a1_2], u8 *, 0);
                    if (temp_a6 != NULL) {
                        if ((1 << (arg0->args[1] & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[1] >> 5) * 4)), s32, 0)) {
                            var_f3 = FIELD(arg0, f32, 0x30);
                        } else {
                            var_f3 = -FIELD(arg0, f32, 0x30);
                        }
                        temp_f1 = FIELD(temp_a6, f32, 0x198) + var_f3;
                        FIELD(temp_a6, f32, 0x198) = temp_f1;
                        if (temp_f1 < 0.0f) {
                            FIELD(temp_a6, f32, 0x198) = 0.0f;
                        }
                        if (!(FIELD(temp_a6, f32, 0x198) <= 1.0f)) {
                            FIELD(temp_a6, f32, 0x198) = 1.0f;
                        }
                    }
                    var_a5 += 1;
                    var_a1_2 = var_a5 * 4;
                } while (var_a5 < 4);
                return;
            }
        } else {
            func_00588E30(arg0);
        }
    } else {
        if (temp_a1 == -1) {
            func_00588E30(arg0);
            return;
        }
        var_a3 += 5;
        goto loop_6;
    }
}


void F2_func_006FB020(Job *arg0) {
    if (func_00589C20() != 0) {
        arg0->step = 4;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    func_005400E0((s32)FIELD(arg0, u16, 0x68), 0x3C);
    func_00588E30(arg0);
}


void F2_func_006FB080(Job *arg0) {
    DrawObjFull *temp_s0;

    s8 temp_a1;

    temp_s0 = &D_00476DD0[D_0048BF60.unk1D];
    if (func_00589C20() != 0) {
        arg0->step = 5;
        arg0->wait = 1;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    temp_a1 = arg0->step;
    switch (temp_a1) {
    case 0:
        if (func_005889D0(temp_s0, 0x2D1E) == 1) {
            arg0->step += 1;
            arg0->wait = 0x3C;
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
            temp_s0->unkAD4 = 2;
            if (arg0->args[2] != 0xFF) {
                func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
            }
            func_005400E0((s32)FIELD(arg0, u16, 0x6C), 0x3C);
            return;
        }
        arg0->step = 5;
        arg0->wait = 1;
        if ((1 << (arg0->args[4] & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[4] >> 5) * 4)), s32, 0)) {
            if (temp_s0->unkB98 == 5) {
                func_005400E0(0x1A, 0x3C);
                return;
            }
            func_005400E0(0x18, 0x3C);
            return;
        }
        if (temp_s0->unkB98 == 5) {
            func_005400E0(0x14, 0x3C);
            return;
        }
        func_005400E0(0xF, 0x3C);
        break;
    case 1:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            arg0->step += 1;
            arg0->wait = 1;
            func_00574ED0(arg0, 1);
            func_00574C10(arg0->args[3] + 1, 1);
            return;
        }
        break;
    case 2:
        func_00574F30(arg0, 3, 5);
        func_00574C10(arg0->args[3] + 1, 1);
        break;
    case 3:
        arg0->step = temp_a1 + 1;
        arg0->wait = 0x3C;
        if (temp_s0->unkB98 == 5) {
            func_005400E0((arg0->args[3] + 4) & 0xFFFF, 0x3C);
        } else {
            func_005400E0((arg0->args[3] + 2) & 0xFFFF, 0x3C);
        }
        func_005403E0(arg0->args[1], 1);
        func_005405F0((u32)arg0->args[4], 1, arg0->player);
        func_00584090(temp_s0, 0x2D1E);
    case 4:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            arg0->step += 1;
            arg0->wait = 0x3C;
            func_005400E0(0x26, 0x3C);
        }
        break;
    case 5:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            func_005405F0((u32)arg0->args[0], 0, arg0->player);
            if ((arg0->args[2] != 0xFF) && (*D_003AEF55 == arg0->args[2])) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006FB410(Job *arg0) {
    u8 frame[0x60];
    DrawObjFull *temp_s2;
    s16 var_s1;
    s32 temp_s0;
    s32 var_at;
    s32 var_v0;
    s8 temp_a1;

    u32 temp_v1;

    FIELD(frame, u128, 0x50) = FIELD(F2_D_0074EF00, u128, 0);
    temp_s2 = &D_00476DD0[D_0048BF60.unk1D];
    if (func_00589C20() != 0) {
        arg0->step = 5;
        arg0->wait = 1;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    temp_a1 = arg0->step;
    switch (temp_a1) {
    case 0:
        var_s1 = 0;
loop_10:
        temp_s0 = var_s1 & 0xFFFF;
        if (temp_s0 >= 4) {
            var_at = temp_s0 < 4;
        } else {
            temp_v1 = arg0->args[1] + temp_s0;
            var_v0 = var_s1 + 1;
            if (!(FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_v1 >> 5) * 4)), s32, 0x180) & (1 << (temp_v1 & 0x1F)))) {
                var_at = temp_s0 < 4;
                if (func_005889D0(temp_s2, (s32)FIELD((((var_s1 & 0xFFFF) * 4) + (s32)frame), u16, 0x50)) != 1) {
                    var_v0 = var_s1 + 1;
                    var_s1 = var_v0 & 0xFFFF;
                    goto loop_10;
                }
            } else {
                var_s1 = var_v0 & 0xFFFF;
                goto loop_10;
            }
        }
        if (var_at != 0) {
            arg0->step += 1;
            arg0->wait = 0x3C;
            arg0->unkE = var_s1;
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
            temp_s2->unkAD4 = 2;
            if (arg0->args[2] != 0xFF) {
                func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
            }
            func_005400E0((s32)FIELD(arg0, u16, 0x6C), 0x3C);
            return;
        }
        arg0->step = 5;
        arg0->wait = 1;
        if (temp_s2->unkB98 == 5) {
            func_005400E0(0x1A, 0x3C);
            return;
        }
        func_005400E0(0x18, 0x3C);
        break;
    case 1:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            arg0->step += 1;
            arg0->wait = 1;
            func_00574ED0(arg0, 1);
            func_00574C10(arg0->args[3] + 1, 1);
            return;
        }
        break;
    case 2:
        func_00574F30(arg0, 3, 5);
        func_00574C10(arg0->args[3] + 1, 1);
        break;
    case 3:
        arg0->step = temp_a1 + 1;
        arg0->wait = 0x3C;
        func_005400E0((arg0->args[3] + 2) & 0xFFFF, 0x3C);
        func_005403E0(arg0->args[1] + arg0->unkE, 1);
        func_005405F0(arg0->args[4] + arg0->unkE, 1, arg0->player);
        func_005405F0(arg0->args[4] + 4, 1, arg0->player);
        func_005842A0(temp_s2, FIELD(((arg0->unkE * 4) + (s32)frame), u16, 0x50));
    case 4:
        arg0->step += 1;
        arg0->wait = 1;
    case 5:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            func_005405F0((u32)arg0->args[0], 0, arg0->player);
            if ((arg0->args[2] != 0xFF) && (*D_003AEF55 == arg0->args[2])) {
                *D_003AEF56 = 0;
                D_003AEF84[*D_003AEF55].on = 0;
            }
            func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006FB7B0(Job *arg0) {
    s8 temp_a0_2;

    if (func_00589C20() != 0) {
        arg0->step = 3;
    } else {
        D_0048BF60.unkB9 = 3;
    }
    if (D_0048AD90[(u32)arg0->args[1] >> 5] & (1 << (arg0->args[1] & 0x1F))) {
        arg0->step = 3;
    }
    temp_a0_2 = arg0->step;
    switch (temp_a0_2) {
    case 0:
        arg0->step = temp_a0_2 + 1;
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 5);
        FIELD(((u8 *)&D_00476DD0->unkAD4 + (D_0048BF60.unk1D * 0x1100)), s8, 0) = 2;
        if (arg0->args[2] != 0xFF) {
            func_0058EB70(arg0->args[2] & 0xFF, 0xFFFF);
        }
        func_00574ED0(arg0, 1);
        func_00574C10(arg0->args[3], 1);
        break;
    case 1:
        func_00574F30(arg0, 2, 3);
        func_00574C10(arg0->args[3], 1);
        break;
    case 2:
        arg0->step = temp_a0_2 + 1;
        func_005405F0(arg0->args[0] + 1, 1, arg0->player);
        func_005405F0(0x85, 1, arg0->player);
        if (arg0->args[4] == 0) {
            func_005400E0((arg0->args[3] + 1) & 0xFFFF, 0x3C);
            func_001B6FD0(NULL, 0x6C);
        } else {
            func_001B6FD0(NULL, 0x6B);
        }
    case 3:
        func_005405F0((u32)arg0->args[0], 0, arg0->player);
        if (*D_003AEF55 == arg0->args[3]) {
            *D_003AEF56 = 0;
            D_003AEF84[*D_003AEF55].on = 0;
        }
        func_00540CC0(&D_00476DD0[D_0048BF60.unk1D], 0);
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006FB9F0(Job *arg0) {
    u8 frame[0x40];

    s32 var_v0;

    FIELD((frame + 0x20), u128, 0) = (u128)FIELD(F2_D_0074EF10, u128, 0);
    FIELD((frame + 0x20), u128, 0x10) = (u128)FIELD(F2_D_0074EF10, u128, 0x10);
    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    if (func_001AF4D0() == 1) {
        var_v0 = FIELD(((((s32)D_0048BF60.unkBA % 4) * 4) + (s32)frame), s32, 0x20);
    } else {
        var_v0 = FIELD(((((s32)D_0048BF60.unkBA % 4) * 4) + (s32)frame), s32, 0x30);
    }
    F2_D_00491270 = var_v0;
    func_00588E30(arg0);
}


void F2_func_006FBAE0(Job *arg0) {
    u8 frame[0x110];
    u128 *var_a1;
    s32 temp_a0_3;
    s32 temp_a3;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a4;
    s32 var_s0;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s3;
    s32 var_s4;
    s32 var_v1;
    s32 var_v1_2;
    s8 var_s1;
    s8 var_v1_3;
    u8 *var_a2;
    u8 *temp_v0;
    u8 *temp_v0_2;
    u8 *temp_v0_3;
    u8 *temp_v0_4;
    u8 *temp_v0_5;

    u8 *var_a0_2;

    var_a2 = F2_D_0074EF60;
    var_a1 = (u128 *)(frame + 0x80);
    FIELD((frame + 0x100), s64, 0) = (s64)FIELD(F2_D_0074EF30, s64, 0);
    var_a0 = 4;
    FIELD((frame + 0x100), f32, 8) = (f32)FIELD(F2_D_0074EF30, f32, 8);
    FIELD((frame + 0xD0), u128, 0) = (u128)FIELD(F2_D_0074EF40, u128, 0);
    FIELD((frame + 0xD0), s64, 0x10) = (s64)FIELD(F2_D_0074EF40, s64, 0x10);
    do {
        var_a0 -= 1;
        *var_a1 = FIELD(var_a2, u128, 0);
        var_a2 += 0x10;
        var_a1 = (u128 *)((u8 *)var_a1 + 0x10);
    } while (var_a0 > 0);
    FIELD(var_a1, s64, 0) = (s64)FIELD(var_a2, s64, 0);
    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        var_s1 = 0;
        arg0->wait = 0;
        arg0->unkE = 0x96;
loop_14:
        temp_s0 = var_s1 & 0xFFFF;
        if (temp_s0 < 9) {
            temp_v0 = func_00543800(arg0, F2_func_006FD9D0);
            if (temp_v0 != NULL) {
                if (temp_s0 < 3) {
                    FIELD(temp_v0, u8, 6) = func_00551690(var_s1 & 0xFF);
                    FIELD(temp_v0, s8, 4) = (s8)(temp_s0 & 1);
                    FIELD(temp_v0, s8, 5) = var_s1;
                } else {
                    FIELD(temp_v0, u8, 6) = func_00551690(FIELD(((temp_s0 * 2) + (s32)frame), u8, 0xFA));
                    FIELD(temp_v0, s8, 4) = 2;
                    FIELD(temp_v0, s8, 5) = (s8)(arg0->args[0] + (temp_s0 - 3));
                }
                var_s1 = (var_s1 + 1) & 0xFFFF;
                goto loop_14;
            }
        }
    case 1:
        if ((1 << (arg0->args[1] & 0x1F)) & FIELD(((u8 *)(u8 *)&D_0048AC10 + (((u32)arg0->args[1] >> 5) * 4)), s32, 0)) {
            var_s0 = 0;
            arg0->step += 1;
            var_s1_2 = 0 & 0xFFFF;
            do {
                var_s3 = 0;
                var_s4 = 0;
                temp_s2 = var_s1_2 * 3;
                var_a4 = 0 & 0xFFFF;
loop_18:
                temp_v1 = var_a4 + (arg0->args[0] + temp_s2);
                var_v1 = var_s4 + 1;
                if (FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_v1 >> 5) * 4)), s32, 0x180) & (1 << (temp_v1 & 0x1F))) {
                    var_s3 = 1 & 0xFF;
                    temp_v0_2 = (u8 *)(((var_a4 + temp_s2) * 0xC) + (s32)frame);
                    temp_v0_3 = (u8 *)temp_v0_2 + 0x80;
                    FIELD((frame + 0xF0), f32, 0) = (f32)FIELD(temp_v0_2, f32, 0x80);
                    FIELD((frame + 0xF0), f32, 4) = (f32)FIELD(temp_v0_3, f32, 4);
                    FIELD((frame + 0xF0), f32, 8) = (f32)FIELD(temp_v0_3, f32, 8);
                    F2_func_005B0DC0((frame + 0xF0), -0x8000, var_s1_2);
                    var_v1 = var_s4 + 1;
                }
                var_s4 = var_v1 & 0xFFFF;
                var_a4 = var_s4 & 0xFFFF;
                if (var_s4 < 3) {
                    goto loop_18;
                }
                var_v1_2 = var_s0 + 1;
                if (var_s3 != 0) {
                    temp_v0_4 = (u8 *)(((var_s0 & 0xFFFF) * 0xC) + (s32)frame);
                    temp_v0_5 = (u8 *)temp_v0_4 + 0xD0;
                    FIELD((frame + 0xF0), f32, 0) = (f32)FIELD(temp_v0_4, f32, 0xD0);
                    FIELD((frame + 0xF0), f32, 4) = (f32)FIELD(temp_v0_5, f32, 4);
                    FIELD((frame + 0xF0), f32, 8) = (f32)FIELD(temp_v0_5, f32, 8);
                    func_001B6FD0((f32 *) (frame + 0xF0), 0x6A);
                    var_v1_2 = var_s0 + 1;
                }
                var_s0 = var_v1_2 & 0xFFFF;
                var_s1_2 = var_s0 & 0xFFFF;
            } while (var_s0 < 2);
            return;
        }
        if (arg0->wait != 0) {
            arg0->wait = 0;
            arg0->unkE = 0x96;
        } else {
            arg0->unkE--;
            if (((s16)(arg0->unkE)) <= 0) {
                arg0->wait = 1;
            }
        }
        var_s1_3 = 0;
        do {
            temp_a0_3 = arg0->args[0] + (var_s1_3 & 0xFFFF);
            temp_a3 = func_00551690(FIELD((((var_s1_3 & 0xFFFF) * 2) + (s32)frame), u8, 0x100)) & 0xFF;
            if (FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_a0_3 >> 5) * 4)), s32, 0x180) & (1 << (temp_a0_3 & 0x1F))) {
                var_a0_2 = (u8 *)&D_00470090 + temp_a3;
                var_v1_3 = D_00470090.partFlags[temp_a3] & 0x7F;
            } else {
                var_a0_2 = (u8 *)&D_00470090 + temp_a3;
                var_v1_3 = D_00470090.partFlags[temp_a3] | 0x80;
            }
            FIELD(var_a0_2, s8, 0x8A0) = var_v1_3;
            var_s1_3 = (var_s1_3 + 1) & 0xFFFF;
        } while (var_s1_3 < 6);
        break;
    case 2:
        func_00588E30(arg0);
        break;
    }
}


void F2_func_006FBEC0(Job *arg0) {
    u8 frame[0x30];

    FIELD(frame, s64, 0x28) = F2_D_0024A420;
    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    switch (arg0->step) {
    case 0:
        arg0->step++;
        arg0->wait = 0;
        arg0->unkE = 0;
        break;
    case 1:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            arg0->wait = 0x20;
            func_001B6FD0(NULL, FIELD((((func_001ADEF0(1) & 0xFFFF & 1) * 4) + (s32)frame), s32, 0x28));
            arg0->unkE++;
            if (((s16)(arg0->unkE)) >= 2) {
                arg0->step += 1;
                arg0->wait = 0xC;
            }
        }
        break;
    case 2:
        arg0->wait--;
        if (((s16)(arg0->wait)) <= 0) {
            arg0->step += 1;
            func_001B6FD0(NULL, 0x6A);
        case 3:
            func_00588E30(arg0);
        }
        break;
    }
}


void F2_func_006FC020(u8 *arg0) {
    DrawObjFull *temp_s1;

    temp_s1 = &D_00476DD0[FIELD(arg0, u8, 0x100)];
    if (func_00589C90() != 0) {
        FIELD(arg0, s8, 4) = 2;
        FIELD(arg0, s16, 0xC) = 0;
    }
    if (temp_s1->isNpc == 0) {
        D_0048BF60.unkB9 = 3;
    }
    ((s16 (*)(void *, DrawObjFull *)) F2_D_0074EFB0[FIELD(arg0, s8, 4)])(arg0, temp_s1);
}


void F2_func_006FC0C0(u8 *arg0, DrawObjFull *arg1) {
    FIELD(arg0, s8, 4) = 1;
    FIELD(arg0, s8, 5) = 0;
    FIELD(arg0, s8, 6) = 0;
    FIELD(arg0, s8, 3) = 3;
    func_00540CC0(arg1, 5);
}


void F2_func_006FC0F0(u8 *arg0, DrawObjFull *arg1) {
    if (FIELD(arg0, s8, 5) == 0) {
        FIELD(arg0, s8, 5) = 1;
        if (FIELD(arg0, s32, 0x60) == 0x1D) {
            arg1->unkABC[0] = (f32)0x11C6;
            arg1->unkABC[1] = 0.0f;
            arg1->unkABC[2] = (f32)0x1E3C;
            arg1->unkAC8 = 0x8000;
            arg1->unkACC = 170.0f;
            func_00540CC0(arg1, 0x18);
        }
        if (FIELD(arg0, s32, 0x60) == 0x1E) {
            arg1->unkABC[0] = (f32)0x11C6;
            arg1->unkABC[1] = 0.0f;
            arg1->unkABC[2] = (f32)0x1D7E;
            arg1->unkAC8 = 0;
            arg1->unkACC = 170.0f;
            func_00540CC0(arg1, 0x18);
        }
    }
}


void F2_func_006FC1D0(Job *arg0, DrawObjFull *arg1) {
    if (arg0->count == 0) {
        func_00540CC0(arg1, 0);
    }
    func_005405F0((u32)arg0->args[0], 0, arg0->player);
    func_005405F0((u32)arg0->args[1], 0, arg0->player);
    func_00588E30(arg0);
}


void F2_func_006FC230(Job *arg0, u8 *arg1) {
    if (((FIELD(arg1, u8, 0xBB4) == 0) || (FIELD(arg1, u16, 0x1E2) == D_00306590.unk22)) && ((u8) *D_0048BF50 == 0) && (FIELD(arg1, s32, 0xBBC) & 0x40)) {
        arg0->step = (s8)arg0->unk3;
        arg0->unk3 = 3;
        return;
    }
    func_005405F0((u32)arg0->args[0], 0, arg0->player);
    func_005405F0((u32)arg0->args[1], 0, arg0->player);
    func_00588E30(arg0);
}


void F2_func_006FC2D0(Job *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_a5;
    s32 temp_s1_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a4;
    s32 var_a5;
    s32 var_a5_2;
    s32 var_a6;
    s32 var_s0;
    s32 var_s0_2;
    s64 var_v1;

    u8 *temp_a4;

    if (D_00476DD0[arg0->player].isNpc != 0) {
        func_00588E30(arg0);
        return;
    }
    if (arg0->args[4] == 0) {
        F2_D_00491278 = 0x12C;
        F2_D_0024B2A8 = 0;
        func_00588E30(arg0);
        return;
    }
    temp_a1 = FIELD((F2_D_0074FD30[D_0048BF60.unkBA] + ((func_001ADEF0(0) & 0xFFFF & 3) * 4)), s32, 0);
    var_a0 = 0;
loop_6:
    temp_v0 = var_a0 & 0xFFFF;
    if (FIELD((temp_a1 + (temp_v0 * 0xC)), s16, 0) >= 0) {
        var_a0 = (var_a0 + 1) & 0xFFFF;
        goto loop_6;
    }
    temp_s1_2 = arg0->args[0];
    var_v1 = 0;
    var_a6 = 0;
loop_22:
    temp_a3 = var_a6 & 0xFFFF;
    temp_a0 = temp_s1_2 + temp_a3;
    if (temp_a3 < temp_v0) {
        temp_a5 = 1 << (temp_a0 & 0x1F);
        temp_a4 = (u8 *)(u8 *)&D_0048AC10 + ((temp_a0 >> 5) * 4);
        temp_a3_2 = FIELD(temp_a4, s32, 0x180) & temp_a5;
        if ((temp_a3_2 == 0) && (FIELD(temp_a4, s32, 0x1C0) & temp_a5)) {
            var_v1 = (s8)(1);
            var_a5 = 0;
loop_13:
            temp_a1_2 = var_a5 & 0xFFFF;
            temp_a0_2 = temp_s1_2 + temp_a1_2;
            if (temp_a1_2 >= temp_v0) {
                var_s0 = var_a5 & 0xFFFF;
            } else {
                var_s0 = var_a5 & 0xFFFF;
                if (!(FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_a0_2 >> 5) * 4)), s32, 0x180) & (1 << (temp_a0_2 & 0x1F)))) {
                    var_a5 = (var_a5 + 1) & 0xFFFF;
                    goto loop_13;
                }
            }
            if (var_s0 >= temp_v0) {
                var_s0 = -1;
            }
        } else {
            var_a0_2 = var_a6 + 1;
            if (temp_a3_2 != 0) {
                if (!(FIELD(temp_a4, s32, 0x1C0) & temp_a5)) {
                    var_s0 = var_a6 & 0xFFFF;
                    var_v1 = 1;
                } else {
                    var_a0_2 = var_a6 + 1;
                    var_a6 = var_a0_2 & 0xFFFF;
                    goto loop_22;
                }
            } else {
                var_a6 = var_a0_2 & 0xFFFF;
                goto loop_22;
            }
        }
    }
    if (var_v1 != 0) {
        F2_func_006FC580(arg0, var_s0);
    } else if (F2_D_00491278 <= 0) {
        var_a5_2 = -1;
        var_a4 = 0;
loop_30:
        temp_a0_3 = var_a4 & 0xFFFF;
        temp_v1 = temp_s1_2 + temp_a0_3;
        if (temp_a0_3 < temp_v0) {
            if (FIELD(((u8 *)(u8 *)&D_0048AC10 + ((temp_v1 >> 5) * 4)), s32, 0x180) & (1 << (temp_v1 & 0x1F))) {
                var_a5_2 = var_a4 & 0xFFFF;
            }
            var_a4 = (var_a4 + 1) & 0xFFFF;
            goto loop_30;
        }
        var_s0_2 = var_a5_2 + 1;
        if (var_s0_2 >= temp_v0) {
            var_s0_2 = 0;
        }
        var_a0_3 = temp_s1_2 + var_s0_2;
        if (var_a5_2 >= 0) {
            func_005403E0(temp_s1_2 + var_a5_2, 0);
            var_a0_3 = temp_s1_2 + var_s0_2;
        }
        func_005403E0(var_a0_3, 1);
        F2_func_006FC580(arg0, var_s0_2);
    }
    func_00588E30(arg0);
}


s32 func_0068B1B0(Npc *n) {
    u8 frame[0x80];

    DrawObjFull *temp_s0;

    FIELD(frame, u8, 0x7F) = 0;
    temp_s0 = &D_00476DD0[n->unk1020 - 1];
    n->unk1156[2] = (u8)temp_s0->unkAD0;
    if (func_005519C0(n->unk1156[2], (frame + 0x7F), (frame + 0x7E), (frame + 0x7D)) == 1) {
        if (FIELD(frame, u8, 0x7F) != 0) {
            if ((func_00652AC0((s32)n->slot, (s32)FIELD(frame, u8, 0x7E)) >= 0) && (func_005CD0B0(FIELD(n, s8, 0x1E2), (s8)n->unk1156[2]) == 1)) {
                n->unkFCF = 6;
                n->unk31[1] = 0xFF;
                n->unkFDC[0] = temp_s0->unk38[0];
                n->unkFDC[1] = temp_s0->unk38[1];
                n->unkFDC[2] = temp_s0->unk38[2];
                func_00551550(n->unk1156[2], (Thing *) n, n->unkFDC, (s32 *)(frame + 0x78), 0);
                n->unkFF4 = (u16)FIELD(frame, s32, 0x78);
                if (FIELD(frame, u8, 0x7F) != 0) {
                    func_005F4B70(n->slot, FIELD(frame, u8, 0x7E), 0);
                }
                if (n->unkFB7 != 1) {
                    if (!(n->unkBA0 & 0x08000000)) {
                        if (n->unkFB7 != 1) {
                            n->act[0] = 0;
                            n->act[1] = 0;
                            n->act[2] = 0;
                            n->act[3] = 0;
                            n->unkFB8[0] = 0;
                        }
                        n->unkFB7 = 1;
                        n->visible = 1;
                    }
                    func_005F4BD0(n, 1);
                }
                n->unkBA0 &= 0xF7FFFFFF;
                return 1;
            }
            return 0;
        }
        n->unkFDC[0] = temp_s0->unk38[0];
        n->unkFDC[1] = temp_s0->unk38[1];
        n->unkFDC[2] = temp_s0->unk38[2];
        func_00551550(n->unk1156[2], (Thing *) n, n->unkFDC, (s32 *)(frame + 0x74), (s32)temp_s0->unkAD1);
        n->unkFF4 = (u16)FIELD(frame, s32, 0x74);
        FIELD((frame + 0x68), f32, 0) = temp_s0->unk38[0];
        FIELD((frame + 0x68), f32, 4) = (f32)temp_s0->unk38[1];
        FIELD((frame + 0x68), f32, 8) = (f32)temp_s0->unk38[2];
        func_00551550(n->unk1156[2], (Thing *) n, (f32 *)(frame + 0x68), (s32 *)(frame + 0x74), (s32)temp_s0->unkAD1);
        FIELD((frame + 0x58), s64, 0) = FIELD((frame + 0x68), s64, 0);
        FIELD((frame + 0x58), f32, 8) = (f32)FIELD((frame + 0x68), f32, 8);
        func_00347240((f32 *)(frame + 0x58), n->unkFF4, 160.0f);
        if (func_00634380((DrawObjFull *) n, (f32 *)(frame + 0x68)) < func_00634380((DrawObjFull *) n, (f32 *)(frame + 0x58))) {
            n->unkFDC[0] = FIELD((frame + 0x68), f32, 0);
            n->unkFDC[1] = FIELD((frame + 0x68), f32, 4);
            n->unkFDC[2] = FIELD((frame + 0x68), f32, 8);
            n->unkFF4 = (u16)FIELD(frame, s32, 0x74);
            if (n->unkFB7 != 1) {
                if (!(n->unkBA0 & 0x08000000)) {
                    if (n->unkFB7 != 1) {
                        n->act[0] = 0;
                        n->act[1] = 0;
                        n->act[2] = 0;
                        n->act[3] = 0;
                        n->unkFB8[0] = 0;
                    }
                    n->unkFB7 = 1;
                    n->visible = 1;
                }
                func_005F4BD0(n, 1);
            }
            n->unkBA0 &= 0xF7FFFFFF;
            return 1;
        }
        func_005F4BD0(n, 1);
        n->unkFCF = 6;
        n->unkFCA = 0;
        n->unkBA0 &= ~0x4000;
        n->unk31[1] = 0xFF;
        return 1;
    }
    return 0;
}

#endif

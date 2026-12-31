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
#include "jobtasks.h"
#include "leech.h"
#include "message.h"
#include "model.h"
#include "thanatos.h"
#include "thing.h"

ItemObj *func_00560900(s32 at);
ItemObj *func_0067B6A0(u16 type, s32 a1, s32 a2);
ItemObj *func_0067B7A0(void *o);
Thing *func_00687F20(s32 back);
Thing *func_006881C0(u8 slot, u8 kind, u8 def, u8 high);
extern Ctrl D_003063E0;
extern CurveKey *D_0023AF80[];
extern DrawObjFull *D_0023BDF4;
extern DrawObjFull *D_0023BE04;
extern EnemyMotions D_0048FDB0[6];
extern Mat44 D_00470BB0[];
extern Slot1468 D_0042A2C0[];
extern Thing D_003FFCA0[50];
extern char D_0070BF08[];
extern char D_0070BF10[];
extern char D_0070BFB0[];
extern char D_0070BFE0[];
extern f32 D_00239CF0;
extern f32 D_003062A4[3];
extern f32 D_00395EA4;
extern f32 D_00395EA8;
extern f32 D_006F6E80[];
extern f32 F2_D_00249E18;
extern f32 F2_D_0024B1E4;
extern f32 F2_D_0024B1E8;
extern f32 F2_D_0024B1EC;
extern f32 F2_D_00729410[];
extern f32 F2_D_0072DB00[];
extern f32 F2_D_0072DB04[];
extern f32 F2_D_0072DB08[];
extern s16 D_00306290[4];
extern s16 D_0030629C[4];
extern s16 D_0030640A;
extern s16 D_00395EAC[];
extern s16 D_00395EAE[];
extern s16 D_006F4F40[][4][8];
extern s16 D_006F5EC0[][4][8];
extern s16 D_006F78E0[][8];
extern s16 D_006F7960[][8];
extern s16 D_00717B20[1000][2];
extern s16 D_0071956A[];
extern s16 F2_D_00249FD0[];
extern s16 F2_D_0024B200;
extern s16 F2_D_00719150[];
extern s16 F2_D_0073C530;
extern s16 F2_D_0073C536;
extern s32 *D_00719ECC[5];
extern s32 D_0023BF58;
extern s32 D_0023BF5C;
extern s32 D_003063E8[];
extern s32 D_006E57F0[];
extern s32 D_006F6E40[];
extern s32 D_006F6E60[];
extern s32 D_007122A0[32];
extern s32 D_00719584[];
extern s32 D_00719588;
extern s32 D_0071958C;
extern s32 D_00719590[];
extern s32 D_00719594;
extern s32 D_00719598;
extern s32 D_0071959C;
extern s32 D_007195A0;
extern s32 D_007195A4;
extern s32 D_00719EC8;
extern s32 D_00719EDC;
extern s32 F2_D_00249F60[];
extern s32 F2_D_00249FA0[];
extern s32 F2_D_00249FA8[];
extern s32 F2_D_00249FB0[];
extern s32 F2_D_00249FB4[];
extern s32 F2_D_00249FB8[];
extern s32 F2_D_0024B1C4;
extern s32 F2_D_0024B1C8;
extern s32 F2_D_0024B1F0;
extern s32 F2_D_0024B1F4;
extern s32 F2_D_00719220[];
extern s32 F2_D_007350C4;
extern s32 F2_D_0073C5D0[];
extern s32 F2_D_0073C600[];
extern s32 F2_D_0073C630[];
extern s8 D_0023BF44;
extern s8 D_0023BF4C;
extern s8 D_0023BF50;
extern s8 D_0023BF54;
extern s8 D_0023BF64;
extern s8 D_003062BD[];
extern s8 D_003062BE[];
extern s8 D_00720030[0x80];
extern s8 D_007200B0[0x80];
extern s8 F2_D_00249640;
extern s8 F2_D_0024B19C;
extern s8 F2_D_0024B1DC;
extern s8 F2_D_003134E4[];
extern s8 F2_D_003134E8[];
extern s8 F2_D_00730690[];
extern u16 D_0048AFB4[][6];
extern u16 D_0048B9B0[2];
extern u16 D_0048B9B2[];
extern u16 F2_D_00490C10;
extern u32 D_0023BE14;
extern u32 D_00710C00[96][3];
extern u8 *D_0023AFB8;
extern u8 *D_006ED840[];
extern u8 *D_00719EB8[5];
extern u8 *D_00719EE0[5];
extern u8 D_0023AFD0[];
extern u8 D_0023BF60;
extern u8 D_0023BF78[2];
extern u8 D_0023BF84[4];
extern u8 D_003060D8[];
extern u8 D_003062B0[];
extern u8 D_00341EB0[];
extern u8 D_0035FE60[];
extern u8 D_00395720[][0x3C];
extern u8 D_00395EA0[0x930];
extern u8 D_00395EB0[];
extern u8 D_00396330[];
extern u8 D_003AD380[];
extern u8 D_003AEF75[];
extern u8 D_003E8230[][0x1170];
extern u8 D_00470930[];
extern u8 D_0048AEA2[];
extern u8 D_0048AEA5[];
extern u8 D_0048C030[];
extern u8 D_0048E620[][0x3EC];
extern u8 D_006E5800[];
extern u8 D_006E5820[];
extern u8 D_006E5840[];
extern u8 D_006E5850[];
extern u8 D_006E5860[];
extern u8 D_006E5880[];
extern u8 D_006EC130[];
extern u8 D_006EC1F0[];
extern u8 D_006ED780[][2];
extern u8 D_006ED800[];
extern u8 D_006F7AE0[];
extern u8 D_00712320[0x80];
extern u8 D_007123A0[];
extern u8 D_007131A0[];
extern u8 D_00718AC4[];
extern u8 D_007194C0[];
extern u8 D_0071A05A[];
extern u8 D_0071A05E[];
extern u8 D_0071A071[];
extern u8 F2_D_00249F68[];
extern u8 F2_D_00249F70[];
extern u8 F2_D_0024AF38;
extern u8 F2_D_0024B1D4;
extern u8 F2_D_0024B1E0;
extern u8 F2_D_0024B1F8;
extern u8 F2_D_0024B1FC;
extern u8 F2_D_003134E5;
extern u8 F2_D_003134E6;
extern u8 F2_D_003134E7;
extern u8 F2_D_003134E9;
extern u8 F2_D_003134EA;
extern u8 F2_D_003134EB;
extern u8 F2_D_00397B20[];
extern u8 F2_D_00476DD0[];
extern u8 F2_D_00491192;
extern u8 F2_D_00726F10[];
extern u8 F2_D_00726F40[];
extern u8 F2_D_00726F60[];
extern u8 F2_D_0072D980[];
extern u8 F2_D_0072DA00[];
extern u8 F2_D_0072DA40[];
extern u8 F2_D_0072DAC0[];
extern u8 F2_D_00730710[];
extern u8 F2_D_00730730[];
extern u8 F2_D_0073C220[];
extern u8 F2_D_0073C248[];
extern u8 F2_D_0073C750[];
extern u8 F2_D_0073C751[];
extern u8 F2_D_00753B38[];
extern u8 F2_D_00753B50[];
extern u8 F2_D_00753B68[];
extern u8 F2_D_007604F4[];
extern u8 F2_D_00760672[];
f32 F2_func_0063BCD0(void *arg0);
void F2_func_0069F480(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 f1);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
f32 func_00634380(DrawObjFull *o, f32 *pos);
f32 func_0067DAF0(u8 area);
s16 func_005C6480(u8 *c, DrawObjFull *p);
s32 *func_00687CA0(void *l, s32 rank);
s32 F2_func_0057E6D0(s32 arg0);
s32 F2_func_00596B10(u8 *arg0, s32 arg1, s32 arg2);
s32 F2_func_005F54D0(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4);
s32 F2_func_00611900(Thing *arg0, DrawObjFull *arg1, s32 arg2, s32 arg3, f32 fparg0);
s32 F2_func_00613D80(u8 *arg0, f32 *arg1, f32 *arg2, u32 arg3);
s32 F2_func_0068AAE0(s32 arg0, s32 a1);
s32 F2_func_0068ABA0(s32 arg0, f32 *arg1, s32 arg2);
s32 F2_func_0068ACB0(f32 *arg0, s32 arg1);
s32 F2_func_0068B650(u8 *arg0);
s32 F2_func_0068BC10(s32 arg0);
s32 F2_func_0068BCE0(u8 *arg0, s32 arg1);
s32 F2_func_0068BD80(u8 *arg0, s32 arg1);
s32 F2_func_00697B70(s32 arg0);
s32 F2_func_0069AE70(u8 *arg0);
s32 F2_func_0069C390(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
s32 F2_func_0069C5C0(u8 *arg0);
s32 F2_func_0069C620(u8 *arg0);
s32 F2_func_0069E4B0(void *arg0);
s32 F2_func_0069E4E0(Npc *arg0);
s32 F2_func_0069E7B0(Npc *arg0);
s32 F2_func_0069E920(Thing *arg0);
s32 F2_func_0069ED00(Npc *arg0);
s32 F2_func_0069EFE0(void *arg0);
s32 F2_func_0069F0D0(s32 arg0);
s32 F2_func_0069F590(Npc *arg0);
s32 F2_func_0069F630(Npc *arg0, s32 arg1);
s32 F2_func_0069F7A0(void *arg0, f32 fparg0);
s32 F2_func_0069F850(void *arg0);
s32 F2_func_0069F940(void *arg0, s32 arg1);
ret_s16 F2_func_006BBCB0(void);
s32 F2_func_006BBD10(void);
s32 F2_func_006BCF00(void);
s32 func_001A96E0(const char *name, void *buf);
s32 func_001AF4D0(void);
s32 func_001AF500(void);
s32 func_001B2340(EnemySet *e);
s32 func_001B7950(Thing *t);
s32 func_001B88D0(DrawObjFull *o, s32 n, s32 id);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_00347340(DrawObjFull *o, s8 table, s32 index);
s32 func_00551600(u8 id);
s32 func_005609F0(ItemObj *o);
s32 func_00579240(s32 frame, Thing *t, s8 mode, s32 sound, f32 speed);
s32 func_00590CC0(void *a);
s32 func_0067D590(u8 item, DrawObjFull *o);
s32 func_0067D6C0(DrawObjFull *o);
s32 func_0067DA50(s8 *item, f32 *p);
s32 func_0067DB70(u8 slot, u8 side);
s32 func_0067DCD0(void *s);
s32 func_0067DDE0(void *s);
s32 func_0067DEE0(void *s);
s32 func_0067E360(u8 slot, void *o);
s32 func_0067E490(s32 *cell, f32 *p);
s32 func_0067E9C0(DrawObjFull *o, u8 item);
s32 func_00680CA0(void *l);
s32 func_00685060(void);
s32 func_00685590(DrawObjFull *p);
s32 func_006859A0(DrawObjFull *p);
s32 func_006862A0(DrawObjFull *p);
s32 func_00686840(DrawObjFull *p);
s32 func_00686910(DrawObjFull *p, DrawObjFull *o);
s32 func_00686BB0(DrawObjFull *p);
s32 func_00687130(DrawObjFull *p);
s32 func_006873E0(u8 *line);
s32 func_00687A80(u8 c);
s32 func_006AC490(void);
s32 sprintf(char *s, const char *f, ...);
s32 F2_func_0068B700(s32 arg0, s32 arg1, s32 arg2);
s32 F2_func_0068BDF0(u8 *arg0, s32 arg1);
s8 F2_func_00692D90(u8 *arg0, s32 arg1, s32 arg2);
s8 func_001B7980(Thing *t);
s8 func_00602B40(void *t, u8 who, f32 *out, const f32 *to, const f32 *from);
s8 func_0067D8B0(s8 x, s8 y);
u8 *func_00680950(void *def, u8 group);
u8 *func_006873A0(u8 *text, s32 n);
u8 F2_func_0068C420(s32 arg0);
u8 F2_func_0069AF10(u8 *arg0);
u8 func_00551690(u8 model);
u8 func_00634640(DrawObjFull *p, s32 a);
u8 func_00688C10(void);
u8 func_006BC9D0(DrawObjFull *obj);
void *func_00595D90(void *arg0, void *arg1, s32 arg2, s32 arg3);
void *func_00595E60(void *arg0, void *arg1, s32 arg2, s32 arg3, s8 arg4);
void *func_00595F30(void *arg0, void *arg1, s32 arg2, s32 arg3);
void *func_0067AD30(s8 a, s8 b, s16 type);
void *func_0067BFA0(s8 n);
void *func_00680D00(void *def, u8 group, u8 kind);
void *func_00685190(s32 who, s32 i, s32 alt);
void *func_006854F0(void);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_005A8F20(u8 *arg0);
void F2_func_005A92B0(u8 *arg0);
void F2_func_005ABAE0(u8 *arg0);
void F2_func_00613330(void);
void F2_func_00688AE0(void);
void F2_func_006899A0(void);
void F2_func_00689F20(u8 *arg0);
void F2_func_0068A170(u8 *arg0, u8 *arg1);
void F2_func_0068AA40(u8 arg0, s32 arg1);
void F2_func_0068AA90(u8 arg0, s32 arg1);
void F2_func_0068B880(s32 arg0, s32 arg1);
void F2_func_0068B8E0(void);
void F2_func_0068BA70(s32 arg0, u8 *arg1);
void F2_func_0068BB30(s32 arg0, u8 *arg1);
void F2_func_0068BF70(u8 *arg0, s32 arg1);
void F2_func_0068C5B0(void);
void F2_func_0068C650(f32 *arg0, f32 *arg1, u8 *arg2);
void F2_func_0068E100(u8 *arg0, u8 *arg1);
void F2_func_0068FCB0(u8 *arg0, s32 arg1);
void F2_func_0068FD80(u8 *arg0);
void F2_func_006965E0(void);
void F2_func_00696610(void);
void F2_func_00697200(u8 *arg0);
void F2_func_006975E0(void);
void F2_func_00697BA0(Thing *arg0, f32 fparg0);
void F2_func_006985B0(Thing *arg0);
void F2_func_00698920(u8 *arg0);
void F2_func_00698940(Thing *arg0);
void F2_func_00698D50(u8 *arg0);
void F2_func_00698D70(Thing *arg0);
void F2_func_00699010(Npc *arg0);
void F2_func_006994A0(u8 *arg0);
void F2_func_006994C0(Npc *arg0);
void F2_func_00699BD0(Npc *arg0);
void F2_func_0069A390(Npc *arg0);
void F2_func_0069AFA0(Thing *arg0);
void F2_func_0069B1C0(Thing *arg0);
void F2_func_0069B530(Npc *arg0);
void F2_func_0069B9C0(Thing *arg0);
void F2_func_0069BB50(Npc *arg0);
void F2_func_0069C590(u8 *arg0);
void F2_func_0069C690(Npc *arg0);
void F2_func_0069C870(Thing *arg0);
void F2_func_0069CA00(u8 *arg0);
void F2_func_0069CA20(Thing *arg0);
void F2_func_0069E9E0(Npc *arg0, s32 arg1);
void F2_func_0069EEE0(void *arg0);
void F2_func_0069F110(Thing *arg0, s32 arg1);
void F2_func_0069F6D0(void *arg0);
void F2_func_0069FA50(Thing *arg0);
void F2_func_0069FB20(void *arg0);
void F2_func_0069FE70(Thing *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001B1DE0(void);
void func_001B3720(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text);
void func_001B37E0(s32 x, s32 y, s32 timer, s32 size, u8 *text, u8 alpha);
void func_001B38B0(u8 *t);
void func_001B6FD0(f32 *pos, s32 id);
void func_001B7060(f32 *pos, s32 id, s32 flag);
void func_001D3AE0(u8 kind, u8 slot, u8 n, u8 sub, s32 shared);
void func_001D5100(void);
void func_001D6E70(u8 *types);
void func_003415E0(Vec3 *from, f32 *tan, Vec3 *to, Vec3 *out, f32 t);
void func_00346B90(DrawObjFull *o);
void func_00347580(void);
void func_00577060(u8 *r);
void func_00578850(Thing *t);
void func_00578DB0(s32 frame, Thing *t, s32 sound, s32 range, f32 speed);
void func_005A79E0(u8 k, Mat44 *m);
void func_005A7A60(u8 k);
void func_005A7D30(u8 *t);
void func_005A7D70(u8 *t);
void func_005E8600(void);
void func_0062CB30(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
void func_0064CF50(DrawObjFull *o, u8 kind);
void func_0064F690(u8 type, s16 id);
void func_0067ACB0(void);
void func_0067AF70(void *s);
void func_0067B070(f32 *out, void *s);
void func_0067B2C0(void);
void func_0067B550(void *d);
void func_0067B890(u8 *arg0, s32 arg1);
void func_0067BA30(u8 *arg0, s32 arg1, s32 arg2);
void func_0067BC50(u8 *arg0, s32 arg1);
void func_0067BDD0(void *o);
void func_0067C000(s8 n);
void func_0067C080(s8 n);
void func_0067C1A0(void);
void func_0067C2D0(void);
void func_0067C6E0(void);
void func_0067CA80(void);
void func_0067CB00(void *s);
void func_0067D7C0(s8 now, s8 prev, s32 a2);
void func_0067E290(u8 slot);
void func_0067E460(u8 item);
void func_0067ECE0(u8 slot);
void func_0067FA80(void);
void func_0067FB70(void *f);
void func_0067FC90(u8 n);
void func_0067FCD0(u8 i);
void func_0067FE20(u8 i);
void func_006801A0(DrawObjFull *o, f32 *pos);
void func_00680260(f32 *pos);
void func_00680330(DrawObjFull *o, f32 *pos);
void func_00680410(Thing *t, f32 *pos);
void func_006804C0(f32 *pos);
void func_00681820(s8 i);
void func_00682FC0(DrawObjFull *o, u8 id);
void func_00683C90(u8 i);
void func_00683CF0(u8 v, u8 i);
void func_006841A0(void *t);
void func_006844F0(void *t);
void func_00684FC0(u8 *data, s32 kind, s32 slot);
void func_00685280(void);
void func_00685380(void);
void func_00685470(void);
void func_00685AA0(void);
void func_00685CF0(void);
void func_00685D80(DrawObjFull *p);
void func_00686090(DrawObjFull *p);
void func_00686290(DrawObjFull *p, s32 n);
void func_00686530(DrawObjFull *p);
void func_00686CF0(void);
void func_00686DF0(s32 a);
void func_00686F10(void);
void func_00686F30(void);
void func_00686F80(DrawObjFull *p, void *e);
void func_006871E0(void);
void func_00687420(void *s, s32 ch);
void func_00687B60(s32 kind, s32 id, s32 x, s32 y, s32 timer, s32 rank);
void func_00687BD0(s32 kind, s32 id);
void func_00687E60(s32 n, s32 on);
void func_00688010(void);
void func_00688390(u8 n, u8 slot, u8 type, u8 def, s32 shared);
void func_00688480(Thing *t);
void func_00688640(void);
void func_006897A0(void);
void func_00689980(Thing *t, EnemySet *e);
void func_00689DF0(void *s);
s32 func_0068A0B0(Npc *n);

void F2_func_00689F20(u8 *arg0) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a2;
    s32 temp_a2_2;

    u8 *temp_s0;

    temp_s0 = (u8 *)D_00395720 + (FIELD(arg0, u8, 0x240) << 6);
    if (FIELD(arg0, s32, 0x23C) & 8) {
        FIELD(arg0, s8, 1) = 0;
    } else {
        FIELD(arg0, s8, 1) = 1;
    }
    if (FIELD(temp_s0, s8, 0x25) > 0) {
        temp_a0 = FIELD(temp_s0, s32, 0x20);
        if (temp_a0 & 2) {
            temp_a1 = FIELD(temp_s0, s32, 0x30);
            if (temp_a1 != 0) {
                func_0067B890(temp_s0, temp_a1);
            }
            F2_func_0068A170(arg0, temp_s0);
        } else if (temp_a0 & 0x80) {
            switch (FIELD(temp_s0, u8, 0x1B)) {
            case 1:
                FIELD(temp_s0, s8, 0x17) += 1;
                break;
            case 2:
                FIELD(temp_s0, s8, 0x16) = FIELD(temp_s0, s8, 0x16) + 1;
                break;
            case 4:
                FIELD(temp_s0, s8, 0x17) -= 1;
                break;
            case 8:
                FIELD(temp_s0, s8, 0x16) = FIELD(temp_s0, s8, 0x16) - 1;
                break;
            }
            if (func_001AF500() == 1) {
                temp_a2 = D_0048BF60.unk1D * 0x1100;
                if ((FIELD(temp_s0, u8, 0x27) & (1 << FIELD(((u8 *)&D_00476DD0->kind + temp_a2), u8, 0))) && (FIELD(temp_s0, u8, 3) == FIELD(((u8 *)&D_00476DD0->unkCB0 + temp_a2), u8, 0)) && (FIELD(((u8 *)&D_00476DD0->unkBA0 + temp_a2), s32, 0) & 0x20000000)) {
                    func_0064CF50(&D_00476DD0[D_0048BF60.unk1D], 9);
                }
            }
            temp_a1_2 = FIELD(temp_s0, s32, 0x34);
            if (temp_a1_2 != 0) {
                temp_a2_2 = FIELD(temp_s0, s32, 0x38);
                if (temp_a2_2 != 0) {
                    func_0067BA30(temp_s0, temp_a1_2, temp_a2_2);
                }
            }
            temp_a1_3 = FIELD(temp_s0, s32, 0x3C);
            if (temp_a1_3 != 0) {
                func_0067BC50(temp_s0, temp_a1_3);
            }
            FIELD(arg0, u8, 5) = (u8)FIELD(temp_s0, u8, 0x1B);
            FIELD(arg0, s8, 8) = 0;
            FIELD(temp_s0, s32, 0x20) = (s32)(FIELD(temp_s0, s32, 0x20) & ~0x80);
            FIELD(temp_s0, s32, 0x20) = (s32)(FIELD(temp_s0, s32, 0x20) | 2);
            D_0023BF44 = 1;
        }
        FIELD(temp_s0, f32, 8) = (f32)FIELD(arg0, f32, 0x200);
        FIELD(temp_s0, f32, 0xC) = (f32)FIELD(arg0, f32, 0x204);
        FIELD(temp_s0, f32, 0x10) = (f32)FIELD(arg0, f32, 0x208);
    }
    if (FIELD(arg0, s32, 0x23C) & 8) {
        FIELD(arg0, f32, 0x1F0) = (f32)FIELD(arg0, f32, 0x200);
        FIELD(arg0, f32, 0x1F4) = (f32)FIELD(arg0, f32, 0x204);
        FIELD(arg0, f32, 0x1F8) = (f32)FIELD(arg0, f32, 0x208);
    }
}


void F2_func_0068A170(u8 *arg0, u8 *arg1) {
    f32 temp_f1;
    f32 var_f20;
    s16 temp_v1;
    s32 var_v1;
    u32 var_a6;

    u8 temp_a0;

    var_a6 = 0;
    var_f20 = 0.0f;
    while (var_a6 < (u32)D_0023BE14) {
        if (FIELD(arg1, u8, 0x27) & (1 << var_a6)) {
            if (var_f20 != 0.0f) {
                var_f20 = 2.5f;
            } else {
                var_f20 = 1.25f * F2_D_00729410[D_00476DD0[var_a6].unkB98];
            }
        }
        var_a6 += 1;
    }
    if (var_f20 == 0.0f) {
        var_f20 = 1.0f;
    }
    temp_a0 = FIELD(arg0, u8, 8);
    switch (temp_a0) {
    case 0:
        FIELD(arg0, u8, 8) = (u8)(temp_a0 + 1);
        temp_f1 = 50.0f / var_f20;
        if (!(temp_f1 >= 2.1474836e9f)) {
            var_v1 = (s32)temp_f1;
        } else {
            var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
        }
        FIELD(arg0, s16, 0xC) = (s16)var_v1;
        FIELD(arg0, f32, 0x218) = 0.0f;
        func_001B7060((f32 *)((u8 *)(u8 *)arg1 + 8), 0x1B, F2_func_0068C420((s32)FIELD(arg1, u8, 3)) & 0xFF);
    case 1:
        switch (FIELD(arg0, u8, 5)) {
        case 1:
            FIELD(arg0, f32, 0x208) += var_f20;
            break;
        case 2:
            FIELD(arg0, f32, 0x200) = FIELD(arg0, f32, 0x200) + var_f20;
            break;
        case 4:
            FIELD(arg0, f32, 0x208) -= var_f20;
            break;
        case 8:
            FIELD(arg0, f32, 0x200) = FIELD(arg0, f32, 0x200) - var_f20;
            break;
        }
        FIELD(arg0, f32, 0x218) += var_f20;
        temp_v1 = FIELD(arg0, s16, 0xC) - 1;
        FIELD(arg0, s16, 0xC) = temp_v1;
        if (temp_v1 <= 0) {
            FIELD(arg0, u8, 8) = (u8)(FIELD(arg0, u8, 8) + 1);
        }
        if (!(FIELD(arg0, f32, 0x218) <= (50.0f + var_f20))) {
            FIELD(arg0, u8, 8) = 0xFF;
            break;
        }
        break;
    default:
        func_0067E460(FIELD(arg1, u8, 3));
        break;
    }
}


void F2_func_0068AA40(u8 arg0, s32 arg1) {
    u8 *temp_a2;

    temp_a2 = (u8 *)D_00395720 + ((arg0 & 0xFF & 0x1F) << 6);
    if (FIELD(temp_a2, s8, 0) != 0) {
        FIELD(temp_a2, u8, 0x19) = (u8)(FIELD(temp_a2, u8, 0x19) | ((1 << (arg1 & 0xFF & 3)) & 0xFF));
    }
}


void F2_func_0068AA90(u8 arg0, s32 arg1) {
    u8 *temp_a2;

    temp_a2 = (u8 *)D_00395720 + ((arg0 & 0xFF & 0x1F) << 6);
    if (FIELD(temp_a2, s8, 0) != 0) {
        FIELD(temp_a2, u8, 0x19) = (u8)(FIELD(temp_a2, u8, 0x19) & (~(1 << (arg1 & 0xFF & 3)) & 0xFF));
    }
}


s32 F2_func_0068AAE0(s32 arg0, s32 a1) {
    u8 *temp_s0;

    temp_s0 = (u8 *)D_00395720 + ((arg0 & 0xFF & 0x1F) << 6);
    if (FIELD(temp_s0, s8, 0) == 0) {
        return 0;
    }
    if (FIELD(temp_s0, s32, 0x20) & 2) {
        return 0;
    }
    if (FIELD(temp_s0, s8, 0x24) < (s8)F2_func_0068BDF0(temp_s0, a1)) {
        return 0;
    }
    if (FIELD(temp_s0, s32, 0x20) & 0x40) {
        return 0;
    }
    if (FIELD(temp_s0, u8, 0x1C) != 0) {
        return 0;
    }
    return FIELD(temp_s0, u8, 0x28) == 0;
}


s32 F2_func_0068B650(u8 *arg0) {
    s32 temp_a3;
    s32 temp_v1;

    s8 var_a4;

    var_a4 = FIELD(arg0, s8, 0x16);
    temp_a3 = var_a4 + (FIELD(arg0, s8, 0x1D) - 1);
    temp_v1 = FIELD(arg0, s8, 0x17) - 1;
    if (temp_v1 < 0) {
        return 0;
    }
loop_10:
    if (temp_a3 < var_a4) {
        return 1;
    }
    if (var_a4 >= 0) {
        if (var_a4 >= *D_00395EAC) {
            return 0;
        }
        if ((1 << (temp_v1 & 0x1F)) & FIELD(((u8 *)(&(*D_00710C00)[temp_v1 >> 5]) + (var_a4 * 0xC)), s32, 0)) {
            return 0;
        }
        var_a4 += 1;
        goto loop_10;
    }
    return 0;
}


s32 F2_func_0068B700(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 var_a3;
    s64 var_s0;
    s64 var_v1_2;
    u32 var_a4;
    u8 temp_a5;
    u8 temp_v1;

    u8 *temp_v0;

    var_s0 = 0;
    if (func_001AF510() == 0) {
        return 0;
    }
    temp_v0 = (u8 *)D_00395720 + ((arg0 & 0xFF & 0x1F) << 6);
    if (FIELD(temp_v0, s8, 0) == 0) {
        return 0;
    }
    if (FIELD(temp_v0, s32, 0x20) & 0x30) {
        return 0;
    }
    if (FIELD(temp_v0, u8, 0x19) != 0) {
        return 0;
    }
    temp_a0 = (arg1 & 0xFFFF) + 0x2000;
    temp_a5 = (1 << (((temp_a0 < 0) ? (s32)(temp_a0 + 0x3FFF) >> 0xE : temp_a0 >> 0xE) & 3)) & FIELD(temp_v0, u8, 0x18) & 0xFF;
    if (temp_a5 != 0) {
        temp_v1 = FIELD(temp_v0, u8, 0x1C);
        if ((temp_v1 == 0) || (temp_v1 == temp_a5)) {
            var_a3 = 0;
            var_a4 = 0;
            while (var_a4 < (u32)D_0023BE14) {
                if ((FIELD(temp_v0, u8, 0x28) | (1 << (arg2 & 0xFF))) & (1 << var_a4)) {
                    var_a3 += 1;
                }
                var_a4 += 1;
            }
            var_v1_2 = (s64)0 << 0x38;
            if (FIELD(temp_v0, s8, 0x26) >= var_a3) {
                var_s0 = 1;
                goto block_20;
            }
        } else {
block_20:
            var_v1_2 = (s64)var_s0 << 0x38;
        }
        if ((var_v1_2 >> 0x38) == 1) {
            FIELD(temp_v0, u8, 0x1C) = temp_a5;
            FIELD(temp_v0, u8, 0x28) = (u8)(FIELD(temp_v0, u8, 0x28) | ((1 << (arg2 & 0xFF)) & 0xFF));
        }
    }
    return var_s0;
}


void F2_func_0068B880(s32 arg0, s32 arg1) {
    u8 *temp_a2;

    temp_a2 = (u8 *)D_00395720 + ((arg0 & 0xFF & 0x1F) << 6);
    if (FIELD(temp_a2, s8, 0) != 0) {
        FIELD(temp_a2, u8, 0x28) = (u8)(FIELD(temp_a2, u8, 0x28) & (~(1 << (arg1 & 0xFF)) & 0xFF));
        if (FIELD(temp_a2, u8, 0x28) == 0) {
            FIELD(temp_a2, s8, 0x1C) = 0;
        }
    }
}


void F2_func_0068BA70(s32 arg0, u8 *arg1) {
    s32 temp_a0;
    u8 temp_a0_2;
    u8 temp_a2;

    u8 *temp_a3;

    if ((arg1 != NULL) && (temp_a3 = (u8 *)D_00395720 + ((arg0 & 0xFF & 0x1F) << 6), (temp_a3 != NULL))) {
        if (FIELD(temp_a3, s8, 0) == 0) {
            return;
        }
        temp_a0 = FIELD(arg1, u16, 0x92) + 0x2000;
        temp_a2 = (1 << (((temp_a0 < 0) ? (s32)(temp_a0 + 0x3FFF) >> 0xE : temp_a0 >> 0xE) & 3)) & FIELD(temp_a3, u8, 0x18) & 0xFF;
        if ((FIELD(temp_a3, u8, 0x27) == 0) || (temp_a0_2 = FIELD(temp_a3, u8, 0x1B), (temp_a0_2 == 0)) || (temp_a0_2 == (temp_a2 & 0xFF))) {
            FIELD(temp_a3, u8, 0x1B) = temp_a2;
            FIELD(temp_a3, u8, 0x27) = (u8)(FIELD(temp_a3, u8, 0x27) | ((1 << FIELD(arg1, u8, 3)) & 0xFF));
        }
    }
}


void F2_func_0068BB30(s32 arg0, u8 *arg1) {
    u8 *temp_a0;

    temp_a0 = (u8 *)D_00395720 + ((arg0 & 0xFF & 0x1F) << 6);
    if (temp_a0 != NULL) {
        if (FIELD(temp_a0, s8, 0) == 0) {
            return;
        }
        FIELD(temp_a0, u8, 0x27) = (u8)(FIELD(temp_a0, u8, 0x27) & (~(1 << FIELD(arg1, u8, 3)) & 0xFF));
        if ((FIELD(temp_a0, s32, 0x20) & 2) || (FIELD(temp_a0, u8, 0x27) == 0)) {
            FIELD(temp_a0, s32, 0x20) = (s32)(FIELD(temp_a0, s32, 0x20) & ~2);
            func_0067AF70(temp_a0);
        }
    }
}


s32 F2_func_0068BC10(s32 arg0) {
    s32 var_a4;
    s32 var_a5;
    s32 var_v0;
    u32 var_a6;

    u8 *temp_a3;

    var_a5 = 0;
    temp_a3 = (u8 *)D_00395720 + ((arg0 & 0xFF & 0x1F) << 6);
    var_a4 = 0;
    if (FIELD(temp_a3, s8, 0) == 0) {
        
                return 0;
    }
    var_a6 = 0;
    while (var_a6 < (u32)D_0023BE14) {
        if (FIELD(temp_a3, u8, 0x27) & (1 << var_a6)) {
            var_a5 += 1;
            if (D_00476DD0[var_a6].unkB98 == 1) {
                var_v0 = 2;
            } else {
                var_v0 = 1;
            }
            var_a4 += var_v0;
        }
        var_a6 += 1;
    }
    if ((var_a4 >= FIELD(temp_a3, s8, 0x25)) && (FIELD(temp_a3, s8, 0x26) >= var_a5)) {
        return 1;
    }
    return 0;
}


s32 F2_func_0068BCE0(u8 *arg0, s32 arg1) {
    s32 var_a4;
    s32 var_a5;

    s32 var_v0;

    var_a4 = 0;
    if ((arg0 == NULL) || (FIELD(arg0, s8, 0) == 0)) {
        return 0;
    }
    var_a5 = 0;
    while (var_a5 < (s32)D_0023BE14) {
        if ((FIELD(arg0, u8, 0x27) | (1 << (s8)arg1)) & (1 << var_a5)) {
            if (D_00476DD0[var_a5].unkB98 == 1) {
                var_v0 = 2;
            } else {
                var_v0 = 1;
            }
            var_a4 += var_v0;
        }
        var_a5 += 1;
    }
    return var_a4 >= FIELD(arg0, s8, 0x25);
}


s32 F2_func_0068BD80(u8 *arg0, s32 arg1) {
    s32 var_a3;

    s32 var_a4;

    var_a3 = 0;
    if ((arg0 == NULL) || (FIELD(arg0, s8, 0) == 0)) {
        return 0;
    }
    var_a4 = 0;
    while (var_a4 < (s32)D_0023BE14) {
        if ((FIELD(arg0, u8, 0x27) | (1 << (s8)arg1)) & (1 << var_a4)) {
            var_a3 += 1;
        }
        var_a4 += 1;
    }
    return FIELD(arg0, s8, 0x26) >= var_a3;
}


s32 F2_func_0068BDF0(u8 *arg0, s32 arg1) {
    s32 var_a3;

    s64 var_a2;

    var_a2 = 0;
    if ((arg0 == NULL) || (FIELD(arg0, s8, 0) == 0)) {
        return 0;
    }
    var_a3 = 0;
    while (var_a3 < (s32)D_0023BE14) {
        if ((FIELD(arg0, u8, 0x19) | (1 << (arg1 & 0xFF))) & (1 << var_a3)) {
            var_a2 += 1;
        }
        var_a3 += 1;
    }
    return (s8)(var_a2);
}


void F2_func_0068BF70(u8 *arg0, s32 arg1) {
    Vec3 v;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f5;
    s32 temp_a0;
    s32 var_v1;
    s32 var_v1_2;

    u8 *temp_a1;

    temp_a1 = (u8 *)D_00395720 + ((arg1 & 0xFF & 0x1F) << 6);
    if (temp_a1 != NULL) {
        if (FIELD(temp_a1, s8, 0) == 0) {
            return;
        }
        func_0067B070(&v.x, temp_a1);
        temp_a0 = FIELD(arg0, u16, 0x92) + 0x2000;
        var_v1 = temp_a0 >> 0xE;
        temp_f5 = 0.5f * (50.0f * (f32)FIELD(temp_a1, s8, 0x1D));
        temp_f4 = 0.5f * (50.0f * (f32)FIELD(temp_a1, s8, 0x1F));
        if (temp_a0 < 0) {
            var_v1 = (s32)(temp_a0 + 0x3FFF) >> 0xE;
        }
        switch (((1 << (var_v1 & 3)) & 0xFF)) {
        case 2:
            FIELD(arg0, f32, 0xABC) = (f32)(v.x - (50.0f + temp_f5));
            temp_f3 = 20.0f + (v.z - temp_f4);
            temp_f1 = (v.z + temp_f4) - 20.0f;
            if (FIELD(arg0, f32, 0x40) < temp_f3) {
                FIELD(arg0, f32, 0xAC4) = temp_f3;
            }
            var_v1_2 = 0x4000;
            if (!(FIELD(arg0, f32, 0x40) <= temp_f1)) {
                FIELD(arg0, f32, 0xAC4) = temp_f1;
                var_v1_2 = 0x4000;
            }
            FIELD(arg0, s32, 0xAC8) = var_v1_2;
            break;
        case 8:
            FIELD(arg0, f32, 0xABC) = (f32)(v.x + (50.0f + temp_f5));
            temp_f3_2 = 20.0f + (v.z - temp_f4);
            temp_f1_2 = (v.z + temp_f4) - 20.0f;
            if (FIELD(arg0, f32, 0x40) < temp_f3_2) {
                FIELD(arg0, f32, 0xAC4) = temp_f3_2;
            }
            var_v1_2 = 0xC000;
            if (!(FIELD(arg0, f32, 0x40) <= temp_f1_2)) {
                FIELD(arg0, f32, 0xAC4) = temp_f1_2;
                var_v1_2 = 0xC000;
            }
            FIELD(arg0, s32, 0xAC8) = var_v1_2;
            break;
        case 1:
            FIELD(arg0, f32, 0xAC4) = (f32)(v.z - (50.0f + temp_f4));
            temp_f3_3 = 20.0f + (v.x - temp_f5);
            temp_f1_3 = (v.x + temp_f5) - 20.0f;
            if (FIELD(arg0, f32, 0x38) < temp_f3_3) {
                FIELD(arg0, f32, 0xABC) = temp_f3_3;
            }
            if (!(FIELD(arg0, f32, 0x38) <= temp_f1_3)) {
                FIELD(arg0, f32, 0xABC) = temp_f1_3;
            }
            FIELD(arg0, s32, 0xAC8) = 0;
            return;
        case 4:
            FIELD(arg0, f32, 0xAC4) = (f32)(v.z + (50.0f + temp_f4));
            temp_f3_4 = 20.0f + (v.x - temp_f5);
            temp_f1_4 = (v.x + temp_f5) - 20.0f;
            if (FIELD(arg0, f32, 0x38) < temp_f3_4) {
                FIELD(arg0, f32, 0xABC) = temp_f3_4;
            }
            var_v1_2 = 0x8000;
            if (!(FIELD(arg0, f32, 0x38) <= temp_f1_4)) {
                FIELD(arg0, f32, 0xABC) = temp_f1_4;
                var_v1_2 = 0x8000;
            }
            FIELD(arg0, s32, 0xAC8) = var_v1_2;
            break;
        }
    }
}


u8 F2_func_0068C420(s32 arg0) {
    u8 *temp_v1;

    temp_v1 = (u8 *)D_00395720 + ((arg0 & 0xFF) << 6);
    if (FIELD(temp_v1, s8, 0) == 0) {
        return 0;
    }
    return FIELD(temp_v1, u8, 5);
}


void F2_func_0068C650(f32 *arg0, f32 *arg1, u8 *arg2) {
    u8 frame[0x50];
    Vec3 v;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f5;
    f32 temp_f7;
    f32 temp_f8;
    f32 var_f0;
    s8 temp_a0;
    s8 temp_a2;

    u8 *temp_v1;

    if (func_001916E0(arg0, arg1) == 0.0f) {
        var_f0 = FIELD(arg0, f32, 8);
        FIELD(arg2, f32, 0) = (f32)FIELD(arg0, f32, 0);
        FIELD(arg2, f32, 4) = (f32)FIELD(arg0, f32, 4);
    } else if ((s8)func_0067DA50((s8 *)(frame + 0x4F), arg1) == 0) {
        var_f0 = FIELD(arg0, f32, 8);
        FIELD(arg2, f32, 0) = (f32)FIELD(arg0, f32, 0);
        FIELD(arg2, f32, 4) = (f32)FIELD(arg0, f32, 4);
    } else {
        FIELD(&v.x, f32, 0) = FIELD(arg0, f32, 0);
        FIELD(&v.x, f32, 4) = (f32)FIELD(arg0, f32, 4);
        FIELD(&v.x, f32, 8) = (f32)FIELD(arg0, f32, 8);
        temp_v1 = (u8 *)D_00395720 + ((u8)FIELD(frame, s8, 0x4F) << 6);
        temp_a2 = FIELD(temp_v1, s8, 0x16);
        temp_a0 = FIELD(temp_v1, s8, 0x17);
        temp_f8 = (FIELD(D_00395EA0, f32, 0) + (50.0f * (f32)(temp_a2 + FIELD(temp_v1, s8, 0x1D)))) - 20.0f;
        temp_f7 = 20.0f + (FIELD(D_00395EA0, f32, 0) + (50.0f * (f32)temp_a2));
        temp_f5 = (D_00395EA8 + (50.0f * (f32)(temp_a0 + FIELD(temp_v1, s8, 0x1F)))) - 20.0f;
        temp_f1 = 20.0f + (D_00395EA8 + (50.0f * (f32)temp_a0));
        if (v.x < temp_f7) {
            v.x = temp_f7;
        } else if (!(v.x <= temp_f8)) {
            v.x = temp_f8;
        }
        temp_f0 = v.z;
        if (temp_f0 < temp_f1) {
            v.z = temp_f1;
        } else if (!(temp_f0 <= temp_f5)) {
            v.z = temp_f5;
        }
        var_f0 = FIELD(&v.x, f32, 8);
        FIELD(arg2, f32, 0) = (f32)FIELD(&v.x, f32, 0);
        FIELD(arg2, f32, 4) = (f32)FIELD(&v.x, f32, 4);
    }
    FIELD(arg2, f32, 8) = var_f0;
}


void F2_func_0068E100(u8 *arg0, u8 *arg1) {
    u8 frame[0x70];
    u128 *var_a1;
    s32 var_v1;
    u8 *var_a0;

    u8 *temp_v0;

    var_v1 = 3;
    var_a0 = F2_D_0072DAC0;
    var_a1 = (u128 *)(frame + 0x30);
    do {
        var_v1 -= 1;
        *var_a1 = FIELD(var_a0, u128, 0);
        var_a0 += 0x10;
        var_a1 = (u128 *)((u8 *)var_a1 + 0x10);
    } while (var_v1 > 0);
    FIELD(var_a1, f32, 0) = (f32)FIELD(var_a0, f32, 0);
    if (func_001B6980(0xAE) == 0) {
        if (arg0 != NULL) {
            if (FIELD(arg0, u8, 8) == 2) {
                if (FIELD(arg0, u8, 9) != 0x12) {
                    return;
                }
                goto block_7;
            }
        } else {
block_7:
            FIELD((frame + 0x50), f32, 0) = (f32)FIELD(arg1, f32, 0);
            FIELD((frame + 0x50), f32, 4) = (f32)FIELD(arg1, f32, 4);
            FIELD((frame + 0x50), f32, 8) = (f32)FIELD(arg1, f32, 8);
            temp_v0 = func_00543800(NULL, F2_func_005A92B0);
            if (temp_v0 != NULL) {
                FIELD(temp_v0, u8 *, 0x28) = func_00680D00((frame + 0x30), FIELD(arg0, u8, 0x175), 0);
                FIELD(temp_v0, u8 *, 0x24) = arg0;
            }
        }
    }
}


void F2_func_0068FCB0(u8 *arg0, s32 arg1) {
    if ((D_0048BF60.unk28 == 0) && (arg0 != NULL) && (FIELD(arg0, s16, 0x540) > 0)) {
        if (*D_003AEF75 != 0) {
            return;
        }
        if ((F2_D_003134E4[FIELD(arg0, u8, 3)] < 0) && (func_00543800(arg0, F2_func_005ABAE0) != NULL)) {
            F2_D_003134E4[FIELD(arg0, u8, 3)] = 0xF;
            F2_D_003134E8[FIELD(arg0, u8, 3)] = arg1 & 3;
        }
    }
}


void F2_func_0068FD80(u8 *arg0) {
    u8 frame[0xA0];
    f32 temp_f20;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f7;
    s32 temp_a1;
    s8 temp_s0;
    s8 temp_v1;

    u8 temp_a0;

    if ((D_0048BF60.unk28 == 0) && (arg0 != NULL) && (FIELD(arg0, s16, 0x540) > 0)) {
        if (*D_003AEF75 != 0) {
            return;
        }
        temp_a0 = FIELD(arg0, u8, 3);
        temp_v1 = F2_D_003134E4[temp_a0];
        if ((temp_v1 >= 0) && (temp_v1 < 0xF)) {
            temp_s0 = F2_D_003134E8[temp_a0];
            temp_f20 = (f32)temp_v1;
            memcpy((frame + 0x30), D_003060D8, 0x68);
            if (temp_f20 <= 7.0f) {
                var_f7 = temp_f20 / 7.0f;
            } else {
                var_f7 = (14.0f - temp_f20) / 7.0f;
            }
            temp_a1 = (s8)(s64)temp_s0 * 0xC;
            temp_f6 = var_f7 * FIELD(((u8 *)F2_D_0072DB00 + temp_a1), f32, 0);
            FIELD(frame, f32, 0x34) += temp_f6;
            temp_f5 = var_f7 * FIELD(((u8 *)F2_D_0072DB04 + temp_a1), f32, 0);
            FIELD(frame, f32, 0x38) += temp_f5;
            temp_f4 = var_f7 * FIELD(((u8 *)F2_D_0072DB08 + temp_a1), f32, 0);
            FIELD(frame, f32, 0x58) += temp_f5;
            FIELD(frame, f32, 0x54) += temp_f6;
            FIELD(frame, f32, 0x3C) += temp_f4;
            FIELD(frame, f32, 0x5C) += temp_f4;
            func_001AE9C0(0x5A, (u32) (frame + 0x30));
        }
    }
}


s8 F2_func_00692D90(u8 *arg0, s32 arg1, s32 arg2) {
    s8 var_v0;

    u16 temp_v0;

    temp_v0 = FIELD(arg0, u16, 0xBC8);
    if ((temp_v0 != 0) && (((temp_v0 & 0xFFFF) - 1) != 0x5A)) {
        return ((s32)(func_001ADEF0(1) & 0xFFFF) % 6) + 0xB8;
    }
    if ((arg2 != 0) && (((arg2 & 0xFFFF) - 1) != 0x5A)) {
        return ((s32)(func_001ADEF0(1) & 0xFFFF) % 3) + 0x29;
    }
    var_v0 = F2_D_00730690[(FIELD(arg0, u8, 0xBB0) * 0x10) + (((arg1 & 0xFF) * 2) + (func_001ADEF0(1) & 0xFFFF & 1))];
    if (var_v0 == 0) {
        var_v0 = -1;
    }
    return var_v0;
}


void F2_func_006965E0(void) {
    F2_func_00696610();
    F2_func_00613330();
}


void F2_func_00696610(void) {
    u8 frame[0x1B0];
    EnemySet *var_s4;
    EnemySet *var_s4_2;
    s16 *var_a5;
    s16 *var_v0;
    Thing *temp_v0_2;
    Thing *temp_v0_3;
    s32 var_a1;
    s32 var_a2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s5;
    s64 temp_a0_4;
    s64 temp_a1;
    s64 temp_v1_16;
    s64 temp_v1_18;
    s64 temp_v1_7;
    s64 temp_v1_9;
    s64 var_a0;
    s64 var_a1_2;
    s64 var_a1_3;
    s64 var_a1_4;
    s64 var_a4;
    s64 var_a5_2;
    s64 var_a5_3;
    s64 var_s1;
    s64 var_s2;
    s64 var_s3;
    s64 var_s6;
    s64 var_s6_2;
    s64 var_t4;
    s64 var_v0_3;
    u8 *temp_v1_10;
    u8 *temp_v1_19;
    u8 temp_a0_2;
    u8 temp_a0_5;
    u8 temp_a6;
    u8 temp_a6_2;
    u8 temp_fp;
    u8 temp_v0;
    u8 temp_v1_13;
    u8 temp_v1_15;
    u8 temp_v1_17;
    u8 temp_v1_4;
    u8 temp_v1_6;
    u8 temp_v1_8;
    u8 var_v0_2;
    u8 var_v0_4;

    u8 *temp_a5;

    var_s2 = 0;
    if (D_0048BF60.unk28 == 0) {
        F2_D_0024B1D4 = 0;
        temp_fp = (u8)D_00720030[D_00306590.unk1C];
        var_s4 = &D_0071A030[(u8)D_007200B0[D_00306590.unk1C]];
        memset((frame + 0xA0), 0, 0x100);
        var_s0 = 0;
        memset((frame + 0x1A0), 0, 8);
        var_s1 = 0;
        var_s3 = 0;
loop_57:
        if ((s8)var_s3 >= (s32)temp_fp) {
            var_s5 = 0;
            var_s4_2 = D_0071A030;
loop_118:
            if (var_s5 >= (s32)D_0048BF60.unkBE) {
                var_s0_2 = 0;
                memset((frame + 0x1A8), 0, 8);
                var_a2 = 0;
                var_v0 = (s16 *)(frame + 0x0);
                do {
                    temp_v0 = FIELD(var_v0, u8, 0xA0);
                    if (temp_v0 != 0x59) {
                        if ((temp_v0 != 3) && (temp_v0 != 2)) {
                            if (temp_v0 != 0) {
                                var_s0_2 |= 1;
                            }
                        } else {
                            var_s0_2 |= 4;
                        }
                    } else {
                        var_s0_2 |= 2;
                    }
                    var_a2 += 1;
                    var_v0 = (s16 *)(var_a2 + (s32)frame);
                } while (var_a2 < 0x100);
                var_a1 = 0;
                var_a4 = 0;
                var_a5 = (s16 *)(frame + 0x0);
                do {
                    temp_a6 = FIELD(var_a5, u8, 0xA0);
                    if (temp_a6 != 0) {
                        if (var_a1 == 1) {
                            if (var_s0_2 & 2) {
                                FIELD(((s8)var_a4 + (s32)frame), s8, 0x1A8) = 2;
                            } else if (var_s0_2 & 1) {
                                FIELD(((s8)var_a4 + (s32)frame), s8, 0x1A8) = 3;
                            } else {
                                FIELD(((s8)var_a4 + (s32)frame), s8, 0x1A8) = 4;
                            }
                            goto block_143;
                        }
                        if (var_a1 == 2) {
                            var_t4 = 0;
                            var_a5_2 = (s64)0 << 0x38;
                            do {
                                temp_a6_2 = FIELD(((var_a5_2 >> 0x38) + (s32)frame), u8, 0x1A0);
                                var_a5_3 = var_t4 + 1;
                                if (temp_a6_2 != 0) {
                                    temp_a5 = (u8 *)((s8)var_a4 + (s32)frame);
                                    var_a4 = (s8)((var_a4 + 1));
                                    FIELD(temp_a5, u8, 0x1A8) = temp_a6_2;
                                    var_a5_3 = var_t4 + 1;
                                }
                                var_t4 = (s8)(var_a5_3);
                                var_a5_2 = (s64)var_t4 << 0x38;
                            } while (var_t4 < 8);
                        } else {
                            FIELD(((s8)var_a4 + (s32)frame), u8, 0x1A8) = temp_a6;
block_143:
                            var_a4 = (s8)((var_a4 + 1));
                        }
                    }
                    var_a1 += 1;
                    var_a5 = (s16 *)(var_a1 + (s32)frame);
                } while (var_a1 < 0x100);
                func_001D6E70((frame + 0x1A8));
            } else {
                if (func_001B6980(0x46) == 0) {
                    if (var_s4_2->type == 0xA) {
                        if (var_s4_2->unk2F[0] != 0xFF) {
                            goto block_63;
                        }
                        var_s5 += 1;
                        var_s4_2 = (EnemySet *)((u8 *)var_s4_2 + 0x60);
                        goto loop_118;
                    }
block_63:
                    if (var_s4_2->type == 0x29) {
                        if (var_s4_2->unk2F[0] != 0xFF) {
                            goto block_66;
                        }
                        var_s5 += 1;
                        var_s4_2 = (EnemySet *)((u8 *)var_s4_2 + 0x60);
                        goto loop_118;
                    }
block_66:
                    if (var_s4_2->type == 0x1D) {
                        if (var_s4_2->unk2F[0] != 0xFF) {
                            if ((var_s4_2->type != 0x13) || (var_s4_2->unk2F[0] != 0xFF)) {
                                goto block_71;
                            }
                            var_s5 += 1;
                            var_s4_2 = (EnemySet *)((u8 *)var_s4_2 + 0x60);
                            goto loop_118;
                        }
                        var_s5 += 1;
                        var_s4_2 = (EnemySet *)((u8 *)var_s4_2 + 0x60);
                        goto loop_118;
                    }
                    if ((var_s4_2->type != 0x13) || (var_s4_2->unk2F[0] != 0xFF)) {
                        goto block_71;
                    }
                    var_s5 += 1;
                    var_s4_2 = (EnemySet *)((u8 *)var_s4_2 + 0x60);
                    goto loop_118;
                }
block_71:
                if (var_s4_2->always != 0) {
                    if (var_s4_2->type != F2_D_00490C10) {
                        if ((var_s4_2->type == *D_0048B9B0) || (var_s4_2->type == *D_0048B9B2)) {
                            goto block_76;
                        }
                        var_s5 += 1;
                        var_s4_2 = (EnemySet *)((u8 *)var_s4_2 + 0x60);
                        goto loop_118;
                    }
block_76:
                    var_s4_2->obj = 0xFF;
                    if ((D_0048AC10.flags[var_s4_2->flag >> 5] & (1 << (var_s4_2->flag & 0x1F))) && (func_001B2340(var_s4_2) != 0)) {
                        temp_v0_2 = func_00687F20(1);
                        if (temp_v0_2 != NULL) {
                            temp_v0_2->active = 1;
                            temp_v0_2->type = 2;
                            temp_v0_2->kind = var_s4_2->type;
                            var_s4_2->obj = temp_v0_2->index;
                            temp_v0_2->update = (u8 *) F2_D_00719220[F2_D_00719150[var_s4_2->type]];
                            temp_v0_2->draw = D_00341EB0;
                            temp_v0_2->slot = (u8)var_s2;
                            temp_v0_2->model = &D_0042A2C0[(s8)(var_s2)];
                            temp_v0_2->color[0] = 0xFF;
                            var_s2 = (s8)((var_s2 + 1));
                            temp_v0_2->color[1] = 0xFF;
                            temp_v0_2->color[2] = 0xFF;
                            temp_v0_2->color[3] = 0xFF;
                            temp_v0_2->unkCA0 = -1;
                            temp_v0_2->unkCA1 = 0xFF;
                            func_00689980(temp_v0_2, var_s4_2);
                            F2_func_00697200((u8 *)temp_v0_2);
                            temp_v0_2->scenario = D_00306590.unk1C;
                            if ((temp_v0_2->kind == 1) || (temp_v0_2->kind == 0x11) || (temp_v0_2->kind == 0x25)) {
                                if (func_001B7950(temp_v0_2) == 0) {
                                    temp_v1_4 = (var_s0 & 0xFF) + 2;
                                    var_s0 = (var_s0 + 1) & 0xFF;
                                    temp_v0_2->unk554 = temp_v1_4;
                                } else {
                                    temp_v0_2->unk554 = (var_s0 & 0xFF) + 0x21;
                                }
                                temp_v0_2->variant = func_001B7980(temp_v0_2);
                                if (temp_v0_2->kind == 1) {
                                    FIELD((temp_v0_2->kind + (s32)frame), u8, 0xA0) = (u8)temp_v0_2->variant;
                                }
                            } else {
                                temp_v0_2->unk554 = 0;
                                temp_v1_6 = temp_v0_2->kind;
                                if (((u32)(temp_v1_6 - 0xB) < 2) || (temp_v1_6 == 0xE)) {
                                    var_v0_2 = FIELD(frame, u8, 0xAB);
                                    if (var_v0_2 == 0) {
                                        temp_v0_2->variant = func_001B7980(temp_v0_2);
                                        FIELD(frame, u8, 0xAB) = temp_v0_2->variant;
                                    } else {
                                        goto block_102;
                                    }
                                } else if (temp_v1_6 == 2) {
                                    FIELD(frame, s8, 0xA2) = 1;
                                    var_s6 = (s16)(1);
                                    temp_v0_2->variant = func_001B7980(temp_v0_2);
                                    var_a0 = 0;
                                    temp_a1 = (s16)(var_s1);
loop_97:
                                    temp_v1_7 = (s8)(var_a0);
                                    if (temp_v1_7 < temp_a1) {
                                        temp_v1_8 = FIELD((temp_v1_7 + (s32)frame), u8, 0x1A0);
                                        if (temp_v0_2->variant == temp_v1_8) {
                                            temp_v0_2->variant = temp_v1_8;
                                            var_s6 = 0;
                                        }
                                        var_a0 = (s8)((var_a0 + 1));
                                        goto loop_97;
                                    }
                                    if (var_s6 != 0) {
                                        var_s1 = (s16)((var_s1 + 1));
                                        FIELD((temp_a1 + (s32)frame), u8, 0x1A0) = (u8)temp_v0_2->variant;
                                    }
                                } else {
                                    var_v0_2 = FIELD((temp_v1_6 + (s32)frame), u8, 0xA0);
                                    if (var_v0_2 == 0) {
                                        temp_v0_2->variant = func_001B7980(temp_v0_2);
                                        FIELD((temp_v0_2->kind + (s32)frame), u8, 0xA0) = (u8)temp_v0_2->variant;
                                    } else {
block_102:
                                        temp_v0_2->variant = var_v0_2;
                                    }
                                }
                            }
                            if (D_00306590.unk1C == var_s4_2->room) {
                                var_s4_2->unk6 = 1;
                            } else {
                                func_00578850(temp_v0_2);
                            }
                            func_00688390(temp_v0_2->unk54D, temp_v0_2->slot, temp_v0_2->kind, FIELD(temp_v0_2, u8, 0xBD2), F2_func_0057E6D0((s32)temp_v0_2->kind) & 0xFF);
                            temp_v0_2->model->unk1464 = NULL;
                            temp_v0_2->model->unk1460 = NULL;
                            var_a1_2 = 0;
                            if (func_00347340((DrawObjFull *) temp_v0_2, 2, (s32)temp_v0_2->kind) != 0) {
                                func_00347580();
                                var_a1_2 = 0;
                            }
loop_110:
                            temp_v1_9 = (s8)(var_a1_2);
                            if (temp_v1_9 < (s32)temp_v0_2->model->nparts) {
                                temp_v0_2->parts[temp_v1_9] = 1;
                                var_a1_2 = (s8)((var_a1_2 + 1));
                                goto loop_110;
                            }
                            temp_v0_2->unk54E = temp_v0_2->kind;
                            temp_a0_2 = D_0048C030[temp_v0_2->kind];
                            if (temp_a0_2 != 0xFF) {
                                temp_v0_2->anims = &D_0048FDB0[temp_a0_2];
                                temp_v0_2->unk524 = (s8)temp_v0_2->anims->per;
                                temp_v1_10 = D_0048E620[D_0048C030[temp_v0_2->kind]];
                                if (temp_v1_10[1] != 0) {
                                    temp_v0_2->motions[0] = temp_v1_10;
                                } else {
                                    goto block_116;
                                }
                            } else {
                                temp_v0_2->anims = NULL;
block_116:
                                temp_v0_2->motions[0] = NULL;
                            }
                            var_s5 += 1;
                            var_s4_2 = (EnemySet *)((u8 *)var_s4_2 + 0x60);
                            goto loop_118;
                        }
                    } else {
                        var_s5 += 1;
                        var_s4_2 = (EnemySet *)((u8 *)var_s4_2 + 0x60);
                        goto loop_118;
                    }
                } else {
                    var_s5 += 1;
                    var_s4_2 = (EnemySet *)((u8 *)var_s4_2 + 0x60);
                    goto loop_118;
                }
            }
        } else {
            var_s4->obj = 0xFF;
            var_v0_3 = var_s3 + 1;
            if (D_0048AC10.flags[var_s4->flag >> 5] & (1 << (var_s4->flag & 0x1F))) {
                if (func_001B6980(0x46) == 0) {
                    if (var_s4->type == 0xA) {
                        if (var_s4->unk2F[0] != 0xFF) {
                            goto block_7;
                        }
                        var_v0_3 = var_s3 + 1;
                        var_s4 = (EnemySet *)((u8 *)var_s4 + 0x60);
                        var_s3 = (s8)(var_v0_3);
                        goto loop_57;
                    }
block_7:
                    if (var_s4->type == 0x29) {
                        if (var_s4->unk2F[0] != 0xFF) {
                            goto block_10;
                        }
                        var_v0_3 = var_s3 + 1;
                        var_s4 = (EnemySet *)((u8 *)var_s4 + 0x60);
                        var_s3 = (s8)(var_v0_3);
                        goto loop_57;
                    }
block_10:
                    if (var_s4->type == 0x1D) {
                        if (var_s4->unk2F[0] != 0xFF) {
                            if ((var_s4->type != 0x13) || (var_s4->unk2F[0] != 0xFF)) {
                                goto block_16;
                            }
                            var_v0_3 = var_s3 + 1;
                            var_s4 = (EnemySet *)((u8 *)var_s4 + 0x60);
                            var_s3 = (s8)(var_v0_3);
                            goto loop_57;
                        }
                        var_v0_3 = var_s3 + 1;
                        var_s4 = (EnemySet *)((u8 *)var_s4 + 0x60);
                        var_s3 = (s8)(var_v0_3);
                        goto loop_57;
                    }
                    if ((var_s4->type != 0x13) || (var_s4->unk2F[0] != 0xFF)) {
                        goto block_16;
                    }
                    var_v0_3 = var_s3 + 1;
                    var_s4 = (EnemySet *)((u8 *)var_s4 + 0x60);
                    var_s3 = (s8)(var_v0_3);
                    goto loop_57;
                }
block_16:
                if (((func_001B6980(0x23) == 0) || (var_s4->type != 0x16)) && (var_s4->always == 0)) {
                    temp_v0_3 = func_00687F20(1);
                    if (temp_v0_3 != NULL) {
                        temp_v0_3->active = 1;
                        temp_v0_3->type = 2;
                        temp_v0_3->kind = var_s4->type;
                        var_s4->obj = temp_v0_3->index;
                        temp_v0_3->update = (u8 *) F2_D_00719220[F2_D_00719150[var_s4->type]];
                        temp_v0_3->draw = D_00341EB0;
                        temp_v0_3->slot = (u8)var_s2;
                        temp_v0_3->model = &D_0042A2C0[(s8)(var_s2)];
                        temp_v0_3->color[0] = 0xFF;
                        var_s2 = (s8)((var_s2 + 1));
                        temp_v0_3->color[1] = 0xFF;
                        temp_v0_3->color[2] = 0xFF;
                        temp_v0_3->color[3] = 0xFF;
                        temp_v0_3->unkCA0 = -1;
                        temp_v0_3->unkCA1 = 0xFF;
                        func_00689980(temp_v0_3, var_s4);
                        F2_func_00697200((u8 *)temp_v0_3);
                        temp_v0_3->scenario = D_00306590.unk1C;
                        if ((temp_v0_3->kind == 1) || (temp_v0_3->kind == 0x11) || (temp_v0_3->kind == 0x25)) {
                            if (func_001B7950(temp_v0_3) == 0) {
                                temp_v1_13 = (var_s0 & 0xFF) + 2;
                                var_s0 = (var_s0 + 1) & 0xFF;
                                temp_v0_3->unk554 = temp_v1_13;
                            } else {
                                temp_v0_3->unk554 = (var_s0 & 0xFF) + 0x21;
                            }
                            temp_v0_3->variant = func_001B7980(temp_v0_3);
                            if (temp_v0_3->kind == 1) {
                                FIELD((temp_v0_3->kind + (s32)frame), u8, 0xA0) = (u8)temp_v0_3->variant;
                            }
                        } else {
                            temp_v0_3->unk554 = 0;
                            temp_v1_15 = temp_v0_3->kind;
                            if (((u32)(temp_v1_15 - 0xB) < 2) || (temp_v1_15 == 0xE)) {
                                var_v0_4 = FIELD(frame, u8, 0xAB);
                                if (var_v0_4 == 0) {
                                    temp_v0_3->variant = func_001B7980(temp_v0_3);
                                    FIELD(frame, u8, 0xAB) = temp_v0_3->variant;
                                } else {
                                    goto block_43;
                                }
                            } else if (temp_v1_15 == 2) {
                                FIELD(frame, s8, 0xA2) = 1;
                                var_s6_2 = (s16)(1);
                                temp_v0_3->variant = func_001B7980(temp_v0_3);
                                var_a1_3 = 0;
                                temp_a0_4 = (s16)(var_s1);
loop_38:
                                temp_v1_16 = (s8)(var_a1_3);
                                if (temp_v1_16 < temp_a0_4) {
                                    temp_v1_17 = FIELD((temp_v1_16 + (s32)frame), u8, 0x1A0);
                                    if (temp_v0_3->variant == temp_v1_17) {
                                        temp_v0_3->variant = temp_v1_17;
                                        var_s6_2 = 0;
                                    }
                                    var_a1_3 = (s8)((var_a1_3 + 1));
                                    goto loop_38;
                                }
                                if (var_s6_2 != 0) {
                                    var_s1 = (s16)((var_s1 + 1));
                                    FIELD((temp_a0_4 + (s32)frame), u8, 0x1A0) = (u8)temp_v0_3->variant;
                                }
                            } else {
                                var_v0_4 = FIELD((temp_v1_15 + (s32)frame), u8, 0xA0);
                                if (var_v0_4 == 0) {
                                    temp_v0_3->variant = func_001B7980(temp_v0_3);
                                    FIELD((temp_v0_3->kind + (s32)frame), u8, 0xA0) = (u8)temp_v0_3->variant;
                                } else {
block_43:
                                    temp_v0_3->variant = var_v0_4;
                                }
                            }
                        }
                        func_00688390(temp_v0_3->unk54D, temp_v0_3->slot, temp_v0_3->kind, FIELD(temp_v0_3, u8, 0xBD2), F2_func_0057E6D0((s32)temp_v0_3->kind) & 0xFF);
                        temp_v0_3->model->unk1464 = NULL;
                        temp_v0_3->model->unk1460 = NULL;
                        var_a1_4 = 0;
                        if (func_00347340((DrawObjFull *) temp_v0_3, 2, (s32)temp_v0_3->kind) != 0) {
                            func_00347580();
                            var_a1_4 = 0;
                        }
loop_48:
                        temp_v1_18 = (s8)(var_a1_4);
                        if (temp_v1_18 < (s32)temp_v0_3->model->nparts) {
                            temp_v0_3->parts[temp_v1_18] = 1;
                            var_a1_4 = (s8)((var_a1_4 + 1));
                            goto loop_48;
                        }
                        temp_v0_3->unk54E = temp_v0_3->kind;
                        temp_a0_5 = D_0048C030[temp_v0_3->kind];
                        if (temp_a0_5 != 0xFF) {
                            temp_v0_3->anims = &D_0048FDB0[temp_a0_5];
                            temp_v0_3->unk524 = (s8)temp_v0_3->anims->per;
                            temp_v1_19 = D_0048E620[D_0048C030[temp_v0_3->kind]];
                            if (temp_v1_19[1] != 0) {
                                temp_v0_3->motions[0] = temp_v1_19;
                            } else {
                                goto block_54;
                            }
                        } else {
                            temp_v0_3->anims = NULL;
block_54:
                            temp_v0_3->motions[0] = NULL;
                        }
                        var_v0_3 = var_s3 + 1;
                        var_s4 = (EnemySet *)((u8 *)var_s4 + 0x60);
                        var_s3 = (s8)(var_v0_3);
                        goto loop_57;
                    }
                } else {
                    var_v0_3 = var_s3 + 1;
                    var_s4 = (EnemySet *)((u8 *)var_s4 + 0x60);
                    var_s3 = (s8)(var_v0_3);
                    goto loop_57;
                }
            } else {
                var_s4 = (EnemySet *)((u8 *)var_s4 + 0x60);
                var_s3 = (s8)(var_v0_3);
                goto loop_57;
            }
        }
    }
}


void F2_func_00697200(u8 *arg0) {
    s32 temp_a1;
    s64 temp_a0_2;
    s64 temp_a0_4;
    s64 temp_a0_5;
    s64 var_a2;
    s64 var_a2_2;
    s64 var_a2_3;
    s64 var_a3;
    s64 var_a4;
    u8 *temp_v1;
    u8 temp_a1_2;
    u8 var_s1;
    u8 *temp_a0_3;
    u8 *temp_v1_2;

    u8 *temp_v1_3;

    var_s1 = FIELD((F2_D_00760672 + (FIELD(arg0, u8, 0xBB0) * 0x60)), u8, 0);
    if (func_001AF500() == 0) {
        var_s1 = 0;
    }
    switch (FIELD(arg0, u8, 0xBBC)) {
    case 0:
    case 4:
        var_a3 = 0;
        do {
            temp_a0_2 = (s16)(var_a3);
            temp_v1 = F2_D_0073C220 + ((var_s1 & 0xFF) * 5) + temp_a0_2;
            var_a3 = (s16)((var_a3 + 1));
            FIELD(((u8 *)(u8 *)arg0 + temp_a0_2), u8, 0xBCE) = (u8) *temp_v1;
        } while (var_a3 < 4);
        break;
    case 1:
        temp_a1 = (var_s1 & 0xFF) * 5;
        if (FIELD((F2_D_0073C248 + temp_a1), u8, 0) == 4) {
            FIELD(arg0, u8, 0xBBC) = 2;
            var_a2 = (s16)(1);
            var_a4 = 0;
            do {
                temp_a0_3 = (u8 *)(u8 *)arg0 + (s16)var_a4;
                temp_a1_2 = FIELD((F2_D_0073C220 + temp_a1 + (s16)var_a2), u8, 0x28);
                var_a2 = (s16)((var_a2 + 1));
                var_a4 = (s16)((var_a4 + 1));
                FIELD(temp_a0_3, u8, 0xBCE) = temp_a1_2;
            } while (var_a2 < 5);
            return;
        }
        var_a2_2 = 0;
        do {
            temp_a0_4 = (s16)(var_a2_2);
            temp_v1_2 = F2_D_0073C220 + temp_a1 + temp_a0_4;
            var_a2_2 = (s16)((var_a2_2 + 1));
            FIELD(((u8 *)(u8 *)arg0 + temp_a0_4), u8, 0xBCE) = (u8)FIELD(temp_v1_2, u8, 0x28);
        } while (var_a2_2 < 4);
        break;
    case 2:
        var_a2_3 = 0;
        do {
            temp_a0_5 = (s16)(var_a2_3);
            temp_v1_3 = F2_D_0073C220 + ((var_s1 & 0xFF) * 5) + temp_a0_5;
            var_a2_3 = (s16)((var_a2_3 + 1));
            FIELD(((u8 *)(u8 *)arg0 + temp_a0_5), u8, 0xBCE) = (u8)FIELD(temp_v1_3, u8, 0x50);
        } while (var_a2_3 < 4);
        break;
    }
}


void F2_func_006975E0(void) {
    EnemySet *temp_a7;

    s32 var_a1;

    var_a1 = 0;
    while ((var_a1 & 0xFFFF) < (s32)D_0048BF60.unkBE) {
        temp_a7 = &D_0071A030[var_a1 & 0xFFFF];
        if ((D_0048AC10.flags[temp_a7->flag >> 5] & (1 << (temp_a7->flag & 0x1F))) && ((temp_a7->hp <= 0) || (temp_a7->unk45 & 1))) {
            F2_D_00491192 |= (1 << temp_a7->unk5B[3]) & 0xFF;
        }
        var_a1 = (var_a1 + 1) & 0xFFFF;
    }
}


s32 F2_func_00697B70(s32 arg0) {
    s32 temp_v1;

    temp_v1 = arg0 & 0xFFFF;
    if (temp_v1 == 0) {
        return 1;
    }
    return (1 << temp_v1) & 0xFFFF;
}


void F2_func_00697BA0(Thing *arg0, f32 fparg0) {
    switch (((u16)arg0->layers[0].frame)) {
    case 0x64:
        func_00578E40(0xA, arg0, 0, 1, fparg0);
        func_00578E40(0x22, arg0, 0, 1, fparg0);
        func_00578E40(0x44, arg0, 0xB, 1, fparg0);
        func_00578E40(0xBC, arg0, 0xB, 1, fparg0);
        func_00578E40(0x134, arg0, 0xB, 1, fparg0);
        break;
    case 0x65:
        func_00578E40(0xA, arg0, 0, 1, fparg0);
        func_00578E40(0x22, arg0, 0, 1, fparg0);
        func_00578DB0(0x44, arg0, 9, 0, fparg0);
        func_00578DB0(0x104, arg0, 0xA, 0, fparg0);
        break;
    case 0x6E:
        func_00578E40(0x2C, arg0, 0, 1, fparg0);
        func_00578E40(0x64, arg0, 0, 1, fparg0);
        func_00578DB0(0x6E, arg0, 9, 0, fparg0);
        func_00578E40(0x88, arg0, 0, 1, fparg0);
        func_00578E40(0xB2, arg0, 0, 1, fparg0);
        func_00578E40(0xC8, arg0, 0xB, 1, fparg0);
        func_00578E40(0xDE, arg0, 0, 1, fparg0);
        func_00578E40(0x118, arg0, 0, 1, fparg0);
        func_00578E40(0x13A, arg0, 0, 1, fparg0);
        func_00578E40(0x14A, arg0, 0xB, 1, fparg0);
        func_00578E40(0x166, arg0, 0, 1, fparg0);
        break;
    case 0x6F:
        func_00578E40(0x14, arg0, 0, 1, fparg0);
        func_00578E40(0x14, arg0, 0xD, 1, fparg0);
        func_00578E40(0x36, arg0, 0, 1, fparg0);
        break;
    case 0x70:
        func_00578E40(0xA, arg0, 0, 1, fparg0);
        break;
    case 0x79:
    case 0x78:
        func_00578E40(0x1A, arg0, 0, 1, fparg0);
        func_00578E40(0x38, arg0, 0, 1, fparg0);
        func_00578E40(0x3C, arg0, 0xB, 1, fparg0);
        func_00578E40(0x4A, arg0, 0, 1, fparg0);
        func_00578E40(0x6E, arg0, 0, 1, fparg0);
        break;
    case 0x7C:
    case 0x7D:
        func_00578E40(2, arg0, 0, 1, fparg0);
        func_00578E40(0xA, arg0, 0, 1, fparg0);
    case 0x7E:
        func_00578E40(6, arg0, 9, 1, fparg0);
        func_00578DB0(0xC, arg0, 3, 0, fparg0);
        break;
    case 0x82:
        func_00578E40(6, arg0, 9, 1, fparg0);
        func_00578DB0(8, arg0, 3, 0, fparg0);
        break;
    case 0x83:
        func_00578E40(6, arg0, 9, 1, fparg0);
        func_00578DB0(8, arg0, 3, 0, fparg0);
        break;
    case 0xC8:
        func_00578E40(6, arg0, 9, 1, fparg0);
        func_00578DB0(0x14, arg0, 8, 0, fparg0);
        func_00579240(0x16, arg0, 0, (arg0->def + 0x8B) & 0xFF, fparg0);
        func_00578DB0(0x1A, arg0, 0xF, 0, fparg0);
        break;
    case 0xCD:
        func_00578E40(6, arg0, 9, 1, fparg0);
        func_00578DB0(0x14, arg0, 8, 0, fparg0);
        func_00579240(0x16, arg0, 0, (arg0->def + 0x95) & 0xFF, fparg0);
        func_00578DB0(0x1A, arg0, 0xF, 0, fparg0);
        break;
    case 0xC9:
        func_00578DB0(0x22, arg0, 9, 0, fparg0);
        break;
    case 0xCA:
        if (arg0->def == 0) {
            if (arg0->act[1] == 3) {
                func_00579240(0x18, arg0, 0, 0x8E, fparg0);
            } else {
                func_00579240(0x18, arg0, 0, 0x8D, fparg0);
            }
        } else if (arg0->act[1] == 3) {
            func_00579240(0x18, arg0, 0, 0x90, fparg0);
        } else {
            func_00579240(0x18, arg0, 0, 0x8F, fparg0);
        }
        func_00578E40(6, arg0, 9, 1, fparg0);
        func_00578DB0(8, arg0, 3, 0, fparg0);
        break;
    case 0x84:
    case 0xCB:
        func_00578DB0(2, arg0, 2, 0, fparg0);
        break;
    case 0xCE:
        func_00578DB0(0x2C, arg0, 0x12, 0, fparg0);
        break;
    case 0xCF:
        if (arg0->def == 0) {
            func_00579240(8, arg0, 0, 0xC5, fparg0);
            func_00579240(8, arg0, 0, 0xC1, fparg0);
            func_00579240(8, arg0, 0, 0xC2, fparg0);
        } else {
            func_00579240(8, arg0, 0, 0xC6, fparg0);
            func_00579240(8, arg0, 0, 0xC3, fparg0);
            func_00579240(8, arg0, 0, 0xC4, fparg0);
        }
        func_00578DB0(2, arg0, 9, 0, fparg0);
        func_00578DB0(2, arg0, 0xF, 0, fparg0);
        func_00578E40(0x24, arg0, 0, 1, fparg0);
        break;
    case 0xD0:
        if (arg0->def == 0) {
            func_00579240(8, arg0, 0, 0xC5, fparg0);
            func_00579240(8, arg0, 0, 0xC1, fparg0);
            func_00579240(8, arg0, 0, 0xC2, fparg0);
        } else {
            func_00579240(8, arg0, 0, 0xC6, fparg0);
            func_00579240(8, arg0, 0, 0xC3, fparg0);
            func_00579240(8, arg0, 0, 0xC4, fparg0);
        }
        func_00578DB0(2, arg0, 9, 0, fparg0);
        func_00578DB0(2, arg0, 0xF, 0, fparg0);
        func_00578E40(0x24, arg0, 0, 1, fparg0);
        break;
    case 0xCC:
        func_00579240(0x1A, arg0, 0, 0x97, fparg0);
        func_00578E40(6, arg0, 9, 1, fparg0);
        func_00578DB0(8, arg0, 3, 0, fparg0);
    case 0x12C:
        if (arg0->act[0] != 4) {
            func_00578E40(6, arg0, 5, 1, fparg0);
        }
        func_00578DB0(0x4E, arg0, 4, 0, fparg0);
        break;
    case 0x12E:
        func_00578E40(0xC, arg0, 0xB, 1, fparg0);
        func_00578E40(0x5A, arg0, 9, 1, fparg0);
        break;
    case 0x130:
        if (arg0->act[0] == 4) {
            func_00578DB0(0x10, arg0, 7, 0, fparg0);
        } else {
            func_00578E40(0x10, arg0, 5, 1, fparg0);
        }
        func_00578DB0(0xBA, arg0, 4, 0, fparg0);
        func_00578E40(0x62, arg0, 0, 1, fparg0);
        func_00578E40(0x86, arg0, 0, 1, fparg0);
        break;
    case 0x131:
        func_00578DB0(0x1A, arg0, 7, 0, fparg0);
        func_00578DB0(0x94, arg0, 4, 0, fparg0);
        break;
    }
}


void F2_func_006985B0(Thing *arg0) {
    f32 var_f0;
    s8 var_v0;

    u8 *temp_v0_2;

    F2_D_0024B1F4 = (s32)arg0->target;
    arg0->prevPos[0] = arg0->pos[0];
    arg0->prevPos[1] = arg0->pos[1];
    arg0->prevPos[2] = arg0->pos[2];
    arg0->prevRot[0] = arg0->rot[0];
    arg0->prevRot[1] = arg0->rot[1];
    arg0->prevRot[2] = arg0->rot[2];
    arg0->prevRot[3] = arg0->unk96;
    arg0->unk54A = 0x10;
    arg0->unk54A &= 0xFFFB;
    arg0->unkC36 = 0;
    arg0->unkC94 &= ~0x201;
    arg0->unk32 = 0;
    arg0->unkBA5 = 0;
    arg0->unkC82 = 0;
    F2_D_0024B1E0 = 0;
    FIELD(arg0, s8, 0xD89) = 0;
    arg0->unkBAC[8] = 0;
    F2_D_0024B1F4 = (s32)arg0->target;
    if (arg0->target != NULL) {
        var_f0 = func_00579440(arg0, FIELD(F2_D_0024B1F4, s8, 3));
    } else {
        var_f0 = (f32)0x05F5E100;
    }
    arg0->unkBD4 = var_f0;
    if (arg0->act[0] != 3) {
        if (arg0->act[0] != 4) {
            func_00604750(arg0, arg0->unkBCC, arg0->unkBD0, arg0->unkC8C, 0x14);
        }
    }
    if ((F2_func_0069E4B0(arg0) != 0) && (arg0->unk13F != 0)) {
        F2_func_0069E4E0((Npc *) arg0);
    }
    if ((arg0->def == 0) && (var_v0 = 1, !(arg0->pos[1] < 390.0f))) {
        FIELD(arg0, u8, 0xD85) = 1;
    } else {
        FIELD(arg0, u8, 0xD85) = 0;
        var_v0 = arg0->unkB9D;
    }
    F2_D_0024B1DC = var_v0;
    if (arg0->act[0] != 3) {
        func_0060EB00(arg0);
    }
    ((s16 (*)(Thing *)) F2_D_0073C5D0[arg0->act[0]])(arg0);
    if (FIELD(arg0, u8, 0xD85) != 0) {
        temp_v0_2 = FIELD(F2_D_007350C4, u8 *, 8);
        arg0->unkC70.v[0] = FIELD(temp_v0_2, f32, 0);
        arg0->unkC70.v[1] = FIELD(temp_v0_2, f32, 4);
        arg0->unkC70.v[2] = FIELD(temp_v0_2, f32, 8);
        arg0->unkC70.v[3] = FIELD(temp_v0_2, f32, 0xC);
        arg0->unk1AC.v[0] = arg0->unkC70.v[0];
        arg0->unk1AC.v[1] = arg0->unkC70.v[1];
        arg0->unk1AC.v[2] = arg0->unkC70.v[2];
        arg0->unk1AC.v[3] = arg0->unkC70.v[3];
    }
    if (FIELD(arg0, s16, 0xD6E) > 0) {
        FIELD(arg0, s8, 0xD83) = 1;
        FIELD(arg0, s16, 0xD6E) -= 1;
    } else {
        FIELD(arg0, s8, 0xD83) = 0;
        FIELD(arg0, s16, 0xD6E) = 0;
    }
    if (arg0->unkC82 == 0) {
        if (F2_D_0024B1E0 != 0) {
            func_0060DD80(arg0);
        } else {
            func_0062CA30(arg0);
        }
    } else {
        memset(arg0->unkC0, 0, 0xC);
    }
    if (arg0->unkD60[2] != 0) {
        arg0->unkD60[2]--;
    }
    if (arg0->unkD60[4] > 0) {
        arg0->unkD60[4]--;
    } else {
        arg0->unkD60[4] = 0;
    }
    if (arg0->unkD60[3] > 0) {
        arg0->unkD60[3]--;
    } else {
        arg0->unkD60[3] = 0;
    }
    if (FIELD(arg0, s8, 0xD89) != 0) {
        if (FIELD(arg0, s8, 0xD88) < 0) {
            func_001B79B0(arg0, 0x13, 0);
        }
        func_005AD890(arg0, (s8 *) &arg0->unkD6C[1]);
    }
    F2_func_0069F6D0(arg0);
    F2_func_0069F110(arg0, 0);
    func_006031B0(arg0);
    F2_func_0069FB20(arg0);
    if ((arg0->scenario != 0x19) && (arg0->scenario != 0x1B)) {
        F2_func_0069FE70(arg0, 0, 0xFA, 100.0f, -50.0f);
        F2_func_0069FA50(arg0);
    }
    arg0->unkBAC[8] = (u8)arg0->unkC36;
    func_00576690(arg0, (s32)arg0->unkC36);
}


void F2_func_00698920(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00249FB0[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00698940(Thing *arg0) {
    DrawObjFull *temp_v1;

    u8 *temp_a1;

    arg0->unkC94 &= ~0x20;
    temp_v1 = &D_00476DD0[func_0060DFA0(arg0) & 0xFF];
    F2_D_0024B1F4 = (s32)temp_v1;
    arg0->target = temp_v1;
    FIELD(arg0, s8, 0xD69) = 0;
    FIELD(arg0, s8, 0xD84) = 0;
    arg0->padD2D[0x10] = 3;
    FIELD(arg0, s8, 0xD67) = 0;
    arg0->padCD0[0x18] = 0;
    arg0->pushA.unk2[2] = 0;
    func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], arg0->mtx);
    arg0->visible = 0;
    arg0->shadow = 0;
    FIELD(arg0, s16, 0xD72) = 0;
    FIELD(arg0, s16, 0xD76) = (s16)(0x3C / (s32)D_0023BF7C);
    arg0->unkD60[2] = 0;
    arg0->unkD60[3] = 0;
    arg0->unkD60[4] = 0;
    FIELD(arg0, s8, 0xD87) = 8;
    arg0->unkBAC[9] = arg0->unkBAC[0];
    memset(arg0->unkBE8, 0, 4);
    memset(&arg0->unkC, 0, 8);
    if ((s32)arg0->scenario >= 0x1C) {
        arg0->unkBAC[0] = 0xFF;
        arg0->unkBAC[1] = 0xFF;
    } else {
        arg0->unkBAC[0] = FIELD((F2_D_0073C750 + (arg0->scenario * 2)), u8, 0);
        arg0->unkBAC[1] = FIELD((F2_D_0073C751 + (arg0->scenario * 2)), u8, 0);
        arg0->unkBAC[3] = arg0->unkBAC[0];
        arg0->unkC9B = arg0->unkBAC[3];
    }
    arg0->unkD60[1] = arg0->hp - 0x4B0;
    if (arg0->unkD60[1] < 0) {
        arg0->unkD60[1] = 0;
    }
    if (arg0->hp <= 0) {
        arg0->visible = 1;
        arg0->shadow = 1;
        arg0->act[0] = 4;
        arg0->act[1] = 0;
        arg0->act[2] = 0x63;
        arg0->act[3] = 0;
        arg0->unk54A |= 4;
        arg0->unk32 = 0xFF;
        arg0->parts[0x21] |= 1;
        arg0->unkC94 |= 0x201;
        F2_func_0069F480(arg0, 0x17, 0, 0.0f, 10.0f);
        return;
    }
    switch (arg0->unkC2B) {
    case 1:
        arg0->act[0] = 6;
        arg0->act[1] = 0;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        arg0->visible = 1;
        arg0->shadow = 1;
        F2_func_0069F480(arg0, 0, 0, 0.0f, 0.0f);
        break;
    case 2:
        arg0->act[0] = 6;
        arg0->act[1] = 1;
        arg0->act[2] = 0xFF;
        arg0->act[3] = 0;
        arg0->visible = 1;
        arg0->shadow = 1;
        F2_func_0069F480(arg0, 0xE, 0, 0.0f, 0.0f);
        break;
    default:
        arg0->act[0] = 5;
        arg0->act[1] = 0;
        arg0->act[2] = 0;
        arg0->act[3] = 0;
        arg0->visible = 1;
        arg0->shadow = 1;
        F2_func_0069F480(arg0, 0, 0, 0.0f, 0.0f);
        break;
    }
    arg0->unkC94 |= 0x201;
    arg0->unkBDA = 0x1F4;
    arg0->unkBDC = 0x7D0;
    arg0->unkC84 = 1;
    arg0->unkF0 = 1.0f;
    arg0->unkC80 = 0;
    arg0->unk520 = -1;
    arg0->unkC2E = 0;
    arg0->unkC9B = 0;
    arg0->unkC9A = 0;
    arg0->unkC26 = 0;
    arg0->maxHp = arg0->hp;
    F2_D_0024B200 = 0;
    while (F2_D_0024B200 < (s32)arg0->anims->per) {
        arg0->layers[F2_D_0024B200].unk10[0xB] = 0;
        F2_D_0024B200 += 1;
    }
    arg0->unk1A8 = (u8 *) F2_D_00249FA0[arg0->def];
    arg0->unk1D8 = (u8 *) F2_D_00249FA8[arg0->def];
    temp_a1 = FIELD((F2_D_007350C4 + (arg0->def * 4)), u8 *, 0);
    arg0->unkC70.v[0] = FIELD(temp_a1, f32, 0);
    arg0->unkC70.v[1] = FIELD(temp_a1, f32, 4);
    arg0->unkC70.v[2] = FIELD(temp_a1, f32, 8);
    arg0->unkC70.v[3] = FIELD(temp_a1, f32, 0xC);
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
    arg0->unk551 = 0x14;
    arg0->unk552 = 0x14;
    FIELD(arg0, s8, 0xD82) = 0;
}


void F2_func_00698D50(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_00249FB8[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_00698D70(Thing *arg0) {
    u8 temp_a1;

    arg0->unk54A = 7;
    arg0->unkC94 |= 0x201;
    arg0->unk32 = 0xFF;
    arg0->parts[0x21] |= 1;
    FIELD(arg0, s8, 0xD89) = 1;
    temp_a1 = arg0->act[2];
    switch (temp_a1) {
    case 0xFF:
        func_0055C030(arg0, 1.0f);
        if (FIELD((D_0071A05E + (arg0->set * 0x60)), u8, 0) != 0) {
            arg0->act[2] = 1;
            arg0->unkC = (0x3C / (s32)D_0023BF7C) * FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0);
            FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
            arg0->unkC2B = 0;
            func_00602250(arg0->unkC44, func_006022A0(arg0->pos, -1) & 0xFF);
            func_00576690(arg0, 0x5A);
        }
        break;
    case 0:
        arg0->act[2] = temp_a1 + 1;
        arg0->unkC = (0x3C / (s32)D_0023BF7C) * FIELD((D_0071A071 + (arg0->set * 0x60)), u8, 0);
        FIELD((D_0071A05A + (arg0->set * 0x60)), s8, 0) = 0;
        arg0->unkC2B = 0;
        break;
    case 1:
        arg0->unkC--;
        if (arg0->unkC < 0) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0xA, 0, 0.0f, 10.0f);
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x10, 0, 0.0f, 0.0f);
        }
        break;
    case 3:
        if (func_0055C030(arg0, 1.0f) == 0) {
            if (F2_func_0069F7A0(arg0, 24.0f) != 0) {
                goto block_17;
            }
        } else {
block_17:
            F2_func_0069E9E0((Npc *) arg0, 0);
        }
        break;
    }
}


void F2_func_006994A0(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0073C600[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_0069A390(Npc *arg0) {
    u8 frame[0xD0];
    s16 *var_a1;
    s16 *var_a1_2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a0_2;
    s64 temp_v0_3;
    s64 temp_v0_4;
    s32 temp_a0;
    u8 *var_a2;
    u8 *var_a2_2;

    if (!(F2_func_0069F590(arg0) & 0xFF) && (F2_func_00611900((Thing *) arg0, (DrawObjFull *) F2_D_0024B1F4, 0xE38, 0x16, 400.0f) != 0) && (F2_func_0069EFE0(arg0) != 0)) {
        func_0055C030((Thing *) arg0, 1.0f);
        return;
    }
    temp_a0 = arg0->act[2];
    if (temp_a0 != 0xF) {
        if (temp_a0 != 0xE) {
            if (temp_a0 != 0xD) {
                if (temp_a0 != 0xC) {
                    if (temp_a0 != 5) {
                        if (temp_a0 != 4) {
                            if (temp_a0 != 3) {
                                if (temp_a0 != 2) {
                                    if (temp_a0 != 1) {
                                        if (temp_a0 != 0) {
                                            if (temp_a0 != 0xFF) {
                                                goto block_65;
                                            }
                                            arg0->unkC88[0x1F] = func_00602480((f32 *) &arg0->unkC50, arg0->unk38, (s8) arg0->unkC88[0x1E], 0, F2_D_0024B1DC, arg0->unk92);
                                            if (arg0->unkC88[0x1F] == 0xFF) {
                                                F2_func_0069E9E0(arg0, 0);
                                                return;
                                            }
                                            FIELD(arg0, s16, 0xD74) = 0;
                                            if (F2_D_0073C536 != arg0->unk1F2) {
                                                F2_func_0069F480((Thing *) arg0, 3, 0, 0.0f, 10.0f);
                                            } else {
                                                func_0055C030((Thing *) arg0, 1.0f);
                                            }
                                            var_a1 = (s16 *)(frame + 0x80);
                                            var_a0 = 8;
                                            var_a2 = FIELD(arg0->model, u8 *, 0x870);
                                            do {
                                                var_a0 -= 1;
                                                temp_v0 = FIELD(var_a2, s32, 4);
                                                FIELD(var_a1, s32, 0) = (s32) FIELD(var_a2, s32, 0);
                                                var_a2 = (u8 *)((u8 *)var_a2 + 8);
                                                FIELD(var_a1, s32, 4) = temp_v0;
                                                var_a1 = (s16 *)((u8 *)var_a1 + 8);
                                            } while (var_a0 > 0);
                                            FIELD(frame, f32, 0xC0) = FIELD(frame, f32, 0xB0);
                                            FIELD(frame, f32, 0xC4) = FIELD(frame, f32, 0xB4);
                                            FIELD(frame, f32, 0xC8) = FIELD(frame, f32, 0xB8);
                                            temp_v1 = F2_func_00613D80((u8 *) arg0, (f32 *)(frame + 0xC0), (f32 *) &arg0->unkC50, 0xF1B8U) & 0xFFFF;
                                            if (!(temp_v1 & 0x8000)) {
                                                arg0->act[2] = 4;
                                                arg0->unkF4[0x21] |= 1;
                                                FIELD(arg0, s16, 0xD6C) = 0x555;
                                                func_0055C520((Thing *) arg0);
                                                F2_func_0069F480((Thing *) arg0, (temp_v1 & 1) ? 8 : 7, 0, 0.0f, 10.0f);
                                                return;
                                            }
                                            arg0->act[2] = 1;
                                            arg0->act[3] = 0;
                                            if (arg0->unkBBA == 0) {
                                                arg0->unkF4[0x21] = 0;
                                                func_005A9960((Thing *) arg0, 0x92, 1U);
                                            }
                                            arg0->unkE = F2_D_00249FD0[func_001ADEF0(1) & 0xFFFF & 3];
                                            arg0->unkE = (s16) ((s16) arg0->unkE / (s32) D_0023BF7C);
                                            FIELD(arg0, s8, 0xC54) = 0x3B;
                                            return;
                                        }
                                        arg0->act[2] = temp_a0 + 1;
                                        if (F2_D_0073C536 != arg0->unk1F2) {
                                            F2_func_0069F480((Thing *) arg0, 3, 0, 0.0f, 10.0f);
                                        } else {
                                            func_0055C030((Thing *) arg0, 1.0f);
                                        }
                                        arg0->unkC = (s16) (0x3C / (s32) D_0023BF7C);
                                        FIELD(arg0, s16, 0xD74) = 0;
                                        if (arg0->unkBBA == 0) {
                                            arg0->unkF4[0x21] = 0;
                                            func_005A9960((Thing *) arg0, 0x92, 1U);
                                        }
                                    } else {
                                        if ((FIELD(((FIELD(arg0, u8, 0xC43) * 2) + (u8 *)arg0), s16, 0xC00) < 0xFA) || (FIELD(arg0, f32, 0xBEC) <= 100.0f) || (((s8)(func_006055F0((Thing *) arg0, (f32 *) &arg0->unkC50, 0x9C68U))) == 0)) {
                                            if (F2_D_0073C536 == arg0->unk1F2) {
                                                if (!(arg0->unk1E4 < 4.0f)) {
                                                    arg0->act[2] = 3;
                                                    FIELD(arg0, s16, 0x9A) = 0;
                                                    arg0->unkF4[0x21] |= 1;
                                                    F2_func_0069F480((Thing *) arg0, 4, 0, 0.0f, 10.0f);
                                                    func_0055C4B0((Thing *) arg0);
                                                    return;
                                                }
                                                goto block_44;
                                            }
block_44:
                                            F2_func_0069E9E0(arg0, 0);
                                            return;
                                        }
block_65:
                                        if (func_001B6980(0x40) != 0) {
                                            func_0055C030((Thing *) arg0, 1.0f);
                                            return;
                                        }
                                        if (F2_func_0069F0D0((s32) arg0) != 0) {
                                            if (FIELD(arg0, u8, 0xD84) != 0) {
                                                F2_D_0024B1EC = FIELD(arg0, f32, 0xC60) - arg0->unk38[0];
                                                temp_f0 = FIELD(arg0, f32, 0xC68) - arg0->unk38[2];
                                                F2_D_0024B1E8 = temp_f0;
                                                F2_D_0024B1E4 = func_00341860((F2_D_0024B1EC * F2_D_0024B1EC) + (temp_f0 * temp_f0));
                                            } else {
                                                F2_D_0024B1E4 = 0.0f;
                                            }
                                            if (F2_D_0024B1E4 <= 50.0f) {
                                                arg0->unkC88[0x1E] = arg0->unkC88[0x1F];
                                                arg0->unkC88[0x1F] = func_00602B40(arg0, FIELD(arg0, u8, 0xC43), (f32 *) &arg0->unkC50, (const f32 *)(F2_D_0024B1F4 + 0x38), arg0->unk38);
                                                arg0->unkE = (s16) (0x258 / (s32) D_0023BF7C);
                                            }
                                            FIELD(arg0, u8, 0xD84) = 1U;
                                            goto block_82;
                                        }
                                        FIELD(arg0, u8, 0xD84) = 0U;
                                        F2_D_0024B1EC = FIELD(arg0, f32, 0xC60) - arg0->unk38[0];
                                        temp_f0_2 = FIELD(arg0, f32, 0xC68) - arg0->unk38[2];
                                        F2_D_0024B1E8 = temp_f0_2;
                                        temp_f20 = func_00341860((F2_D_0024B1EC * F2_D_0024B1EC) + (temp_f0_2 * temp_f0_2));
                                        if (F2_func_0069AE70((u8 *)arg0) != 0) {
                                            if (FIELD(arg0, f32, 0xBEC) < 200.0f) {
                                                if (func_006055F0((Thing *) arg0, (const f32 *)(F2_D_0024B1F4 + 0x38), 0x5550U) != 0) {
                                                    arg0->act[2] = 3;
                                                    arg0->unkF4[0x21] |= 1;
                                                    F2_func_0069F480((Thing *) arg0, 4, 0, 0.0f, 10.0f);
                                                    return;
                                                }
                                                goto block_78;
                                            }
                                            goto block_79;
                                        }
block_78:
block_79:
                                        if (temp_f20 <= 50.0f) {
                                            arg0->unkC88[0x1E] = arg0->unkC88[0x1F];
                                            arg0->unkC88[0x1F] = func_00602B40(arg0, FIELD(arg0, u8, 0xC43), (f32 *) &arg0->unkC50, (const f32 *)(F2_D_0024B1F4 + 0x38), arg0->unk38);
                                            arg0->unkE = (s16) (0x258 / (s32) D_0023BF7C);
                                        }
                                        FIELD(arg0, f32, 0xC60) = (f32) FIELD(F2_D_0024B1F4, f32, 0x38);
                                        FIELD(arg0, f32, 0xC68) = (f32) FIELD(F2_D_0024B1F4, f32, 0x40);
block_82:
                                        var_a1_2 = (s16 *)(frame + 0x40);
                                        var_a0_2 = 8;
                                        var_a2_2 = FIELD(arg0->model, u8 *, 0x870);
                                        do {
                                            var_a0_2 -= 1;
                                            temp_v0_2 = FIELD(var_a2_2, s32, 4);
                                            FIELD(var_a1_2, s32, 0) = (s32) FIELD(var_a2_2, s32, 0);
                                            var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
                                            FIELD(var_a1_2, s32, 4) = temp_v0_2;
                                            var_a1_2 = (s16 *)((u8 *)var_a1_2 + 8);
                                        } while (var_a0_2 > 0);
                                        FIELD(frame, f32, 0xC0) = FIELD(frame, f32, 0x70);
                                        FIELD(frame, f32, 0xC4) = FIELD(frame, f32, 0x74);
                                        FIELD(frame, f32, 0xC8) = FIELD(frame, f32, 0x78);
                                        temp_v1_2 = F2_func_00613D80((u8 *) arg0, (f32 *)(frame + 0xC0), (f32 *) &arg0->unkC50, 0xF1B8U) & 0xFFFF;
                                        if (!(temp_v1_2 & 0x8000)) {
                                            arg0->act[2] = 4;
                                            arg0->unkF4[0x21] |= 1;
                                            FIELD(arg0, s16, 0xD6C) = 0x555;
                                            func_0055C520((Thing *) arg0);
                                            F2_func_0069F480((Thing *) arg0, (temp_v1_2 & 1) ? 8 : 7, 0, 0.0f, 10.0f);
                                            return;
                                        }
                                        temp_v0_3 = func_00605690((Thing *) arg0, (f32 *) &arg0->unkC50, (s32) FIELD(arg0, s16, 0xBF8), 0x8000U, (s8) arg0->unkC88[8]);
                                        arg0->unk92 += (s16)(temp_v0_3);
                                        FIELD(arg0, s16, 0x9A) = (s16) temp_v0_3;
                                        FIELD(arg0, f32, 0xD1C) = (f32) -(f32) ((s16) FIELD(arg0, s16, 0x9A) / 30);
                                        temp_v0_4 = FIELD(arg0, s16, 0xD74) + 1;
                                        FIELD(arg0, s16, 0xD74) = (s16) temp_v0_4;
                                        if (((s16)(temp_v0_4)) >= (0x12C / (s32) D_0023BF7C)) {
                                            arg0->act[2] = 3;
                                            arg0->unkF4[0x21] |= 1;
                                            F2_func_0069F480((Thing *) arg0, 4, 0, 0.0f, 10.0f);
                                            return;
                                        }
                                        func_0055C030((Thing *) arg0, 1.0f);
                                    }
                                }
                            } else {
                                arg0->unk92 += FIELD(arg0, s16, 0x9A);
                                FIELD(arg0, s16, 0x9A) = (s16) (s32) ((f32) FIELD(arg0, s16, 0x9A) + FIELD(arg0, f32, 0xD1C));
                                if (func_0055C030((Thing *) arg0, 1.0f) == 0) {
                                    if (F2_func_0069F7A0(arg0, 34.0f) != 0) {
                                        goto block_48;
                                    }
                                } else {
block_48:
                                    arg0->act[0] = 1;
                                    arg0->act[1] = 1;
                                    arg0->act[2] = 0xFF;
                                    arg0->act[3] = 0;
                                }
                            }
                        } else if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
                            arg0->act[2] += 1;
                            arg0->unkC = (s16) (2 / (s32) D_0023BF7C);
                        }
                    } else {
                        func_0055C030((Thing *) arg0, 1.0f);
                        temp_v1_3 = arg0->unkC - 1;
                        arg0->unkC = temp_v1_3;
                        if (((s16)(temp_v1_3)) <= 0) {
                            arg0->act[2] = 0;
                            arg0->unk92 ^= -0x8000;
                            if (arg0->unkBBA == 0) {
                                arg0->unkF4[0x21] = 0;
                                func_005A9960((Thing *) arg0, 0x92, 1U);
                            }
                            func_0055C520((Thing *) arg0);
                            F2_func_0069F480((Thing *) arg0, 3, 0, 16.0f, 0.0f);
                        }
                    }
                } else if (func_0055C030((Thing *) arg0, 1.0f) != 0) {
                    arg0->act[2] += 1;
                    arg0->unkC = (s16) (2 / (s32) D_0023BF7C);
                }
            } else {
                func_0055C030((Thing *) arg0, 1.0f);
                temp_v1_4 = arg0->unkC - 1;
                arg0->unkC = temp_v1_4;
                if (((s16)(temp_v1_4)) <= 0) {
                    arg0->act[2] += 1;
                    arg0->unkC = (s16) (0x3C / (s32) D_0023BF7C);
                    arg0->unk92 ^= -0x8000;
                    if (arg0->unkBBA == 0) {
                        arg0->unkF4[0x21] = 0;
                        func_005A9960((Thing *) arg0, 0x92, 1U);
                    }
                    func_0055C520((Thing *) arg0);
                    F2_func_0069F480((Thing *) arg0, 3, 0, 16.0f, 0.0f);
                }
            }
        } else {
            func_0055C030((Thing *) arg0, 1.0f);
            temp_v1_5 = arg0->unkC - 1;
            arg0->unkC = temp_v1_5;
            if (((s16)(temp_v1_5)) <= 0) {
                arg0->act[2] = 0;
            }
        }
    } else {
        func_0055C030((Thing *) arg0, 1.0f);
        if (F2_func_0069AF10((u8 *)arg0) != 0) {
            arg0->act[2] = 0;
        }
    }
}


s32 F2_func_0069AE70(u8 *arg0) {
    s32 temp_a0;

    u8 temp_v1;

    temp_v1 = FIELD(F2_D_0024B1F4, u8, 2);
    if ((temp_v1 != 1) && (temp_v1 != 0)) {
        if (FIELD(arg0, u8, 0xC4A) == 0) {
            return 1;
        }
        return 0;
    }
    if (func_00634640((DrawObjFull *) F2_D_0024B1F4, 0) == 0) {
        temp_a0 = FIELD(F2_D_0024B1F4, s32, 0xBB8);
        if (!(temp_a0 & 0x400)) {
            if ((FIELD(F2_D_0024B1F4, u8, 0x54B) == 0xA) || (temp_a0 & 8)) {
                goto block_7;
            }
            return 0;
        }
        return 1;
    }
block_7:
    return 1;
}


u8 F2_func_0069AF10(u8 *arg0) {
    s32 temp_a0;

    u8 temp_v1;

    temp_v1 = FIELD(F2_D_0024B1F4, u8, 2);
    if ((temp_v1 != 1) && (temp_v1 != 0)) {
        return FIELD(arg0, u8, 0xC4A);
    }
    if (func_00634640((DrawObjFull *) F2_D_0024B1F4, 0) == 0) {
        temp_a0 = FIELD(F2_D_0024B1F4, s32, 0xBB8);
        if (!(temp_a0 & 0x400)) {
            if ((FIELD(F2_D_0024B1F4, u8, 0x54B) != 0xA) && !(temp_a0 & 8)) {
                return 1;
            }
            return 0;
        }

        return 0;
    }
    return 0;
}


void F2_func_0069AFA0(Thing *arg0) {
    arg0->unk54A = 7;
    arg0->unkC94 |= 0x201;
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x40;
    case 0:
        arg0->unkC82 = 1;
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            arg0->act[2] = 1;
            arg0->parts[0x21] |= 1;
            func_0055C520(arg0);
            F2_func_0069F480(arg0, 0xE, 0, 14.0f, 10.0f);
        }
        FIELD(arg0, s8, 0xD87) -= 1;
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        if (!(arg0->layers[0].unk0 < 20.0f)) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 9, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            arg0->act[2] += 1;
            arg0->pos[1] = 400.0f;
            F2_func_0069F480(arg0, 0x10, 0, 0.0f, 0.0f);
        }
        if (!(arg0->layers[0].unk0 < 26.0f)) {
            arg0->unkBA5 = 1;
            arg0->unk54A = 1;
            arg0->unk32 = 0xFF;
        }
        break;
    case 3:
        arg0->unk32 = 0xFF;
        if (func_0055C030(arg0, 1.0f) == 0) {
            if (F2_func_0069F7A0(arg0, 24.0f) != 0) {
                goto block_19;
            }
        } else {
block_19:
            arg0->act[0] = 1;
            arg0->act[1] = 8;
            arg0->act[2] = 0xFF;
            arg0->act[3] = 0;
        }
        break;
    }
}


void F2_func_0069B1C0(Thing *arg0) {
    u8 frame[0x80];
    Vec3 v;

    f32 temp_f1;

    arg0->unk54A = 7;
    arg0->unk32 = 0xFF;
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->unkC36 = 0x40;
    case 0:
        arg0->act[2] = 1;
        FIELD(arg0, u8, 0xD82) = 0;
        arg0->parts[0x21] |= 1;
        arg0->unkC = (s16)(0x3C / (s32)D_0023BF7C);
        FIELD(frame, s32, 0x68) = 0x41D80000;
        FIELD(frame, f32, 0x60) = 0.0f;
        FIELD(frame, s32, 0x64) = 0;
        func_00340310(arg0->rot[0], arg0->rot[1], arg0->rot[2], (f32 *)(frame + 0x20));
        func_001913A0(&v.x, (const f32 *)(frame + 0x60), (const f32 *)(frame + 0x20));
        FIELD(arg0, f32, 0xD24) = (f32)FIELD(&v.x, f32, 0);
        FIELD(arg0, s32, 0xD28) = (s32)FIELD(&v.x, s32, 4);
        FIELD(arg0, f32, 0xD2C) = (f32)FIELD(&v.x, f32, 8);
        FIELD(arg0, s32, 0xD28) = 0;
        arg0->unkCC = -(v.x / 50.0f);
        arg0->unkD0 = -1.5f;
        arg0->unkD4 = -(v.z / 50.0f);
        F2_func_0069F480(arg0, 0xE, 0, 0.0f, 10.0f);
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkC--;
        if (arg0->unkC < 0) {
            arg0->act[2] += 1;
            F2_func_0069F480(arg0, 0x11, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        if ((s8)arg0->layers[0].unk8[5] & 0x40) {
            FIELD(arg0, u8, 0xD82) = 0;
            switch (FIELD(arg0, u8, 0xD82)) {
            case 3:
                arg0->act[0] = 3;
                arg0->act[1] = 3;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                func_006057B0(arg0, arg0->unkC24);
                break;
            case 1:
                arg0->unk32 = 0xFF;
                arg0->act[0] = 4;
                arg0->act[1] = 0;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                arg0->unkC2E = 0;
                func_006352B0((DrawObjFull *) F2_D_0024B1F0);
                break;
            case 2:
                arg0->act[0] = 3;
                arg0->act[1] = 4;
                arg0->act[2] = 0xFF;
                arg0->act[3] = 0;
                arg0->unk32 = 0xFF;
                func_006057B0(arg0, arg0->unkC24);
                break;
            default:
                arg0->act[2] += 1;
                arg0->pos[1] = 0.0f;
                F2_func_0069F480(arg0, 0x10, 0, 0.0f, 0.0f);
                func_0055C4B0(arg0);
                break;
            }
        }
        arg0->unkBA5 = 1;
        arg0->unk54A = 1;
        temp_f1 = arg0->layers[0].unk0;
        if (!(temp_f1 < 18.0f) && (temp_f1 <= 32.0f)) {
            arg0->rot[1] += (s16)(func_00605690(arg0, arg0->unkC44, (s32)((s64)(arg0->unkBDA * 0x19000000000000) >> 0x30), 0x9FF6, 1));
        }
        break;
    case 3:
        if (func_0055C030(arg0, 1.0f) == 0) {
            if (F2_func_0069F7A0(arg0, 24.0f) != 0) {
                goto block_26;
            }
        } else {
block_26:
            F2_func_0069E9E0((Npc *) arg0, 0);
        }
        break;
    }
}


void F2_func_0069B9C0(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        if (F2_D_0073C536 != (u16)arg0->layers[0].frame) {
            func_0055C520(arg0);
            F2_func_0069F480(arg0, 3, 0, 0.0f, 10.0f);
        } else {
            func_0055C030(arg0, 1.0f);
        }
        arg0->unkC = (s16)(0x78 / (s32)D_0023BF7C);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3B;
        }
        arg0->act[2] = 1;
        break;
    case 1:
        func_0055C030(arg0, 1.0f);
        arg0->unkC--;
        if (arg0->unkC <= 0) {
            arg0->act[2] += 1;
            arg0->parts[0x21] |= 1;
            F2_func_0069F480(arg0, 4, 0, 0.0f, 10.0f);
            func_0055C4B0(arg0);
        }
        break;
    case 2:
        if (func_0055C030(arg0, 1.0f) == 0) {
            if (F2_func_0069F7A0(arg0, 34.0f) != 0) {
                goto block_17;
            }
        } else {
block_17:
            F2_func_0069E9E0((Npc *) arg0, 0);
        }
        break;
    }
}


s32 F2_func_0069C390(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u8 frame[0x60];
    f32 temp_f0;
    f32 temp_f0_2;
    s32 temp_v1_3;
    s32 var_v0;
    s32 temp_lo1;
    s32 temp_a1;
    u32 temp_v1_2;
    u32 var_a0;
    u32 var_a2;
    s32 temp_v1;

    FIELD((frame + 0x50), f32, 0) = FIELD(arg1, f32, 0);
    FIELD((frame + 0x50), f32, 4) = (f32) FIELD(arg1, f32, 4);
    FIELD((frame + 0x50), f32, 8) = (f32) FIELD(arg1, f32, 8);
    temp_v1 = FIELD(arg0, u8, 0xB);
    if (temp_v1 != 1) {
        if (temp_v1 != 0) {
            return 1;
        }
        F2_D_0024B1E0 = 1;
        FIELD(arg0, u8, 0xB) = (u8) (FIELD(arg0, u8, 0xB) + 1);
        F2_D_0024B1EC = FIELD(arg0, f32, 0x38) - FIELD(frame, f32, 0x50);
        temp_f0 = FIELD(arg0, f32, 0x40) - FIELD(frame, f32, 0x58);
        F2_D_0024B1E8 = temp_f0;
        F2_D_0024B1E4 = func_00341860((F2_D_0024B1EC * F2_D_0024B1EC) + (temp_f0 * temp_f0));
        temp_v1_2 = arg3 & 0xFFFF;
        FIELD(arg0, s32, 0x4E4) = 0;
        FIELD(arg0, s32, 0x4E8) = 0;
        var_a2 = arg2 & 0xFFFF;
        temp_lo1 = (s32) temp_v1_2 / (s32) D_0023BF7C;
        temp_f0_2 = F2_D_0024B1E4 / (f32) ((s32) (temp_v1_2 >> 2) / (s32) D_0023BF7C);
        FIELD(arg0, f32, 0x4EC) = temp_f0_2;
        FIELD(arg0, f32, 0xD2C) = temp_f0_2;
        FIELD(arg0, s16, 0xC) = (s16) temp_lo1;
        temp_a1 = FIELD(arg0, u16, 0x92);
        var_a0 = temp_a1 - var_a2;
        if (temp_a1 < var_a2) {
            var_a0 = var_a2 - temp_a1;
        }
        if (var_a0 >= 0x8001U) {
            var_a0 = 0x10000 - var_a0;
        }
        if (var_a2 < temp_a1) {
            var_a2 += 0x10000;
        }
        if ((u32) (var_a2 - temp_a1) >= 0x8001U) {
            var_v0 = -(s16) (var_a0 / (u32) temp_lo1);
        } else {
            var_v0 = (s16) (var_a0 / (u32) temp_lo1);
        }
        FIELD(arg0, s16, 0x9A) = var_v0;
        func_00346CD0((s16 *)(frame + 0x48), (const f32 *)((u8 *)(u8 *)arg0 + 0x38), (const f32 *)(frame + 0x50));
        FIELD(arg0, s16, 0x96) = FIELD(frame, Rot4, 0x48).v[1];
        goto block_17;
    }
    F2_D_0024B1E0 = 1;
    temp_v1_3 = FIELD(arg0, s16, 0xC) - 1;
    FIELD(arg0, s16, 0xC) = temp_v1_3;
    if (((s16)(temp_v1_3)) <= 0) {
        FIELD(arg0, u8, 0xB) = (u8) (FIELD(arg0, u8, 0xB) + 1);
        FIELD(arg0, u16, 0x92) = arg2;
        return 1;
    }
    FIELD(arg0, f32, 0x4EC) = (f32) FIELD(arg0, f32, 0xD2C);
    FIELD(arg0, u16, 0x92) = (u16) ((s16) FIELD(arg0, u16, 0x92) + FIELD(arg0, s16, 0x9A));
block_17:
    return 0;
}


void F2_func_0069C590(u8 *arg0) {
    FIELD(arg0, s8, 8) = 1;
    FIELD(arg0, s8, 9) = 4;
    FIELD(arg0, s8, 0xA) = 0xFF;
    FIELD(arg0, s8, 0xB) = 0;
    FIELD(arg0, s16, 0x92) = (s16)FIELD(arg0, s16, 0xD78);
}


s32 F2_func_0069C5C0(u8 *arg0) {
    if (FIELD(arg0, f32, 0xD30) != FIELD(arg0, f32, 0xC60)) {
        return 0;
    }
    if (FIELD(arg0, f32, 0xD34) != FIELD(arg0, f32, 0xC64)) {
        return 0;
    }
    return ((FIELD(arg0, f32, 0xD38) != FIELD(arg0, f32, 0xC68)) ? 0 : 1) & 0xFF;
}


s32 F2_func_0069C620(u8 *arg0) {
    f32 temp_f1;
    u16 temp_a1;

    u16 temp_v1;

    temp_a1 = FIELD(arg0, u16, 0xD78);
    temp_v1 = FIELD(arg0, u16, 0x92);
    if ((s32)temp_v1 >= (temp_a1 - 0x2000)) {
        if ((temp_a1 + 0x2000) >= (s32)temp_v1) {
            temp_f1 = FIELD(arg0, f32, 0x40);
            if (!(temp_f1 < (f32)0x5C3) && (temp_f1 <= (f32)0x5E1)) {
                return 1;
            }
        }

        return 0;
    }
    return 0;
}


void F2_func_0069C870(Thing *arg0) {
    f32 var_f12;
    f32 var_f12_2;
    f32 var_f13;
    u16 temp_v1;

    u16 temp_v1_2;

    FIELD(arg0, s8, 0xD89) = 1;
    switch (arg0->act[2]) {
    case 0xFF:
        arg0->act[2] = 1;
        arg0->parts[0x21] |= 1;
        arg0->unkE = (s16)(0x3C / (s32)D_0023BF7C);
        temp_v1 = (u16)arg0->layers[0].frame;
        if ((temp_v1 == 0x64) || (temp_v1 == 0x65)) {
            var_f12 = 58.0f;
            var_f13 = 10.0f;
        } else {
            var_f13 = 20.0f;
            var_f12 = 0.0f;
            arg0->unkE += (s16)((0x3A / (s32)D_0023BF7C));
        }
        F2_func_0069F480(arg0, 0, 0, var_f12, var_f13);
        arg0->unkC36 = 0x3D;
        break;
    case 0:
        arg0->act[2] = 1;
        arg0->parts[0x21] |= 1;
        temp_v1_2 = (u16)arg0->layers[0].frame;
        if (temp_v1_2 != 0x64) {
            if (temp_v1_2 == 0x65) {
                goto block_12;
            }
            var_f12_2 = 0.0f;
        } else {
block_12:
            var_f12_2 = 58.0f;
        }
        F2_func_0069F480(arg0, 0, 0, var_f12_2, 10.0f);
        break;
    case 1:
        F2_D_0024B1FC = func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            F2_func_0069E9E0((Npc *) arg0, 3);
        }
        break;
    }
}


void F2_func_0069CA00(u8 *arg0) {
    ((s16 (*)(u8 *)) F2_D_0073C630[FIELD(arg0, u8, 9)])(arg0);
}


void F2_func_0069CA20(Thing *arg0) {
    switch (arg0->act[2]) {
    case 0xFF:
    case 0:
        arg0->parts[0x21] |= 1;
        F2_func_0069F480(arg0, (arg0->act[1] * 5) + 0xD, 0, 10.0f, 10.0f);
        func_0055C4B0(arg0);
        if (arg0->act[2] == 0xFF) {
            arg0->unkC36 = 0x3C;
        }
        arg0->act[2] = 1;
        break;
    case 1:
        if ((func_0055C030(arg0, 1.0f) != 0) || (F2_func_0069F7A0(arg0, 56.0f) != 0)) {
            arg0->act[2] += 1;
            if (F2_func_0069F7A0(arg0, 56.0f) != 0) {
                arg0->unkD60[4] = 0x3C;
                F2_func_0069E9E0((Npc *) arg0, 1);
                return;
            }
            arg0->unkE = (s16)(0x3C / (s32)D_0023BF7C);
            F2_func_0069F480(arg0, 0, 0, 0.0f, 10.0f);
        }
        break;
    case 2:
        func_0055C030(arg0, 1.0f);
        arg0->unkE--;
        if (arg0->unkE <= 0) {
            arg0->unkD60[4] = 0x3C;
            F2_func_0069E9E0((Npc *) arg0, 1);
        }
        break;
    }
}


void func_0067D7C0(s8 now, s8 prev, s32 a2) {
    s64 temp_a3;
    s64 temp_v1;
    u8 *temp_a3_2;

    u8 *temp_a4;

    temp_a3 = (s8)((s64)prev);
    temp_v1 = (s8)((s64)now);
    if (temp_v1 != temp_a3) {
        if (temp_v1 >= 0) {
            temp_a4 = (u8 *)D_00395720 + ((temp_v1 & 0x1F) << 6);
            if (temp_a4 != NULL) {
                if (FIELD(temp_a4, s8, 0) == 0) {
                    return;
                }
                FIELD(temp_a4, u8, 0x19) = (u8)(FIELD(temp_a4, u8, 0x19) | ((1 << (a2 & 0xFF & 3)) & 0xFF));
                goto block_7;
            }
        } else {
block_7:
            if ((temp_a3 >= 0) && (temp_a3_2 = (u8 *)D_00395720 + ((temp_a3 & 0x1F) << 6), (temp_a3_2 != NULL))) {
                if (FIELD(temp_a3_2, s8, 0) == 0) {
                    return;
                }
                FIELD(temp_a3_2, u8, 0x19) = (u8)(FIELD(temp_a3_2, u8, 0x19) & (~(1 << (a2 & 0xFF & 3)) & 0xFF));
            }
        }
    }
}


void func_0067C6E0(void) {
    s32 var_s1;

    u8 *var_s0;

    if (F2_D_0024B19C != 0) {
        func_0067C1A0();
        F2_func_0068C5B0();
        F2_D_0024B19C = 0;
    }
    if (D_0023BF50 != 0) {
        var_s1 = 0;
        var_s0 = F2_D_00397B20;
        do {
            if ((s8)FIELD(var_s0, u8, 0) != 0) {
                FIELD(var_s0, s8, 3) = func_0067D8B0(FIELD(var_s0, s8, 1), FIELD(var_s0, s8, 2));
            }
            var_s1 += 1;
            var_s0 += 4;
        } while (var_s1 < 8);
    }
}


void func_0067B890(u8 *arg0, s32 arg1) {
    u8 frame[0x130];
    Vec3 v;
    f32 temp_f20;
    f32 temp_f21;
    s32 temp_s2;
    s32 var_s3;
    u8 *temp_a1;
    u8 *temp_s1;

    u8 *temp_v0;

    FIELD((frame + 0xB0), u128, 0) = (u128)FIELD(D_006E5800, u128, 0);
    FIELD((frame + 0xB0), u128, 0x10) = (u128)FIELD(D_006E5800, u128, 0x10);
    if (arg0 != NULL) {
        if (FIELD(arg0, s8, 0) == 0) {
            return;
        }
        temp_f21 = 50.0f * (f32)FIELD(arg0, s8, 0x1D);
        temp_f20 = 50.0f * (f32)FIELD(arg0, s8, 0x1F);
        func_0067B070(&v.x, arg0);
        var_s3 = 0;
        do {
            func_00340310(0, FIELD(arg0, u16, 0x14) << 0xE, 0, (f32 *)(frame + 0xD0));
            temp_s2 = var_s3 * 8;
            temp_v0 = (u8 *)(temp_s2 + (s32)frame);
            temp_s1 = (u8 *)temp_v0 + 0xB0;
            FIELD(frame, f32, 0x120) = temp_f21 * FIELD(temp_v0, f32, 0xB0);
            FIELD(frame, s32, 0x124) = 0;
            FIELD(frame, f32, 0x128) = temp_f20 * FIELD(temp_s1, f32, 4);
            func_00191410((f32 *)(frame + 0x120), (const f32 *)(frame + 0xD0));
            temp_a1 = (u8 *)(arg1 + temp_s2);
            var_s3 += 1;
            FIELD(temp_a1, s32, 0) = (s32)(v.x + FIELD(frame, f32, 0x120) + (10.0f * FIELD(temp_v0, f32, 0xB0)));
            FIELD(temp_a1, s32, 4) = (s32)(v.z + FIELD(frame, f32, 0x128) + (10.0f * FIELD(temp_s1, f32, 4)));
        } while (var_s3 < 4);
    }
}


void func_0067C1A0(void) {
    DrawObjFull *var_v1;
    s32 var_a0;
    s32 var_a3;
    u32 var_a6;
    u8 *temp_a2;

    u8 *temp_a1;

    var_a3 = 0;
    var_v1 = D_00476DD0;
    var_a0 = 0 << 6;
    do {
        temp_a2 = &(*D_00395720)[var_a0];
        if ((s8)FIELD(temp_a2, u8, 0) != 0) {
            FIELD(temp_a2, s8, 0x19) = 0;
        }
        var_a3 += 1;
        var_a0 = var_a3 << 6;
    } while (var_a3 < 0x10);
    var_a6 = 0;
    while (var_a6 < (u32)D_0023BE14) {
        if ((var_v1->active != 0) && (var_v1->unkBA0 & 0x01000000)) {
            if ((s32)var_v1->unkCB0 > 0) {
                temp_a1 = (u8 *)D_00395720 + ((var_v1->unkCB0 & 0x1F) << 6);
                FIELD(temp_a1, u8, 0x19) = (u8)(FIELD(temp_a1, u8, 0x19) | ((1 << var_a6) & 0xFF));
            }
        }
        var_a6 += 1;
        var_v1 = (DrawObjFull *)((u8 *)var_v1 + 0x1100);
    }
}


void func_0067BA30(u8 *arg0, s32 arg1, s32 arg2) {
    u8 frame[0x150];
    Vec3 v;
    f32 temp_f20;
    f32 temp_f21;
    s32 temp_s1;
    s32 var_s2;
    u8 *temp_a1;
    u8 *temp_a2;
    u8 *temp_a3;
    u8 *temp_s0;

    u8 *temp_v0;

    FIELD((frame + 0xD0), u128, 0) = (u128)FIELD(D_006E5820, u128, 0);
    FIELD((frame + 0xD0), u128, 0x10) = (u128)FIELD(D_006E5820, u128, 0x10);
    FIELD(frame, u128, 0xC0) = FIELD(D_006E5840, u128, 0);
    FIELD(frame, u128, 0xB0) = FIELD(D_006E5850, u128, 0);
    if (arg0 != NULL) {
        if (FIELD(arg0, s8, 0) == 0) {
            return;
        }
        temp_f21 = 50.0f * (f32)FIELD(arg0, s8, 0x1D);
        temp_f20 = 50.0f * (f32)FIELD(arg0, s8, 0x1F);
        func_0067B070(&v.x, arg0);
        var_s2 = 0;
        do {
            func_00340310(0, FIELD(arg0, u16, 0x14) << 0xE, 0, (f32 *)(frame + 0xF0));
            temp_s1 = var_s2 * 8;
            temp_v0 = (u8 *)(temp_s1 + (s32)frame);
            temp_s0 = (u8 *)temp_v0 + 0xD0;
            FIELD(frame, f32, 0x140) = temp_f21 * FIELD(temp_v0, f32, 0xD0);
            FIELD(frame, s32, 0x144) = 0;
            FIELD(frame, f32, 0x148) = temp_f20 * FIELD(temp_s0, f32, 4);
            func_00191410((f32 *)(frame + 0x140), (const f32 *)(frame + 0xF0));
            temp_a3 = (u8 *)(arg1 + temp_s1);
            temp_a2 = (u8 *)(arg2 + temp_s1);
            temp_a1 = (u8 *)((var_s2 * 4) + (s32)frame);
            var_s2 += 1;
            FIELD(temp_a3, s32, 0) = (s32)(v.x + FIELD(frame, f32, 0x140) + (10.0f * FIELD(temp_v0, f32, 0xD0)));
            FIELD(temp_a3, s32, 4) = (s32)(v.z + FIELD(frame, f32, 0x148) + FIELD(temp_a1, f32, 0xC0));
            FIELD(temp_a2, s32, 0) = (s32)(v.x + FIELD(frame, f32, 0x140) + FIELD(temp_a1, f32, 0xB0));
            FIELD(temp_a2, s32, 4) = (s32)(v.z + FIELD(frame, f32, 0x148) + (10.0f * FIELD(temp_s0, f32, 4)));
        } while (var_s2 < 4);
    }
}


void func_0067BC50(u8 *arg0, s32 arg1) {
    u8 frame[0x110];
    Vec3 v;
    f32 temp_f20;
    f32 temp_f21;
    s32 temp_s0;
    s32 var_s3;
    u8 *temp_a1;

    u8 *temp_v0;

    FIELD((frame + 0x90), u128, 0) = (u128)FIELD(D_006E5860, u128, 0);
    FIELD((frame + 0x90), u128, 0x10) = (u128)FIELD(D_006E5860, u128, 0x10);
    if (arg0 != NULL) {
        if (FIELD(arg0, s8, 0) == 0) {
            return;
        }
        temp_f21 = 50.0f * (f32)FIELD(arg0, s8, 0x1D);
        temp_f20 = 50.0f * (f32)FIELD(arg0, s8, 0x1F);
        func_0067B070(&v.x, arg0);
        var_s3 = 0;
        do {
            func_00340310(0, FIELD(arg0, u16, 0x14) << 0xE, 0, (f32 *)(frame + 0xB0));
            temp_s0 = var_s3 * 8;
            temp_v0 = (u8 *)(temp_s0 + (s32)frame);
            FIELD(frame, f32, 0x100) = temp_f21 * FIELD(temp_v0, f32, 0x90);
            FIELD(frame, s32, 0x104) = 0;
            FIELD(frame, f32, 0x108) = temp_f20 * FIELD(((u8 *)temp_v0 + 0x90), f32, 4);
            func_00191410((f32 *)(frame + 0x100), (const f32 *)(frame + 0xB0));
            var_s3 += 1;
            temp_a1 = (u8 *)(arg1 + temp_s0);
            FIELD(temp_a1, s32, 0) = (s32)(v.x + FIELD(frame, f32, 0x100));
            FIELD(temp_a1, s32, 4) = (s32)(v.z + FIELD(frame, f32, 0x108));
        } while (var_s3 < 4);
    }
}


void func_0067FC90(u8 n) {
    s32 temp_a2;

    temp_a2 = n & 0xFF;
    if ((temp_a2 < 4) && (FIELD((D_003AD380 + (temp_a2 * 0x688)), u16, 0) != 0)) {
        D_003062BE[0] = (s8)n;
    }
}


void func_0067FCD0(u8 i) {
    u8 frame[0xB0];
    s32 temp_s0;
    u8 *temp_s2;
    u8 *temp_s4;

    u8 *temp_v1;

    temp_s2 = D_003AD380 + (*D_003062BE * 0x688);
    if (*D_003062BE >= 0) {
        temp_s0 = i & 0xFF;
        if (FIELD(temp_s2, u16, 0) == 0) {
            return;
        }
        temp_v1 = (temp_s0 * 0x34) + temp_s2;
        if (!(FIELD(temp_v1, f32, 0x30) <= 0.0f)) {
            func_0067FE20(i);
            temp_s4 = (u8 *)temp_s2 + (temp_s0 * 0x34);
            memcpy((frame + 0x70), (u8 *)temp_s4 + 4, 0x10);
            memcpy((frame + 0x80), (u8 *)temp_s4 + 0x14, 0x10);
            memcpy((frame + 0x90), (u8 *)temp_s4 + 0x24, 0xC);
            FIELD(frame, f32, 0x9C) = FIELD(temp_v1, f32, 0x30);
            FIELD(frame, f32, 0xA0) = FIELD(temp_s4, f32, 0x34);
            FIELD((D_00712320 + (temp_s0 * 4)), u8 *, 0) = func_00680D00((frame + 0x70), 0, 1);
            FIELD(temp_s2, s32, 0x684) = (s32)(FIELD(temp_s2, s32, 0x684) | (1 << temp_s0));
        }
    }
}


void func_0067FE20(u8 i) {
    u8 *temp_a0;

    u8 *temp_s0;

    temp_a0 = FIELD((D_00712320 + ((i & 0xFF) * 4)), u8 *, 0);
    temp_s0 = D_003AD380 + (*D_003062BE * 0x688);
    if (temp_a0 != NULL) {
        func_00680CA0(temp_a0);
    }
    FIELD(temp_s0, s32, 0x684) = (s32)(FIELD(temp_s0, s32, 0x684) & ~(1 << (i & 0xFF)));
}


void func_00680410(Thing *t, f32 *pos) {
    u8 frame[0x70];
    u128 *var_a1;
    s32 var_v1;
    u8 *var_a0;

    u8 *temp_v0;

    var_v1 = 3;
    var_a0 = F2_D_0072DA40;
    var_a1 = (u128 *)(frame + 0x30);
    do {
        var_v1 -= 1;
        *var_a1 = FIELD(var_a0, u128, 0);
        var_a0 += 0x10;
        var_a1 = (u128 *)((u8 *)var_a1 + 0x10);
    } while (var_v1 > 0);
    FIELD(var_a1, f32, 0) = (f32)FIELD(var_a0, f32, 0);
    if (func_001B6980(0xAE) == 0) {
        FIELD((frame + 0x50), f32, 0) = (f32)FIELD(pos, f32, 0);
        FIELD((frame + 0x50), f32, 4) = (f32)FIELD(pos, f32, 4);
        FIELD((frame + 0x50), f32, 8) = (f32)FIELD(pos, f32, 8);
        temp_v0 = func_00543800(NULL, func_005A7D70);
        if (temp_v0 != NULL) {
            FIELD(temp_v0, u8 *, 0x28) = func_00680D00((frame + 0x30), t->pad175, 0);
            FIELD(temp_v0, Thing *, 0x24) = t;
        }
    }
}


void func_00681820(s8 i) {
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f0_5;
    f32 var_f0_6;
    f32 var_f12;
    f32 var_f1;
    f32 var_f1_10;
    f32 var_f1_11;
    f32 var_f1_12;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f1_6;
    f32 var_f1_7;
    f32 var_f1_8;
    f32 var_f1_9;
    f32 var_f20;
    s32 *temp_s1;
    s32 temp_a1_2;
    s32 temp_v1;
    s64 temp_a1;
    u16 temp_a0;
    u16 temp_v1_8;
    u8 temp_v1_10;
    u8 temp_v1_11;
    u8 temp_v1_12;
    u8 temp_v1_13;
    u8 temp_v1_14;
    u8 temp_v1_15;
    u8 temp_v1_16;
    u8 temp_v1_17;
    u8 temp_v1_18;
    u8 temp_v1_19;
    u8 temp_v1_20;
    u8 temp_v1_2;
    u8 temp_v1_3;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 temp_v1_6;
    u8 temp_v1_7;
    u8 temp_v1_9;
    u8 *temp_s0;

    u8 *temp_s2;

    temp_a1 = (s8)((s64)i);
    temp_s0 = FIELD((D_0035FE60 + (temp_a1 * 8)), u8 *, 0);
    if (temp_s0 != NULL) {
        temp_s1 = &D_007122A0[temp_a1 & 0x1F];
        temp_v1 = *temp_s1;
        if (temp_v1 != 0) {
            temp_a0 = FIELD(temp_s0, u16, 0x32);
            temp_s2 = (u8 *)(temp_v1 + 4);
            if (temp_a0 == 0xFFFF) {
                FIELD(temp_s2, f32, 0x20) = (f32)FIELD(temp_s0, f32, 8);
                FIELD(temp_s2, f32, 0x24) = (f32)FIELD(temp_s0, f32, 0xC);
                FIELD(temp_s2, f32, 0x28) = (f32)FIELD(temp_s0, f32, 0x10);
                func_005E5B80((const f32 *)((u8 *)temp_s2 + 0x20), (u8 *)(*temp_s1 + 1), 0xFF);
                FIELD(temp_s2, f32, 0x30) = (f32)FIELD(temp_s0, f32, 0x20);
                temp_v1_2 = FIELD(temp_s0, u8, 0x24);
                if ((s32)temp_v1_2 >= 0) {
                    var_f1 = (f32)temp_v1_2;
                } else {
                    var_f1 = 2.0f * (f32)((temp_v1_2 >> 1) | (temp_v1_2 & 1));
                }
                FIELD(temp_v1, f32, 4) = (f32)(var_f1 / 255.0f);
                temp_v1_3 = FIELD(temp_s0, u8, 0x25);
                if ((s32)temp_v1_3 >= 0) {
                    var_f1_2 = (f32)temp_v1_3;
                } else {
                    var_f1_2 = 2.0f * (f32)((temp_v1_3 >> 1) | (temp_v1_3 & 1));
                }
                FIELD(temp_s2, f32, 4) = (f32)(var_f1_2 / 255.0f);
                temp_v1_4 = FIELD(temp_s0, u8, 0x26);
                if ((s32)temp_v1_4 >= 0) {
                    var_f1_3 = (f32)temp_v1_4;
                } else {
                    var_f1_3 = 2.0f * (f32)((temp_v1_4 >> 1) | (temp_v1_4 & 1));
                }
                FIELD(temp_s2, f32, 8) = (f32)(var_f1_3 / 255.0f);
                temp_v1_5 = FIELD(temp_s0, u8, 0x28);
                if ((s32)temp_v1_5 >= 0) {
                    var_f1_4 = (f32)temp_v1_5;
                } else {
                    var_f1_4 = 2.0f * (f32)((temp_v1_5 >> 1) | (temp_v1_5 & 1));
                }
                FIELD(temp_s2, f32, 0x10) = (f32)(var_f1_4 / 255.0f);
                temp_v1_6 = FIELD(temp_s0, u8, 0x29);
                if ((s32)temp_v1_6 >= 0) {
                    var_f1_5 = (f32)temp_v1_6;
                } else {
                    var_f1_5 = 2.0f * (f32)((temp_v1_6 >> 1) | (temp_v1_6 & 1));
                }
                FIELD(temp_s2, f32, 0x14) = (f32)(var_f1_5 / 255.0f);
                temp_v1_7 = FIELD(temp_s0, u8, 0x2A);
                if ((s32)temp_v1_7 >= 0) {
                    var_f1_6 = (f32)temp_v1_7;
                } else {
                    var_f1_6 = 2.0f * (f32)((temp_v1_7 >> 1) | (temp_v1_7 & 1));
                }
                FIELD(temp_s2, f32, 0x18) = (f32)(var_f1_6 / 255.0f);
                FIELD(temp_s2, f32, 0x2C) = (f32)FIELD(temp_s0, f32, 0x2C);
                if (FIELD(temp_s0, s8, 1) == 0) {
                    goto block_66;
                }
            } else {
                temp_v1_8 = FIELD(temp_s0, u16, 2);
                var_f20 = (f32)(temp_a0 - temp_v1_8);
                if (var_f20 == 0.0f) {
                    var_f12 = 1.0f;
                } else {
                    var_f12 = (f32)(D_0035FFD0.frames - temp_v1_8) / var_f20;
                }
                func_003415E0((Vec3 *)((u8 *)temp_s0 + 8), (f32 *)((u8 *)temp_s0 + 0x14), (Vec3 *)((u8 *)temp_s0 + 0x38), (Vec3 *)((u8 *)temp_s2 + 0x20), var_f12);
                func_005E5B80((const f32 *)((u8 *)temp_s2 + 0x20), (u8 *)(*temp_s1 + 1), 0xFF);
                if (D_00306590.unkC != 0) {
                    var_f20 /= 2.0f;
                }
                if (!(var_f20 <= 1.0f)) {
                    FIELD(temp_s2, f32, 0x30) += ((FIELD(temp_s0, f32, 0x50) - FIELD(temp_s0, f32, 0x20)) / var_f20);
                    temp_v1_9 = FIELD(temp_s0, u8, 0x55);
                    if ((s32)temp_v1_9 >= 0) {
                        var_f1_7 = (f32)temp_v1_9;
                    } else {
                        var_f1_7 = 2.0f * (f32)((temp_v1_9 >> 1) | (temp_v1_9 & 1));
                    }
                    temp_v1_10 = FIELD(temp_s0, u8, 0x25);
                    if ((s32)temp_v1_10 >= 0) {
                        var_f0 = (f32)temp_v1_10;
                    } else {
                        var_f0 = 2.0f * (f32)((temp_v1_10 >> 1) | (temp_v1_10 & 1));
                    }
                    temp_v1_11 = FIELD(temp_s0, u8, 0x56);
                    if ((s32)temp_v1_11 >= 0) {
                        var_f1_8 = (f32)temp_v1_11;
                    } else {
                        var_f1_8 = 2.0f * (f32)((temp_v1_11 >> 1) | (temp_v1_11 & 1));
                    }
                    temp_v1_12 = FIELD(temp_s0, u8, 0x26);
                    if ((s32)temp_v1_12 >= 0) {
                        var_f0_2 = (f32)temp_v1_12;
                    } else {
                        var_f0_2 = 2.0f * (f32)((temp_v1_12 >> 1) | (temp_v1_12 & 1));
                    }
                    temp_v1_13 = FIELD(temp_s0, u8, 0x54);
                    if ((s32)temp_v1_13 >= 0) {
                        var_f1_9 = (f32)temp_v1_13;
                    } else {
                        var_f1_9 = 2.0f * (f32)((temp_v1_13 >> 1) | (temp_v1_13 & 1));
                    }
                    temp_v1_14 = FIELD(temp_s0, u8, 0x24);
                    if ((s32)temp_v1_14 >= 0) {
                        var_f0_3 = (f32)temp_v1_14;
                    } else {
                        var_f0_3 = 2.0f * (f32)((temp_v1_14 >> 1) | (temp_v1_14 & 1));
                    }
                    FIELD(temp_v1, f32, 4) = (f32)(FIELD(temp_v1, f32, 4) + (((var_f1_9 - var_f0_3) / 255.0f) / var_f20));
                    FIELD(temp_s2, f32, 4) = (f32)(FIELD(temp_s2, f32, 4) + (((var_f1_7 - var_f0) / 255.0f) / var_f20));
                    FIELD(temp_s2, f32, 8) = (f32)(FIELD(temp_s2, f32, 8) + (((var_f1_8 - var_f0_2) / 255.0f) / var_f20));
                    temp_v1_15 = FIELD(temp_s0, u8, 0x59);
                    if ((s32)temp_v1_15 >= 0) {
                        var_f1_10 = (f32)temp_v1_15;
                    } else {
                        var_f1_10 = 2.0f * (f32)((temp_v1_15 >> 1) | (temp_v1_15 & 1));
                    }
                    temp_v1_16 = FIELD(temp_s0, u8, 0x29);
                    if ((s32)temp_v1_16 >= 0) {
                        var_f0_4 = (f32)temp_v1_16;
                    } else {
                        var_f0_4 = 2.0f * (f32)((temp_v1_16 >> 1) | (temp_v1_16 & 1));
                    }
                    temp_v1_17 = FIELD(temp_s0, u8, 0x5A);
                    if ((s32)temp_v1_17 >= 0) {
                        var_f1_11 = (f32)temp_v1_17;
                    } else {
                        var_f1_11 = 2.0f * (f32)((temp_v1_17 >> 1) | (temp_v1_17 & 1));
                    }
                    temp_v1_18 = FIELD(temp_s0, u8, 0x2A);
                    if ((s32)temp_v1_18 >= 0) {
                        var_f0_5 = (f32)temp_v1_18;
                    } else {
                        var_f0_5 = 2.0f * (f32)((temp_v1_18 >> 1) | (temp_v1_18 & 1));
                    }
                    temp_v1_19 = FIELD(temp_s0, u8, 0x58);
                    if ((s32)temp_v1_19 >= 0) {
                        var_f1_12 = (f32)temp_v1_19;
                    } else {
                        var_f1_12 = 2.0f * (f32)((temp_v1_19 >> 1) | (temp_v1_19 & 1));
                    }
                    temp_v1_20 = FIELD(temp_s0, u8, 0x28);
                    if ((s32)temp_v1_20 >= 0) {
                        var_f0_6 = (f32)temp_v1_20;
                    } else {
                        var_f0_6 = 2.0f * (f32)((temp_v1_20 >> 1) | (temp_v1_20 & 1));
                    }
                    FIELD(temp_s2, f32, 0x10) += (((var_f1_12 - var_f0_6) / 255.0f) / var_f20);
                    FIELD(temp_s2, f32, 0x14) += (((var_f1_10 - var_f0_4) / 255.0f) / var_f20);
                    FIELD(temp_s2, f32, 0x18) += (((var_f1_11 - var_f0_5) / 255.0f) / var_f20);
                    FIELD(temp_s2, f32, 0x2C) += ((FIELD(temp_s0, f32, 0x5C) - FIELD(temp_s0, f32, 0x2C)) / var_f20);
                    if (FIELD(temp_s0, s8, 1) == 0) {
block_66:
                        FIELD(temp_s2, f32, 0x2C) = 0.0f;
                    }
                }
            }
            temp_a1_2 = *temp_s1;
            if (FIELD(temp_a1_2, u8, 2) == 2) {
                FIELD(D_0023BF58, u8, 1) = (u8)FIELD(temp_a1_2, u8, 1);
                memcpy((void *)(D_0023BF58 + 4), temp_s2, 0x34);
            }
        }
    }
}


void func_00684FC0(u8 *data, s32 kind, s32 slot) {
    u8 **var_v1;

    u8 *var_a0;

    var_a0 = data;
    if (kind == 0) {
        var_v1 = &D_00719EB8[slot];
        D_00719ECC[slot] = (s32 *) &var_a0[FIELD(var_a0, s32, 0x10)];
        var_a0 = &var_a0[FIELD(var_a0, s32, 0x14)];
    } else {
        var_v1 = &D_00719EE0[slot];
    }
    *var_v1 = var_a0;
    if (slot != 4) {
        F2_D_007604F4[FIELD(((u8 *)&D_00476DD0->kind + (slot * 0x1100)), u8, 0)] = (u8)slot;
    }
}


void func_00687420(void *s, s32 ch) {
    DrawObjFull *var_s4;
    s16 *temp_v1_6;
    s16 temp_s3;
    s16 temp_v0_5;
    s16 temp_v1;
    s16 temp_v1_3;
    s16 temp_v1_4;
    s16 temp_v1_5;
    s16 var_v0;
    s32 temp_hi;
    s32 temp_v0;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s3;
    s32 var_s5;
    s64 var_s2;
    s8 temp_v0_3;
    s8 temp_v0_6;
    s8 var_a0;
    u8 *temp_s2;
    u8 *temp_s3_2;
    u8 *temp_s3_3;
    u8 *temp_s4;
    u8 *var_a1;
    u8 temp_v1_2;

    u8 *temp_v0_2;

    var_s4 = FIELD(s, DrawObjFull *, 0x5C);
    temp_v1 = FIELD(s, s16, 2);
    switch (temp_v1) {
    case 0:
        FIELD(s, s16, 2) = 1;
        var_a0 = 0;
        var_a1 = FIELD(s, u8 *, 0x14);
loop_7:
        temp_v1_2 = *var_a1;
        var_a1 += 1;
        if (temp_v1_2 != 0) {
            if (temp_v1_2 == 0xA) {
                var_a0 += 1;
            }
            goto loop_7;
        }
        FIELD(s, s8, 0x69) = var_a0;
        FIELD(s, s8, 0x68) = 0;
        var_s4->unk1075 = FIELD(s, s8, 0x92);
    case 1:
        FIELD(s, s8, 0xA) = 8;
        FIELD(s, u8, 0xC) = 0;
        FIELD(s, s16, 2) = 2;
        FIELD(s, s8, 0xB) = 0;
        FIELD(s, s16, 0xE) = 0;
        FIELD(s, s16, 4) = (s16)FIELD(s, s16, 6);
        memset((u8 *)(u8 *)s + 0x18, 0, 0x40);
        FIELD(s, s16, 0x10) = func_006873E0(func_006873A0(FIELD(s, u8 *, 0x14), (s32)FIELD(s, s8, 0x68)));
        temp_v1_3 = FIELD(s, s16, 0x10);
        temp_v0 = temp_v1_3 * 0xA;
        FIELD(s, s16, 0x5A) = (s16)(0x140 - ((temp_v0 < 0) ? (s64)((s32)(temp_v0 + 1) >> 1) : (s64)(temp_v1_3 * 0xA00000000) >> 0x21));
        func_001B88D0(FIELD(s, DrawObjFull *, 0x5C), ch ^ 1, (s32)FIELD(s, s16, 0x58));
        temp_s2 = FIELD(s, u8 *, 0x14);
        FIELD(s, s16, 0x62) = 0;
        memset((u8 *)(u8 *)s + 0x72, 0, 0x20);
        var_s3 = 0;
        while (var_s3 < FIELD(s, s16, 0x10)) {
            if (func_00687A80(*temp_s2) == 0) {
                var_s3 += 2;
            } else {
                var_s3 += 1;
            }
            FIELD(s, s16, 0x62) += 1;
        }
        temp_v1_4 = FIELD(s, s16, 0x62);
        if (temp_v1_4 >= 3) {
            var_s4 = FIELD(s, DrawObjFull *, 0x5C);
            var_s2 = 0;
            if ((var_s4 != NULL) && (FIELD(var_s4, s32, 0xDC8) != 0)) {
                FIELD(s, s8, 0x65) = (s8)(s32)(D_00239CF0 * (f32)temp_v1_4);
                if (FIELD(s, s8, 0x67) == 0) {
                    var_s2 = FIELD(s, s8, 0x65) + (func_001ADEF0(1) & 0xFFFF & 1);
                } else {
                    FIELD(s, s8, 0x65) = 0;
                    var_s2 = (s8)(0);
                }
            }
loop_30:
            if (var_s2 != 0) {
                temp_s3 = FIELD(s, s16, 0x62);
                if (temp_s3 >= 2) {
                    temp_hi = (s32)(func_001ADEF0(1) & 0xFFFF) % temp_s3;
                    if ((temp_hi != 0) && (temp_hi < temp_s3)) {
                        temp_v0_2 = (u8 *)(u8 *)s + temp_hi;
                        var_s2 -= 1;
                        if (FIELD(temp_v0_2, s8, 0x72) == 0) {
                            FIELD(temp_v0_2, s8, 0x72) = 1;
                        }
                    }
                    goto loop_30;
                }
            }
        }
        FIELD(s, s8, 0x66) = 0;
    case 2:
        var_s4->unkFAB = 1;
        temp_v0_3 = FIELD(s, s8, 0xA) - 1;
        FIELD(s, s8, 0xA) = temp_v0_3;
        if ((s8)(s64)temp_v0_3 < 0) {
            FIELD(s, s16, 2) = 3;
            FIELD(s, s8, 0xA) = 0;
            FIELD(s, u8, 0xC) = 0x80;
        } else {
            FIELD(s, u8, 0xC) += 0x10;
            if ((s32)FIELD(s, u8, 0xC) >= 0x81) {
                FIELD(s, u8, 0xC) = 0x80;
            }
        }
    default:
block_46:
        FIELD(s, s8, 0xB) -= 1;
        var_s2_2 = 0;
        if (FIELD(s, s8, 0xB) < 0) {
            FIELD(s, s8, 0xB) = 0;
            var_s2_2 = 1;
        }
        func_001B38B0((u8 *)(u8 *)s + 0x18);
        if (var_s2_2 != 0) {
            memset((u8 *)(u8 *)s + 0x18, 0, 0x40);
            temp_s3_2 = FIELD(s, u8 *, 0x14);
            memcpy((u8 *)(u8 *)s + 0x18, (u8 *)(u8 *)s + 0x6A, 4);
            var_s5 = 0;
            if (FIELD(s, s8, 0x67) != 0) {
                memcpy((u8 *)(u8 *)s + 0x1C, temp_s3_2, (u32)FIELD(s, s16, 0xE));
            } else {
                var_s2_3 = 0;
                while (var_s5 < FIELD(s, s16, 0xE)) {
                    temp_s4 = &FIELD(s, u8 *, 0x14)[var_s5];
                    if (func_00687A80(*temp_s4) == 0) {
                        if (FIELD(((u8 *)(u8 *)s + var_s2_3), s8, 0x72) != 0) {
                            memcpy((u8 *)(u8 *)s + var_s5 + 0x1C, D_0023AFB8, 2);
                        } else {
                            memcpy((u8 *)(u8 *)s + var_s5 + 0x1C, temp_s4, 2);
                        }
                        var_s5 += 2;
                    } else {
                        memcpy((u8 *)(u8 *)s + var_s5 + 0x1C, temp_s4, 1);
                        var_s5 += 1;
                    }
                    var_s2_3 += 1;
                }
            }
            temp_v1_5 = FIELD(s, s16, 0xE);
            temp_s3_3 = &temp_s3_2[temp_v1_5];
            if (temp_v1_5 < FIELD(s, s16, 0x10)) {
                if (func_00687A80(*temp_s3_3) == 0) {
                    if (FIELD((FIELD(s, s8, 0x66) + (u8 *)s), s8, 0x72) != 0) {
                        memcpy((u8 *)(u8 *)s + FIELD(s, s16, 0xE) + 0x1C, D_0023AFB8, 2);
                    } else {
                        memcpy((u8 *)(u8 *)s + FIELD(s, s16, 0xE) + 0x1C, temp_s3_3, 2);
                    }
                    var_v0 = FIELD(s, s16, 0xE) + 2;
                } else {
                    memcpy((u8 *)(u8 *)s + FIELD(s, s16, 0xE) + 0x1C, temp_s3_3, 1);
                    var_v0 = FIELD(s, s16, 0xE) + 1;
                }
                FIELD(s, s16, 0xE) = var_v0;
                FIELD(s, s8, 0x66) += 1;
            }
        }
        switch (F2_func_006BCF00()) {
        case 1:
        case 2:
        case 5:
        case 6:
            break;
        case 0:
        case 3:
        case 4:
            if (ch == 0) {
                func_001B37E0((s32)FIELD(s, s16, 0x5A), 0x140, 1, 0x14, (u8 *)(u8 *)s + 0x18, FIELD(s, u8, 0xC));
            } else {
                func_001B37E0((s32)FIELD(s, s16, 0x5A), 0x15A, 1, 0x14, (u8 *)(u8 *)s + 0x18, FIELD(s, u8, 0xC));
            }
            break;
        }
        if ((FIELD(s, s16, 4) < 0x1E) && (FIELD((D_0023BF78 + (ch * 2)), s16, 0) >= 2)) {
            temp_v1_6 = FIELD((D_00718AC4 + (ch << 6)), s16 *, 0);
            if ((temp_v1_6 != NULL) && (*temp_v1_6 != 0)) {
                FIELD(s, s16, 4) = 0;
            }
        }
        break;
    case 3:
        var_s4->unkFAB = 1;
        if (FIELD(s, s16, 0xE) >= FIELD(s, s16, 0x10)) {
            temp_v0_5 = FIELD(s, s16, 4) - 1;
            FIELD(s, s16, 4) = temp_v0_5;
            if (temp_v0_5 < 0) {
                FIELD(s, s8, 0xA) = 8;
                FIELD(s, s16, 2) = 4;
            }
        }
        goto block_46;
    case 4:
        temp_v0_6 = FIELD(s, s8, 0xA) - 1;
        FIELD(s, s8, 0xA) = temp_v0_6;
        if ((s8)(s64)temp_v0_6 < 0) {
            FIELD(s, s8, 0x68) += 1;
            if (FIELD(s, s8, 0x68) < FIELD(s, s8, 0x69)) {
                FIELD(s, s16, 2) = 1;
            } else {
                FIELD(s, s16, 0) = 0;
                var_s4->unk1075 = 0;
            }
            FIELD(s, s8, 0xA) = 0;
            FIELD(s, u8, 0xC) = 0;
            func_001B38B0((u8 *)(u8 *)s + 0x18);
            return;
        }
        FIELD(s, u8, 0xC) -= 0x10;
        if ((s32)FIELD(s, u8, 0xC) >= 0x81) {
            FIELD(s, u8, 0xC) = 0;
        }
        goto block_46;
        break;
    }
}


void func_00685280(void) {
    s16 *temp_a3;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_a2_2;
    u32 var_a1;
    u8 *temp_v1;

    u8 *temp_v1_3;

    memset(D_007194C0, 0, 0xA3C);
    func_00685470();
    var_a2 = 0x1F;
    do {
        temp_v1 = D_007194C0 + (var_a2 * 4);
        var_a2 -= 1;
        FIELD(temp_v1, s32, 0xE4) = -1;
    } while (var_a2 >= 0);
    var_a2_2 = 0;
    do {
        temp_a3 = D_00717B20[var_a2_2];
        var_a2_2 += 1;
        FIELD(temp_a3, s16, 0) = -1;
        temp_a3[1] = 0;
    } while (var_a2_2 < 0x3E8);
    F2_D_0024B1C8 = 0;
    var_a1 = 0;
    F2_D_0024B1C4 = 0;
    while (var_a1 < (u32)D_0023BE14) {
        temp_v1_2 = var_a1 * 0x1100;
        var_a1 += 1;
        temp_v1_3 = (u8 *)D_00476DD0 + temp_v1_2;
        FIELD(temp_v1_3, s32, 0xDC4) = 0;
        FIELD(temp_v1_3, s32, 0xDC8) = 0;
        FIELD(temp_v1_3, s16, 0xDCC) = 0;
        FIELD(temp_v1_3, s16, 0xDCE) = 0;
        FIELD(temp_v1_3, s8, 0xDD0) = 0;
        FIELD(temp_v1_3, s8, 0xDD1) = 0;
        FIELD(temp_v1_3, s16, 0xDD2) = 0;
        FIELD(temp_v1_3, s8, 0xDD4) = 0;
        FIELD(temp_v1_3, s8, 0xDD5) = 0;
        FIELD(temp_v1_3, s8, 0xDD6) = 0;
        FIELD(temp_v1_3, s8, 0xDD7) = 0;
        FIELD(temp_v1_3, s32, 0xDC0) = 0;
    }
}


void func_00685380(void) {
    s16 *temp_a3;
    s32 temp_v1_2;
    s32 var_a2;
    s32 var_a2_2;
    u32 var_a1;
    u8 *temp_v1;

    u8 *temp_v1_3;

    func_00685470();
    var_a2 = 0x1F;
    do {
        temp_v1 = D_007194C0 + (var_a2 * 4);
        var_a2 -= 1;
        FIELD(temp_v1, s32, 0xE4) = -1;
    } while (var_a2 >= 0);
    var_a2_2 = 0;
    do {
        temp_a3 = D_00717B20[var_a2_2];
        var_a2_2 += 1;
        FIELD(temp_a3, s16, 0) = -1;
        temp_a3[1] = 0;
    } while (var_a2_2 < 0x3E8);
    F2_D_0024B1C8 = 0;
    var_a1 = 0;
    F2_D_0024B1C4 = 0;
    while (var_a1 < (u32)D_0023BE14) {
        temp_v1_2 = var_a1 * 0x1100;
        var_a1 += 1;
        temp_v1_3 = (u8 *)D_00476DD0 + temp_v1_2;
        FIELD(temp_v1_3, s32, 0xDC4) = 0;
        FIELD(temp_v1_3, s32, 0xDC8) = 0;
        FIELD(temp_v1_3, s16, 0xDCC) = 0;
        FIELD(temp_v1_3, s16, 0xDCE) = 0;
        FIELD(temp_v1_3, s8, 0xDD0) = 0;
        FIELD(temp_v1_3, s8, 0xDD1) = 0;
        FIELD(temp_v1_3, s16, 0xDD2) = 0;
        FIELD(temp_v1_3, s8, 0xDD4) = 0;
        FIELD(temp_v1_3, s8, 0xDD5) = 0;
        FIELD(temp_v1_3, s8, 0xDD6) = 0;
        FIELD(temp_v1_3, s8, 0xDD7) = 0;
        FIELD(temp_v1_3, s32, 0xDC0) = 0;
    }
}


void func_00689980(Thing *t, EnemySet *e) {
    DrawObjFull *var_v0_2;
    f32 temp_f0;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    s64 temp_a0;

    s64 var_v0;

    var_v0 = 0;
    t->set = e->index;
    t->hp = e->hp;
    t->maxHp = e->maxHp;
    t->unkBA3 = e->unk20;
    t->unkB9E = (u8)e->unk21;
    t->pos[0] = (f32)e->pos[0];
    t->pos[1] = (f32)e->pos[1];
    t->pos[2] = (f32)e->pos[2];
    t->rot[0] = (s16)e->rot[0];
    t->rot[1] = (s16)e->rot[1];
    t->rot[2] = 0;
    t->shadow = 1;
    t->unkAA8 = 0.0f;
    t->def = (u16)e->variant;
    t->unkBA9 = e->flag;
    t->unk1DC = t->unkAEC;
    t->unk54D = 0;
    t->unkBA7 = e->unk29;
    t->unkC2B = e->unk2A;
    t->unkB9C = e->unk2B;
    t->unkB9D = (s8)e->unk3A;
    t->unkB9A = e->always;
    t->unkBAA = e->unk2D;
    do {
        temp_a0 = (s16)(var_v0);
        var_v0 = (s16)((var_v0 + 1));
        t->unkBAC[temp_a0] = e->unk2F[temp_a0];
    } while (var_v0 < 0xA);
    t->unkC26 = e->unk7 & 0xF;
    if (e->unk7 & 0x80) {
        t->unkC25 = 1;
        var_v0_2 = (DrawObjFull *)((u8 *)D_003E8230 + (((s32)t->unkC26 % 10) * 0x1180));
    } else {
        t->unkC25 = 0;
        var_v0_2 = &D_00476DD0[t->unkC26 & 3];
    }
    t->target = var_v0_2;
    t->unkBA6 = 0;
    t->unkC2E = 0;
    FIELD(t, s16, 0xC52) = 0;
    FIELD(t, s32, 0xBF0) = 0x3F800000;
    t->unk199 = func_006BC9D0((DrawObjFull *) t);
    temp_f0 = D_00357500[t->kind].defs[t->def].scale;
    t->scale[2] = temp_f0;
    t->scale[1] = temp_f0;
    t->scale[0] = temp_f0;
    if (e->scale[0] != 0) {
        if ((s32)e->scale[0] >= 0) {
            var_f1 = (f32)e->scale[0];
        } else {
            var_f1 = 2.0f * (f32)((e->scale[0] >> 1) | (e->scale[0] & 1));
        }
        t->scale[0] = var_f1 / 100.0f;
    }
    if (e->scale[1] != 0) {
        if ((s32)e->scale[1] >= 0) {
            var_f1_2 = (f32)e->scale[1];
        } else {
            var_f1_2 = 2.0f * (f32)((e->scale[1] >> 1) | (e->scale[1] & 1));
        }
        t->scale[1] = var_f1_2 / 100.0f;
    }
    if (e->scale[2] != 0) {
        if ((s32)e->scale[2] >= 0) {
            var_f1_3 = (f32)e->scale[2];
        } else {
            var_f1_3 = 2.0f * (f32)((e->scale[2] >> 1) | (e->scale[2] & 1));
        }
        t->scale[2] = var_f1_3 / 100.0f;
    }
    t->unk4 = e->unk46;
    t->unk5 = e->unk47;
    t->unkB9F = 0;
    t->unkBA1 = e->unk53;
    t->unkC86 = e->unk50;
    t->unkC87 = e->unk51;
    t->unkC88 = e->unk52;
    t->unkC8C = D_006F6E40[e->unk4C];
    t->unkC90 = D_006F6E60[e->unk4D];
    t->unkBCC = D_006F6E80[e->unk4A];
    t->unkBD0 = D_006F6E80[e->unk4B];
    t->unkC89 = e->unk48;
    t->unkC8A = e->unk49;
    t->unkBDA = D_006F78E0[e->unk54][func_001ADEF0(0) & 0xFFFF & 7];
    t->unkBDC = D_006F7960[e->unk54][func_001ADEF0(0) & 0xFFFF & 7];
    t->unkC20 = 1;
    t->unkC21 = 1;
    t->unkC23 = 0;
    t->unkC24_ = 0;
    t->unkC24 = D_006F7AE0[t->kind];
    t->unkC27 = e->unk55;
    t->unkC28 = e->unk56;
    t->unkC2A = e->unk4E;
    t->unkC85 = e->unk4F;
    t->unkC84 = 3;
    t->unkBA4 = e->unk5A;
    t->target = &D_00476DD0[D_0048BF60.unk1D];
}


void func_006897A0(void) {
    DrawObjFull *var_s0_2;
    EnemySet *temp_a0_2;
    EnemySet *temp_a1;
    s32 var_s1;
    s64 temp_a0;
    s64 temp_v1;
    s64 var_a1;
    s64 var_s0;
    s64 var_v0_2;
    s8 temp_v0;
    u8 *temp_a3;
    u8 temp_a2;
    u8 temp_a2_2;
    u8 temp_v0_2;

    u8 var_v0;

    var_s1 = 0;
    if (D_00306590.unkC != 0) {
        var_v0 = 2;
    } else {
        var_v0 = 1;
    }
    D_0023BF7C = var_v0;
    var_a1 = 0;
    do {
        temp_v1 = (s16)(var_a1);
        var_a1 = (s16)((var_a1 + 1));
        D_0023BF84[temp_v1] = 0;
    } while (var_a1 < 4);
    if (D_0048BF60.timeS != F2_D_0024AF38) {
        temp_v0 = F2_D_00249640 - 1;
        F2_D_00249640 = temp_v0;
        F2_D_0024AF38 = D_0048BF60.timeS;
        if ((s8)(s64)temp_v0 <= 0) {
            var_s1 = 1;
            F2_D_00249640 = 5;
        }
    }
    var_s0 = 0;
    if (D_003FFCA0 != NULL) {
        do {
            temp_a0 = (s16)(var_s0);
            temp_a3 = &D_00386310[temp_a0];
            temp_a2 = *temp_a3;
            var_v0_2 = var_s0 + 1;
            if (temp_a2 != 0xFF) {
                temp_a0_2 = &D_0071A030[temp_a0];
                if (temp_a0_2->unk44 != 2) {
                    temp_v0_2 = temp_a2 - 1;
                    if (var_s1 != 0) {
                        *temp_a3 = temp_v0_2;
                        if ((temp_v0_2 & 0xFF) <= 0) {
                            *temp_a3 = 0xFF;
                            func_00577060(&temp_a0_2->index);
                        }
                    }
                }
                var_v0_2 = var_s0 + 1;
            }
            var_s0 = (s16)(var_v0_2);
        } while (var_s0 < 0x100);
    }
    var_s0_2 = D_0023BDF4;
    while (var_s0_2 != NULL) {
        if (var_s0_2->active != 0) {
            temp_a2_2 = var_s0_2->unkB98;
            temp_a1 = &D_0071A030[temp_a2_2];
            temp_a1->unk45 &= 0xEF;
            FIELD(var_s0_2, s32, 0xCB0) = (s32)(FIELD(var_s0_2, s32, 0xCB0) & ~0x4000);
            ((s16 (*)(DrawObjFull *, EnemySet *, u8)) var_s0_2->update)(var_s0_2, temp_a1, temp_a2_2);
            if (!(FIELD(var_s0_2, s32, 0xCB0) & 4)) {
                func_0062CB30(var_s0_2);
            }
            if (var_s0_2->unkC88[0xF] == 0) {
                var_s0_2->unkC88[0xF] = 1;
                func_00346B90(var_s0_2);
            }
        }
        var_s0_2->unkC88[0x1C] = 0;
        var_s0_2 = var_s0_2->next;
    }
    F2_func_006975E0();
}


Thing *func_006881C0(u8 slot, u8 kind, u8 def, u8 high) {
    Thing *temp_v0;
    f32 temp_f0;

    s32 var_a0;

    temp_v0 = func_00687F20(1);
    if (temp_v0 == NULL) {
        return NULL;
    }
    temp_v0->active = 0;
    temp_v0->visible = 0;
    temp_v0->type = 2;
    temp_v0->kind = kind;
    temp_v0->slot = slot;
    temp_v0->def = def & 0xFF;
    temp_v0->unk54D = high;
    temp_v0->update = func_00688480;
    temp_v0->draw = D_00341EB0;
    temp_v0->model = &D_0042A2C0[slot & 0xFF];
    temp_v0->unkF0 = 1.0f;
    temp_f0 = D_00357500[temp_v0->kind].defs[temp_v0->def].scale;
    temp_v0->scale[2] = temp_f0;
    temp_v0->scale[1] = temp_f0;
    temp_v0->scale[0] = temp_f0;
    func_001D5100();
    func_001D3AE0(temp_v0->unk54D, temp_v0->slot, temp_v0->kind, (u8)FIELD(temp_v0, s8, 0xBD2), 0);
    var_a0 = 0;
    while (var_a0 < (s32)temp_v0->model->nparts) {
        temp_v0->parts[var_a0] = 1;
        var_a0 += 1;
    }
    temp_v0->color[0] = 0xFF;
    temp_v0->color[1] = 0xFF;
    temp_v0->color[2] = 0xFF;
    temp_v0->color[3] = 0xFF;
    temp_v0->unkCA0 = -1;
    temp_v0->unkCA1 = 0xFF;
    temp_v0->model->unk1464 = NULL;
    temp_v0->model->unk1460 = NULL;
    if (func_00347340((DrawObjFull *) temp_v0, 2, (s32)temp_v0->kind) != 0) {
        func_00347580();
    }
    return temp_v0;
}

#endif

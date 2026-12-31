#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "cri.h"
#include "ctrl.h"
#include "enemykind.h"
#include "f2names.h"
#include "jobs.h"
#include "model.h"
#include "motion.h"
#include "ps2mem.h"
#include "system.h"

char *func_001C02A0(s32 file, s32 item);
char *strcat(char *d, const char *s);
char *strcpy(char *d, const char *s);
extern Ctrl D_003063E0;
extern Slot1468 D_0047F4D0[];
extern char D_0055FC70[];
extern char D_0055FC80[];
extern f32 D_00239CB8;
extern f32 D_00239CC8;
extern f32 D_00239CD0;
extern f32 D_00281DF4;
extern f32 D_003062C0[4];
extern f32 D_00306338[3];
extern f32 D_0030633C;
extern f32 D_00306340;
extern f32 D_00306344[3];
extern f32 D_00306348;
extern f32 D_0030634C;
extern f32 F2_D_00249154;
extern f32 F2_D_00249198;
extern f32 F2_D_002491B0;
extern f32 F2_D_002491EC;
extern f32 F2_D_00249200;
extern f32 F2_D_00249210;
extern f32 F2_D_00249214;
extern f32 F2_D_00249218;
extern f32 F2_D_0024B098;
extern f32 F2_D_0024B09C;
extern f32 F2_D_0031330C;
extern f32 F2_D_00313310;
extern f32 F2_D_00313314;
extern f32 F2_D_00313390;
extern f32 F2_D_003133A0;
extern f32 F2_D_003133BC;
extern f32 F2_D_003133C0;
extern f32 F2_D_003133C4;
extern f32 F2_D_003133F8;
extern f32 F2_D_00313408;
extern f32 F2_D_00313424;
extern f32 F2_D_00568734;
extern f32 F2_D_00568738;
extern f32 F2_D_00568810[];
extern s16 D_0023A450;
extern s16 D_0023A452;
extern s16 D_0023A454;
extern s16 D_0023A456;
extern s16 D_0023A458;
extern s16 D_0023A45A;
extern s16 D_0023A45C;
extern s16 D_0023A45E;
extern s16 D_003064FC;
extern s16 D_003064FE;
extern s16 D_005594F8;
extern s16 D_005594FA;
extern s16 D_0055A5B8;
extern s16 D_0055A5BA;
extern s16 F2_D_002496A8;
extern s16 F2_D_002496AA;
extern s16 F2_D_002496C8;
extern s16 F2_D_002496CA;
extern s16 F2_D_002496CC;
extern s16 F2_D_002496CE;
extern s16 F2_D_00308080[];
extern s16 F2_D_0030808C[];
extern s16 F2_D_0030808E;
extern s16 F2_D_003134AE;
extern s16 F2_D_003134B0;
extern s16 F2_D_003134B2;
extern s16 F2_D_00569F70[][2];
extern s16 F2_D_00569FA0[5];
extern s16 F2_D_00569FAA[5];
extern s16 F2_D_0056A560[];
extern s16 F2_D_0056A5B0[];
extern s16 F2_D_0056ADA2;
extern s16 F2_D_0056B012;
extern s16 F2_D_0056B016;
extern s16 F2_D_0056B01A;
extern s16 F2_D_0056B132;
extern s16 F2_D_0056B152;
extern s16 F2_D_0056B154;
extern s16 F2_D_0056B156;
extern s16 F2_D_0056B158;
extern s16 F2_D_0056B15A;
extern s16 F2_D_0056B150;
extern s32 D_0023A448;
extern s32 D_0023A44C;
extern s32 D_0023BA18;
extern s32 D_0023BE34;
extern s32 D_0023BE38;
extern s32 D_0023BE3C;
extern s32 D_0023BE40;
extern s32 D_0023BE44;
extern s32 D_00281DB4;
extern s32 D_00281DBC[];
extern s32 D_00281DC0[];
extern s32 D_002821A4[];
extern s32 D_003062C4;
extern s32 D_003062C8;
extern s32 D_00306380;
extern s32 D_003063E8[];
extern s32 D_003063F8[];
extern s32 F2_D_0024B074;
extern s32 F2_D_0024B078;
extern s32 F2_D_0024B07C;
extern s32 F2_D_0024B080;
extern s32 F2_D_00311D34;
extern s32 F2_D_00311D40[];
extern s32 F2_D_00311D58[];
extern s32 F2_D_003130BC[];
extern s32 F2_D_00313264;
extern s32 F2_D_0031326C;
extern s32 F2_D_003132EC;
extern s32 F2_D_003132F0;
extern s32 F2_D_003132F4;
extern s32 F2_D_003132FC;
extern s32 F2_D_00313300;
extern s32 F2_D_00313304;
extern s32 F2_D_0031331C;
extern s32 F2_D_00313320;
extern s32 F2_D_00313324;
extern s32 F2_D_00313354;
extern s32 F2_D_00313358;
extern s32 F2_D_0031335C;
extern s32 F2_D_00313364;
extern s32 F2_D_00313368;
extern s32 F2_D_0031336C;
extern s32 F2_D_00313374;
extern s32 F2_D_00313378;
extern s32 F2_D_0031337C;
extern s32 F2_D_00313384;
extern s32 F2_D_00313388;
extern s32 F2_D_0031338C;
extern s32 F2_D_00313394;
extern s32 F2_D_00313398;
extern s32 F2_D_003133B8;
extern s32 F2_D_003133CC;
extern s32 F2_D_003133D0;
extern s32 F2_D_003133D4;
extern s32 F2_D_003133DC;
extern s32 F2_D_003133E0;
extern s32 F2_D_003133E4;
extern s32 F2_D_003133EC;
extern s32 F2_D_003133F0;
extern s32 F2_D_003133F4;
extern s32 F2_D_003133FC;
extern s32 F2_D_00313400;
extern s32 F2_D_00313404;
extern s32 F2_D_0031340C;
extern s32 F2_D_00313420;
extern s32 F2_D_00313890;
extern s32 F2_D_00313894;
extern s32 F2_D_00313898;
extern s32 F2_D_00565520[];
extern s32 F2_D_00568440[];
extern s32 F2_D_00568480;
extern s32 F2_D_00568494;
extern s32 F2_D_0056849C;
extern s32 F2_D_005684A0;
extern s32 F2_D_005684A4;
extern s32 F2_D_005684A8;
extern s32 F2_D_005684AC;
extern s32 F2_D_005684B0;
extern s32 F2_D_005684B8;
extern s32 F2_D_005684C8;
extern s32 F2_D_00568510[];
extern s32 F2_D_00568C40[];
extern s32 F2_D_00569FC8[];
extern s32 F2_D_0056A8C0[];
extern s32 F2_D_0056B870[];
extern u16 D_003062CC;
extern u16 F2_D_00313496;
extern u16 F2_D_00313498;
extern u16 F2_D_0031349A;
extern u16 F2_D_0035A080[][6];
extern u16 F2_D_00564938[];
extern u16 F2_D_0056493C;
extern u16 F2_D_0056CA88;
extern u8 D_002F88B0[0x30];
extern u8 D_002F88B1;
extern u8 D_002F88B6[];
extern u8 D_002F88D0;
extern u8 D_002F88D1[];
extern u8 D_00301D60[];
extern u8 D_0030627C[];
extern u8 D_0030627D;
extern u8 D_0030627E;
extern u8 D_00306390[0x10];
extern u8 D_00306646[];
extern u8 D_00306647;
extern u8 D_00306658[];
extern u8 D_00306659[];
extern u8 D_0030665C[];
extern u8 D_004BEEF0[][0x4C];
extern u8 D_00558073;
extern u8 D_005580BC[];
extern u8 D_005593B0[];
extern u8 D_00559400[];
extern u8 D_00559450[];
extern u8 D_005594A0[];
extern u8 D_00559690[];
extern u8 D_0055A250[];
extern u8 D_0055A310[];
extern u8 D_0055A3D0[];
extern u8 D_0055A400[];
extern u8 D_0055A5F0[];
extern u8 D_0055B210[];
extern u8 D_00560F68[];
extern u8 D_00560F70[];
extern u8 D_00560F80[];
extern u8 F2_D_001B3FA0[];
extern u8 F2_D_00249698[];
extern u8 F2_D_00249699[];
extern u8 F2_D_002496A0[];
extern u8 F2_D_00308072;
extern u8 F2_D_00308073;
extern u8 F2_D_00308074;
extern u8 F2_D_00308075;
extern u8 F2_D_00308078[];
extern u8 F2_D_0030807C[];
extern u8 F2_D_00308087[];
extern u8 F2_D_00308088[];
extern u8 F2_D_00308089[];
extern u8 F2_D_0030808A[];
extern u8 F2_D_00308090;
extern u8 F2_D_00308091;
extern u8 F2_D_00311D38[];
extern u8 F2_D_00311D53;
extern u8 F2_D_00311D55;
extern u8 F2_D_00311D80[];
extern u8 F2_D_00311E18[];
extern u8 F2_D_00311E20[];
extern u8 F2_D_00311E28[];
extern u8 F2_D_00311E38[];
extern u8 F2_D_00311E98[];
extern u8 F2_D_00311EA0[];
extern u8 F2_D_0031274C[];
extern u8 F2_D_0031274E[];
extern u8 F2_D_00312750[];
extern u8 F2_D_00312752[];
extern u8 F2_D_00312754[];
extern u8 F2_D_00312756[];
extern u8 F2_D_00312758[];
extern u8 F2_D_003130D8[];
extern u8 F2_D_0031313C[];
extern u8 F2_D_003132E8[];
extern u8 F2_D_00313350[];
extern u8 F2_D_00313428;
extern u8 F2_D_00313429;
extern u8 F2_D_0031342A;
extern u8 F2_D_0031342B;
extern u8 F2_D_0031349C;
extern u8 F2_D_0031349D;
extern u8 F2_D_0031349E;
extern u8 F2_D_0031349F;
extern u8 F2_D_003134A0[];
extern u8 F2_D_003134A8;
extern u8 F2_D_003134A9;
extern u8 F2_D_003134AA;
extern u8 F2_D_003134AB;
extern u8 F2_D_003134AC[];
extern u8 F2_D_003134B4[];
extern u8 F2_D_003134C0[];
extern u8 F2_D_003134CC;
extern u8 F2_D_003134CD;
extern u8 F2_D_003134CE;
extern u8 F2_D_003134CF;
extern u8 F2_D_003134E0[];
extern u8 F2_D_0035A082[];
extern u8 F2_D_00564FC0[];
extern u8 F2_D_00565450[];
extern u8 F2_D_00565540[];
extern u8 F2_D_005658C0[];
extern u8 F2_D_005658CE[];
extern u8 F2_D_00565914[];
extern u8 F2_D_0056593E[];
extern u8 F2_D_00565976[];
extern u8 F2_D_005659F4[];
extern u8 F2_D_00565B1A[];
extern u8 F2_D_00565B28[];
extern u8 F2_D_00565B36[];
extern u8 F2_D_00565B52[];
extern u8 F2_D_00565C32[];
extern u8 F2_D_00565D90[];
extern u8 F2_D_00565DBA[];
extern u8 F2_D_00565E2A[];
extern u8 F2_D_00565E7E[];
extern u8 F2_D_00565E8C[];
extern u8 F2_D_00565EA8[];
extern u8 F2_D_00565EC4[];
extern u8 F2_D_00565F18[];
extern u8 F2_D_00565F96[];
extern u8 F2_D_00565FA4[];
extern u8 F2_D_00565FE0[];
extern u8 F2_D_00567240[];
extern u8 F2_D_00567250[];
extern u8 F2_D_00567320[];
extern u8 F2_D_0056734A[];
extern u8 F2_D_00567360[];
extern u8 F2_D_0056736E[];
extern u8 F2_D_00567380[];
extern u8 F2_D_0056738E[];
extern u8 F2_D_005673A0[];
extern u8 F2_D_00567410[];
extern u8 F2_D_00567480[];
extern u8 F2_D_005674C0[];
extern u8 F2_D_00567EA0[];
extern u8 F2_D_00567F00[];
extern u8 F2_D_00568488[];
extern u8 F2_D_005684BC[];
extern u8 F2_D_005684D0[];
extern u8 F2_D_005684F0[];
extern u8 F2_D_00568530[];
extern u8 F2_D_00568570[];
extern u8 F2_D_005685B6[];
extern u8 F2_D_005685C4[];
extern u8 F2_D_005685E0[];
extern u8 F2_D_00568710[];
extern u8 F2_D_00568730[];
extern u8 F2_D_005687A0[];
extern u8 F2_D_00568870[];
extern u8 F2_D_0056887A[];
extern u8 F2_D_0056887B[];
extern u8 F2_D_00568890[];
extern u8 F2_D_00568892[];
extern u8 F2_D_00568894[];
extern u8 F2_D_00568896[];
extern u8 F2_D_005688C0[];
extern u8 F2_D_00568900[];
extern u8 F2_D_00568950[];
extern u8 F2_D_0056896A;
extern u8 F2_D_0056896B;
extern u8 F2_D_0056896E;
extern u8 F2_D_0056896F;
extern u8 F2_D_00568A38[];
extern u8 F2_D_00568A4C[];
extern u8 F2_D_00568A88[];
extern u8 F2_D_00568A9C[];
extern u8 F2_D_00568AB0[];
extern u8 F2_D_00568AC4[];
extern u8 F2_D_00568AE0[];
extern u8 F2_D_00568C10[];
extern u8 F2_D_00568C20[];
extern u8 F2_D_00568C70[];
extern u8 F2_D_00568D74[];
extern u8 F2_D_00568DB0[];
extern u8 F2_D_005692A0[];
extern u8 F2_D_00569354[];
extern u8 F2_D_0056941C;
extern u8 F2_D_00569A98[];
extern u8 F2_D_00569AC0[];
extern u8 F2_D_00569B30[];
extern u8 F2_D_00569B60[];
extern u8 F2_D_00569B74[];
extern u8 F2_D_00569B90[];
extern u8 F2_D_00569CBC[];
extern u8 F2_D_00569DAC[];
extern u8 F2_D_00569DD4[];
extern u8 F2_D_00569E00[];
extern u8 F2_D_00569E14[];
extern u8 F2_D_00569F72[];
extern u8 F2_D_00569FB4[];
extern u8 F2_D_00569FBE[];
extern u8 F2_D_0056A030[];
extern u8 F2_D_0056A4C0[];
extern u8 F2_D_0056A508[];
extern u8 F2_D_0056A520[];
extern u8 F2_D_0056A570[];
extern u8 F2_D_0056A5D0[];
extern u8 F2_D_0056A650[];
extern u8 F2_D_0056A9F0[];
extern u8 F2_D_0056AAF8[];
extern u8 F2_D_0056AB10[];
extern u8 F2_D_0056AC20[];
extern u8 F2_D_0056AC50[];
extern u8 F2_D_0056AC98[];
extern u8 F2_D_0056ACD4[];
extern u8 F2_D_0056ACE0[];
extern u8 F2_D_0056ADA0[];
extern u8 F2_D_0056B010[];
extern u8 F2_D_0056B020[];
extern u8 F2_D_0056B068[];
extern u8 F2_D_0056B074[];
extern u8 F2_D_0056B080[];
extern u8 F2_D_0056B08C[];
extern u8 F2_D_0056B108[];
extern u8 F2_D_0056B120[];
extern u8 F2_D_0056B130[];
extern u8 F2_D_0056B162[];
extern u8 F2_D_0056B1E0[];
extern u8 F2_D_0056B2A0[];
extern u8 F2_D_0056B348[];
extern u8 F2_D_0056B354[];
extern u8 F2_D_0056B360[];
extern u8 F2_D_0056B384[];
extern u8 F2_D_0056B3D8[];
extern u8 F2_D_0056B440[];
extern u8 F2_D_0056B560[];
extern u8 F2_D_0056B56C[];
extern u8 F2_D_0056B590[];
extern u8 F2_D_0056B9C8[];
extern u8 F2_D_0056BC40[];
extern u8 F2_D_0056BC50[];
extern u8 F2_D_0056BC60[];
extern u8 F2_D_0056BC70[];
extern u8 F2_D_0056BC80[];
extern u8 F2_D_0056BC90[];
extern u8 F2_D_0056BCB0[];
extern u8 F2_D_0056BCE0[];
extern u8 F2_D_0056BD10[];
extern u8 F2_D_0056BD40[];
extern u8 F2_D_0056BD70[];
extern u8 F2_D_0056BDA0[];
extern u8 F2_D_0056BDD0[];
extern u8 F2_D_0056BE00[];
extern u8 F2_D_0056BF10[];
extern u8 F2_D_0056BF70[];
extern u8 F2_D_0056BFC0[];
extern u8 F2_D_0056BFD8[];
extern u8 F2_D_0056C030[];
extern u8 F2_D_0056C040[];
extern u8 F2_D_0056C050[];
extern u8 F2_D_0056C070[];
extern u8 F2_D_0056C110[];
extern u8 F2_D_0056C360[];
extern u8 F2_D_0056C368[];
extern u8 F2_D_0056C4A0[];
extern u8 F2_D_0056C4C0[];
extern u8 F2_D_0056C4E0[];
extern u8 F2_D_0056C500[];
extern u8 F2_D_0056C520[];
extern u8 F2_D_0056C538[];
extern u8 F2_D_0056C608[];
extern u8 F2_D_0056C610[];
extern u8 F2_D_0056C618[];
extern u8 F2_D_0056C620[];
extern u8 F2_D_0056C628[];
extern u8 F2_D_0056C630[];
extern u8 F2_D_0056C6C0[];
extern u8 F2_D_0056C8C8[];
extern u8 F2_D_0056C8D0[];
extern u8 F2_D_0056C8D8[];
extern u8 F2_D_0056C8F0[];
extern u8 F2_D_0056C900[];
extern u8 F2_D_0056C930[];
extern u8 F2_D_0056C960[];
extern u8 F2_D_0056C990[];
extern u8 F2_D_0056C9A8[];
extern u8 F2_D_0056C9B8[];
extern u8 F2_D_0056C9D0[];
extern u8 F2_D_0056C9F0[];
extern u8 F2_D_0056CA10[];
extern u8 F2_D_0056CA18[];
extern u8 F2_D_0056CA20[];
extern u8 F2_D_0056CA80[];
extern u8 F2_D_0056CA90[];
extern u8 F2_D_0056CB90[];
extern u8 F2_D_0056CC90[];
extern u8 F2_D_0056CD90[];
extern u8 F2_D_0056CE90[];
extern u8 F2_D_0056CF90[];
extern u8 F2_D_0056D090[];
extern u8 F2_D_0056D190[];
extern u8 F2_D_0056D290[];
extern u8 F2_D_0056D490[];
extern u8 F2_D_0056D590[];
extern u8 F2_D_0056D790[];
extern u8 F2_D_0056D890[];
extern u8 F2_D_0056DA90[];
extern u8 F2_D_0056DB90[];
extern u8 F2_D_0056DD90[];
extern u8 F2_D_0056DE90[];
extern void *D_0029B0B8[3];
f32 func_001916E0(const f32 *a, const f32 *b);
f32 func_00191B60(f32 x);
f32 func_001BBB60(void *arg0);
s32 F2_func_001A9770(s8 *arg0, s32 arg1);
s32 F2_func_001ADB80(s32 n);
s32 F2_func_001B6150(char *s);
s32 F2_func_001C2E20(void);
s32 F2_func_001DD9C0(u8 *data, u8 *work, u8 *head);
s32 F2_func_0034E530(s32 arg0);
s32 F2_func_005446C0(void);
s32 F2_func_00545A20(void);
s32 F2_func_005461D0(s32 arg0, s32 arg1, s32 arg2);
s32 F2_func_00546240(s32 arg0);
s32 F2_func_005463F0(void);
s32 F2_func_005467E0(u32 *arg0);
s32 F2_func_00546820(u32 *arg0);
s32 F2_func_00546DB0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, f32 fparg0, f32 fparg1);
s32 F2_func_00547300(u8 *arg0, f32 fparg0);
s32 F2_func_00548210(void);
s32 F2_func_00548370(u8 *arg0);
s32 F2_func_00548FF0(u8 arg0);
s32 F2_func_005499D0(s32 arg0, s32 arg1);
s32 F2_func_00549A20(s32 arg0, s32 arg1);
s32 F2_func_0054AB90(u8 *arg0, s32 arg1);
s32 F2_func_0054ED50(u8 *arg0, u8 *arg1);
s32 F2_func_0054EE50(u8 *arg0, u8 *arg1);
s32 F2_func_00550AD0(u8 *arg0);
s32 F2_func_00551690(s32 arg0, s32 arg1);
s32 F2_func_005516E0(s32 arg0);
s32 F2_func_00551700(s32 arg0, s32 arg1);
s32 F2_func_005517C0(s32 arg0);
s32 F2_func_00551810(void);
s32 F2_func_00551820(void);
s32 F2_func_00551830(void);
s32 F2_func_00552060(s32 arg0);
s32 F2_func_00552120(s32 arg0);
s32 F2_func_005533E0(u8 *arg0);
s32 F2_func_00554830(u8 *arg0);
s32 F2_func_005553D0(s32 arg0, s32 arg1, s32 arg2);
s32 F2_func_005553F0(s32 arg1, s32 a1);
s32 F2_func_00555E70(u8 *arg0, u8 *arg1);
s32 F2_func_00558EB0(u8 *arg0, u8 *arg1);
s32 F2_func_0055BF40(u8 *arg0);
s32 F2_func_00561850(s32 arg0, s32 arg1, s32 arg2);
s32 F2_func_00561C30(s32 arg0, s32 arg1);
s32 F2_func_00561E20(s32 arg0);
s32 F2_func_005620F0(s32 arg0);
s32 F2_func_00562490(s32 arg0);
s32 func_0018BC50(u32 n, s32 unused);
s32 func_0018C9A0(u32 entry, DmaQueue *q);
s32 func_0018D0E0(void);
s32 func_0018D710(s32 handle);
s32 func_00191F90(f32 t0, f32 t1, f32 *out, FlBone *b);
s32 func_001924A0(FlBone *n);
s32 func_00192BD0(f32 frame, FlBone *root, u16 id);
s32 func_001937B0(u32 *pkt);
s32 func_00193920(void *l);
s32 func_0019CD60(s32 n, s32 *handles);
s32 func_001A0170(u8 mode, u32 c);
s32 func_001AA5C0(const char *name);
s32 func_001AAB10(void *s);
s32 func_001AAE10(void *r);
s32 func_001AB0A0(void *arg0);
s32 func_001AB4F0(void *t);
s32 func_001AD190(s32 n);
s32 func_001AD1E0(s32 n);
s32 func_001ADBA0(s32 n);
s32 func_001AECB0(s32 arg0);
s32 func_001B6980(s32 a);
s32 func_001B87F0(s32 n, s32 bgm, s32 c);
s32 func_001B89E0();
s32 func_001BBA60(void);
s32 func_001BBCC0(f32 *arg0);
s32 func_001BF5B0(void);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_001D04D0(s32 id);
s32 func_001D3500(u32 addr);
s32 func_001D3540(u32 addr);
s32 func_0034A2F0(void);
s32 func_0034B080(s32 x);
s32 func_0034B0C0(s32 x);
s32 func_0034D4C0(s32 arg0);
s32 func_00540CB0(void *w);
s32 func_00549470(void);
s32 func_00549550(void);
s32 func_0054A610(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_0054A680(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_0054A700(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 sprintf(char *s, const char *f, ...);
s64 F2_func_00350660(s32 arg0);
s64 F2_func_005474E0(u8 *arg0, u16 arg1, f32 fparg0);
s64 F2_func_00547710(u8 *arg0, f32 fparg0);
s64 F2_func_00549B10(s32 a0, s32 a1);
s64 F2_func_00549B40(s32 a0, s32 a1);
s8 *func_001C02F0(s32 arg0);
u16 F2_func_00551740(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
u16 F2_func_00551780(s32 arg0, s32 arg1, s32 arg2);
u32 *func_001B56E0(u32 *p, u32 src, s32 dbp, s32 dbw, s32 psm, s32 dx, s32 dy, s32 w, s32 h);
u32 *func_001C0220(s32 id);
u32 func_001982C0(u32 c, s32 alphaOnly);
u32 func_0019BF60(u32 size);
u32 strlen(const char *s);
u8 F2_func_00547860(u8 *arg0, s32 bone);
u8 func_0034A290(void);
u8 func_0034D610(u8 n);
void *func_001CFE20(s32 id, u32 addr);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001AA1F0(DrawObjFull *arg1, s32 a1);
void F2_func_001AAD20(void);
void F2_func_001B0300(void);
void F2_func_001B1E30(u8 *arg0);
void F2_func_001B9A70(s32 arg0, s32 arg1);
void F2_func_001BC200(void);
void F2_func_001C28B0(s32 arg0);
void F2_func_001C2920(void);
void F2_func_001C2930(void);
void F2_func_001C69D0(void);
void F2_func_0034C200(void);
void F2_func_0034DC50(s32 arg0);
void F2_func_0034E310(void);
void F2_func_00543C40(void);
void F2_func_00543F50(u8 *arg0);
void F2_func_00544250(u8 *arg0);
void F2_func_005442B0(void);
void F2_func_00544370(u8 *arg0);
void F2_func_005445A0(void);
void F2_func_005445E0(s32 arg0);
void F2_func_00544630(s32 arg0);
void F2_func_00544650(u8 *arg0);
void F2_func_00544670(u8 *arg0);
void F2_func_00544690(u8 *arg0);
void F2_func_005447C0(u8 *arg0);
void F2_func_005447E0(void);
void F2_func_005448B0(s32 arg0);
void F2_func_00544B40(void);
void F2_func_00544B50(void);
void F2_func_00544C40(void);
void F2_func_00544D10(void);
void F2_func_00544DA0(s32 arg0);
void F2_func_00544E20(void);
void F2_func_00544EB0(void);
void F2_func_005450A0(u8 *arg0, s32 arg2);
void F2_func_00545700(s64 arg0, s64 arg1, s16 arg2, s16 arg3);
void F2_func_005458B0(void);
void F2_func_00545940(void);
void F2_func_005459A0(void);
void F2_func_00545B20(u8 *arg0);
void F2_func_00545EE0(void);
void F2_func_00545F80(void);
void F2_func_00546170(void);
void F2_func_00546180(void);
void F2_func_00546190(void);
void F2_func_005461A0(void);
void F2_func_005461B0(void);
void F2_func_005461C0(void);
void F2_func_00546290(void);
void F2_func_00546420(void);
void F2_func_00546480(s32 arg0);
void F2_func_00546590(void);
void F2_func_005466E0(void);
void F2_func_005467A0(s32 arg0);
void F2_func_00547230(u8 *arg0, s32 arg1, f32 fparg0, f32 fparg1);
void F2_func_00547AA0(u8 *arg0, u8 *arg1);
void F2_func_00547B20(u8 *arg0);
void F2_func_00547B60(u8 *arg0, s32 arg1);
void F2_func_00547C50(s32 arg0);
void F2_func_00547E10(s32 arg0);
void F2_func_00547F40(u32 arg0);
void F2_func_005480C0(void);
void F2_func_005485F0(s32 arg0);
void F2_func_00548690(void);
void F2_func_00548840(void);
void F2_func_005488F0(void);
void F2_func_00548AC0(u8 *arg0);
void F2_func_00548BA0(u8 *arg0);
void F2_func_00548C30(u8 *arg0);
void F2_func_00548CE0(void);
void F2_func_00548E00(u8 *arg0, u8 *arg1);
void F2_func_00549040(u8 *arg0);
void F2_func_005490B0(u8 *arg0);
void F2_func_00549180(u8 *arg0);
void F2_func_00549290(s64 arg0, u8 *arg1);
void F2_func_00549480(void);
void F2_func_00549610(u8 *arg0);
void F2_func_00549650(void);
void F2_func_00549A70(s32 arg0, s32 arg1);
void F2_func_00549AC0(s32 arg0, s32 arg1);
void F2_func_00549B70(s32 arg2, s32 a1, s32 a2);
void F2_func_00549BB0(void);
void F2_func_00549C50(u8 *arg0);
void F2_func_00549DA0(void);
void F2_func_0054A000(u8 *arg0, s32 arg1);
void F2_func_0054A190(u8 *arg0);
void F2_func_0054A460(u8 *arg0, s32 arg1);
void F2_func_0054A7F0(u8 *arg0, s32 a1);
void F2_func_0054A950(u8 *arg0, s32 arg1);
void F2_func_0054AAF0(u8 *arg0, s32 arg1);
void F2_func_0054AD70(void);
void F2_func_0054AE10(s32 arg0, s32 x, s32 y, s16 rows, s32 shown, s32 at, s16 h);
void F2_func_0054AF20(u8 *arg0);
void F2_func_0054B0A0(void);
void F2_func_0054B150(u8 *arg0);
void F2_func_0054B2A0(u8 *arg0);
void F2_func_0054B8E0(u8 *arg0);
void F2_func_0054B990(u8 *arg0);
void F2_func_0054BC60(u8 *arg0, s32 arg1);
void F2_func_0054BDB0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void F2_func_0054C050(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void F2_func_0054C2F0(u8 *arg0, u8 *arg4, s64 arg5);
void F2_func_0054C590(u8 *arg0, s32 arg1);
void F2_func_0054C930(u8 *arg0);
void F2_func_0054CCB0(u8 *arg0, s32 arg1);
void F2_func_0054D140(s32 arg0, u32 arg1);
void F2_func_0054D1B0(u8 *arg0);
void F2_func_0054D550(u8 *arg0);
void F2_func_0054D770(u32 arg0);
void F2_func_0054D7E0(u32 arg0);
void F2_func_0054D8C0(s32 arg0);
void F2_func_0054D8F0(s32 arg0);
void F2_func_0054D910(s32 arg0);
void F2_func_0054D970(u32 arg0);
void F2_func_0054DA50(u8 *arg0);
void F2_func_0054DC70(s32 arg0, u32 arg1);
void F2_func_0054DCE0(u8 *arg0);
void F2_func_0054E2C0(u8 *arg0, s32 arg2);
void F2_func_0054E4B0(u8 *arg0, s64 arg1);
void F2_func_0054E6B0(u8 *arg0, f32 fparg0);
void F2_func_0054E9F0(s32 *arg0);
void F2_func_0054EA60(u16 arg0, s32 arg1, s32 arg2, s32 arg3);
void F2_func_0054EED0(void);
void F2_func_0054F130(void);
void F2_func_0054F1C0(u8 *arg0);
void F2_func_0054F3D0(void);
void F2_func_0054F480(u8 *arg0);
void F2_func_0054FE60(u8 *arg0);
void F2_func_00550C90(u8 *arg0);
void F2_func_00550D00(void);
void F2_func_00551070(u8 *arg0);
void F2_func_005518F0(u8 *arg0, u8 *arg1, s32 arg2);
void F2_func_00551FC0(u8 *arg0, s32 arg1);
void F2_func_005520A0(s32 arg0, s32 arg1, s32 arg2);
void F2_func_00552160(u8 *arg0);
void F2_func_00552250(u8 *arg0);
void F2_func_00552340(u8 *arg0);
void F2_func_00552BD0(u8 *arg0);
void F2_func_00552BF0(u8 *arg0);
void F2_func_00552C10(u8 *arg0);
void F2_func_00552C60(u8 *arg0);
void F2_func_00552C80(u8 *arg0);
void F2_func_00553420(void);
void F2_func_00553C30(u8 *arg0, u8 *arg1);
void F2_func_00554870(void);
void F2_func_005548E0(u8 *arg0, u8 *arg1);
void F2_func_00555450(u8 *arg0, u8 *arg1);
void F2_func_00556020(u8 *arg0, s32 arg1);
void F2_func_005562C0(u8 *arg0, u8 *arg1);
void F2_func_00557110(void);
void F2_func_005577A0(u8 *arg0, u8 *arg1);
void F2_func_00557DC0(void);
void F2_func_00558430(u8 *arg0, u8 *arg1);
void F2_func_00558970(u8 *arg0, u8 *arg1);
void F2_func_00558FB0(s32 arg0, s32 arg1, s32 arg3, s32 a3);
void F2_func_00559050(u8 *arg0, u8 *arg1, s32 arg2, u8 *arg3);
void F2_func_0055AAF0(u8 *arg0);
void F2_func_0055ABE0(u8 *arg0);
void F2_func_0055ADA0(u8 *arg0);
void F2_func_0055ADB0(u8 *arg0);
void F2_func_0055ADC0(u8 *arg0);
void F2_func_0055ADF0(u8 *arg0);
void F2_func_0055AF40(u8 *arg0);
void F2_func_0055AF50(u8 *arg0);
void F2_func_0055B260(u8 *arg0, u8 *arg1);
void F2_func_0055B3B0(u8 *arg1, s32 a1);
void F2_func_0055B7C0(u8 *arg0, u8 *arg1);
void F2_func_0055BAE0(void);
void F2_func_0055BB20(void);
void F2_func_0055BC70(u8 *arg0);
void F2_func_0055BE10(s32 arg0, u8 *arg1);
void F2_func_0055CB80(void);
void F2_func_0055CE10(s32 arg1, s32 arg2, s32 a2);
void F2_func_0055D0C0(void);
void F2_func_0055D520(s32 arg1, s32 arg2, s32 a2);
void F2_func_0055D7A0(void);
void F2_func_0055DF80(void);
void F2_func_0055E5B0(void);
void F2_func_0055EB50(void);
void F2_func_0055EF20(s32 arg1, s32 a1);
void F2_func_0055F0D0(void);
void F2_func_0055F250(void);
void F2_func_0055F4C0(s32 arg1, s32 a1);
void F2_func_0055F650(void);
void F2_func_00560350(void);
void F2_func_00562550(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_005627B0(u8 *arg0, s32 arg1, s32 arg2);
void F2_func_00562A20(s32 arg1, s32 arg2, s32 arg3, s32 a3);
void F2_func_00563450(u8 *arg0);
void F2_func_005638A0(void);
void F2_func_00564340(void);
void func_0012A3F8(ADXT adxt, s32 ptid, s32 fid);
void func_00189618(u128 *src, u128 *dst, s32 n);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_0018D730(void);
void func_0018F830(f32 x, f32 y, f32 z, f32 *m);
void func_0018F8E0(f32 x, f32 y, f32 z, f32 *m);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
void func_00190ED0(f32 *dst, const f32 *src);
void func_00191750(f32 *v);
void func_00192210(FlBone *b);
void func_001922B0(f32 *out, FlBone *b);
void func_00192350(s16 *list, f32 *mats);
void func_00192BE0(FlBone *b, f32 *parent);
void func_0019C020(u32 addr);
void func_001A9510(u32 room);
void func_001AA600(s32 scenario);
void func_001AAA60(void);
void func_001AAAB0(void);
void func_001AC210(void);
void func_001AD470(void);
void func_001AD680(s32 n, s32 limit, s32 frames);
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid);
void func_001ADC30(s32 n);
void func_001ADD00(s32 n);
void func_001ADD90(s32 n);
void func_001AE290(void);
void func_001AE430(s32 a, s32 b);
void func_001AE7E0(void);
void func_001AE7F0(void);
void func_001AE810(u16 *src, u16 *dst);
void func_001AE8E0(s32 i);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001AE9D0(s32 x, s32 y);
void func_001AEC00(void);
void func_001AEC40(s32 arg0);
void func_001B0090(void);
void func_001B0160(void);
void func_001B0230(void);
void func_001B02B0(void);
void func_001B0450(Slot1468 *m);
void func_001B0C60(u8 *set);
void func_001B11F0(void);
void func_001B1910(s32 count);
void func_001B2D00(void);
void func_001B3720(s32 prio, s32 x, s32 y, s32 timer, s32 size, u8 *text);
void func_001B3920(void);
void func_001B3960(void);
void func_001B39B0(u32 mode);
void func_001B4300(s32 size);
void func_001B4320(s32 x, s32 y);
void func_001B4340(s32 z);
void func_001B4360(s32 off);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B43C0(u8 *s);
void func_001B6D70(s32 sound);
void func_001B6DA0(s32 vol);
void func_001B6E30(s32 vol);
void func_001B6EF0(s32 id);
void func_001B89B0(void);
void func_001B8E60(s32 arg1, s32 a1);
void func_001B9140(s32 frames);
void func_001B9410(void);
void func_001BA7A0(s16 id);
void func_001BA870(void);
void func_001BC530(void);
void func_001BC600(s32 install);
void func_001BFFB0(char *src, char *dst);
void func_001C07C0(u32 *msg, s32 x, s32 y);
void func_001C0940(s32 mode, s32 kind);
void func_001D0300(s32 first, s32 n);
void func_001D0440(s32 base);
void func_001D4880(u8 *base, MotionSet *set, void *g, s32 size, u8 mode);
void func_001D4B20(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base);
void func_001D5500(s32 *offsets, s32 *tex, s32 n);
void func_001D6CD0(void);
void func_001D6CE0(void);
void func_001D6D00(void);
void func_001D99A0(void);
void func_00345480(void);
void func_00345740(void);
void func_00346B30(void *p);
void func_00349B40(void);
void func_00349D00(s32 arg0);
void func_00349E20(void);
void func_0034A3D0(void);
void func_0034AFB0(s32 which);
void func_0034D3C0(s32 arg0, void *arg1);
void func_00540040(void);
void func_005403B0(void *w);
void func_005403E0(void *w);
void func_00540BB0(void *w);
void func_00540C40(void *w);
void func_00540C60(void *w);
void func_00540C90(void *w);
void func_00540CD0(void *w);
void func_00540D00(void *w);
void func_00540E30(void *w);
void func_00540F30(void *w);
void func_005411F0(void *w);
void func_00541240(void);
void func_005412A0(void *w);
void func_005415E0(s32 tex, void *s);
void func_00541680(void *w, s32 which);
void func_00541CB0(void *w);
void func_00541FA0(void);
void func_00541FB0(void *w);
void func_00542020(void *w);
void func_005423B0(void *w);
void func_00542460(void);
void func_00542490(void *w);
void func_00542540(void *w);
void func_00542550(void *w);
void func_00542560(void *w);
void func_00542640(void *w);
void func_00542F70(void *w);
void func_00543050(void *w);
void func_00543A40(void *s);
void func_00543B40(void *s, s32 dir);
void func_00543DA0(void *s, s32 dir);
void func_005440C0(void *e, s32 n);
void func_005442F0(void *s);
void func_00544310(void *s);
void func_00544330(void *s);
void func_00544350(void *s);
void func_00544370(void *s);
void func_00544FA0(void *e, s32 n);
void func_00545530(void *w, void *s);
void func_00545840(void *e, s32 n);
void func_00545A70(void *s);
void F2_func_00546870(u8 *arg0, s32 arg1);
void func_005482F0(void *w, void *s);
void func_00548A00(void *s, void *e, s32 n);
void func_00548EB0(void *s, s32 z);
void func_00549640(void);
void func_00549690(u8 *arg0);
void func_005498E0(void);
void func_00549A50(void);
void func_00549AC0(void);
void func_00549B00(u8 *arg0, s32 arg1, s32 arg2);
void func_0054A0C0(void);
void func_0054ADF0(s32 arg1, s32 arg2, s32 a2);
void func_0054B3A0(s32 arg1, s32 arg2, s32 a2);
void func_0054B7E0(s32 arg1, s32 arg2, s32 a2);
void func_0054BFE0(void);
void func_0054BFF0(u8 *arg0, s32 arg1, s32 arg2);
void func_0054C240(void);
void func_0054C370(u8 *arg0, s32 arg1);
void func_0054CBB0(void *w);
void func_0054CDD0(void);
void func_0054CEC0(void);
void func_0054D050(void);
void func_0054D2A0(s32 arg0, s32 arg1, s32 arg2);
void func_0054D4A0(u8 *arg0);
void func_0054D800(u8 *arg0);
void func_00552410(void);
void func_005525D0(s8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_00557AF0(u8 *arg0, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 a6);

void F2_func_00543C40(void) {
    u8 frame[0x90];
    s32 *var_a0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s0;
    s32 var_s1;
    s32 var_s4;
    s32 var_v1;
    s8 **temp_s0;
    s8 **var_s2;
    s8 *temp_a0_2;
    s8 temp_a0;
    u8 *var_a1;
    u8 *var_s3;
    u8 *temp_v0;

    u8 *temp_v1;

    F2_func_0054C050(F2_D_00568570, (s32)F2_D_00568530, 5, -1);
    temp_v0 = FIELD(F2_D_0024B074, u8 *, 0x22B0);
    if ((temp_v0 == NULL) || ((u32)(FIELD(temp_v0, s8, 2) - 4) >= 2)) {
        if (FIELD(F2_D_0024B074, s32, 0xC) == 0) {
            F2_func_0054C050(F2_D_005685B6, (s32)F2_D_00568530, 1, -1);
            F2_func_0054C050(F2_D_005685C4, (s32)F2_D_00568530, 1, -0xAFAFB0);
        } else {
            F2_func_0054C050(F2_D_005685B6, (s32)F2_D_00568530, 1, -0xAFAFB0);
            F2_func_0054C050(F2_D_005685C4, (s32)F2_D_00568530, 1, -1);
        }
        temp_v0_2 = func_001D04D0(0xC);
        FIELD(frame, s32, 0x8C) = temp_v0_2;
        if (temp_v0_2 != 0) {
            func_001AE9C0(0xD, 0);
            func_001AE9C0(0x5F, 5);
            func_001AE9C0(0x60, 0);
            func_001AE9C0(0x63, 0);
            func_001AE9C0(0x6C, 0);
            func_0019CD60(1, (s32 *)(frame + 0x8C));
            func_001AE9C0(4, (u32)FIELD(frame, s32, 0x8C));
            func_001AE430(4, 5);
            var_s4 = 0;
            var_s3 = F2_D_005685E0;
            var_a0 = (s32 *)(frame + 0x70);
            do {
                var_v1 = 5;
                var_a1 = var_s3;
loop_8:
                var_v1 -= 1;
                *var_a0 = FIELD(var_a1, s32, 0);
                var_a1 += 4;
                var_a0 = (s32 *)((u8 *)var_a0 + 4);
                if (var_v1 > 0) {
                    goto loop_8;
                }
                var_s3 += 0x14;
                FIELD(frame, s16, 0x80) += FIELD(frame, s16, 0x7C);
                FIELD(frame, s16, 0x82) += FIELD(frame, s16, 0x7E);
                func_001AAB10((frame + 0x70));
                var_s4 += 1;
                var_a0 = (s32 *)(frame + 0x70);
            } while (var_s4 < 0xF);
        }
    }
    temp_s0 = (s8 **)F2_func_001C1DA0();
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    func_001B4380(0x80808080);
    temp_v0_3 = 0x280 - (F2_func_001B6150((char *)FIELD(temp_s0, s8 *, 0x10)) * 0xC);
    func_001B4320(((temp_v0_3 < 0) ? (s32)(temp_v0_3 + 1) >> 1 : temp_v0_3 >> 1), 0x32);
    func_001B43C0((u8 *) FIELD(temp_s0, s8 *, 0x10));
    temp_v1 = FIELD(F2_D_0024B074, u8 *, 0x22B0);
    if (temp_v1 != NULL) {
        temp_a0 = FIELD(temp_v1, s8, 2);
        if (temp_a0 != 4) {
            if (temp_a0 == 5) {
                return;
            }
            goto block_16;
        }
    } else {
block_16:
        var_s1 = 0x130;
        func_001B4380(0x80008080);
        func_001B4300(0x14);
        var_s2 = (s8 **)((u8 *)temp_s0 + 0x24);
        if (FIELD(F2_D_0024B074, s32, 0xC) == 0) {
            var_s2 = (s8 **)((u8 *)temp_s0 + 0x14);
        }
        var_s0 = 0;
        do {
            func_001B4320(0x74, var_s1);
            temp_a0_2 = *var_s2;
            var_s2 = (s8 **)((u8 *)var_s2 + 4);
            func_001B43C0((u8 *) temp_a0_2);
            var_s0 += 1;
            var_s1 += 0x16;
        } while (var_s0 < 4);
    }
}


void F2_func_00543F50(u8 *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_v1;
    u16 temp_a0;

    u16 temp_a1_2;

    if (FIELD(arg0, s8, 2) != 0) {
        FIELD(F2_D_0024B074, u8 *, 0x22B0) = arg0;
        temp_f1 = F2_D_0024B098 + F2_D_00249198;
        F2_D_0024B098 = temp_f1;
        if (!(temp_f1 < 512.0f)) {
            F2_D_0024B098 = temp_f1 - 512.0f;
        }
        temp_f1_2 = F2_D_0024B09C + F2_D_002491EC;
        F2_D_0024B09C = temp_f1_2;
        if (!(temp_f1_2 < 512.0f)) {
            F2_D_0024B09C = temp_f1_2 - 512.0f;
        }
    }
    switch (FIELD(arg0, s8, 2)) {
    case 0:
        func_001B39B0(7);
        F2_D_0024B074 = (s32)((u8 *)(u8 *)arg0 + 0x228);
        memset((u8 *) F2_D_0024B074, 0, 0x22E8);
        func_001AEC40((s32)F2_func_005442B0);
        func_001AEC40((s32)F2_func_00543C40);
        func_001BA7A0(8);
        FIELD(F2_D_0024B074, u8 *, 0x22B0) = arg0;
        FIELD(F2_D_0024B074, s32, 0x24) = 0x14;
        FIELD(arg0, s8, 2) = (s8)(FIELD(arg0, s8, 2) + 1);
        break;
    case 1:
        temp_v1 = FIELD(F2_D_0024B074, s32, 0x24) - 1;
        FIELD(F2_D_0024B074, s32, 0x24) = temp_v1;
        if (temp_v1 == 0) {
            FIELD(arg0, s8, 2) = (s8)(FIELD(arg0, s8, 2) + 1);
        }
        break;
    case 2:
        temp_a1_2 = FIELD(arg0, u16, 0x58);
        var_v1 = temp_a1_2 & 2;
        if (temp_a1_2 & 1) {
            if (FIELD(F2_D_0024B074, s32, 0xC) != 0) {
                func_001B6EF0(2);
                FIELD(F2_D_0024B074, s32, 0xC) = 0;
                return;
            }
            var_v1 = temp_a1_2 & 2;
            goto block_20;
        }
block_20:
        if ((var_v1 != 0) && (FIELD(F2_D_0024B074, s32, 0xC) == 0)) {
            func_001B6EF0(2);
            FIELD(F2_D_0024B074, s32, 0xC) = 1;
            return;
        }
        temp_a0 = FIELD(arg0, u16, 0x52);
        if (temp_a0 & 0x20) {
            func_001B6EF0(4);
            FIELD(arg0, s8, 2) = (s8)(FIELD(arg0, s8, 2) + 1);
            return;
        }
        if (temp_a0 & 0x10) {
            func_001B6EF0(1);
            func_001BA7A0(7);
            FIELD(F2_D_0024B074, s32, 0x24) = 0x14;
            FIELD(arg0, s8, 2) = 0x63;
        }
        break;
    case 3:
        if (FIELD(F2_D_0024B074, s32, 0xC) == 0) {
            func_001C0940(5, 1);
        } else {
            func_001C0940(5, 2);
        }
        FIELD(arg0, s8, 2) = (s8)(FIELD(arg0, s8, 2) + 1);
        break;
    case 4:
        if (F2_func_001C2E20() == 0) {
            if ((FIELD(F2_D_0024B074, s32, 0xC) == 1) && (func_001BF5B0() >= 0)) {
                func_001C0940(1, 1);
                FIELD(arg0, s8, 2) = (s8)(FIELD(arg0, s8, 2) + 1);
                return;
            }
            FIELD(F2_D_0024B074, s32, 0x24) = 5;
            FIELD(arg0, s8, 2) = 1;
        }
        break;
    case 5:
        if (F2_func_001C2E20() == 0) {
            FIELD(F2_D_0024B074, s32, 0x24) = 5;
            FIELD(arg0, s8, 2) = 1;
        }
        break;
    case 0x63:
        temp_v1_2 = FIELD(F2_D_0024B074, s32, 0x24) - 1;
        FIELD(F2_D_0024B074, s32, 0x24) = temp_v1_2;
        if (temp_v1_2 == 0) {
            F2_func_00544250(arg0);
        }
        break;
    }
}


void F2_func_00544250(u8 *arg0) {
    func_001B39B0(6);
    func_001D6CD0();
    func_001AECB0((s32)F2_func_005442B0);
    func_001AECB0((s32)F2_func_00543C40);
    func_001BA870();
    func_005403B0(arg0);
}


void F2_func_005442B0(void) {
    s32 sp1C;

    sp1C = func_001D04D0(9);
    if (sp1C != 0) {
        func_001AE290();
        func_001AE9C0(0xD, 0);
        func_001AE9C0(0x5F, 5);
        func_001AE9C0(0x60, 0);
        func_001AE9C0(0x63, 0);
        func_001AE9C0(0x6C, 0);
        func_0019CD60(1, &sp1C);
        func_001AE9C0(4, (u32)sp1C);
        func_001AE430(4, 5);
        F2_func_0054E6B0(F2_D_00568710, F2_D_0024B098);
        F2_func_0054E6B0(F2_D_00568710, F2_D_0024B09C);
    }
}


void F2_func_00544370(u8 *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_a0;
    u32 temp_v0;

    if (FIELD(arg0, s8, 2) != 0) {
        FIELD(F2_D_0024B074, u8 *, 0x22B0) = arg0;
        temp_f1 = F2_D_0024B098 + F2_D_00249198;
        F2_D_0024B098 = temp_f1;
        if (!(temp_f1 < 512.0f)) {
            F2_D_0024B098 = temp_f1 - 512.0f;
        }
        temp_f1_2 = F2_D_0024B09C + F2_D_002491EC;
        F2_D_0024B09C = temp_f1_2;
        if (!(temp_f1_2 < 512.0f)) {
            F2_D_0024B09C = temp_f1_2 - 512.0f;
        }
    }
    temp_a0 = FIELD(arg0, s8, 2);
    if (temp_a0 != 4) {
        if (temp_a0 != 3) {
            if (temp_a0 != 2) {
                if (temp_a0 != 1) {
                    if (temp_a0 != 0) {
                        return;
                    }
                    func_001D6D00();
                    func_001B89B0();
                    F2_func_005448B0((s32) ((u8 *)(u8 *)arg0 + 0x228));
                    func_001AEC40((s32) F2_func_005442B0);
                    FIELD(arg0, s8, 2) = (s8) (FIELD(arg0, s8, 2) + 1);
                    return;
                }
                FIELD(F2_D_0024B074, u16, 0x34) = (u16) FIELD(arg0, u16, 0x58);
                FIELD(F2_D_0024B074, u16, 0x36) = (u16) FIELD(arg0, u16, 0x56);
                FIELD(F2_D_0024B074, u16, 0x38) = (u16) FIELD(arg0, u16, 0x5A);
                if (FIELD(arg0, s32, 0x68) == 0) {
                    F2_func_00544690(arg0);
                }
            } else {
                FIELD(F2_D_0024B074, u16, 0x34) = (u16) FIELD(arg0, u16, 0x58);
                FIELD(F2_D_0024B074, u16, 0x36) = (u16) FIELD(arg0, u16, 0x56);
                FIELD(F2_D_0024B074, u16, 0x38) = (u16) FIELD(arg0, u16, 0x5A);
                temp_v0 = FIELD(F2_D_0024B074, u32, 0);
                switch (temp_v0) {
                case 1:
                    F2_func_00549BB0();
                    break;
                case 2:
                    F2_func_005450A0(arg0, 0);
                    break;
                case 3:
                    F2_func_00545B20(arg0);
                    break;
                case 4:
                    F2_func_00546180();
                    break;
                case 5:
                    F2_func_005461A0();
                    break;
                case 6:
                    F2_func_005461C0();
                    break;
                }
                F2_func_00546290();
            }
        }
    } else {
        func_001B39B0(6U);
        func_001D6CD0();
        func_001AECB0((s32) F2_func_005442B0);
        F2_func_00546420();
        func_005403B0(arg0);
    }
}


void F2_func_005445A0(void) {
    func_001AEC00();
    FIELD(FIELD(F2_D_0024B074, u8 *, 0x22B0), s8, 2) = 4;
    func_001B39B0(6);
}


void F2_func_005445E0(s32 arg0) {
    FIELD(F2_D_0024B074, s32, 0) = 2;
    FIELD(F2_D_0024B074, s8, 8) = 0;
    FIELD(F2_D_0024B074, s32, 0xC) = arg0;
    func_001AECB0((s32)F2_func_005442B0);
    func_001AECB0((s32)F2_func_00549DA0);
}


void F2_func_00544630(s32 arg0) {
    FIELD(F2_D_0024B074, s32, 0) = 3;
    FIELD(F2_D_0024B074, s8, 8) = 0;
    FIELD(F2_D_0024B074, s32, 0xC) = arg0;
}


void F2_func_00544650(u8 *arg0) {
    FIELD(arg0, s32, 4) = 4;
    FIELD(arg0, s32, 8) = 0;
    FIELD(arg0, s32, 0xC) = 0;
}


void F2_func_00544670(u8 *arg0) {
    FIELD(arg0, s32, 4) = 5;
    FIELD(arg0, s32, 8) = 0;
    FIELD(arg0, s32, 0xC) = 0;
}


void F2_func_00544690(u8 *arg0) {
    FIELD(arg0, s8, 2) = 2;
    FIELD(F2_D_0024B074, s32, 0) = 1;
    FIELD(F2_D_0024B074, s8, 8) = 0;
    FIELD(F2_D_0024B074, s32, 0xC) = 0;
}


s32 F2_func_005446C0(void) {
    s32 var_at;
    s32 var_s0;
    u16 temp_v1;

    u32 temp_v1_2;

    temp_v1 = FIELD(F2_D_0024B074, u16, 0x34);
    if (temp_v1 & 0x800) {
        temp_v1_2 = FIELD(F2_D_0024B074, u32, 0);
        var_s0 = temp_v1_2 - 1;
        var_at = temp_v1_2 < 7;
        if (var_s0 <= 0) {
            var_s0 = 6;
            goto block_7;
        }
        goto block_8;
    }
    if (temp_v1 & 0x400) {
        var_s0 = FIELD(F2_D_0024B074, u32, 0) + 1;
        if (var_s0 >= 7) {
            var_s0 = 2;
        }
block_7:
        var_at = FIELD(F2_D_0024B074, u32, 0) < 7;
block_8:
        if (var_at != 0) {
            switch (FIELD(F2_D_0024B074, u32, 0)) {
            case 2:
                F2_func_00544D10();
                break;
            case 3:
                F2_func_005459A0();
                break;
            case 4:
                F2_func_00546170();
                break;
            case 5:
                F2_func_00546190();
                break;
            case 6:
                F2_func_005461B0();
                break;
            }
        }
        FIELD(F2_D_0024B074, s8, 8) = 0;
        FIELD(F2_D_0024B074, u32, 0) = (u32)var_s0;
        return 1;
    }
    return 0;
}


void F2_func_005447C0(u8 *arg0) {
    FIELD(arg0, s32, 4) = 2;
    FIELD(arg0, s32, 8) = 2;
    FIELD(arg0, s32, 0xC) = 0;
}


void F2_func_005447E0(void) {
    u8 frame[0x160];
    s32 *var_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 var_s3;

    u16 *temp_s4;

    D_00306590.unk1A = 0xFFFF;
    sprintf((char *)(frame + 0x60), (const char *)F2_D_0056BC40);
    temp_s1 = D_00306590.unk4C;
    if (func_001CFBB0((const char *)(frame + 0x60), (u8 *) temp_s1, 0x10001, 0) > 0) {
        temp_s2 = FIELD(temp_s1, s32, 4);
        var_s0 = (s32 *)(temp_s1 + 8);
        var_s3 = 0;
        temp_s4 = (u16 *)(D_00306590.unk4C + 0x180000);
        while (var_s3 < temp_s2) {
            func_001AE810((u16 *)(temp_s1 + *var_s0), temp_s4);
            func_001CFE20(var_s3 + 0x2600, (u32)temp_s4);
            var_s0 = (s32 *)((u8 *)var_s0 + 8);
            var_s3 += 1;
        }
    }
}


void F2_func_005448B0(s32 arg0) {
    s32 temp_a5;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;

    s32 var_s0;

    F2_func_001AEFE0(0);
    F2_func_005447E0();
    F2_D_0024B078 = arg0;
    memset((u8 *) F2_D_0024B078, 0, 0xB10);
    F2_D_0024B074 = arg0 + 0xB40;
    memset((u8 *) F2_D_0024B074, 0, 0x22E8);
    FIELD(F2_D_0024B074, s32, 0x40) = func_0018D6D0(0x38283F, 1);
    temp_a5 = (arg0 + 0x2E67) & ~0x3F;
    FIELD(F2_D_0024B074, s32, 0x44) = (s32)((func_0018D720(FIELD(F2_D_0024B074, s32, 0x40)) + 0x3F) & ~0x3F);
    var_s0 = (temp_a5 + 0x4BF) & ~0x3F;
    FIELD(F2_D_0024B074, s32, 0x2114) = (s32)(FIELD(F2_D_0024B074, s32, 0x44) + 0x232300);
    FIELD(F2_D_0024B074, s32, 0x222C) = temp_a5;
    FIELD(F2_D_0024B074, s32, 0x2230) = (s32)(temp_a5 + 0x240);
    FIELD(F2_D_0024B074, s32, 0x2244) = var_s0;
    temp_v0 = func_001CFBB0((const char *)F2_D_0056BC50, (u8 *) FIELD(F2_D_0024B074, s32, 0x2244), 0x10001, 0);
    if (temp_v0 != 0) {
        temp_v1 = FIELD(F2_D_0024B074, s32, 0x2244);
        FIELD(F2_D_0024B074, s32, 0x2248) = (s32)(temp_v1 + FIELD(temp_v1, s32, 0));
        FIELD(F2_D_0024B074, s32, 0x224C) = (s32)FIELD(temp_v1, s32, 4);
        FIELD(F2_D_0024B074, s32, 0x2250) = (s32)(FIELD(F2_D_0024B074, s32, 0x2244) + FIELD(temp_v1, s32, 8));
        FIELD(F2_D_0024B074, s32, 0x2254) = (s32)FIELD(temp_v1, s32, 0xC);
        FIELD(F2_D_0024B074, s32, 0x2258) = (s32)(FIELD(F2_D_0024B074, s32, 0x2244) + FIELD(temp_v1, s32, 0x10));
        FIELD(F2_D_0024B074, s32, 0x225C) = (s32)FIELD(temp_v1, s32, 0x14);
        FIELD(F2_D_0024B074, s32, 0x2260) = (s32)(FIELD(F2_D_0024B074, s32, 0x2244) + FIELD(temp_v1, s32, 0x18));
        FIELD(F2_D_0024B074, s32, 0x2264) = (s32)FIELD(temp_v1, s32, 0x1C);
        FIELD(F2_D_0024B074, s32, 0x2268) = (s32)(FIELD(F2_D_0024B074, s32, 0x2244) + FIELD(temp_v1, s32, 0x20));
        FIELD(F2_D_0024B074, s32, 0x226C) = (s32)FIELD(temp_v1, s32, 0x24);
        temp_v1_2 = FIELD(F2_D_0024B074, s32, 0x2244) + temp_v0;
        FIELD(F2_D_0024B074, s32, 0x2274) = temp_v1_2;
        temp_v1_3 = temp_v1_2 + FIELD(F2_D_0024B074, s32, 0x224C);
        FIELD(F2_D_0024B074, s32, 0x2278) = temp_v1_3;
        temp_v1_4 = temp_v1_3 + FIELD(F2_D_0024B074, s32, 0x2254);
        FIELD(F2_D_0024B074, s32, 0x2288) = temp_v1_4;
        temp_v1_5 = temp_v1_4 + FIELD(F2_D_0024B074, s32, 0x224C);
        FIELD(F2_D_0024B074, s32, 0x228C) = temp_v1_5;
        temp_v1_6 = temp_v1_5 + FIELD(F2_D_0024B074, s32, 0x2254);
        FIELD(F2_D_0024B074, s32, 0x229C) = temp_v1_6;
        temp_v1_7 = temp_v1_6 + FIELD(F2_D_0024B074, s32, 0x224C);
        FIELD(F2_D_0024B074, s32, 0x22A0) = temp_v1_7;
        temp_s0 = (temp_v1_7 + FIELD(F2_D_0024B074, s32, 0x2254) + 0x3F) & ~0x3F;
        FIELD(F2_D_0024B074, s32, 0x2270) = temp_s0;
        var_s0 = temp_s0 + 0x100000;
        F2_func_00544B40();
    }
    FIELD(F2_D_0024B074, s32, 0x22D8) = (s32)FIELD(F2_D_0024B074, s32, 0x2270);
    FIELD(F2_D_0024B074, s32, 0x22DC) = (s32)(FIELD(F2_D_0024B074, s32, 0x22D8) + 0x8000);
    FIELD(F2_D_0024B074, s32, 0x22BC) = (s32)(var_s0 - (arg0 + 0xB40));
    func_001B1910(0x400);
    FIELD(F2_D_0024B074, s32, 0xE8) = 0;
    F2_func_00547C50(0);
    func_001B39B0(7);
    func_001B3920();
}


void F2_func_00544B40(void) {
}


void F2_func_00544B50(void) {
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    func_001B4380(0x80808000);
    func_001B4320(0x40, 0x20);
    func_001B43C0(F2_D_0056BC60);
    func_001B4300(0x10);
    func_001B4320(0x40, 0x38);
    if (FIELD(F2_D_0024B074, s32, 0xC) == 0) {
        func_001B4380(0x80008080);
    } else {
        func_001B4380(0x80808080);
    }
    func_001B43C0(F2_D_0056B9C8);
    func_001B4320(0x40, 0x48);
    if (FIELD(F2_D_0024B074, s32, 0xC) == 1) {
        func_001B4380(0x80008080);
    } else {
        func_001B4380(0x80808080);
    }
    func_001B43C0(F2_D_0056BC70);
}


void F2_func_00544C40(void) {
    FIELD(F2_D_0024B074, s32, 0x54) = 0;
    FIELD(F2_D_0024B074, s32, 0x50) = (s32)FIELD(F2_D_0024B074, s32, 0x54);
    FIELD(F2_D_0024B074, s32, 0x58) = (s32)FIELD(F2_D_0024B074, s32, 0x54);
    FIELD(F2_D_0024B074, s32, 0x5C) = 7;
    FIELD(F2_D_0024B074, s32, 0x2218) = (s32)(func_0019BF60(0x82000) & 0xFFFF);
    FIELD(F2_D_0024B074, s32, 0x221C) = (s32)FIELD(F2_D_0024B074, s32, 0x2218);
    FIELD(F2_D_0024B074, s32, 0x2220) = (s32)(FIELD(F2_D_0024B074, s32, 0x221C) + 0x800);
    FIELD(F2_D_0024B074, s32, 0x48) = (s32)FIELD(F2_D_0024B074, s32, 0x2250);
    FIELD(F2_D_0024B074, s32, 0x4C) = (s32)FIELD(F2_D_0024B074, s32, 0x2254);
    FIELD(F2_D_0024B074, s32, 0x9C) = 1;
    FIELD(F2_D_0024B074, s32, 0xA0) = 0;
    FIELD(F2_D_0024B074, s32, 0x90) = 0x3F800000;
    FIELD(F2_D_0024B074, s32, 0x94) = 0x3F800000;
    FIELD(F2_D_0024B074, s8, 0x3D) = 0;
    FIELD(F2_D_0024B074, s8, 0x3C) = 0;
    func_001AEC40((s32)F2_func_005458B0);
}


void F2_func_00544D10(void) {
    s32 temp_v1;

    FIELD(F2_D_0024B078, s32, 0x18) = (s32)FIELD(F2_D_0024B074, s32, 0xC);
    temp_v1 = FIELD(F2_D_0024B078, s32, 0x18);
    FIELD(F2_D_0024B078, s32, 0x28) = (s32)(((temp_v1 < 0) ? (s32)(temp_v1 + 0xF) >> 4 : temp_v1 >> 4) * 0x10);
    F2_func_0054A190((u8 *) F2_D_0024B078);
    func_001AECB0((s32)F2_func_005458B0);
    func_001AEC40((s32)F2_func_005442B0);
    func_001AEC40((s32)F2_func_00549DA0);
    FIELD(F2_D_0024B074, s8, 8) = 0;
    func_0019C020((u32)FIELD(F2_D_0024B074, u16, 0x2218));
    FIELD(F2_D_0024B074, s32, 0x2218) = 0;
}


void F2_func_00544DA0(s32 arg0) {
    u8 frame[0x50];

    u8 *temp_a1;

    FIELD(F2_D_0024B074, s8, 0x2118) = 0;
    if (arg0 < FIELD(F2_D_0024B074, s32, 0x4C)) {
        temp_a1 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x48) + (arg0 * 0x98));
        if (FIELD(temp_a1, s8, 8) != 0) {
            func_001BFFB0((char *)((u8 *)temp_a1 + 8), (char *)(frame + 0x10));
            sprintf((char *)(F2_D_0024B074 + 0x2118), (const char *)F2_D_0056BC80, (frame + 0x10));
        }
    }
}


void F2_func_00544E20(void) {
    FIELD(F2_D_0024B074, u16, 0x3A) = 0;
    if (D_003064FC > 0) {
        FIELD(F2_D_0024B074, u16, 0x3A) = (u16)(FIELD(F2_D_0024B074, u16, 0x3A) | 8);
    }
    if (D_003064FC < 0) {
        FIELD(F2_D_0024B074, u16, 0x3A) = (u16)(FIELD(F2_D_0024B074, u16, 0x3A) | 4);
    }
    if (D_003064FE > 0) {
        FIELD(F2_D_0024B074, u16, 0x3A) = (u16)(FIELD(F2_D_0024B074, u16, 0x3A) | 2);
    }
    if (D_003064FE < 0) {
        FIELD(F2_D_0024B074, u16, 0x3A) = (u16)(FIELD(F2_D_0024B074, u16, 0x3A) | 1);
    }
}


void F2_func_00544EB0(void) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f4;

    f32 temp_f5;

    temp_f0 = FIELD(F2_D_0024B074, f32, 0x90);
    temp_f1 = FIELD(F2_D_0024B074, f32, 0x94);
    if (temp_f1 < temp_f0) {
        temp_f3 = temp_f0 - temp_f1;
        FIELD(F2_D_0024B074, f32, 0x88) += ((640.0f * temp_f3) / 2.0f);
        FIELD(F2_D_0024B074, f32, 0x8C) += ((402.0f * temp_f3) / 2.0f);
        if (!(FIELD(F2_D_0024B074, f32, 0x88) <= 0.0f)) {
            FIELD(F2_D_0024B074, f32, 0x88) = 0.0f;
        }
        if (!(FIELD(F2_D_0024B074, f32, 0x8C) <= 22.0f)) {
            FIELD(F2_D_0024B074, f32, 0x8C) = 22.0f;
        }
        temp_f4 = FIELD(F2_D_0024B074, f32, 0x94);
        temp_f2 = FIELD(F2_D_0024B074, f32, 0x88);
        temp_f1_2 = (402.0f * temp_f4) + FIELD(F2_D_0024B074, f32, 0x8C);
        temp_f0_2 = (640.0f * temp_f4) + temp_f2;
        if (temp_f0_2 < 640.0f) {
            FIELD(F2_D_0024B074, f32, 0x88) = (f32)(temp_f2 - (temp_f0_2 - 640.0f));
        }
        temp_f0_3 = (f32)0x1A9;
        if (temp_f1_2 < temp_f0_3) {
            FIELD(F2_D_0024B074, f32, 0x8C) -= (temp_f1_2 - temp_f0_3);
        }
    } else if (!(temp_f1 <= temp_f0)) {
        temp_f5 = temp_f1 - temp_f0;
        FIELD(F2_D_0024B074, f32, 0x88) -= ((640.0f * temp_f5) / 2.0f);
        FIELD(F2_D_0024B074, f32, 0x8C) -= ((402.0f * temp_f5) / 2.0f);
        temp_f1_3 = 640.0f * FIELD(F2_D_0024B074, f32, 0x94);
        if ((temp_f1_3 + FIELD(F2_D_0024B074, f32, 0x88)) < 640.0f) {
            FIELD(F2_D_0024B074, f32, 0x88) = (f32)(640.0f - temp_f1_3);
        }
        temp_f0_4 = (f32)0x1A9;
        temp_f2_2 = 402.0f * FIELD(F2_D_0024B074, f32, 0x94);
        if ((temp_f2_2 + FIELD(F2_D_0024B074, f32, 0x8C)) < temp_f0_4) {
            FIELD(F2_D_0024B074, f32, 0x8C) = (f32)(temp_f0_4 - temp_f2_2);
        }
    }
}


void F2_func_005450A0(u8 *arg0, s32 arg2) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f2;
    f32 temp_f3;
    s32 temp_v0;
    s32 temp_v1_3;
    s32 var_s0;
    u16 temp_v1;
    u16 temp_v1_2;
    u32 temp_a0_2;

    u32 temp_a0_3;

    F2_func_00544E20();
    switch (FIELD(F2_D_0024B074, u8, 8)) {
    case 0:
        F2_func_00544C40();
        FIELD(F2_D_0024B074, u8, 8) = (u8)(FIELD(F2_D_0024B074, u8, 8) + 1);
    case 1:
        FIELD(F2_D_0024B074, s32, 0xA0) = (s32)FIELD(F2_D_0024B074, s32, 0xC);
        FIELD(F2_D_0024B074, u8, 8) = (u8)(FIELD(F2_D_0024B074, u8, 8) + 1);
    case 2:
        F2_func_00544DA0(FIELD(F2_D_0024B074, s32, 0xA0));
        if (FIELD(F2_D_0024B074, s8, 0x2118) == 0) {
            FIELD(F2_D_0024B074, s32, 0xC) = (s32)(s16)FIELD(F2_D_0024B074, s16, 0xA0);
            FIELD(F2_D_0024B074, u8, 8) = 1;
            return;
        }
        FIELD(F2_D_0024B074, u8, 8) = (u8)(FIELD(F2_D_0024B074, u8, 8) + 1);
    case 3:
        if (F2_func_005461D0(FIELD(F2_D_0024B074, s32, 0xA0), FIELD(F2_D_0024B074, s32, 0x54), 0) == 0) {
            FIELD(F2_D_0024B074, u8, 8) = (u8)(FIELD(F2_D_0024B074, u8, 8) + 1);
        case 4:
            if (F2_func_00546240(FIELD(F2_D_0024B074, s32, 0x54)) != 0) {
                func_001AE810(FIELD(F2_D_0024B074, u16 *, 0x2110), (u16 *)(FIELD(F2_D_0024B074, s32, 0x44) + (FIELD(F2_D_0024B074, s32, 0x54) * 0x50500)));
                FIELD(F2_D_0024B074, s8, 0x3C) = 0;
                F2_func_00546590();
                FIELD(F2_D_0024B074, f32, 0x90) = 1.0f;
                FIELD(F2_D_0024B074, f32, 0x94) = 1.0f;
                FIELD(F2_D_0024B074, f32, 0x88) = 0.0f;
                FIELD(F2_D_0024B074, f32, 0x8C) = 22.0f;
                FIELD(F2_D_0024B074, u8, 8) = 0xA;
                FIELD(F2_D_0024B074, u32, 0xA4) = 0x808080;
                return;
            }
        } else {
        }
        break;
    case 5:
        if (F2_func_005463F0() != 0) {
            func_001B6EF0(7);
            F2_func_00544D10();
            F2_func_00544690(arg0);
            return;
        }
        if (FIELD(F2_D_0024B074, u16, 0x34) & 0x200) {
            func_001B6EF0(0);
            FIELD(F2_D_0024B074, u8, 0x3D) = (u8)(FIELD(F2_D_0024B074, u8, 0x3D) ^ 1);
        }
        var_s0 = FIELD(F2_D_0024B074, s32, 0xC);
        temp_v1 = FIELD(F2_D_0024B074, u16, 0x34);
        if (temp_v1 & 0x800) {
loop_24:
            if (var_s0 != 0) {
                var_s0 -= 1;
            } else {
                var_s0 = FIELD(F2_D_0024B074, s32, 0x4C) - 1;
            }
            if (var_s0 != FIELD(F2_D_0024B074, s32, 0xC)) {
                if (F2_func_00549A20(0, var_s0) != 0) {
                    FIELD((u8 *) F2_D_0024B074, s8, 0x3C) = 2;
                    func_001B6EF0(4);
                    FIELD(F2_D_0024B074, s32, 0xA0) = var_s0;
                    F2_func_00544DA0(FIELD(F2_D_0024B074, s32, 0xA0));
                    if (FIELD(F2_D_0024B074, s8, 0x2118) == 0) {
                        FIELD(F2_D_0024B074, s8, 0x3C) = 0;
                        FIELD(F2_D_0024B074, s32, 0xA0) = (s32)FIELD(F2_D_0024B074, s32, 0xC);
                        F2_func_005467A0(0x80808080);
                        return;
                    }
                    FIELD(F2_D_0024B074, s32, 0xC) = (s32)(s16)FIELD(F2_D_0024B074, s16, 0xA0);
                    FIELD(F2_D_0024B074, u8, 8) = 0xB;
                    return;
                }
                goto loop_24;
            }
            goto block_40;
        }
        if (temp_v1 & 0x400) {
loop_31:
            if (var_s0 != (FIELD(F2_D_0024B074, s32, 0x4C) - 1)) {
                var_s0 += 1;
            } else {
                var_s0 = 0;
            }
            if (var_s0 != FIELD(F2_D_0024B074, s32, 0xC)) {
                if (F2_func_00549A20(0, var_s0) != 0) {
                    FIELD((u8 *) F2_D_0024B074, s8, 0x3C) = 1;
                    func_001B6EF0(4);
                    FIELD(F2_D_0024B074, s32, 0xA0) = var_s0;
                    F2_func_00544DA0(FIELD(F2_D_0024B074, s32, 0xA0));
                    if (FIELD(F2_D_0024B074, s8, 0x2118) == 0) {
                        FIELD(F2_D_0024B074, s8, 0x3C) = 0;
                        FIELD(F2_D_0024B074, s32, 0xA0) = (s32)FIELD(F2_D_0024B074, s32, 0xC);
                        F2_func_005467A0(0x80808080);
                        return;
                    }
                    FIELD(F2_D_0024B074, s32, 0xC) = (s32)(s16)FIELD(F2_D_0024B074, s16, 0xA0);
                    FIELD(F2_D_0024B074, u8, 8) = 0xB;
                    return;
                }
                goto loop_31;
            }
            goto block_40;
        }
block_40:
        if (F2_func_005463F0() != 0) {
            func_001B6EF0(7);
            FIELD(F2_D_0024B074, s32, 0xC) = (s32)(s16)FIELD(F2_D_0024B074, s16, 0xA0);
            FIELD(F2_D_0024B074, u8, 8) = 1;
            return;
        }
        FIELD(F2_D_0024B074, f32, 0x90) = (f32)FIELD(F2_D_0024B074, f32, 0x94);
        temp_v1_2 = FIELD(F2_D_0024B074, u16, 0x3A);
        if (temp_v1_2 & 1) {
            temp_f1 = F2_D_00249210 + FIELD(F2_D_0024B074, f32, 0x94);
            if (!(temp_f1 >= 2.0f)) {
                FIELD(F2_D_0024B074, f32, 0x94) = temp_f1;
            } else {
                FIELD(F2_D_0024B074, f32, 0x94) = 2.0f;
            }
            F2_func_00544EB0();
        } else if (temp_v1_2 & 2) {
            temp_f1_2 = FIELD(F2_D_0024B074, f32, 0x94) - F2_D_00249210;
            if (temp_f1_2 > 1.0f) {
                FIELD(F2_D_0024B074, f32, 0x94) = temp_f1_2;
            } else {
                FIELD(F2_D_0024B074, f32, 0x94) = 1.0f;
            }
            F2_func_00544EB0();
        } else {
            temp_f3 = FIELD(F2_D_0024B074, f32, 0x94);
            if (!(temp_f3 <= 1.0f)) {
                if (FIELD(F2_D_0024B074, u16, 0x36) & 8) {
                    FIELD(F2_D_0024B074, f32, 0x88) -= (4.0f * temp_f3);
                    temp_f1_3 = 640.0f * FIELD(F2_D_0024B074, f32, 0x94);
                    if ((temp_f1_3 + FIELD(F2_D_0024B074, f32, 0x88)) < 640.0f) {
                        FIELD(F2_D_0024B074, f32, 0x88) = (f32)(640.0f - temp_f1_3);
                    }
                }
                if (FIELD(F2_D_0024B074, u16, 0x36) & 4) {
                    FIELD(F2_D_0024B074, f32, 0x88) += (4.0f * FIELD(F2_D_0024B074, f32, 0x94));
                    if (!(FIELD(F2_D_0024B074, f32, 0x88) <= 0.0f)) {
                        FIELD(F2_D_0024B074, f32, 0x88) = 0.0f;
                    }
                }
                if (FIELD(F2_D_0024B074, u16, 0x36) & 2) {
                    FIELD(F2_D_0024B074, f32, 0x8C) -= (4.0f * FIELD(F2_D_0024B074, f32, 0x94));
                    temp_f0 = (f32)0x1A9;
                    temp_f2 = 402.0f * FIELD(F2_D_0024B074, f32, 0x94);
                    if ((temp_f2 + FIELD(F2_D_0024B074, f32, 0x8C)) < temp_f0) {
                        FIELD(F2_D_0024B074, f32, 0x8C) = (f32)(temp_f0 - temp_f2);
                    }
                }
                if (FIELD(F2_D_0024B074, u16, 0x36) & 1) {
                    FIELD(F2_D_0024B074, f32, 0x8C) += (4.0f * FIELD(F2_D_0024B074, f32, 0x94));
                    if (!(FIELD(F2_D_0024B074, f32, 0x8C) <= 22.0f)) {
                        FIELD(F2_D_0024B074, f32, 0x8C) = 22.0f;
                    }
                }
            }
        }
        F2_func_005467A0(0x80808080);
        break;
    case 0xA:
        temp_a0_2 = FIELD(F2_D_0024B074, u32, 0xA4);
        temp_v1_3 = (temp_a0_2 >> 0x18) & 0xFF;
        if (temp_v1_3 == 0x80) {
            FIELD(F2_D_0024B074, u8, 8) = 5;
        } else {
            FIELD(F2_D_0024B074, u32, 0xA4) = (u32)(((u64)((s64)(s64)temp_a0_2 << 0x28) >> 0x28) | ((((temp_v1_3 + 8) & 0xFF) << 0x18) & 0xFF000000));
        }
        F2_func_005467A0((s32)FIELD(F2_D_0024B074, u32, 0xA4));
        break;
    case 0xB:
        temp_a0_3 = FIELD(F2_D_0024B074, u32, 0xA4);
        temp_v0 = (temp_a0_3 >> 0x18) & 0xFF;
        if (temp_v0 == 0) {
            FIELD(F2_D_0024B074, u8, 8) = 3;
        } else {
            FIELD(F2_D_0024B074, u32, 0xA4) = (u32)(((u64)((s64)(s64)temp_a0_3 << 0x28) >> 0x28) | ((((temp_v0 - 8) & 0xFF) << 0x18) & 0xFF000000));
        }
        F2_func_005467A0((s32)FIELD(F2_D_0024B074, u32, 0xA4));
        break;
    case 0x63:
        F2_func_00544D10();
        FIELD(arg0, s8, 2) = 1;
        break;
    }
}


void F2_func_00545700(s64 arg0, s64 arg1, s16 arg2, s16 arg3) {
    u8 frame[0xB0];
    s16 *var_a0;
    s32 var_s0;
    s32 var_s4;
    s32 var_s5;
    s32 var_v1;
    u8 *var_a1;
    u8 *var_s2;

    u8 *var_s3;

    if (FIELD(F2_D_0024B074, s32, 0) == 2) {
        var_s3 = F2_D_005684D0;
        var_s2 = F2_D_005673A0;
        var_s4 = 7;
    } else {
        var_s3 = F2_D_005684F0;
        var_s2 = F2_D_00567410;
        var_s4 = 8;
    }
    var_s5 = 0;
    while (var_s5 < var_s4) {
        var_a0 = (s16 *)(frame + 0xA0);
        var_v1 = 7;
        var_a1 = var_s2;
        do {
            var_v1 -= 1;
            *var_a0 = FIELD(var_a1, s16, 0);
            var_a1 += 2;
            var_a0 = (s16 *)((u8 *)var_a0 + 2);
        } while (var_v1 > 0);
        var_s2 += 0xE;
        FIELD(frame, s16, 0xA6) += (s16)((s64)arg0);
        FIELD(frame, s16, 0xA8) += (s16)arg1;
        if (var_s5 == 0) {
            FIELD(frame, s16, 0xAA) = arg2;
            FIELD(frame, s16, 0xAC) = arg3;
        }
        F2_func_0054BDB0((frame + 0xA0), (s32)F2_D_00567250, 1, (var_s5 != 0) ? -1 : 0xB0FFFFFF);
        var_s5 += 1;
    }
    func_001B4340(-2);
    func_001B4300(0x10);
    func_001B4370(0);
    func_001B4380(0x80808080);
    var_s0 = arg1 + 0x120;
    while (FIELD(var_s3, u8 *, 0) != NULL) {
        func_001B4320(arg0 + 0x1D6, var_s0);
        func_001B43C0(FIELD(var_s3, u8 *, 0));
        var_s3 += 4;
        var_s0 += 0x16;
    }
}


void F2_func_005458B0(void) {
    u8 temp_a0_2;

    switch (FIELD(F2_D_0024B074, u8, 8)) {
    case 1:
        break;
    case 5:
    case 0xA:
    case 0xB:
        F2_func_005466E0();
        break;
    }
    temp_a0_2 = FIELD(F2_D_0024B074, u8, 0x3D);
    if ((temp_a0_2 != 2) && (temp_a0_2 != 1)) {
        F2_func_00545700(0, 0, 0xF2, 0x80);
    }
}


void F2_func_00545940(void) {
    FIELD(F2_D_0024B074, s32, 0x48) = (s32)FIELD(F2_D_0024B074, s32, 0x2248);
    FIELD(F2_D_0024B074, s32, 0x4C) = (s32)FIELD(F2_D_0024B074, s32, 0x224C);
    FIELD(F2_D_0024B074, s32, 0x9C) = 1;
    FIELD(F2_D_0024B074, s32, 0xA0) = 0;
    FIELD(F2_D_0024B074, s16, 0xE0) = 0x64;
    FIELD(F2_D_0024B074, s8, 0x3C) = 0;
    FIELD(F2_D_0024B074, s8, 0x3D) = 0;
    func_001AEC40((s32)F2_func_00545F80);
}


void F2_func_005459A0(void) {
    s32 temp_v1;

    FIELD(F2_D_0024B078, s32, 0x18) = (s32)FIELD(F2_D_0024B074, s32, 0xC);
    temp_v1 = FIELD(F2_D_0024B078, s32, 0x18);
    FIELD(F2_D_0024B078, s32, 0x28) = (s32)(((temp_v1 < 0) ? (s32)(temp_v1 + 0xF) >> 4 : temp_v1 >> 4) * 0x10);
    F2_func_0054A190((u8 *) F2_D_0024B078);
    func_001AECB0((s32)F2_func_00548CE0);
    func_001AECB0((s32)F2_func_00545F80);
    F2_func_005485F0(1);
    func_001AE8E0(0);
    FIELD(F2_D_0024B074, s8, 8) = 0;
}


s32 F2_func_00545A20(void) {
    s32 temp_v0;
    s32 var_a0;
    s32 var_a1;
    u8 temp_a0;
    u8 *temp_a3;

    u8 *var_a2;

    var_a0 = 0;
    temp_a3 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x2248) + (FIELD(F2_D_0024B074, s32, 0xC) * 0x160));
    do {
        FIELD((F2_D_0024B074 + var_a0), s8, 0xAC) = 0xFF;
        FIELD((F2_D_0024B074 + var_a0), s8, 0xB4) = 0;
        FIELD((F2_D_0024B074 + var_a0), s8, 0xBC) = 0;
        FIELD((F2_D_0024B074 + var_a0), s8, 0xC4) = 0;
        var_a0 += 1;
    } while (var_a0 < 8);
    var_a2 = (u8 *)temp_a3 + 0xC;
    FIELD(F2_D_0024B074, s8, 0xA8) = 0xFF;
    temp_v0 = FIELD(temp_a3, s32, 4);
    var_a1 = 0;
    while (var_a1 < temp_v0) {
        FIELD((F2_D_0024B074 + var_a1), u8, 0xAC) = (u8)FIELD(var_a2, u8, 0);
        FIELD((F2_D_0024B074 + var_a1), u8, 0xB4) = (u8)FIELD(var_a2, u8, 1);
        FIELD((F2_D_0024B074 + var_a1), u8, 0xBC) = (u8)FIELD(var_a2, u8, 2);
        temp_a0 = FIELD(var_a2, u8, 3);
        var_a2 = (u8 *)((u8 *)var_a2 + 4);
        FIELD((F2_D_0024B074 + var_a1), u8, 0xC4) = temp_a0;
        var_a1 += 1;
    }
    if (temp_v0 != 0) {
        FIELD(F2_D_0024B074, s8, 0x3E) = (s8)temp_v0;
        FIELD(F2_D_0024B074, s8, 0x3F) = 0;
        FIELD(F2_D_0024B074, s32, 0x10) = 0;
    }
    return temp_v0;
}


void F2_func_00545B20(u8 *arg0) {
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_s0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_v1;
    u8 temp_a1;

    u8 *var_s1;

    F2_func_00544E20();
    switch (FIELD(F2_D_0024B074, u8, 8)) {
    case 0:
        F2_func_00545940();
        FIELD(F2_D_0024B074, u8, 8) = (u8)(FIELD(F2_D_0024B074, u8, 8) + 1);
    case 1:
        FIELD(F2_D_0024B074, s32, 0xA0) = (s32)FIELD(F2_D_0024B074, s32, 0xC);
        FIELD(F2_D_0024B074, u8, 8) = (u8)(FIELD(F2_D_0024B074, u8, 8) + 1);
        FIELD(F2_D_0024B074, s32, 0x24) = 3;
        break;
    case 2:
        temp_v1 = FIELD(F2_D_0024B074, s32, 0x24) - 1;
        FIELD(F2_D_0024B074, s32, 0x24) = temp_v1;
        if (temp_v1 == 0) {
            FIELD(F2_D_0024B074, u8, 8) = (u8)(FIELD(F2_D_0024B074, u8, 8) + 1);
            if (F2_func_00545A20() == 0) {
                FIELD(F2_D_0024B074, u8, 8) = 5;
                return;
            }
            F2_func_00547C50(1);
            F2_func_00548840();
        case 3:
            temp_a1 = FIELD(F2_D_0024B074, u8, 0x3F);
            if (temp_a1 != FIELD(F2_D_0024B074, u8, 0x3E)) {
                FIELD(F2_D_0024B074, u8, 0xA8) = (u8)FIELD((temp_a1 + F2_D_0024B074), u8, 0xAC);
                FIELD(F2_D_0024B074, u8, 0xA9) = (u8)FIELD((FIELD(F2_D_0024B074, u8, 0x3F) + F2_D_0024B074), u8, 0xB4);
                FIELD(F2_D_0024B074, u8, 0xAA) = (u8)FIELD((FIELD(F2_D_0024B074, u8, 0x3F) + F2_D_0024B074), u8, 0xBC);
                FIELD(F2_D_0024B074, u8, 0xAB) = (u8)FIELD((FIELD(F2_D_0024B074, u8, 0x3F) + F2_D_0024B074), u8, 0xC4);
                if (F2_func_00548370(FIELD(F2_D_0024B074, u8 *, 0x20B8) + (temp_a1 * 0x1100)) != 0) {
                    FIELD(F2_D_0024B074, u8, 8) = 1;
                    return;
                }
                F2_func_00548AC0(FIELD(F2_D_0024B074, u8 *, 0x20B8));
                F2_func_00549040(FIELD(F2_D_0024B074, u8 *, 0x20B8));
                FIELD(F2_D_0024B074, u8, 0x3F) += 1;
                return;
            }
            FIELD(F2_D_0024B074, u8, 8) = 4;
            func_001AE8E0(0);
            FIELD(F2_D_0024B074, s8, 0x3C) = 0;
        case 4:
            if (F2_func_005463F0() != 0) {
                func_001B6EF0(7);
                F2_func_005459A0();
                F2_func_00544690(arg0);
                return;
            }
            var_s1 = FIELD(F2_D_0024B074, u8 *, 0x20B8);
            F2_func_005488F0();
            var_s0 = 0;
            while (var_s0 < (s32)FIELD(F2_D_0024B074, u8, 0x3E)) {
                if (FIELD(F2_D_0024B074, u16, 0x36) & 0x40) {
                    FIELD(var_s1, s16, 0x92) += 0x80;
                }
                if (FIELD(F2_D_0024B074, u16, 0x36) & 0x80) {
                    FIELD(var_s1, s16, 0x92) -= 0x80;
                }
                F2_func_00548AC0(var_s1);
                F2_func_00549040(var_s1);
                var_s0 += 1;
                var_s1 = (u8 *)((u8 *)var_s1 + 0x1100);
            }
            if (FIELD(F2_D_0024B074, u16, 0x34) & 0x200) {
                FIELD(F2_D_0024B074, u8, 0x3D) = (u8)(FIELD(F2_D_0024B074, u8, 0x3D) ^ 1);
                func_001B6EF0(0);
            }
            temp_s0 = FIELD(F2_D_0024B074, s32, 0xC);
            if (FIELD(F2_D_0024B074, u16, 0x34) & 0x800) {
loop_30:
                temp_v1_2 = FIELD(F2_D_0024B074, s32, 0xC);
                if (temp_v1_2 == 0) {
                    var_v1 = FIELD(F2_D_0024B074, s32, 0x224C) - 1;
                } else {
                    var_v1 = temp_v1_2 - 1;
                }
                FIELD(F2_D_0024B074, s32, 0xC) = var_v1;
                temp_a1_2 = FIELD(F2_D_0024B074, s32, 0xC);
                if (temp_s0 != temp_a1_2) {
                    if (F2_func_00549A20(1, temp_a1_2) != 0) {
                        FIELD(F2_D_0024B074, s8, 0x3C) = 2;
                        goto block_36;
                    }
                    goto loop_30;
                }
            } else {
block_36:
                if (FIELD(F2_D_0024B074, u16, 0x34) & 0x400) {
loop_37:
                    FIELD(F2_D_0024B074, s32, 0xC) += 1;
                    if (FIELD(F2_D_0024B074, s32, 0xC) == FIELD(F2_D_0024B074, s32, 0x224C)) {
                        FIELD(F2_D_0024B074, s32, 0xC) = 0;
                    }
                    temp_a1_3 = FIELD(F2_D_0024B074, s32, 0xC);
                    if (temp_s0 != temp_a1_3) {
                        if (F2_func_00549A20(1, temp_a1_3) != 0) {
                            FIELD(F2_D_0024B074, s8, 0x3C) = 1;
                            goto block_42;
                        }
                        goto loop_37;
                    }
                } else {
block_42:
                    if (temp_s0 != FIELD(F2_D_0024B074, s32, 0xC)) {
                        FIELD(F2_D_0024B074, u8, 8) = 1;
                        F2_func_005485F0(1);
                        func_001AE8E0(0);
                        func_001B6EF0(4);
                        return;
                    }
                }
            }
        } else {
        }
        break;
    case 0x63:
        F2_func_005459A0();
        FIELD(arg0, s8, 1) = 1;
        break;
    }
}


void F2_func_00545EE0(void) {
    u8 frame[0x120];

    s32 temp_s0;

    temp_s0 = FIELD(F2_D_0024B074, s32, 0x48) + (FIELD(F2_D_0024B074, s32, 0xC) * 0x160);
    if (F2_func_001B6150((char *)(temp_s0 + 0x60)) != 0) {
        func_001B4340(-2);
        func_001B4300(0x10);
        func_001B4370(0);
        func_001B4380(0x80808080);
        func_001B4320(0x1A4, 0xA0);
        func_001BFFB0((char *)(temp_s0 + 0x60), (char *)(frame + 0x20));
        func_001B43C0((u8 *) (frame + 0x20));
    }
}


void F2_func_00545F80(void) {
    func_001AE9C0(0x6C, 0);
    F2_func_0054BDB0(F2_D_0056734A, (s32)F2_D_00567250, 1, 0x40FFFFFF);
    F2_func_0054B0A0();
    func_001AE9C0(0x6C, 1);
    F2_func_0054BDB0(F2_D_00567480, (s32)F2_D_00567250, 4, -0x01000000);
    if (FIELD(F2_D_0024B074, u8, 8) == 4) {
        F2_func_00548CE0();
    }
    func_001AE9C0(0x6C, 1);
    func_001A0170(0, 0);
    func_001AE9C0(0x6C, 0);
    if (FIELD(F2_D_0024B074, u8, 0x3D) != 2) {
        F2_func_0054BDB0(F2_D_00567320, (s32)F2_D_00567250, 3, -1);
        switch (FIELD(F2_D_0024B074, u8, 0x3C)) {
        case 0:
            F2_func_0054BDB0(F2_D_00567360, (s32)F2_D_00567250, 1, -1);
            F2_func_0054BDB0(F2_D_0056736E, (s32)F2_D_00567250, 1, -1);
            F2_func_00545EE0();
            break;
        case 1:
            F2_func_0054BDB0(F2_D_00567360, (s32)F2_D_00567250, 1, -1);
            F2_func_0054BDB0(F2_D_0056738E, (s32)F2_D_00567250, 1, -1);
            break;
        case 2:
            F2_func_0054BDB0(F2_D_00567380, (s32)F2_D_00567250, 1, -1);
            F2_func_0054BDB0(F2_D_0056736E, (s32)F2_D_00567250, 1, -1);
            break;
        }
        if (FIELD(F2_D_0024B074, u8, 0x3D) != 1) {
            F2_func_00545700(0, 0, 0xF2, 0x94);
        }
    }
}


void F2_func_00546170(void) {
}


void F2_func_00546180(void) {
    F2_func_005446C0();
}


void F2_func_00546190(void) {
}


void F2_func_005461A0(void) {
    F2_func_005446C0();
}


void F2_func_005461B0(void) {
}


void F2_func_005461C0(void) {
    F2_func_005446C0();
}


s32 F2_func_005461D0(s32 arg0, s32 arg1, s32 arg2) {
    if (F2_D_0024B074 == 0) {
        return 1;
    }
    if (FIELD(F2_D_0024B074, s32, 0x20F0) != 0) {
        return 1;
    }
    FIELD(F2_D_0024B074, s32, 0x2110) = (s32)D_00306590.unk4C;
    FIELD(F2_D_0024B074, s32, 0x20F4) = arg2;
    FIELD(F2_D_0024B074, s32, 0x20F8) = arg0;
    FIELD(F2_D_0024B074, s32, 0x20FC) = arg1;
    FIELD(F2_D_0024B074, s32, 0x20F0) = 1;
    FIELD((arg1 + F2_D_0024B074), s8, 0x2100) = 1;
    return 0;
}


s32 F2_func_00546240(s32 arg0) {
    u8 temp_a0;

    if (F2_D_0024B074 == 0) {
        return -1;
    }
    temp_a0 = FIELD((arg0 + F2_D_0024B074), u8, 0x2100);
    if (temp_a0 == 1) {
        return 0;
    }
    if (temp_a0 == 2) {
        return 1;
    }
    return -1;
}


void F2_func_00546290(void) {
    s32 temp_a0;
    s32 temp_a0_2;

    s32 temp_v0;

    if (F2_D_0024B074 != 0) {
        temp_a0 = FIELD(F2_D_0024B074, s32, 0x20F0);
        switch (temp_a0) {
        default:
            if (temp_a0 != 0) {
            }
            break;
        case 1:
            temp_v0 = F2_func_001A9770((s8 *)(F2_D_0024B074 + 0x2118), 1);
            FIELD(F2_D_0024B074, s32, 0x2108) = temp_v0;
            if (temp_v0 == 0) {
                FIELD(F2_D_0024B074, s32, 0x20F0) = 0;
                FIELD((FIELD(F2_D_0024B074, s32, 0x20FC) + F2_D_0024B074), s8, 0x2100) = 0;
                return;
            }
            FIELD(F2_D_0024B074, s32, 0x210C) = ADXF_GetFsizeSct((ADXF)FIELD(F2_D_0024B074, s32, 0x2108));
            ADXF_ReadNw((ADXF)FIELD(F2_D_0024B074, s32, 0x2108), FIELD(F2_D_0024B074, s32, 0x210C), FIELD(F2_D_0024B074, u8 *, 0x2114));
            FIELD(F2_D_0024B074, s32, 0x20F0) = 2;
            goto block_9;
            break;
        case 2:
            block_9:
                            if (ADXF_GetStat((ADXF)FIELD(F2_D_0024B074, s32, 0x2108)) == 3) {
                                if (FIELD(F2_D_0024B074, s32, 0x20F4) == 0) {
                                    memcpy(FIELD(F2_D_0024B074, u8 *, 0x2110), FIELD(F2_D_0024B074, u8 *, 0x2114), FIELD(F2_D_0024B074, s32, 0x210C) << 0xB);
                                }
                                FIELD((FIELD(F2_D_0024B074, s32, 0x20FC) + F2_D_0024B074), s8, 0x2100) = 2;
                                FIELD(F2_D_0024B074, s32, 0x20F0) = 0;
                                ADXF_Close((ADXF)FIELD(F2_D_0024B074, s32, 0x2108));
                                FIELD(F2_D_0024B074, s32, 0x2108) = 0;
                            }
            break;
        case 3:
            temp_a0_2 = FIELD(F2_D_0024B074, s32, 0x2108);
            if (temp_a0_2 != 0) {
                ADXF_Close((ADXF)temp_a0_2);
                FIELD(F2_D_0024B074, s32, 0x2108) = 0;
                FIELD((FIELD(F2_D_0024B074, s32, 0x20FC) + F2_D_0024B074), s8, 0x2100) = 0;
            }
            FIELD(F2_D_0024B074, s32, 0x20F0) = 0;
            break;
        }
    }
}


s32 F2_func_005463F0(void) {
    if (F2_D_0024B074 == 0) {
        return 0;
    }
    return (FIELD(F2_D_0024B074, u16, 0x34) & 0x10) != 0;
}


void F2_func_00546420(void) {
    s32 temp_a0;

    F2_D_00311D34 = FIELD(F2_D_0024B078, s32, 0x24);
    F2_func_005485F0(0);
    func_001D0300(0x2600, 0x10);
    temp_a0 = FIELD(F2_D_0024B074, s32, 0x40);
    if (temp_a0 != 0) {
        func_0018D710(temp_a0);
    }
    F2_D_0024B074 = 0;
    func_001AD470();
    F2_func_001AEFE0(1);
}


void F2_func_00546480(s32 arg0) {
    s32 temp_v1;
    s32 var_a0;
    u8 *var_a4;
    u8 temp_v1_3;
    u8 *temp_a4;

    u8 *temp_v1_2;

    temp_v1 = arg0 * 2;
    FIELD((temp_v1 + F2_D_0024B074), s16, 0x68) = 0;
    FIELD((temp_v1 + F2_D_0024B074), s16, 0x78) = 0;
    FIELD(F2_D_0024B074, u8 *, 0x2224) = NULL;
    FIELD(F2_D_0024B074, u8 *, 0x2228) = NULL;
    if (FIELD((arg0 + F2_D_0024B074), u8, 0x2100) == 2) {
        var_a0 = 0;
        temp_a4 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x44) + (arg0 * 0x50500));
        FIELD((temp_v1 + F2_D_0024B074), u16, 0x68) = (u16)FIELD(temp_a4, u16, 0x94);
        FIELD((temp_v1 + F2_D_0024B074), u16, 0x78) = (u16)FIELD(temp_a4, u16, 0x96);
        temp_v1_2 = (u8 *)(temp_v1 + F2_D_0024B074);
        FIELD(F2_D_0024B074, u8 *, 0x2224) = (u8 *) ((u8 *)temp_a4 + 0x100);
        FIELD(F2_D_0024B074, u8 *, 0x2228) = (u8 *) (FIELD(F2_D_0024B074, u8 *, 0x2224) + (FIELD(temp_v1_2, u16, 0x68) * FIELD(temp_v1_2, u16, 0x78)));
        var_a4 = FIELD(F2_D_0024B074, u8 *, 0x2228) + 3;
        do {
            temp_v1_3 = *var_a4;
            if (temp_v1_3 != 0) {
                if (temp_v1_3 == 0xFF) {
                    *var_a4 = 0x80;
                } else {
                    *var_a4 = (u8)((s32)temp_v1_3 >> 1);
                    if (*var_a4 == 0) {
                        *var_a4 = 1;
                    }
                }
            }
            var_a0 += 1;
            var_a4 += 4;
        } while (var_a0 < 0x100);
    }
}


void F2_func_00546590(void) {
    s32 temp_a5;
    s32 temp_s0;
    s32 temp_v0;
    s32 var_s1;
    u8 *temp_a0;

    u8 *temp_t4;

    FIELD(F2_D_0024B074, s32, 0x2240) = 0;
    temp_a5 = FIELD(F2_D_0024B074, s32, 0x54);
    F2_func_00546480(temp_a5);
    temp_a0 = (u8 *)((temp_a5 * 2) + F2_D_0024B074);
    if (FIELD(temp_a0, u16, 0x68) != 0) {
        if (FIELD(temp_a0, u16, 0x78) == 0) {
            return;
        }
        var_s1 = 0;
        FIELD(F2_D_0024B074, s32, 0x98) = 0x3F800000;
        FIELD(F2_D_0024B074, s32, 0x94) = (s32)FIELD(F2_D_0024B074, s32, 0x98);
        do {
            temp_s0 = var_s1 * 4;
            temp_t4 = FIELD((F2_D_0024B074 + temp_s0), u8 *, 0x222C);
            FIELD(temp_t4, s32, 0) = 0x10000004;
            FIELD(temp_t4, s32, 4) = 0;
            FIELD(temp_t4, s32, 8) = 0;
            FIELD(temp_t4, s32, 0xC) = 0x51000004;
            FIELD(temp_t4, s64, 0x10) = (s64)(3 | ((s64)0x10000000 << 0x20));
            FIELD(temp_t4, s64, 0x18) = 0xE;
            FIELD(temp_t4, s64, 0x20) = 0x3000F;
            FIELD(temp_t4, s64, 0x28) = 0x47;
            FIELD(temp_t4, s64, 0x30) = 0x44;
            FIELD(temp_t4, s64, 0x38) = 0x42;
            FIELD(temp_t4, s64, 0x40) = 5;
            FIELD(temp_t4, s64, 0x48) = 8;
            temp_v0 = F2_func_00546820((u32 *)(F2_func_005467E0((u32 *)((u8 *)temp_t4 + 0x50))));
            FIELD((F2_D_0024B074 + temp_s0), s32, 0x2234) = temp_v0;
            F2_func_00546870((u8 *) temp_v0, 0);
            var_s1 += 1;
        } while (var_s1 < 2);
        FIELD(F2_D_0024B074, s32, 0x223C) = 0;
        FIELD(F2_D_0024B074, s32, 0x2240) = 1;
    }
}


void F2_func_005466E0(void) {
    if (FIELD(F2_D_0024B074, s32, 0x2240) != 0) {
        func_001AE290();
        func_001AE9C0(0x63, 0);
        func_001AE9C0(0x5F, 5);
        func_001AE9C0(0x60, 0);
        func_001AE9C0(0x6C, 0);
        func_001AE9C0(0xD, 0);
        func_001AE430(4, 5);
        func_0018C9A0((u32)((u64)((s64)FIELD(((FIELD(F2_D_0024B074, s32, 0x223C) * 4) + F2_D_0024B074), s32, 0x222C) << 0x24) >> 0x24), &D_00281AF0);
        func_001AE9C0(0x6C, 1);
        FIELD(F2_D_0024B074, s32, 0x223C) = (s32)(FIELD(F2_D_0024B074, s32, 0x223C) ^ 1);
        func_0018D0E0();
    }
}


void F2_func_005467A0(s32 arg0) {
    F2_func_00546870(FIELD(F2_D_0024B074, u8 *, 0x2234), arg0);
    F2_func_00546870(FIELD(F2_D_0024B074, u8 *, 0x2238), arg0);
}


s32 F2_func_005467E0(u32 *arg0) {
    return (s32)(func_001B56E0(arg0, FIELD(F2_D_0024B074, u32, 0x2228), FIELD(F2_D_0024B074, s32, 0x2220), 1, 0, 0, 0, 0x10, (s32)0x10));
}


s32 F2_func_00546820(u32 *arg0) {
    u16 temp_a7;

    u8 *temp_v0;

    temp_v0 = (u8 *)((FIELD(F2_D_0024B074, s32, 0x54) * 2) + F2_D_0024B074);
    temp_a7 = FIELD(temp_v0, u16, 0x68);
    return (s32)(func_001B56E0(arg0, FIELD(F2_D_0024B074, u32, 0x2224), FIELD(F2_D_0024B074, s32, 0x221C), (s32)(temp_a7 >> 6), 0x13, 0, 0, (s32)temp_a7, (s32)(s64)FIELD(temp_v0, u16, 0x78)));
}


void F2_func_00547230(u8 *arg0, s32 arg1, f32 fparg0, f32 fparg1) {
    s32 temp_a0;
    u32 var_s3;
    u8 var_s2;

    u8 *temp_v1;

    temp_a0 = FIELD(arg0, s32, 0xFBC);
    if (temp_a0 != 4) {
        var_s2 = 2;
        if (temp_a0 != 3) {
            var_s2 = FIELD(FIELD(arg0, u8 *, 0x514), u8, 1);
        }
    } else {
        var_s2 = 2;
    }
    var_s3 = 0;
    while (var_s3 < var_s2) {
        F2_func_00546DB0(arg0, FIELD(arg0, u8 *, 0x514), arg1, var_s3 & 0xFFFF, fparg0, fparg1);
        temp_v1 = arg0 + (var_s3 << 5);
        var_s3 += 1;
        FIELD(temp_v1, s16, 0x1F2) = (s16)arg1;
    }
}


s32 F2_func_00547300(u8 *arg0, f32 fparg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f3;

    s8 temp_v1;

    FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) & ~0x60);
    temp_v1 = FIELD(arg0, s8, 0xD);
    if (temp_v1 & 0x10) {
        return 0;
    }
    if (FIELD(arg0, f32, 4) == 0.0f) {
        FIELD(arg0, s8, 0xD) = (s8)(temp_v1 | 0x40);
        if (FIELD(arg0, s8, 0xC) != 0) {
            FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) | 0x20);
        }
        return 3;
    }
    if (!(fparg0 < 0.0f)) {
        FIELD(arg0, f32, 0) = (f32)(FIELD(arg0, f32, 0) + fparg0);
        temp_f1 = FIELD(arg0, f32, 4);
        temp_f0 = FIELD(arg0, f32, 0);
        temp_f3 = temp_f0 - temp_f1;
        if (!(temp_f3 <= 0.0f)) {
            if (FIELD(arg0, s8, 0xC) != 0) {
                FIELD(arg0, f32, 0) = (f32)(FIELD(arg0, f32, 8) + temp_f3);
                temp_f1_2 = FIELD(arg0, f32, 4);
                if (!(FIELD(arg0, f32, 0) <= temp_f1_2)) {
                    FIELD(arg0, f32, 0) = temp_f1_2;
                }
                FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) | 0x20);
                return 2;
            }
            FIELD(arg0, f32, 0) = temp_f1;
            FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) | 0x40);
            return 1;
        }
        if (temp_f3 == 0.0f) {
            FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) | 0x40);
            return 1;
        }
        if (!((temp_f0 + fparg0) <= temp_f1)) {
            FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) | 0x40);
            return 1;
        }

        return 0;
    }
    temp_f1_3 = FIELD(arg0, f32, 0) + fparg0;
    FIELD(arg0, f32, 0) = temp_f1_3;
    if (temp_f1_3 == 0.0f) {
        FIELD(arg0, f32, 0) = (f32)FIELD(arg0, f32, 4);
        FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) | 0x40);
        if (FIELD(arg0, s8, 0xC) != 0) {
            FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) | 0x20);
        }
        return 1;
    }
    if (temp_f1_3 < 0.0f) {
        FIELD(arg0, f32, 0) = (f32)(FIELD(arg0, f32, 4) + temp_f1_3);
        FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) | 0x40);
        if (FIELD(arg0, s8, 0xC) != 0) {
            FIELD(arg0, s8, 0xD) = (s8)(FIELD(arg0, s8, 0xD) | 0x20);
        }
        return 2;
    }
    return 0;
}


s64 F2_func_005474E0(u8 *arg0, u16 arg1, f32 fparg0) {
    Vec3 v;
    FlBone *temp_v0;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f20;
    f32 var_f12;
    s64 temp_s0;
    u8 **temp_s2;
    u8 *temp_s1;

    u8 *temp_v1;

    var_f12 = fparg0;
    temp_v1 = arg0 + ((arg1 & 0xFFFF) << 5);
    temp_s2 = (u8 **)FIELD(arg0, void **, 0x34);
    temp_s1 = (u8 *)temp_v1 + 0x1E4;
    if (D_00306590.unkC != 0) {
        var_f12 *= 2.0f;
    }
    temp_f1 = FIELD(temp_s1, f32, 4);
    temp_f0 = FIELD(temp_v1, f32, 0x1E4) + var_f12;
    if (!(temp_f0 < temp_f1) && !(arg1 & 0xFFFF) && (FIELD(F2_D_0024B074, u8, 0xD5) != 0) && !(temp_f0 <= temp_f1)) {
        FIELD(arg0, s32, 0x40) = 0;
        FIELD(arg0, s32, 0x38) = 0;
        FIELD(arg0, s32, 0x3C) = 0xC2DC0000;
        FIELD(arg0, f32, 0x4E4) = 0.0f;
        FIELD(arg0, f32, 0x4E8) = 0.0f;
        FIELD(arg0, f32, 0x4EC) = 0.0f;
    }
    temp_f20 = FIELD(temp_v1, f32, 0x1E4);
    temp_s0 = (s8)(F2_func_00547300(temp_s1, var_f12));
    if ((temp_s0 >= 2) && !(arg1 & 0xFFFF)) {
        temp_f12 = FIELD(temp_v1, f32, 0x1E4);
        if (temp_f12 != 0.0f) {
            func_00192BD0(temp_f12, FIELD(*temp_s2, FlBone *, 0), arg1);
            func_00191F90(temp_f20, FIELD(temp_s1, f32, 4), &v.x, FIELD(*temp_s2, FlBone *, 4));
            func_00191F90(FIELD(temp_s1, f32, 8), FIELD(temp_v1, f32, 0x1E4), (f32 *) (arg0 + 0x4E4), FIELD(*temp_s2, FlBone *, 4));
            FIELD(arg0, f32, 0x4E4) += v.x;
            FIELD(arg0, f32, 0x4E8) += v.y;
            FIELD(arg0, f32, 0x4EC) += v.z;
            temp_v0 = FIELD(*temp_s2, FlBone *, 4);
            FIELD(arg0, f32, 0x508) = (f32)temp_v0->local[3][0];
            FIELD(arg0, f32, 0x50C) = (f32)temp_v0->local[3][1];
            FIELD(arg0, f32, 0x510) = (f32)temp_v0->local[3][2];
            FIELD(*temp_s2, FlBone *, 4)->local[3][0] = 0.0f;
            FIELD(*temp_s2, FlBone *, 4)->local[3][1] = 0.0f;
            FIELD(*temp_s2, FlBone *, 4)->local[3][2] = 0.0f;
            F2_func_00547860(arg0, (s32)arg1);
        } else {
            FIELD(arg0, f32, 0x508) = 0.0f;
            FIELD(arg0, f32, 0x50C) = 0.0f;
            FIELD(arg0, f32, 0x510) = 0.0f;
            goto block_12;
        }
    } else {
block_12:
        func_00192BD0(FIELD(temp_v1, f32, 0x1E4), FIELD(*temp_s2, FlBone *, 0), arg1);
        if (!(arg1 & 0xFFFF)) {
            F2_func_00547AA0(arg0, *temp_s2);
        }
        F2_func_00547860(arg0, (s32)arg1);
    }
    return temp_s0;
}


s64 F2_func_00547710(u8 *arg0, f32 fparg0) {
    f32 var_f0;
    s64 temp_v0;
    s64 temp_v1;
    s64 var_s0;
    s64 var_v0;
    s64 var_v0_2;

    u8 temp_v1_2;

    var_s0 = 1;
loop_4:
    temp_v1 = (s8)((s64)var_s0);
    if (temp_v1 < (s32)FIELD(arg0, u8, 0x522)) {
        var_v0 = var_s0 + 1;
        if (!(FIELD(((u8 *)(u8 *)arg0 + (temp_v1 << 5)), u8, 0x1FE) & 1)) {
            F2_func_005474E0((u8 *) arg0, (u16)(s8)var_s0, fparg0);
            var_v0 = var_s0 + 1;
        }
        var_s0 = (s8)((s64)var_v0);
        goto loop_4;
    }
    if (FIELD(arg0, u8, 0x1FE) & 1) {
        var_v0_2 = -1;
    } else {
        var_v0_2 = (s8)(F2_func_005474E0((u8 *) arg0, 0, fparg0));
    }
    temp_v0 = (s8)((s64)var_v0_2);
    if (FIELD(arg0, u8, 2) == 0) {
        temp_v1_2 = FIELD(arg0, u8, 0xCEB);
        if (temp_v1_2 != 0) {
            if ((s32)temp_v1_2 >= 0) {
                var_f0 = (f32)temp_v1_2;
            } else {
                var_f0 = 2.0f * (f32)((temp_v1_2 >> 1) | (temp_v1_2 & 1));
            }
            FIELD(arg0, u8, 0xCEA) = (!(FIELD(arg0, f32, 0x1E4) < var_f0)) ? 0x80 : 0;
            if (FIELD(arg0, u8, 3) == D_0048BF60.unk1D) {
                FIELD(arg0, u8, 0xCEA) = (u8)(FIELD(arg0, u8, 0xCEA) | ((!(FIELD(arg0, s32, 0xF90) & 0xF3F) ? 0 : 0x40) & 0xFF));
                return temp_v0;
            }

            return temp_v0;
        }
        FIELD(arg0, u8, 0xCEA) = 0;

        return temp_v0;
    }
    return temp_v0;
}


void F2_func_00547AA0(u8 *arg0, u8 *arg1) {
    u8 *temp_v1;

    FIELD(arg0, f32, 0x4E4) = (f32)(FIELD(FIELD(arg1, u8 *, 4), f32, 0x70) - FIELD(arg0, f32, 0x508));
    FIELD(arg0, f32, 0x4E8) = (f32)(FIELD(FIELD(arg1, u8 *, 4), f32, 0x74) - FIELD(arg0, f32, 0x50C));
    FIELD(arg0, f32, 0x4EC) = (f32)(FIELD(FIELD(arg1, u8 *, 4), f32, 0x78) - FIELD(arg0, f32, 0x510));
    temp_v1 = FIELD(arg1, u8 *, 4);
    FIELD(arg0, f32, 0x508) = (f32)FIELD(temp_v1, f32, 0x70);
    FIELD(arg0, f32, 0x50C) = (f32)FIELD(temp_v1, f32, 0x74);
    FIELD(arg0, f32, 0x510) = (f32)FIELD(temp_v1, f32, 0x78);
    FIELD(FIELD(arg1, u8 *, 4), f32, 0x70) = 0.0f;
    FIELD(FIELD(arg1, u8 *, 4), f32, 0x74) = 0.0f;
    FIELD(FIELD(arg1, u8 *, 4), f32, 0x78) = 0.0f;
}


void F2_func_00547B20(u8 *arg0) {
    u32 var_a2;

    u8 *temp_v1;

    var_a2 = 0;
    while (var_a2 < (u8)FIELD(arg0, u8, 0x522)) {
        temp_v1 = (u8 *)(u8 *)arg0 + (var_a2 << 5);
        var_a2 += 1;
        FIELD(temp_v1, s8, 0x1F0) = 1;
        FIELD(temp_v1, s8, 0x370) = 1;
    }
}


void F2_func_00547B60(u8 *arg0, s32 arg1) {
    s32 *temp_s3;
    s32 temp_a0;
    s32 temp_s4;
    s32 var_s6;
    s32 var_v1;
    u8 **temp_s0;
    u8 **temp_s1;
    u8 *temp_a1;

    u8 *temp_s5;

    temp_s5 = FIELD(arg0, u8 *, 0x34);
    temp_s3 = FIELD(temp_s5, s32 *, 4);
    temp_s4 = FIELD(temp_s5, s32, 0);
    if (*temp_s3 != 0) {
        var_s6 = 0;
        while ((var_s6 & 0xFF) < (s32)FIELD(temp_s5, u16, 0x816)) {
            temp_a0 = (var_s6 & 0xFF) * 4;
            temp_s1 = (u8 **)(temp_s4 + temp_a0);
            temp_a1 = *temp_s1;
            var_v1 = var_s6 + 1;
            if ((arg1 & 0xFFFF) == FIELD(temp_a1, u16, 0xC6)) {
                temp_s0 = (u8 **)((u8 *)temp_s3 + temp_a0);
                func_00190ED0((f32 *)(*temp_s0 + 0x40), (const f32 *)((u8 *)temp_a1 + 0x40));
                FIELD(*temp_s0, f32, 0x104) = (f32)FIELD(*temp_s1, f32, 0x104);
                FIELD(*temp_s0, f32, 0x108) = (f32)FIELD(*temp_s1, f32, 0x108);
                FIELD(*temp_s0, f32, 0x10C) = (f32)FIELD(*temp_s1, f32, 0x10C);
                var_v1 = var_s6 + 1;
            }
            var_s6 = var_v1 & 0xFF;
        }
    }
}


void F2_func_00547C50(s32 arg0) {
    DrawObjFull *var_v1;

    s32 var_a0;

    if (F2_D_0024B074 != 0) {
        if (arg0 == 1) {
            func_001B0090();
            func_001B0160();
            func_001B0230();
            func_001B02B0();
            func_00345480();
            F2_func_00549650();
            var_a0 = 0;
            var_v1 = FIELD(F2_D_0024B074, DrawObjFull *, 0x20B8);
            do {
                var_a0 += 1;
                var_v1->unk92 = 0;
                var_v1 = (DrawObjFull *)((u8 *)var_v1 + 0x1100);
            } while (var_a0 < 8);
            F2_func_00547E10(arg0);
            return;
        }
        FIELD(F2_D_0024B074, s8, 0xCC) = 0;
        FIELD(F2_D_0024B074, s8, 0xCD) = 0;
        FIELD(F2_D_0024B074, s8, 0xCE) = 0;
        FIELD(F2_D_0024B074, s8, 0xCF) = 0;
        FIELD(F2_D_0024B074, s8, 0xD0) = 0;
        FIELD(F2_D_0024B074, s8, 0xD3) = 0;
        FIELD(F2_D_0024B074, s16, 0xDE) = 0;
        FIELD(F2_D_0024B074, s8, 0xD1) = 0;
        FIELD(F2_D_0024B074, s8, 0xD2) = 0;
        FIELD(F2_D_0024B074, s8, 0xD4) = 0;
        FIELD(F2_D_0024B074, s8, 0xD5) = 0;
        FIELD(F2_D_0024B074, s8, 0xD6) = 0;
        FIELD(F2_D_0024B074, s8, 0xD7) = 0;
        FIELD(F2_D_0024B074, s8, 0xD8) = 0;
        FIELD(F2_D_0024B074, s8, 0xD9) = 0;
        FIELD(F2_D_0024B074, s16, 0xE2) = 1;
        FIELD(F2_D_0024B074, s8, 0xDA) = 1;
        FIELD(F2_D_0024B074, s16, 0xE4) = 1;
        F2_func_00548840();
        FIELD(F2_D_0024B074, Slot1468 *, 0x20B4) = D_0047F4D0;
        memset(FIELD(F2_D_0024B074, Slot1468 *, 0x20B4), 0, 0xA340);
        func_001B11F0();
        func_001B0090();
        func_001B0160();
        func_001B0230();
        func_001B02B0();
        func_00345480();
        F2_func_00549650();
        FIELD(F2_D_0024B074, DrawObjFull *, 0x20B8) = D_00476DD0;
        memset(FIELD(F2_D_0024B074, DrawObjFull *, 0x20B8), 0, 0x8800);
        F2_func_00547E10(arg0);
        F2_func_00548210();
    }
}


void F2_func_00547E10(s32 arg0) {
    s32 temp_a2;
    s32 temp_a4;
    s32 var_a2;
    s32 var_a4;
    s32 var_a5;
    s8 *var_a1;
    s32 var_a4_2;
    s32 var_t5;
    s32 var_v1;

    var_a1 = FIELD(F2_D_0024B074, s8 *, 0x20B8);
    var_v1 = FIELD(F2_D_0024B074, u8, 0x3E);
    var_a4 = var_v1 - 1;
    if (var_a4 >= 6) {
        var_a4 = 4;
    }
    var_a2 = var_a4 * 4;
    if (var_a4 < 0) {
        var_a4 = 0;
        var_a2 = 0 * 4;
    }
    temp_a4 = (var_a2 + var_a4) * 4;
    if (arg0 == 0) {
        var_v1 = 5;
    }
    var_t5 = 0;
    while (var_t5 < (s32) var_v1) {
        var_a4_2 = var_t5;
        if (var_t5 >= 5) {
            var_a4_2 = 0;
        }
        FIELD(var_a1, s8, 0) = 1;
        if (arg0 == 0) {
            var_a5 = var_t5 * 0x1468;
            if (var_t5 != 0) {
                FIELD(var_a1, s8, 0) = 0;
                goto block_12;
            }
        } else {
block_12:
            var_a5 = var_t5 * 0x1468;
        }
        FIELD(var_a1, s8, 3) = var_t5;
        temp_a2 = var_a4_2 * 4;
        var_t5 += 1;
        FIELD(var_a1, u8 *, 0x34) = (u8 *) ((u8 *)D_0047F4D0 + var_a5);
        FIELD(var_a1, s32, 0x514) = (s32) (F2_D_0024B074 + 0x16C);
        FIELD(var_a1, f32, 0x38) = (f32) FIELD((F2_D_00568730 + temp_a4 + temp_a2), f32, 0);
        FIELD(var_a1, s32, 0x3C) = 0;
        FIELD(var_a1, f32, 0x40) = (f32) FIELD((F2_D_005687A0 + temp_a4 + temp_a2), f32, 0);
        FIELD(var_a1, s32, 0xF0) = 0x3F800000;
        FIELD(var_a1, s32, 0xB4) = 0x3F800000;
        FIELD(var_a1, s32, 0xB8) = 0x3F800000;
        FIELD(var_a1, s32, 0xBC) = 0x3F800000;
        FIELD(var_a1, s32, 0xAA8) = 0;
        var_a1 += 0x1100;
    }
    while (var_t5 < 8) {
        *var_a1 = 0;
        var_t5 += 1;
        var_a1 += 0x1100;
    }
}


void F2_func_00547F40(u32 arg0) {
    s8 *temp_a4;
    u8 temp_v1;

    u8 var_a2;

    temp_a4 = (s8 *)(F2_D_0024B074 + 0x2118);
    switch (arg0) {
    case 0:
    case 1:
        sprintf((char *)temp_a4, (const char *)F2_D_0056BC90, FIELD(F2_D_0024B074, u16, 0xDC));
        break;
    case 2:
        temp_v1 = FIELD(F2_D_0024B074, u8, 0xD2);
        if ((((temp_v1 != 1) && (temp_v1 != 4)) ? 0 : 1) != 0) {
            var_a2 = FIELD(F2_D_0024B074, u8, 0xD0);
        } else {
            var_a2 = FIELD(F2_D_0024B074, u8, 0xCF);
        }
        sprintf((char *)temp_a4, (const char *)F2_D_0056BCB0, var_a2, FIELD(F2_D_0024B074, u16, 0xDE), temp_a4);
        break;
    case 3:
    case 4:
        sprintf((char *)temp_a4, (const char *)F2_D_0056BCE0, FIELD(F2_D_0024B074, u16, 0xDE));
        break;
    case 5:
        sprintf((char *)temp_a4, (const char *)F2_D_0056BD10, FIELD(F2_D_0024B074, u8, 0xCF), FIELD(F2_D_0024B074, u16, 0xDE), temp_a4);
        break;
    case 6:
    case 7:
        sprintf((char *)temp_a4, (const char *)F2_D_0056BD40, FIELD(F2_D_0024B074, u16, 0xE4));
        break;
    case 8:
        sprintf((char *)temp_a4, (const char *)F2_D_0056BD70, FIELD(F2_D_0024B074, u8, 0xCF), FIELD(F2_D_0024B074, u16, 0xE4), temp_a4);
        break;
    case 0xA:
        sprintf((char *)temp_a4, (const char *)F2_D_0056BDA0, FIELD(F2_D_0024B074, u16, 0xE2));
        break;
    case 0xB:
        sprintf((char *)temp_a4, (const char *)F2_D_0056BDD0, FIELD(F2_D_0024B074, u8, 0xCF), FIELD(F2_D_0024B074, u16, 0xDC), temp_a4);
        break;
    case 0xC:
        sprintf((char *)temp_a4, (const char *)F2_D_0056BE00, FIELD(F2_D_0024B074, u8, 0xCF), FIELD(F2_D_0024B074, u16, 0xDE), temp_a4);
        break;
    }
}


void F2_func_005480C0(void) {
    FIELD(F2_D_0024B074, s8, 0x2118) = 0;
    switch (FIELD(F2_D_0024B074, u8, 0xD2)) {
    case 0:
    case 3:
        switch (FIELD(F2_D_0024B074, u8, 0xD3)) {
        case 0:
            FIELD(F2_D_0024B074, u8, 0xDB) = 0;
            break;
        case 1:
            FIELD(F2_D_0024B074, u8, 0xDB) = 1;
            break;
        case 2:
            FIELD(F2_D_0024B074, u8, 0xDB) = 2;
            break;
        case 3:
            FIELD(F2_D_0024B074, u8, 0xDB) = 3;
            break;
        case 4:
            FIELD(F2_D_0024B074, u8, 0xDB) = 4;
            break;
        case 5:
            FIELD(F2_D_0024B074, u8, 0xDB) = 5;
            break;
        }
        F2_func_00547F40((u32)FIELD(F2_D_0024B074, u8, 0xDB));
        break;
    case 1:
    case 4:
        switch (FIELD(F2_D_0024B074, u8, 0xD3)) {
        case 0:
            FIELD(F2_D_0024B074, u8, 0xDB) = 0;
            break;
        case 1:
            FIELD(F2_D_0024B074, u8, 0xDB) = 1;
            break;
        case 2:
            FIELD(F2_D_0024B074, u8, 0xDB) = 2;
            break;
        case 3:
            FIELD(F2_D_0024B074, u8, 0xDB) = 3;
            break;
        case 4:
            FIELD(F2_D_0024B074, u8, 0xDB) = 4;
            break;
        case 5:
            FIELD(F2_D_0024B074, u8, 0xDB) = 5;
            break;
        case 6:
            FIELD(F2_D_0024B074, u8, 0xDB) = 0xA;
            break;
        }
        F2_func_00547F40((u32)FIELD(F2_D_0024B074, u8, 0xDB));
        break;
    }
}


s32 F2_func_00548210(void) {
    s32 var_s0;
    s32 var_s1;
    u8 *temp_a0;

    u8 *var_s2;

    if (FIELD(F2_D_0024B074, s32, 0xE8) != 0) {
        return 1;
    }
    var_s1 = 0;
    F2_func_005480C0();
    if (FIELD(F2_D_0024B074, s8, 0x2118) != 0) {
        var_s1 = func_001CFBB0((const char *)(F2_D_0024B074 + 0x2118), FIELD(F2_D_0024B074, u8 *, 0x2270), 0x10001, 0);
        if (var_s1 > 0) {
            func_001B0C60((u8 *)(F2_D_0024B074 + 0x16C));
            func_0018D730();
            var_s0 = 0;
            var_s2 = FIELD(F2_D_0024B074, u8 *, 0x20B8);
            do {
                temp_a0 = FIELD(F2_D_0024B074, u8 *, 0x2270);
                FIELD(var_s2, MotionSet *, 0x514)->count = (u8)FIELD(temp_a0, s32, 0);
                FIELD(var_s2, MotionSet *, 0x514)->per = (u8)FIELD(temp_a0, s32, 4);
                FIELD(var_s2, u8, 0x522) = (u8)FIELD(var_s2, MotionSet *, 0x514)->per;
                switch (FIELD(F2_D_0024B074, u8, 0xDB)) {
                case 0:
                case 2:
                case 3:
                case 5:
                case 6:
                case 8:
                case 0xA:
                    func_001D4880(temp_a0, FIELD(var_s2, MotionSet *, 0x514), temp_a0 + 8, var_s1, 0);
                    break;
                case 1:
                case 4:
                case 7:
                    func_001D4880(temp_a0, FIELD(var_s2, MotionSet *, 0x514), temp_a0 + 0xA8, var_s1, 0);
                    break;
                case 0xB:
                case 0xC:
                    func_001D4B20((u16 *) temp_a0, FIELD(var_s2, MotionSet *, 0x514), var_s1, 0xC8, 0);
                    break;
                }
                var_s0 += 1;
                var_s2 = (u8 *)((u8 *)var_s2 + 0x1100);
            } while (var_s0 < 5);
            FIELD(F2_D_0024B074, s32, 0xE8) = 1;
        }
    }
    return var_s1;
}


s32 F2_func_00548370(u8 *arg0) {
    s32 temp_s0;
    s32 var_a0;
    s8 *var_a1_2;
    u8 *var_a1;
    u8 temp_v1;
    u8 var_s1;

    u8 *temp_a3;

    FIELD(arg0, u8, 0xBD0) = (u8)FIELD(F2_D_0024B074, u8, 0xA9);
    temp_v1 = FIELD(F2_D_0024B074, u8, 0xAA);
    temp_s0 = (FIELD(arg0, u8, 3) * 8) + 0x1000;
    if (temp_v1 == 0xFF) {
        FIELD(arg0, s16, 0xBC8) = 0;
        FIELD(arg0, u8, 0x30) = (u8)FIELD(F2_D_0024B074, u8, 0xA8);
        var_s1 = FIELD(arg0, u8, 0x30);
        FIELD(F2_D_0024B074, u8, 0xD2) = 0;
        var_a1 = F2_D_00567EA0 + (FIELD(F2_D_0024B074, u8, 0xA8) * 0xC);
    } else {
        var_s1 = temp_v1 | 0x8000;
        FIELD(arg0, u8, 0x30) = (u8)FIELD(F2_D_0024B074, u8, 0xA8);
        FIELD(arg0, s16, 0xBC8) = (s16)(FIELD(F2_D_0024B074, u8, 0xAA) + 1);
        FIELD(F2_D_0024B074, u8, 0xD2) = 0;
        var_a1 = F2_D_005674C0;
        while (FIELD(var_a1, s32, 0) != FIELD(F2_D_0024B074, u8, 0xAA)) {
            var_a1 += 0xC;
            if (FIELD(var_a1, s32, 0) == -1) {
                var_a1 = NULL;
            }
        }
    }
    if (var_a1 != NULL) {
        FIELD(arg0, f32, 0xB4) = (f32)FIELD(var_a1, f32, 4);
        FIELD(arg0, f32, 0xB8) = (f32)FIELD(var_a1, f32, 4);
        FIELD(arg0, f32, 0xBC) = (f32)FIELD(var_a1, f32, 4);
        FIELD(arg0, f32, 0xAA8) = (f32)FIELD(var_a1, f32, 8);
    }
    temp_a3 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x20B4) + (FIELD(arg0, u8, 3) * 0x1468));
    FIELD(temp_a3, s32, 0) = (s32)((u8 *)temp_a3 + 0x820);
    FIELD(temp_a3, s32, 4) = (s32)(FIELD(F2_D_0024B074, s32, 0x20B4) + (FIELD(arg0, u8, 3) * 0x1468) + 0xA20);
    FIELD(temp_a3, s32, 0x818) = (s32)(FIELD(F2_D_0024B074, s32, 0x20B4) + (FIELD(arg0, u8, 3) * 0x1468) + 0xC20);
    func_001AE9C0(0x15, 2);
    func_001AE9C0(1, 0x800);
    func_001AE9C0(0x12, 0x8000);
    func_001AE9C0(0xC, 0);
    func_001AE9C0(0x66, 1);
    func_001AE9C0(0x62, 1);
    func_001AE9C0(0, 0);
    func_001AE9C0(2, 0);
    if (FIELD(F2_D_0024B074, u8, 0xD2) != 0) {
        return -1;
    }
    FIELD(arg0, s8, 0x549) = 0;
    func_001D0440(temp_s0);
    F2_func_001AA1F0((DrawObjFull *) var_s1, (s32)arg0);
    FIELD(F2_D_0024B074, s8, 0xCC) = 0;
    FIELD(F2_D_0024B074, s8, 0xCC) = 0;
    memset((u8 *)(u8 *)arg0 + 0x1E4, 0, 0x180);
    var_a1_2 = (s8 *)((u8 *)(u8 *)arg0 + 0xF4);
    var_a0 = 0;
    while (var_a0 < (s32)FIELD(FIELD(arg0, u8 *, 0x34), u16, 0x812)) {
        *var_a1_2 = 1;
        var_a0 += 1;
        var_a1_2 += 1;
    }
    FIELD(arg0, s8, 0xF5) = 0;
    FIELD(F2_D_0024B074, s16, 0xE0) = (FIELD(F2_D_0024B074, u8, 0xD2) == 6) ? 1 : 0x65;
    F2_func_00549290(-1, arg0);
    return 0;
}


void F2_func_005485F0(s32 arg0) {
    Slot1468 *temp_a0;
    s32 temp_s1;

    s32 var_s0;

    if (arg0 == 0) {
        func_001B0C60((u8 *)(F2_D_0024B074 + 0x16C));
    }
    var_s0 = 0;
    do {
        temp_s1 = var_s0 * 0x1468;
        temp_a0 = (Slot1468 *)(FIELD(F2_D_0024B074, s32, 0x20B4) + temp_s1);
        if (temp_a0 != NULL) {
            func_001B0450(temp_a0);
            F2_func_001B1E30((u8 *)(FIELD(F2_D_0024B074, s32, 0x20B4) + temp_s1));
        }
        var_s0 += 1;
    } while (var_s0 < 8);
    func_001D0300(0x1000, 0x40);
    func_001D0300(0x1400, 0x40);
    func_0018D730();
}


void F2_func_00548690(void) {
    s64 var_v0;
    s64 var_v0_2;
    s64 var_v0_3;

    s64 var_v0_4;

    var_v0 = (s16)((F2_D_003134A8 + FIELD(F2_D_003134AC, s16, 0)));
    if (var_v0 < 0) {
        var_v0 = 0;
    } else if (var_v0 >= 0x100) {
        var_v0 = 0xFF;
    }
    var_v0_2 = (s16)((F2_D_003134A9 + F2_D_003134AE));
    if (var_v0_2 < 0) {
        var_v0_2 = 0;
    } else if (var_v0_2 >= 0x100) {
        var_v0_2 = 0xFF;
    }
    var_v0_3 = (s16)((F2_D_003134AA + F2_D_003134B0));
    if (var_v0_3 < 0) {
        var_v0_3 = 0;
    } else if (var_v0_3 >= 0x100) {
        var_v0_3 = 0xFF;
    }
    var_v0_4 = (s16)((F2_D_003134AB + F2_D_003134B2));
    if (var_v0_4 < 0) {
        var_v0_4 = 0;
    } else if (var_v0_4 >= 0x100) {
        var_v0_4 = 0xFF;
    }
    func_001AE9C0(0xE, (s16)((s16)((s64)var_v0_3)) | (((s16)((s16)((s64)var_v0_2)) << 8) | (((s16)var_v0_4 << 0x18) | ((s16)((s16)((s64)var_v0)) << 0x10))));
    func_001AE9C0(0x5A, (u32)F2_D_003132E8);
    func_001AE9C0(0x5B, (u32)F2_D_00313350);
    func_001AE9C0(0x5C, (u32) &F2_D_003133B8);
}


void F2_func_00548840(void) {
    FIELD(F2_D_0024B074, s32, 0x20D8) = 0;
    FIELD(F2_D_0024B074, s32, 0x20DC) = 0;
    FIELD(F2_D_0024B074, f32, 0x20E0) = (f32)0x226;
    FIELD(F2_D_0024B074, f32, 0x20C8) = func_001916E0((const f32 *)(F2_D_0024B074 + 0x20D8), (f32 *) F2_D_00568730);
    FIELD(F2_D_0024B074, s32, 0x20DC) = 0x42D20000;
    FIELD(F2_D_0024B074, s32, 0x20CC) = (s32)FIELD(F2_D_0024B074, s32, 0x20D8);
    FIELD(F2_D_0024B074, s32, 0x20D0) = 0x42D20000;
    FIELD(F2_D_0024B074, f32, 0x20D4) = (f32)(FIELD(F2_D_0024B074, f32, 0x20E0) - 100.0f);
    FIELD(F2_D_0024B074, s32, 0x20E4) = 0;
    FIELD(F2_D_0024B074, s32, 0x20E8) = 0;
    FIELD(F2_D_0024B074, s32, 0x20EC) = 0;
}


void F2_func_005488F0(void) {
    if (FIELD(F2_D_0024B074, u16, 0x3A) & 1) {
        FIELD(F2_D_0024B074, f32, 0x20C8) -= 2.0f;
        if (FIELD(F2_D_0024B074, f32, 0x20C8) < 200.0f) {
            FIELD(F2_D_0024B074, f32, 0x20C8) = 200.0f;
        }
    }
    if (FIELD(F2_D_0024B074, u16, 0x3A) & 2) {
        FIELD(F2_D_0024B074, f32, 0x20C8) += 2.0f;
        if (!(FIELD(F2_D_0024B074, f32, 0x20C8) <= 900.0f)) {
            FIELD(F2_D_0024B074, f32, 0x20C8) = 900.0f;
        }
    }
    if (FIELD(F2_D_0024B074, u16, 0x36) & 1) {
        FIELD(F2_D_0024B074, f32, 0x20E8) += 1.0f;
        if (!(FIELD(F2_D_0024B074, f32, 0x20E8) <= 65.0f)) {
            FIELD(F2_D_0024B074, f32, 0x20E8) = 65.0f;
        }
    }
    if (FIELD(F2_D_0024B074, u16, 0x36) & 2) {
        FIELD(F2_D_0024B074, f32, 0x20E8) -= 1.0f;
        if (FIELD(F2_D_0024B074, f32, 0x20E8) < -75.0f) {
            FIELD(F2_D_0024B074, f32, 0x20E8) = -75.0f;
        }
    }
    if (FIELD(F2_D_0024B074, u16, 0x36) & 8) {
        FIELD(F2_D_0024B074, f32, 0x20E4) += 1.0f;
        if (!(FIELD(F2_D_0024B074, f32, 0x20E4) <= 50.0f)) {
            FIELD(F2_D_0024B074, f32, 0x20E4) = 50.0f;
        }
    }
    if (FIELD(F2_D_0024B074, u16, 0x36) & 4) {
        FIELD(F2_D_0024B074, f32, 0x20E4) -= 1.0f;
        if (FIELD(F2_D_0024B074, f32, 0x20E4) < -50.0f) {
            FIELD(F2_D_0024B074, f32, 0x20E4) = -50.0f;
        }
    }
}


void F2_func_00548AC0(u8 *arg0) {
    FIELD(arg0, s32, 0x190) = 0x1FFFF;
    FIELD(arg0, s32, 0x194) = 0;
    FIELD(arg0, s8, 0xC92) = 0;
    FIELD(arg0, s16, 0xD96) = 0;
    FIELD(arg0, s8, 0xBB6) = 0;
    FIELD(arg0, s16, 0x546) = 0;
    FIELD(arg0, s16, 0xBF4) = 0;
    FIELD(arg0, s16, 0xBF6) = 0;
    FIELD(arg0, s32, 0xBB8) = (s32)(FIELD(arg0, s32, 0xBB8) & 0xFBFF77FF);
    FIELD(arg0, s32, 0xBBC) = (s32)(FIELD(arg0, s32, 0xBBC) & ~0x40);
    FIELD(arg0, s8, 0x54F) = 0;
    FIELD(arg0, s8, 0x32) = 0;
    D_0048BF60.unk1D = 0;
    FIELD(arg0, s32, 0xBBC) = (s32)(FIELD(arg0, s32, 0xBBC) & 0xFA9DFFFF);
    F2_func_00548BA0((u8 *) arg0);
    FIELD(arg0, s8, 0xC63) = 0;
    FIELD(arg0, s8, 0x10D1) = 0;
    FIELD(arg0, s32, 0xBB8) = (s32)(FIELD(arg0, s32, 0xBB8) | 0x10000000);
    D_0048BF60.unkB9 = 0;
    F2_func_00549610(arg0);
    func_00192BE0(FIELD(FIELD(arg0, u8 *, 0x34), FlBone *, 0x820), (f32 *)((u8 *)(u8 *)arg0 + 0x50));
    F2_func_00549480();
}


void F2_func_00548BA0(u8 *arg0) {
    FIELD(arg0, f32, 0x44) = (f32)FIELD(arg0, f32, 0x38);
    FIELD(arg0, f32, 0x48) = (f32)FIELD(arg0, f32, 0x3C);
    FIELD(arg0, f32, 0x4C) = (f32)FIELD(arg0, f32, 0x40);
    FIELD(arg0, s16, 0xA0) = (s16)FIELD(arg0, s16, 0x90);
    FIELD(arg0, s16, 0xA2) = (s16)FIELD(arg0, s16, 0x92);
    FIELD(arg0, s16, 0xA4) = (s16)FIELD(arg0, s16, 0x94);
    FIELD(arg0, s16, 0xA6) = (s16)FIELD(arg0, s16, 0x96);
    FIELD(arg0, s32, 0xBB8) = (s32)(FIELD(arg0, s32, 0xBB8) & ~0x2000);
    FIELD(arg0, s32, 0xBBC) = (s32)(FIELD(arg0, s32, 0xBBC) & 0xFFFEFEFF);
    F2_func_00548C30(arg0);
    F2_func_00549180(arg0);
}


void F2_func_00548C30(u8 *arg0) {
    switch (FIELD(arg0, u8, 0xA)) {
    case 0:
        FIELD(arg0, s8, 0x54B) = 0;
        FIELD(arg0, s8, 0xD14) = 0;
        FIELD(arg0, s32, 0xC0) = 0;
        FIELD(arg0, s32, 0xC4) = 0;
        FIELD(arg0, s32, 0xC8) = 0;
        FIELD(arg0, s32, 0xBC0) = 0x3F800000;
        FIELD(arg0, u8, 0xA) = 0x63;
        F2_func_00547230((u8 *) arg0, 0x64, 0.0f, 0.0f);
        F2_func_00547B20(arg0);
        break;
    case 0x63:
        if ((func_001B6980(0x37) == 0) && (FIELD(F2_D_0024B074, u8, 0xCC) == 0)) {
            F2_func_00547710(arg0, 1.0f);
        }
        break;
    }
}


void F2_func_00548CE0(void) {
    f32 sp30[0x10];         /* (what is known: its address is handed on) */
    s32 var_s0;

    u8 *var_s1;

    FIELD(F2_D_0024B074, s32, 0x20BC) = 0;
    FIELD(F2_D_0024B074, s32, 0x20C0) = 0;
    FIELD(F2_D_0024B074, s32, 0x20C4) = (s32)(D_00306590.unk4C + 0x2BF000 + 0x10000);
    func_001AE290();
    F2_func_00548690();
    D_00306380 = 0x420C0000;
    func_00345740();
    func_001AE9C0(0x5E, 0x32);
    func_001AE9C0(0xD, 0);
    func_001AE9C0(0x5F, 5);
    func_001AE9C0(0x60, 0);
    func_001AE9C0(0x67, -1);
    func_001AE9C0(0x63, 0);
    func_001AE9C0(0x6C, 1);
    var_s1 = FIELD(F2_D_0024B074, u8 *, 0x20B8);
    var_s0 = 0;
    while (var_s0 < (s32)FIELD(F2_D_0024B074, u8, 0x3E)) {
        func_0018FAB0(sp30, FIELD(FIELD(var_s1, u8 *, 0x34), Mat44 *, 0x82C));
        F2_func_00548E00(var_s1, (u8 *)var_s1 + 0xF4);
        var_s0 += 1;
        var_s1 = (u8 *)((u8 *)var_s1 + 0x1100);
    }
}


void F2_func_00548E00(u8 *arg0, u8 *arg1) {
    f32 sp70[0x10];         /* (what is known: its address is handed on) */
    s32 temp_s3;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s4;
    u32 temp_a0;
    u8 *var_s5;
    u8 *temp_s2;

    u8 *var_s1;

    var_s5 = arg1;
    temp_s2 = FIELD(arg0, u8 *, 0x34);
    func_0018F8E0(0.0f, 0.0f, 0.0f, sp70);
    func_0018FCA0(0.0f, 0.0f, 0.0f, (Mat44 *) sp70);
    func_001AE9C0(0x19, (u32) sp70);
    func_001AE9C0(0x5E, 0x32);
    temp_s3 = F2_func_00548FF0(0xFF);
    if (FIELD(temp_s2, s32, 0x818) != 0) {
        func_001922B0((f32 *) temp_s3, *FIELD(temp_s2, FlBone **, 0));
    } else {
        func_00192210(*FIELD(temp_s2, FlBone **, 0));
    }
    var_s1 = FIELD(temp_s2, u8 *, 0x808);
    var_s4 = 0;
    while (var_s4 < (s32)FIELD(temp_s2, u16, 0x812)) {
        temp_a0 = FIELD(var_s1, u32, 0);
        if ((temp_a0 != -1) && (temp_a0 != 0)) {
            var_s0 = 0;
            if (*var_s5 != 0) {
                while (var_s0 < FIELD(var_s1, s32, 4)) {
                    func_001AE9C0((var_s0 + 0x3A) & 0xFF, (u32)D_004BEEF0[FIELD(((u8 *)temp_s2 + (FIELD(((u8 *)var_s1 + (var_s0 * 4)), s32, 8) * 2)), u16, 8)]);
                    var_s0 += 1;
                }
                func_001AE9C0(0x5E, 0x32);
                func_001AE9C0(0xD, 0);
                func_001AE9C0(0x5F, 5);
                func_001AE9C0(0x60, 0);
                func_001AE9C0(0x67, -1);
                func_001AE9C0(0x63, 0);
                func_001AE9C0(0x6C, 1);
                temp_v1 = FIELD(temp_s2, s32, 0x818);
                if (temp_v1 != 0) {
                    func_00192350((s16 *)(temp_v1 + (var_s4 * 0x42)), (f32 *) temp_s3);
                }
                func_0018BC50(FIELD(var_s1, u32, 0), 0);
            }
        }
        var_s4 += 1;
        var_s1 = (u8 *)((u8 *)var_s1 + 0x98);
        var_s5 += 1;
    }
}


s32 F2_func_00548FF0(u8 arg0) {
    s32 temp_v1;

    u8 var_a0;

    var_a0 = arg0;
    if ((var_a0 & 0xFF) == 0xFF) {
        var_a0 = FIELD(F2_D_0024B074, u8, 0x20BC);
    }
    temp_v1 = var_a0 & 0xFF;
    if (temp_v1 >= 8) {
        return 0;
    }
    return D_00306590.unk4C + 0x2BF000 + (temp_v1 << 0xD);
}


void F2_func_00549040(u8 *arg0) {
    if (FIELD(arg0, s8, 0) != 0) {
        FIELD(arg0, f32, 0x80) = (f32)FIELD(arg0, f32, 0x38);
        FIELD(arg0, f32, 0x84) = (f32)FIELD(arg0, f32, 0x3C);
        FIELD(arg0, f32, 0x88) = (f32)FIELD(arg0, f32, 0x40);
        func_0018F830(FIELD(arg0, f32, 0xB4), FIELD(arg0, f32, 0xB8), FIELD(arg0, f32, 0xBC), (f32 *)(FIELD(FIELD(arg0, u8 *, 0x34), s32, 0x820) + 0x40));
        F2_func_005490B0(arg0);
        func_00346B30(arg0);
    }
}


void F2_func_005490B0(u8 *arg0) {
    f32 temp_f4;
    f32 var_f0;
    f32 var_f3;

    u8 *temp_v1;

    temp_v1 = FIELD(arg0, u8 *, 0x34);
    var_f3 = 0.0f;
    temp_f4 = (FIELD(FIELD(temp_v1, u8 *, 0x874), f32, 0x34) - FIELD(arg0, f32, 0x3C)) - F2_D_00249214;
    if (!(temp_f4 <= 0.0f)) {
        switch (FIELD(arg0, u8, 2)) {
        case 0:
        case 1:
            var_f3 = FIELD(arg0, f32, 0xAA8) * (FIELD(arg0, f32, 0xB8) / FIELD(((u8 *)F2_D_00568810 + (FIELD(arg0, u8, 0xBB0) * 0xC)), f32, 0));
            break;
        case 2:
            var_f3 = FIELD(arg0, f32, 0xAA8);
            break;
        }
        var_f0 = (temp_f4 * var_f3) / F2_D_00249218;
        if (var_f0 < var_f3) {
            var_f0 = var_f3;
        }
        FIELD(FIELD(((u8 *)temp_v1 + 0x820), u8 *, 4), f32, 0x74) = var_f0;
    }
}


void F2_func_00549290(s64 arg0, u8 *arg1) {
    s32 var_a2;
    s32 var_a5;
    s64 temp_t6;
    s64 var_a0;
    s64 var_a7;
    s64 var_s1;
    s64 var_t4;
    u8 temp_a1;

    u8 *temp_a6;

    var_a0 = arg0;
    temp_a6 = FIELD(arg1, u8 *, 0x514);
    temp_a1 = FIELD(F2_D_0024B074, u8, 0xD2);
    var_a5 = 0;
    switch (temp_a1) {
    case 0:
    case 3:
    case 1:
        var_a5 = 0;
    case 4:
loop_7:
        FIELD(F2_D_0024B074, s16, 0xE0) += (s16)var_a0;
        if ((var_a0 == 0x64) || (var_a0 == -0x64)) {
            var_a0 = (s64)(var_a0 / 100);
        }
        if (FIELD(F2_D_0024B074, s16, 0xE0) >= 0x7CF) {
            FIELD(F2_D_0024B074, s16, 0xE0) = 0x7CF;
            var_a0 = -1;
            var_a5 = (var_a5 + 1) & 0xFF;
        }
        var_a2 = var_a5 & 0xFF;
        if (FIELD(F2_D_0024B074, s16, 0xE0) <= 0) {
            FIELD(F2_D_0024B074, s16, 0xE0) = 0;
            var_a0 = 1;
            var_a5 = (var_a5 + 1) & 0xFF;
            var_a2 = var_a5 & 0xFF;
        }
        if (var_a2 < 2) {
            var_t4 = 0;
            var_a7 = 0;
loop_17:
            temp_t6 = (s16)((s64)var_a7);
            if (temp_t6 < (s32)FIELD(temp_a6, u8, 1)) {
                var_a7 = (s16)((var_a7 + 1));
                var_t4 = (s16)((var_t4 | FIELD(((u8 *)temp_a6 + (((FIELD(((u8 *)temp_a6 + (FIELD(F2_D_0024B074, s16, 0xE0) * 2)), u16, 0xFA4) & 0x7FFF) + temp_t6) * 2)), s16, 4)));
                goto loop_17;
            }
            if (var_t4 != 0) {
                F2_func_00547230((u8 *) arg1, (s32)FIELD(F2_D_0024B074, s16, 0xE0), 0.0f, 0.0f);
                F2_func_00547B20(arg1);
                return;
            }
            goto loop_7;
        }
        func_001924A0(FIELD(FIELD(arg1, u8 *, 0x34), FlBone *, 0x820));
        FIELD(arg1, s32, 0x4E4) = 0;
        var_s1 = 0;
        FIELD(arg1, s32, 0x4E8) = 0;
        FIELD(arg1, s32, 0x4EC) = 0;
        do {
            memset((u8 *)(u8 *)arg1 + ((s16)var_s1 << 5) + 0x1E4, 0, 0x20);
            var_s1 = (s16)((var_s1 + 1));
        } while (var_s1 < 0xC);
        break;
    }
}


void F2_func_00549480(void) {
    Vec3 v;

    f32 temp_f1;

    v.x = FIELD(F2_D_0024B074, f32, 0x20D8) - FIELD(F2_D_00568730, f32, 0);
    v.y = FIELD(F2_D_0024B074, f32, 0x20DC) - F2_D_00568734;
    v.z = FIELD(F2_D_0024B074, f32, 0x20E0) - F2_D_00568738;
    v.y = 0.0f;
    func_00191750(&v.x);
    temp_f1 = v.x * FIELD(F2_D_0024B074, f32, 0x20C8);
    v.x = temp_f1;
    v.y *= FIELD(F2_D_0024B074, f32, 0x20C8);
    v.z *= FIELD(F2_D_0024B074, f32, 0x20C8);
    FIELD(F2_D_0024B074, f32, 0x20D8) = (f32)(FIELD(F2_D_00568730, f32, 0) + temp_f1);
    FIELD(F2_D_0024B074, f32, 0x20E0) = (f32)(F2_D_00568738 + v.z);
    FIELD(F2_D_0024B074, f32, 0x20CC) = (f32)FIELD(F2_D_0024B074, f32, 0x20D8);
    FIELD(F2_D_0024B074, f32, 0x20D4) = (f32)(FIELD(F2_D_0024B074, f32, 0x20E0) - 100.0f);
    FIELD(F2_D_0024B074, f32, 0x20D0) = (f32)FIELD(F2_D_0024B074, f32, 0x20DC);
    D_00306344[0] = FIELD(F2_D_0024B074, f32, 0x20CC) + FIELD(F2_D_0024B074, f32, 0x20E4);
    D_00306348 = FIELD(F2_D_0024B074, f32, 0x20D0) + FIELD(F2_D_0024B074, f32, 0x20E8);
    D_0030634C = FIELD(F2_D_0024B074, f32, 0x20D4) + FIELD(F2_D_0024B074, f32, 0x20EC);
    D_00306338[0] = FIELD(F2_D_0024B074, f32, 0x20D8) + FIELD(F2_D_0024B074, f32, 0x20E4);
    D_0030633C = FIELD(F2_D_0024B074, f32, 0x20DC) + FIELD(F2_D_0024B074, f32, 0x20E8);
    D_00306340 = FIELD(F2_D_0024B074, f32, 0x20E0) + FIELD(F2_D_0024B074, f32, 0x20EC);
}


void F2_func_00549610(u8 *arg0) {
    u8 *temp_v1;

    temp_v1 = FIELD(arg0, u8 *, 0x34);
    if (((u8 *)temp_v1 + 0x820) != 0) {
        func_0018F830(FIELD(arg0, f32, 0xB4), FIELD(arg0, f32, 0xB8), FIELD(arg0, f32, 0xBC), (f32 *)(FIELD(temp_v1, s32, 0x820) + 0x40));
    }
}


void F2_func_00549650(void) {
    F2_D_00313304 = 0;
    F2_D_00313300 = 0;
    F2_D_003132F4 = 0x3F000000;
    F2_D_003132F0 = 0x3F000000;
    F2_D_003132EC = 0x3F000000;
    F2_D_003132FC = 0;
    F2_D_00313394 = 0x440C0000;
    F2_D_0031331C = 0;
    F2_D_00313398 = 0x437A0000;
    F2_D_00313320 = 0;
    F2_D_003133FC = -0x3C560000;
    F2_D_00313400 = -0x3C860000;
    F2_D_00313390 = (f32)0x1A9;
    F2_D_00313496 = 1;
    F2_D_00313324 = 0xBF800000;
    FIELD(F2_D_003132E8, s32, 0) = 0;
    F2_D_0031337C = 0;
    F2_D_00313378 = 0;
    F2_D_00313374 = 0;
    F2_D_0031335C = 0x3F000000;
    F2_D_003133F8 = (f32) -0x23F;
    F2_D_00313358 = 0x3F000000;
    F2_D_00313354 = 0x3F000000;
    F2_D_0031336C = 0;
    F2_D_00313368 = 0;
    F2_D_00313364 = 0;
    F2_D_00313384 = 0;
    F2_D_00313388 = 0;
    F2_D_0031338C = 0xBF800000;
    F2_D_003133F4 = 0xBF800000;
    FIELD(F2_D_00313350, s32, 0) = 0;
    F2_D_00313264 = 0;
    F2_D_0031326C = 0;
    F2_D_003133E4 = 0;
    F2_D_003133E0 = 0;
    F2_D_003133DC = 0;
    F2_D_003133D4 = 0;
    F2_D_003133D0 = 0;
    F2_D_003133CC = 0;
    F2_D_003133EC = 0;
    F2_D_003133F0 = 0;
    F2_D_003133B8 = 0;
    F2_D_00313404 = 0;
    F2_D_0031340C = 0;
    F2_D_0031349A = 2;
    F2_D_00313498 = 2;
    F2_D_00313314 = D_00239CD0;
    F2_D_00313310 = D_00239CD0;
    F2_D_0031330C = D_00239CD0;
    F2_D_003133A0 = F2_D_00249200;
    F2_D_00313408 = F2_D_00249200;
    F2_D_003133C4 = F2_D_00249154;
    F2_D_003133C0 = F2_D_00249154;
    F2_D_003133BC = F2_D_00249154;
    func_001AE9C0(0xE, 0xFF808080);
    D_0030627C[0] = 0;
    F2_D_003134CD = -1;
    F2_D_00313420 = 0x42C80000;
    D_0030627D = 0;
    D_0030627E = 0;
    F2_D_00313428 = 7;
    F2_D_00313429 = 0xA;
    F2_D_0031342A = 0x14;
    F2_D_0031342B = 0x80;
    F2_D_0031349C = 0xFF;
    F2_D_00313424 = (f32)0x10CC;
    F2_D_0031349D = 0xFF;
    F2_D_0031349E = 0xFF;
    F2_D_0031349F = 0xFF;
    F2_D_003134AB = 0xFF;
    F2_D_003134A8 = 0x80;
    F2_D_003134A9 = 0x80;
    F2_D_003134AA = 0x80;
    memset(F2_D_003134A0, 0, 8);
    memset(F2_D_003134AC, 0, 8);
    memset(F2_D_003134C0, 0, 0xC);
    memset(F2_D_003134B4, 0, 0xC);
    memset(F2_D_003134E0, 0, 4);
    D_003062C8 = 0;
    F2_D_003134CE = -1;
    F2_D_003134CC = 2;
    D_003062CC = 1;
    D_003062C4 = 0;
    D_003062C0[0] = 0.0f;
    F2_D_003134CF = 0;
}


s32 F2_func_005499D0(s32 arg0, s32 arg1) {
    return (FIELD(((((arg1 < 0) ? (s32)(arg1 + 0x1F) >> 5 : arg1 >> 5) * 4) + (F2_D_003130D8 + (arg0 * 0x14))), s32, 0) & (1 << (arg1 & 0x1F))) != 0;
}


s32 F2_func_00549A20(s32 arg0, s32 arg1) {
    return (FIELD(((((arg1 < 0) ? (s32)(arg1 + 0x1F) >> 5 : arg1 >> 5) * 4) + (F2_D_0031313C + (arg0 * 0x14))), s32, 0) & (1 << (arg1 & 0x1F))) != 0;
}


void F2_func_00549A70(s32 arg0, s32 arg1) {
    s32 *temp_a0;
    s32 var_v1;

    var_v1 = arg1 >> 5;
    if (arg1 < 0) {
        var_v1 = (s32) (arg1 + 0x1F) >> 5;
    }
    temp_a0 = (s32 *)((var_v1 * 4) + (F2_D_0031313C + (arg0 * 0x14)));
    *temp_a0 |= 1 << (arg1 & 0x1F);
}


void F2_func_00549AC0(s32 arg0, s32 arg1) {
    s32 *temp_a0;
    s32 var_v1;

    var_v1 = arg1 >> 5;
    if (arg1 < 0) {
        var_v1 = (s32) (arg1 + 0x1F) >> 5;
    }
    temp_a0 = (s32 *)((var_v1 * 4) + (F2_D_0031313C + (arg0 * 0x14)));
    *temp_a0 &= ~(1 << (arg1 & 0x1F));
}


s64 F2_func_00549B10(s32 a0, s32 a1) {
    return (s8)(F2_func_005499D0(a0, a1));
}


s64 F2_func_00549B40(s32 a0, s32 a1) {
    return (s8)(F2_func_00549A20(a0, a1));
}


void F2_func_00549B70(s32 arg2, s32 a1, s32 a2) {
    if (a2 == 1) {
        F2_func_00549A70(arg2, a1);
        return;
    }
    F2_func_00549AC0(arg2, a1);
}


void F2_func_00549BB0(void) {
    s32 temp_a0;

    s32 var_v1;

    temp_a0 = FIELD(F2_D_0024B078, s32, 0);
    switch (temp_a0) {
    case 0:
        FIELD(F2_D_0024B078, s32, 0) = (s32)(temp_a0 + 1);
        FIELD(F2_D_0024B078, s32, 4) = 0;
        FIELD(F2_D_0024B078, s32, 0x1C) = 0x1E;
        FIELD(F2_D_0024B078, s32, 0x94) = 0;
        FIELD(F2_D_0024B078, s32, 0x10) = 0;
        var_v1 = F2_D_00311D34;
        if ((u32)var_v1 >= 0x3B9ACA00) {
            var_v1 = 0x3B9AC9FF;
        }
        FIELD(F2_D_0024B078, s32, 0x24) = var_v1;
    case 1:
        F2_func_00549C50((u8 *) F2_D_0024B078);
        break;
    }
}


void F2_func_00549C50(u8 *arg0) {
    s32 temp_a1;
    s32 temp_v1;

    u32 temp_a3;

    temp_a3 = FIELD(arg0, u32, 4);
    temp_a1 = (D_003063E0.pressed | *D_003063F8) & 0xFFFF;
    switch (temp_a3) {
    case 0:
        FIELD(arg0, u32, 4) = (u32)(temp_a3 + 1);
        FIELD(arg0, s32, 8) = 0;
        FIELD(arg0, s32, 0x1C) = 0xA;
        FIELD(arg0, s32, 0xA4) = (s32)F2_D_00565520[FIELD(arg0, s32, 0x10)];
        if (FIELD(arg0, s32, 0x10) == 0) {
            FIELD(arg0, s32, 0xA8) = (s32)FIELD(F2_D_0024B074, s32, 0x2254);
        }
        func_001AEC40((s32)F2_func_00549DA0);
        FIELD(arg0, s32, 0xAC) = 1;
        func_001BA7A0(8);
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1;
        if (temp_v1 <= 0) {
            FIELD(arg0, u32, 4) = (u32)(FIELD(arg0, u32, 4) + 1);
            return;
        }
        break;
    case 2:
        F2_func_0054A460(arg0, temp_a1);
        break;
    case 3:
        F2_func_0054A7F0(arg0, temp_a1);
        break;
    case 4:
        F2_func_0054C590(arg0, temp_a1);
        break;
    case 5:
        F2_func_0054CCB0(arg0, temp_a1);
        break;
    case 6:
        F2_func_0054D550(arg0);
        break;
    case 7:
        F2_func_0054DA50(arg0);
        break;
    }
}


void F2_func_00549DA0(void) {
    u8 frame[0x60];
    s32 temp_s0;
    s32 var_s1;
    s32 var_s2;

    u32 temp_v1;

    if (FIELD(F2_D_0024B074, s32, 0) != 1) {
        return;
    }
    temp_s0 = F2_D_0024B078;
    if (temp_s0 == 0) {
        return;
    }
    F2_func_0054B0A0();
    if (FIELD(temp_s0, s32, 0xAC) == 0) {
        return;
    }
    F2_func_0054B2A0((u8 *) temp_s0);
    F2_func_0054B8E0((u8 *) temp_s0);
    temp_v1 = FIELD(temp_s0, u32, 4);
    if (temp_v1 >= 8) {
        return;
    }
    switch (temp_v1) {
    case 2: goto swNone_2;
    case 3: goto swNone_3;
    case 4: goto swNone_4;
    case 5: goto swNone_5;
    case 6: goto swNone_6;
    }
swNone_2:;
    F2_func_0054AD70();
    if (FIELD(temp_s0, s32, 0x2B8) != 0) {
        goto block_7;
    }
    if (FIELD(temp_s0, s32, 0x2BC) == 0) {
        return;
    }
block_7:
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    if (F2_func_001B6150((char *)(temp_s0 + 0xB0)) == 0) {
        return;
    }
    func_001B4300(0x10);
    func_001B4320(0x1C, 0x134);
    func_001B43C0((u8 *)(temp_s0 + 0xB0));
    if (FIELD(temp_s0, s32, 0x10) == 1) {
        if (FIELD(temp_s0, s32, 0x2BC) == 0) {
            sprintf((char *)(frame + 0x40), (const char *)F2_D_0056BF10, FIELD(temp_s0, s32, 0x2B0), F2_D_005684B8);
            func_001B4320(0x120, 0x134);
            func_001B43C0((u8 *) (frame + 0x40));
            return;
        }
        var_s2 = 0x98;
        if (D_00306590.unk3D != 0) {
            goto block_14;
        }
        var_s2 = 0x134;
        var_s1 = 0x172;
        func_001B4380(0x80000080);
        func_001B4320(var_s2, var_s1);
        func_001B43C0((u8 *) F2_D_00568494);
        func_001B4380(0x80808080);
        sprintf((char *)(frame + 0x40), (const char *)F2_D_0056BF10, FIELD(temp_s0, s32, 0x2B0), F2_D_005684B8);
        func_001B4320(0x120, 0x134);
        func_001B43C0((u8 *) (frame + 0x40));
        return;
    }
    if (F2_func_001B6150((char *)(temp_s0 + 0x1B0)) == 0) {
        if (FIELD(temp_s0, s32, 0x2BC) == 0) {
            sprintf((char *)(frame + 0x40), (const char *)F2_D_0056BF10, FIELD(temp_s0, s32, 0x2B0), F2_D_005684B8);
            func_001B4320(0x120, 0x134);
            func_001B43C0((u8 *) (frame + 0x40));
            return;
        }
        var_s2 = 0x98;
        if (D_00306590.unk3D != 0) {
            goto block_14;
        }
        var_s2 = 0x134;
        var_s1 = 0x172;
        func_001B4380(0x80000080);
        func_001B4320(var_s2, var_s1);
        func_001B43C0((u8 *) F2_D_00568494);
        func_001B4380(0x80808080);
        sprintf((char *)(frame + 0x40), (const char *)F2_D_0056BF10, FIELD(temp_s0, s32, 0x2B0), F2_D_005684B8);
        func_001B4320(0x120, 0x134);
        func_001B43C0((u8 *) (frame + 0x40));
        return;
    }
    func_001B4320(0x1C, 0x144);
    func_001B43C0((u8 *)(temp_s0 + 0x1B0));
    if (FIELD(temp_s0, s32, 0x2BC) == 0) {
        sprintf((char *)(frame + 0x40), (const char *)F2_D_0056BF10, FIELD(temp_s0, s32, 0x2B0), F2_D_005684B8);
        func_001B4320(0x120, 0x134);
        func_001B43C0((u8 *) (frame + 0x40));
        return;
    }
    var_s2 = 0x98;
    if (D_00306590.unk3D != 0) {
        goto block_14;
    }
    var_s2 = 0x134;
    var_s1 = 0x172;
    func_001B4380(0x80000080);
    func_001B4320(var_s2, var_s1);
    func_001B43C0((u8 *) F2_D_00568494);
    func_001B4380(0x80808080);
    sprintf((char *)(frame + 0x40), (const char *)F2_D_0056BF10, FIELD(temp_s0, s32, 0x2B0), F2_D_005684B8);
    func_001B4320(0x120, 0x134);
    func_001B43C0((u8 *) (frame + 0x40));
    return;
block_14:
    var_s1 = 0x178;
    func_001B4380(0x80000080);
    func_001B4320(var_s2, var_s1);
    func_001B43C0((u8 *) F2_D_00568494);
    func_001B4380(0x80808080);
    sprintf((char *)(frame + 0x40), (const char *)F2_D_0056BF10, FIELD(temp_s0, s32, 0x2B0), F2_D_005684B8);
    func_001B4320(0x120, 0x134);
    func_001B43C0((u8 *) (frame + 0x40));
    return;
swNone_3:;
    if (FIELD(temp_s0, s32, 8) < 2) {
        return;
    }
    F2_func_0054B990((u8 *) temp_s0);
    F2_func_0054BC60((u8 *) temp_s0, 0);
    return;
swNone_4:;
    if (FIELD(temp_s0, s32, 8) == 9) {
        return;
    }
    F2_func_0054DCE0((u8 *) temp_s0);
    F2_func_0054BC60((u8 *) temp_s0, 3);
    return;
swNone_5:;
    F2_func_0054D1B0((u8 *) temp_s0);
    F2_func_0054BC60((u8 *) temp_s0, 4);
    return;
swNone_6:;
    if (FIELD(temp_s0, s32, 8) == 9) {
        return;
    }
    F2_func_0054AF20((u8 *) temp_s0);
    F2_func_0054BC60((u8 *) temp_s0, 1);
    return;
}


void F2_func_0054A000(u8 *arg0, s32 arg1) {
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;

    s32 temp_a1;

    func_001B6EF0(2);
    if (arg1 == 0) {
        FIELD(arg0, s32, 0x10) -= 1;
        if (FIELD(arg0, s32, 0x10) < 0) {
            FIELD(arg0, s32, 0x10) = 4;
        }
    } else {
        FIELD(arg0, s32, 0x10) += 1;
        if (FIELD(arg0, s32, 0x10) >= 5) {
            FIELD(arg0, s32, 0x10) = 0;
        }
    }
    switch (FIELD(arg0, s32, 0x10)) {
    case 0:
        FIELD(arg0, s32, 0xA8) = FIELD(F2_D_0024B074, s32, 0x2254);
        break;
    case 1:
        FIELD(arg0, s32, 0xA8) = FIELD(F2_D_0024B074, s32, 0x224C);
        break;
    case 3:
        FIELD(arg0, s32, 0xA8) = FIELD(F2_D_0024B074, s32, 0x2264);
        break;
    case 2:
        FIELD(arg0, s32, 0xA8) = FIELD(F2_D_0024B074, s32, 0x225C);
        break;
    case 4:
        FIELD(arg0, s32, 0xA8) = FIELD(F2_D_0024B074, s32, 0x226C);
        break;
    }
    FIELD(arg0, s8, 0xB0) = 0;
    FIELD(arg0, s8, 0x1B0) = 0;
    temp_a0_2 = FIELD(arg0, s32, 0xA8);
    if (FIELD(arg0, s32, 0x18) >= temp_a0_2) {
        FIELD(arg0, s32, 0x18) = (s32)(temp_a0_2 - 1);
    }
    temp_a1 = FIELD(arg0, s32, 0xA8);
    if (temp_a1 < 0x10) {
        FIELD(arg0, s32, 0x28) = 0;
    } else {
        temp_a0_3 = FIELD(arg0, s32, 0x18);
        temp_a0_4 = ((temp_a0_3 < 0) ? (s32)(temp_a0_3 + 7) >> 3 : temp_a0_3 >> 3) * 8;
        if ((temp_a0_4 + 8) >= temp_a1) {
            FIELD(arg0, s32, 0x28) = (s32)(temp_a0_4 - 8);
        } else {
            FIELD(arg0, s32, 0x28) = temp_a0_4;
        }
    }
    FIELD(arg0, s32, 0xA4) = (s32)F2_D_00565520[FIELD(arg0, s32, 0x10)];
}


void F2_func_0054A190(u8 *arg0) {
    s64 temp_s0;
    s64 temp_s1;
    u16 temp_s2;
    u32 temp_a1;
    u32 temp_a1_2;
    u32 temp_a1_3;
    u32 temp_a2;
    u32 temp_a2_2;
    u8 *temp_s4;
    u8 *temp_s4_2;
    u8 *temp_s4_3;
    u8 *temp_s4_4;

    u8 *temp_s4_5;

    if (FIELD(arg0, s32, 4) != 2) {
        return;
    }
    FIELD(arg0, s8, 0xB0) = 0;
    FIELD(arg0, s8, 0x1B0) = 0;
    FIELD(arg0, s32, 0x2B0) = 0;
    FIELD(arg0, s32, 0x2B4) = 0;
    FIELD(arg0, s32, 0x2B8) = 0;
    FIELD(arg0, s32, 0x2BC) = 0;
    temp_s2 = FIELD(((FIELD(arg0, u32, 0x18) * 8) + FIELD(arg0, s32, 0xA4)), u16, 2);
    temp_s1 = (s8)(F2_func_00549B10(FIELD(arg0, s32, 0x10), (s32)temp_s2));
    temp_s0 = (s8)(F2_func_00549B40(FIELD(arg0, s32, 0x10), (s32)temp_s2));
    if ((temp_s1 != 0) || (temp_s0 != 0)) {
        switch (FIELD(arg0, s32, 0x10)) {
        case 0:
            temp_a2 = FIELD(arg0, u32, 0x18);
            if (temp_a2 < (u32)FIELD(F2_D_0024B074, u32, 0x2254)) {
                temp_s4 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x2250) + (temp_a2 * 0x98));
                func_001BFFB0((char *)((u8 *)temp_s4 + 0x18), (char *)((u8 *)(u8 *)arg0 + 0xB0));
                func_001BFFB0((char *)((u8 *)temp_s4 + 0x58), (char *)((u8 *)(u8 *)arg0 + 0x1B0));
                FIELD(arg0, s32, 0x2B0) = (s32)FIELD(temp_s4, s32, 4);
                FIELD(arg0, s32, 0x2B4) = (s32)temp_s2;
                FIELD(arg0, s32, 0x2B8) = (s32)temp_s1;
block_20:
                FIELD(arg0, s32, 0x2BC) = (s32)temp_s0;
            }
            break;
        case 1:
            temp_a2_2 = FIELD(arg0, u32, 0x18);
            if (temp_a2_2 < (u32)FIELD(F2_D_0024B074, u32, 0x224C)) {
                temp_s4_2 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x2248) + (temp_a2_2 * 0x160));
                func_001BFFB0((char *)((u8 *)temp_s4_2 + 0x20), (char *)((u8 *)(u8 *)arg0 + 0xB0));
                func_001BFFB0((char *)((u8 *)temp_s4_2 + 0x60), (char *)((u8 *)(u8 *)arg0 + 0x1B0));
                FIELD(arg0, s32, 0x2B0) = (s32)FIELD(temp_s4_2, s32, 8);
                FIELD(arg0, s32, 0x2B4) = (s32)temp_s2;
                FIELD(arg0, s32, 0x2B8) = (s32)temp_s1;
                goto block_20;
            }
            break;
        case 2:
            temp_a1 = FIELD(arg0, u32, 0x18);
            if (temp_a1 < (u32)FIELD(F2_D_0024B074, u32, 0x225C)) {
                temp_s4_3 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x2258) + (temp_a1 * 0x88));
                func_001BFFB0((char *)((u8 *)temp_s4_3 + 8), (char *)((u8 *)(u8 *)arg0 + 0xB0));
                func_001BFFB0((char *)((u8 *)temp_s4_3 + 0x48), (char *)((u8 *)(u8 *)arg0 + 0x1B0));
                FIELD(arg0, s32, 0x2B0) = (s32)FIELD(temp_s4_3, s32, 4);
                FIELD(arg0, s32, 0x2B4) = (s32)temp_s2;
                FIELD(arg0, s32, 0x2B8) = (s32)temp_s1;
                goto block_20;
            }
            break;
        case 3:
            temp_a1_2 = FIELD(arg0, u32, 0x18);
            if (temp_a1_2 < (u32)FIELD(F2_D_0024B074, u32, 0x2264)) {
                temp_s4_4 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x2260) + (temp_a1_2 * 0x88));
                func_001BFFB0((char *)((u8 *)temp_s4_4 + 8), (char *)((u8 *)(u8 *)arg0 + 0xB0));
                func_001BFFB0((char *)((u8 *)temp_s4_4 + 0x48), (char *)((u8 *)(u8 *)arg0 + 0x1B0));
                FIELD(arg0, s32, 0x2B0) = (s32)FIELD(temp_s4_4, s32, 4);
                FIELD(arg0, s32, 0x2B4) = (s32)temp_s2;
                FIELD(arg0, s32, 0x2B8) = (s32)temp_s1;
                goto block_20;
            }
            break;
        case 4:
            temp_a1_3 = FIELD(arg0, u32, 0x18);
            if (temp_a1_3 < (u32)FIELD(F2_D_0024B074, u32, 0x226C)) {
                temp_s4_5 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x2268) + (temp_a1_3 * 0x88));
                func_001BFFB0((char *)((u8 *)temp_s4_5 + 8), (char *)((u8 *)(u8 *)arg0 + 0xB0));
                func_001BFFB0((char *)((u8 *)temp_s4_5 + 0x48), (char *)((u8 *)(u8 *)arg0 + 0x1B0));
                FIELD(arg0, s32, 0x2B0) = (s32)FIELD(temp_s4_5, s32, 4);
                FIELD(arg0, s32, 0x2B4) = (s32)temp_s2;
                FIELD(arg0, s32, 0x2B8) = (s32)temp_s1;
                goto block_20;
            }
            break;
        }
    }
}


void F2_func_0054A460(u8 *arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a1_4;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_v1_2;
    s32 var_v1_3;

    u16 temp_s0;

    F2_func_0054A190(arg0);
    temp_a0 = arg1 & 0xFFFF;
    if (temp_a0 & 4) {
        temp_v1 = FIELD(arg0, s32, 0x18) - 1;
        FIELD(arg0, s32, 0x18) = temp_v1;
        if (temp_v1 < 0) {
            FIELD(arg0, s32, 0x18) = 0;
        } else {
            func_001B6EF0(0);
        }
        temp_a0_2 = FIELD(arg0, s32, 0x28);
        if (FIELD(arg0, s32, 0x18) < temp_a0_2) {
            FIELD(arg0, s32, 0x28) = (s32)(temp_a0_2 - 8);
        }
    } else if (temp_a0 & 8) {
        temp_v1_2 = FIELD(arg0, s32, 0x18) + 1;
        FIELD(arg0, s32, 0x18) = temp_v1_2;
        temp_a0_3 = FIELD(arg0, s32, 0xA8);
        if (temp_v1_2 >= temp_a0_3) {
            FIELD(arg0, s32, 0x18) = (s32)(temp_a0_3 - 1);
        } else {
            func_001B6EF0(0);
        }
        temp_a1 = FIELD(arg0, s32, 0x28);
        if (FIELD(arg0, s32, 0x18) >= (temp_a1 + 0x10)) {
            FIELD(arg0, s32, 0x28) = (s32)(temp_a1 + 8);
        }
    } else if (temp_a0 & 1) {
        temp_a0_4 = FIELD(arg0, s32, 0x18);
        var_s0 = temp_a0_4 - 8;
        if (var_s0 < 0) {
            var_s0 = 0;
            if ((((temp_a0_4 < 0) ? (s32)(temp_a0_4 + 7) >> 3 : temp_a0_4 >> 3) * 8) == 0) {
                var_s0 = temp_a0_4;
            } else {
                func_001B6EF0(0);
            }
        } else {
            func_001B6EF0(0);
        }
        FIELD(arg0, s32, 0x18) = var_s0;
        temp_a0_5 = FIELD(arg0, s32, 0x28);
        if (FIELD(arg0, s32, 0x18) < temp_a0_5) {
            FIELD(arg0, s32, 0x28) = (s32)(temp_a0_5 - 8);
        }
    } else if (temp_a0 & 2) {
        temp_a1_2 = FIELD(arg0, s32, 0x18);
        temp_a0_6 = FIELD(arg0, s32, 0xA8);
        var_s0_2 = temp_a1_2 + 8;
        if (var_s0_2 >= temp_a0_6) {
            var_s0_2 = temp_a0_6 - 1;
            var_v1_2 = var_s0_2 >> 3;
            if (var_s0_2 < 0) {
                var_v1_2 = (s32)(var_s0_2 + 7) >> 3;
            }
            var_v1_3 = temp_a1_2 >> 3;
            if (temp_a1_2 < 0) {
                var_v1_3 = (s32)(temp_a1_2 + 7) >> 3;
            }
            if ((var_v1_2 * 8) == (var_v1_3 * 8)) {
                var_s0_2 = temp_a1_2;
            } else {
                func_001B6EF0(0);
            }
        } else {
            func_001B6EF0(0);
        }
        FIELD(arg0, s32, 0x18) = var_s0_2;
        temp_a1_3 = FIELD(arg0, s32, 0x28);
        if (FIELD(arg0, s32, 0x18) >= (temp_a1_3 + 0x10)) {
            FIELD(arg0, s32, 0x28) = (s32)(temp_a1_3 + 8);
        }
    } else {
        if (temp_a0 & 0x800) {
            F2_func_0054A000(arg0, 0);
            return;
        }
        if (temp_a0 & 0x400) {
            F2_func_0054A000(arg0, 1);
            return;
        }
        if (temp_a0 & 0x20) {
            temp_s0 = FIELD(((FIELD(arg0, s32, 0x18) * 8) + FIELD(arg0, s32, 0xA4)), u16, 2);
            if (F2_func_00549B40(FIELD(arg0, s32, 0x10), (s32)temp_s0) != 0) {
                temp_a1_4 = FIELD(arg0, s32, 0x10);
                if (temp_a1_4 != 4) {
                    if (temp_a1_4 != 2) {
                        if (temp_a1_4 != 3) {
                            if (temp_a1_4 != 1) {
                                if (temp_a1_4 != 0) {
                                    if (F2_func_00549B10(FIELD(arg0, s32, 0x10), (s32)temp_s0) != 0) {
                                        func_001B6EF0(1);
                                        FIELD(arg0, s32, 4) = 3;
                                        FIELD(arg0, s32, 8) = 0;
                                        FIELD(arg0, s32, 0xC) = 0;
                                        return;
                                    }
                                    goto block_60;
                                }
                                func_001B6EF0(1);
                                F2_func_005445E0(FIELD(arg0, s32, 0x18));
                                return;
                            }
                            func_001B6EF0(1);
                            F2_func_00544630(FIELD(arg0, s32, 0x18));
                            return;
                        }
                        func_001B6EF0(1);
                        F2_func_00544670(arg0);
                        return;
                    }
                    func_001B6EF0(1);
                    F2_func_00544650(arg0);
                }
            } else {
                if (F2_func_00549B10(FIELD(arg0, s32, 0x10), (s32)temp_s0) != 0) {
                    func_001B6EF0(1);
                    FIELD(arg0, s32, 4) = 3;
                    FIELD(arg0, s32, 8) = 0;
                    FIELD(arg0, s32, 0xC) = 0;
                    return;
                }
                goto block_60;
            }
        } else {
block_60:
            if (D_003063E0.pressed & 0x10) {
                FIELD(arg0, s32, 4) = 6;
                FIELD(arg0, s32, 8) = 0;
                func_001B6EF0(7);
            }
        }
    }
}


void F2_func_0054A7F0(u8 *arg0, s32 a1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;

    u32 temp_a3;

    temp_a3 = FIELD(arg0, u32, 8);
    switch (temp_a3) {
    case 0:
        FIELD(arg0, u32, 8) = (u32)(temp_a3 + 1);
        FIELD(arg0, s32, 0x1C) = 1;
        FIELD(arg0, s32, 0x80) = 0;
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1;
        if (temp_v1 <= 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            FIELD(arg0, s32, 0xC) = 0;
            FIELD(arg0, s32, 0x14) = 1;
            return;
        }
        break;
    case 2:
        temp_v0 = FIELD(arg0, s32, 0xC);
        if (temp_v0 == 0) {
            FIELD(arg0, s32, 0xC) = (s32)(temp_v0 + 1);
            FIELD(arg0, s32, 0x6C) = 0;
        }
        if (F2_func_0054AB90(arg0, 0) != 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
block_19:
            FIELD(arg0, s32, 0xC) = 0;
        }
        break;
    case 3:
        F2_func_0054A950(arg0, a1);
        break;
    case 4:
        F2_func_0054AAF0(arg0, a1);
        break;
    case 5:
        temp_v1_2 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_2;
        if (temp_v1_2 <= 0) {
            FIELD(arg0, u32, 8) = 3;
            FIELD(arg0, s32, 0x84) = 0;
        }
        break;
    case 6:
        temp_v1_3 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_3;
        if (temp_v1_3 <= 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            goto block_19;
        }
        break;
    case 7:
        temp_v0_2 = FIELD(arg0, s32, 0xC);
        if (temp_v0_2 == 0) {
            FIELD(arg0, s32, 0xC) = (s32)(temp_v0_2 + 1);
            FIELD(arg0, s32, 0x6C) = 0;
        }
        if (F2_func_0054AB90(arg0, 1) != 0) {
            FIELD(arg0, s32, 4) = 2;
            FIELD(arg0, u32, 8) = 2;
            goto block_19;
        }
        break;
    }
}


void F2_func_0054A950(u8 *arg0, s32 arg1) {
    s32 temp_s1;
    s32 temp_v1;
    s32 var_v0;

    s32 var_v0_2;

    temp_s1 = arg1 & 0xFFFF;
    if (temp_s1 & 0xC) {
        FIELD(arg0, s32, 0x14) = (s32)(FIELD(arg0, s32, 0x14) ^ 1);
        func_001B6EF0(0);
    }
    if (temp_s1 & 0x20) {
        if (FIELD(arg0, s32, 0x14) == 0) {
            if (FIELD(arg0, s32, 0x24) >= FIELD(arg0, s32, 0x2B0)) {
                FIELD(arg0, s32, 8) = (s32)(FIELD(arg0, s32, 8) + 1);
                var_v0 = F2_D_00311D34;
                if ((u32)var_v0 >= 0x3B9ACA00) {
                    var_v0 = 0x3B9AC9FF;
                }
                FIELD(arg0, s32, 0x24) = var_v0;
                FIELD(arg0, s32, 0x34) = (s32)(FIELD(arg0, s32, 0x24) - FIELD(arg0, s32, 0x2B0));
                FIELD(arg0, s32, 0x38) = (s32)((s32)FIELD(arg0, s32, 0x2B0) / 37);
                temp_v1 = FIELD(arg0, s32, 0x38);
                if (temp_v1 < 7) {
                    var_v0_2 = 7;
                    goto block_11;
                }
                if ((temp_v1 % 10) < 2) {
                    var_v0_2 = temp_v1 + 2;
block_11:
                    FIELD(arg0, s32, 0x38) = var_v0_2;
                }
                func_001B6EF0(1);
            } else {
                FIELD(arg0, s32, 8) = (s32)(FIELD(arg0, s32, 8) + 2);
                FIELD(arg0, s32, 0x1C) = 0x1E;
                FIELD(arg0, s32, 0x84) = 1;
                func_001B6EF0(8);
            }
        } else {
            FIELD(arg0, s32, 8) = 6;
            FIELD(arg0, s32, 0xC) = 0;
            FIELD(arg0, s32, 0x1C) = 5;
            func_001B6EF0(7);
        }
        return;
    }
    if (temp_s1 & 0x10) {
        FIELD(arg0, s32, 8) = 6;
        FIELD(arg0, s32, 0xC) = 0;
        FIELD(arg0, s32, 0x1C) = 5;
        func_001B6EF0(7);
    }
}


void F2_func_0054AAF0(u8 *arg0, s32 arg1) {
    FIELD(arg0, s32, 0x24) -= FIELD(arg0, s32, 0x38);
    if ((FIELD(arg0, s32, 0x34) >= FIELD(arg0, s32, 0x24)) || (arg1 & 0xFFFF & 0x20)) {
        FIELD(arg0, s32, 8) = 6;
        FIELD(arg0, s32, 0x1C) = 0xA;
        F2_D_00311D34 = FIELD(arg0, s32, 0x34);
        FIELD(arg0, s32, 0x24) = (s32)FIELD(arg0, s32, 0x34);
        F2_func_00549B70(FIELD(arg0, s32, 0x10), FIELD(arg0, s32, 0x2B4), 1);
        FIELD(arg0, s32, 0x94) = 1;
    }
    func_001B6EF0(3);
}


s32 F2_func_0054AB90(u8 *arg0, s32 arg1) {
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;

    s32 var_v0;

    var_s0 = 0;
    if (arg1 != 0) {
        temp_a1 = FIELD(arg0, s32, 0x6C);
        switch (temp_a1) {
        case 0:
            FIELD(arg0, s32, 0x6C) = (s32)(temp_a1 + 1);
            FIELD(arg0, s32, 0x70) = 0;
            FIELD(arg0, s32, 0x74) = 0;
            FIELD(arg0, s32, 0x78) = 0;
            FIELD(arg0, s32, 0x80) = 1;
            func_001B6EF0(6);
            break;
        case 1:
            temp_v1 = FIELD(arg0, s32, 0x78);
            var_v0 = temp_v1 + 0x20;
            if (temp_v1 >= 0xDF) {
                FIELD(arg0, s32, 0x6C) = (s32)(temp_a1 + 1);
                FIELD(arg0, s32, 0x78) = 0xFF;
                FIELD(arg0, s32, 0x80) = 0;
            } else {
                goto block_27;
            }
            break;
        case 2:
            temp_v0 = FIELD(arg0, s32, 0x74) + 1;
            FIELD(arg0, s32, 0x74) = temp_v0;
            if (temp_v0 >= 3) {
                FIELD(arg0, s32, 0x6C) += 1;
                FIELD(arg0, s32, 0x74) = 3;
            }
            break;
        case 3:
            temp_v0_2 = FIELD(arg0, s32, 0x70) + 1;
            FIELD(arg0, s32, 0x70) = temp_v0_2;
            if (temp_v0_2 >= 4) {
                FIELD(arg0, s32, 0x78) = 0;
                var_s0 = 1;
            }
            break;
        }
    } else {
        temp_v1_2 = FIELD(arg0, s32, 0x6C);
        switch (temp_v1_2) {
        case 0:
            FIELD(arg0, s32, 0x6C) = (s32)(temp_v1_2 + 1);
            FIELD(arg0, s32, 0x70) = 4;
            FIELD(arg0, s32, 0x74) = 3;
            FIELD(arg0, s32, 0x78) = 0xFF;
            FIELD(arg0, s32, 0x80) = 0;
            func_001B6EF0(5);
            break;
        case 1:
            temp_v0_3 = FIELD(arg0, s32, 0x70) - 1;
            FIELD(arg0, s32, 0x70) = temp_v0_3;
            if (temp_v0_3 <= 0) {
                FIELD(arg0, s32, 0x6C) += 1;
                FIELD(arg0, s32, 0x70) = 0;
            }
            break;
        case 2:
            temp_v0_4 = FIELD(arg0, s32, 0x74) - 1;
            FIELD(arg0, s32, 0x74) = temp_v0_4;
            if (temp_v0_4 <= 0) {
                FIELD(arg0, s32, 0x6C) += 1;
                FIELD(arg0, s32, 0x74) = 0;
                FIELD(arg0, s32, 0x80) = 1;
            }
            break;
        case 3:
            temp_v0_5 = FIELD(arg0, s32, 0x78);
            if (temp_v0_5 < 0x41) {
                FIELD(arg0, s32, 0x78) = 0;
                var_s0 = 1;
                FIELD(arg0, s32, 0x80) = 2;
            } else {
                var_v0 = temp_v0_5 - 0x20;
block_27:
                FIELD(arg0, s32, 0x78) = var_v0;
            }
            break;
        }
    }
    return var_s0;
}


void F2_func_0054AD70(void) {
    F2_func_0054BDB0(F2_D_00565FA4, (s32)F2_D_00565540, 3, -1);
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4300(0x12);
    func_001B4320(0xC8, 0x1A8);
    func_001B43C0(FIELD(F2_D_005684BC, u8 *, 0));
    func_001B4320(0x160, 0x1A8);
    func_001B43C0(FIELD(F2_D_005684BC, u8 *, 4));
    func_001B4320(0x1B8, 0x1A8);
    func_001B43C0(FIELD(F2_D_005684BC, u8 *, 8));
}


void F2_func_0054AF20(u8 *arg0) {
    u8 frame[0x30];
    s16 *var_a0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v1;
    u8 *var_a1;

    switch (FIELD(arg0, s32, 0x80)) {
    case 1:
        F2_func_0054BDB0(F2_D_00565F18, (s32)F2_D_00565540, 9, -1);
        break;
    case 2:
        F2_func_0054BDB0(F2_D_00565F18, (s32)F2_D_00565540, 9, -1);
        var_a0 = (s16 *)(frame + 0x20);
        var_a1 = F2_D_00565C32;
        var_v1 = 7;
        do {
            var_v1 -= 1;
            *var_a0 = FIELD(var_a1, s16, 0);
            var_a1 += 2;
            var_a0 = (s16 *)((u8 *)var_a0 + 2);
        } while (var_v1 > 0);
        FIELD(frame, s16, 0x28) = 0xDC;
        if (FIELD(arg0, s32, 0x14) != 0) {
            FIELD(frame, s16, 0x26) += 0x80;
        }
        F2_func_0054BDB0((frame + 0x20), (s32)F2_D_00565540, 1, -1);
        func_001B4340(-2);
        func_001B4370(0);
        func_001B4380(0x80808080);
        func_001B4300(0x14);
        temp_v0 = F2_func_001B6150((char *)FIELD(F2_D_00568488, s8 *, 0)) * 0x14;
        temp_v0_2 = 0x280 - ((temp_v0 < 0) ? (s32)(temp_v0 + 1) >> 1 : temp_v0 >> 1);
        func_001B4320(((temp_v0_2 < 0) ? (s32)(temp_v0_2 + 1) >> 1 : temp_v0_2 >> 1), 0xC8);
        func_001B43C0((u8 *) FIELD(F2_D_00568488, s8 *, 0));
        func_001B4320(0xEE, 0xDC);
        func_001B43C0(FIELD(F2_D_00568488, u8 *, 4));
        func_001B4320(0x16E, 0xDC);
        func_001B43C0(FIELD(F2_D_00568488, u8 *, 8));
        break;
    }
}


void F2_func_0054B0A0(void) {
    s32 temp_v0;

    s32 temp_v0_2;

    F2_func_0054BDB0(F2_D_005658CE, (s32)F2_D_00565540, 5, -1);
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4300(0x18);
    temp_v0 = F2_func_001B6150((char *)F2_D_00568480) * 0x18;
    temp_v0_2 = 0x280 - ((temp_v0 < 0) ? (s32)(temp_v0 + 1) >> 1 : temp_v0 >> 1);
    func_001B4320(((temp_v0_2 < 0) ? (s32)(temp_v0_2 + 1) >> 1 : temp_v0_2 >> 1), 0x2A);
    func_001B43C0((u8 *) F2_D_00568480);
}


void F2_func_0054B150(u8 *arg0) {
    s64 var_s1;
    s64 var_v1;

    u8 *temp_s0;

    var_s1 = 4;
    var_v1 = (s64)4 << 0x38;
    do {
        temp_s0 = F2_D_00568870 + ((var_v1 >> 0x38) * 2);
        F2_func_0054BDB0(F2_D_005658C0 + (FIELD(temp_s0, u8, 0) * 0xE), (s32)F2_D_00565540, 1, -0x7F7F80);
        F2_func_0054BDB0(F2_D_005658C0 + (FIELD(temp_s0, u8, 1) * 0xE), (s32)F2_D_00565540, 1, -0x7F7F80);
        var_s1 = (s8)((var_s1 - 1));
        var_v1 = (s64)var_s1 << 0x38;
    } while (var_s1 >= 0);
    F2_func_0054BDB0(F2_D_005658C0 + (FIELD((F2_D_0056887A + (FIELD(arg0, s32, 0x10) * 2)), u8, 0) * 0xE), (s32)F2_D_00565540, 1, -1);
    F2_func_0054BDB0(F2_D_005658C0 + (FIELD((F2_D_0056887B + (FIELD(arg0, s32, 0x10) * 2)), u8, 0) * 0xE), (s32)F2_D_00565540, 1, -1);
}


void F2_func_0054B2A0(u8 *arg0) {
    u8 frame[0xF0];
    s16 *var_a0;
    s16 *var_a0_6;
    s16 *var_a0_7;
    s16 *var_a0_8;
    s16 *var_a1_2;
    s16 *var_a1_3;
    s16 *var_a1_4;
    s32 temp_a0;
    s32 temp_fp;
    s32 var_v0_5;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_s6;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s64 temp_s1;
    s64 temp_s3;
    s64 var_a4;
    u8 *var_a1;
    u8 *var_a1_5;
    u8 *var_a1_6;
    u8 *var_a1_7;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a2_3;
    u8 *var_s0;

    F2_func_0054BDB0(F2_D_00565914, (s32) F2_D_00565540, 3, -1);
    F2_func_0054B150(arg0);
    F2_func_0054BDB0(F2_D_0056593E, (s32) F2_D_00565540, 4, -1);
    F2_func_0054BDB0(F2_D_005658C0 + ((FIELD(arg0, s32, 0x10) + 0x11) * 0xE), (s32) F2_D_00565540, 1, -1);
    F2_func_0054BDB0(F2_D_00565976, (s32) F2_D_00565540, 4, -1);
    temp_a0 = FIELD(arg0, s16, 0xA8);
    if (temp_a0 > 0) {
        var_v0 = temp_a0 & 7;
        if (temp_a0 < 0) {
            var_v1 = var_v0 != 0;
            if (var_v0 != 0) {
                var_v0 -= 8;
                goto block_4;
            }
        } else {
block_4:
            var_v1 = var_v0 != 0;
        }
        var_v0_2 = temp_a0 >> 3;
        if (temp_a0 < 0) {
            var_v0_2 = (s32) (temp_a0 + 7) >> 3;
        }
        var_a4 = (s16)(((var_v0_2 + var_v1) - 2));
        if (var_a4 < 0) {
            var_a4 = 0;
        }
        temp_v1 = FIELD(arg0, s32, 0x28);
        var_v0_3 = temp_v1 >> 3;
        if (temp_v1 < 0) {
            var_v0_3 = (s32) (temp_v1 + 7) >> 3;
        }
        F2_func_0054AE10((s32) arg0, 0x25C, 0x8E, 0xC, (s32) var_a4, (s32) ((s16)((s64) var_v0_3)), 0x60);
    }
    if (((s32) F2_D_00564938[FIELD(arg0, s32, 0x10)] > 0) && !(FIELD(arg0, s32, 0x2C) & 1)) {
        var_a0 = (s16 *)(frame + 0xA0);
        var_a1 = F2_D_00565B52;
        var_v1_2 = 7;
        do {
            var_v1_2 -= 1;
            *var_a0 = FIELD(var_a1, s16, 0);
            var_a1 += 2;
            var_a0 = (s16 *)((u8 *)var_a0 + 2);
        } while (var_v1_2 > 0);
        temp_v1_2 = FIELD(arg0, s32, 0x18) - FIELD(arg0, s32, 0x28);
        var_v0_4 = temp_v1_2 >> 3;
        if (temp_v1_2 < 0) {
            var_v0_4 = (s32) (temp_v1_2 + 7) >> 3;
        }
        var_a0_2 = temp_v1_2 & 7;
        if (var_v0_4 != 0) {
            FIELD(frame, s16, 0xA8) += 0x48;
        }
        if ((temp_v1_2 < 0) && (var_a0_2 != 0)) {
            var_a0_2 -= 8;
        }
        FIELD(frame, s16, 0xA6) += (s16)((var_a0_2 * 0x48));
        F2_func_0054BDB0((frame + 0xA0), (s32) F2_D_00565540, 1, -1);
    }
    var_a2 = F2_D_00565B1A;
    var_a1_2 = (s16 *)(frame + 0xD0);
    var_a0_3 = 7;
    FIELD((frame + 0xE0), s64, 0) = (s64) FIELD(F2_D_00567240, s64, 0);
    FIELD((frame + 0xE0), f32, 8) = (f32) FIELD(F2_D_00567240, f32, 8);
    FIELD((frame + 0xE0), s16, 0xC) = (s16) FIELD(F2_D_00567240, s16, 0xC);
    do {
        var_a0_3 -= 1;
        *var_a1_2 = FIELD(var_a2, s16, 0);
        var_a2 += 2;
        var_a1_2 = (s16 *)((u8 *)var_a1_2 + 2);
    } while (var_a0_3 > 0);
    var_a1_3 = (s16 *)(frame + 0xC0);
    var_a2_2 = F2_D_00565B28;
    var_a0_4 = 7;
    do {
        var_a0_4 -= 1;
        *var_a1_3 = FIELD(var_a2_2, s16, 0);
        var_a2_2 += 2;
        var_a1_3 = (s16 *)((u8 *)var_a1_3 + 2);
    } while (var_a0_4 > 0);
    var_a1_4 = (s16 *)(frame + 0xB0);
    var_a2_3 = F2_D_00565B36;
    var_a0_5 = 7;
    do {
        var_a0_5 -= 1;
        *var_a1_4 = FIELD(var_a2_3, s16, 0);
        var_a2_3 += 2;
        var_a1_4 = (s16 *)((u8 *)var_a1_4 + 2);
    } while (var_a0_5 > 0);
    var_s2 = FIELD(arg0, s32, 0x28);
    var_s4 = 0;
    var_s0 = (u8 *)(FIELD(arg0, s32, 0xA4) + (var_s2 * 8));
loop_63:
    if (var_s4 < 0x10) {
        if (var_s2 < (s32) FIELD(arg0, s32, 0xA8)) {
            if (var_s4 == 8) {
                var_a1_5 = F2_D_00565B1A;
                var_a0_6 = (s16 *)(frame + 0xD0);
                var_v1_3 = 7;
                FIELD((frame + 0xE0), s64, 0) = (s64) FIELD(F2_D_00567240, s64, 0);
                FIELD((frame + 0xE0), f32, 8) = (f32) FIELD(F2_D_00567240, f32, 8);
                FIELD((frame + 0xE0), s16, 0xC) = (s16) FIELD(F2_D_00567240, s16, 0xC);
                FIELD(frame, s16, 0xE8) = FIELD(frame, s16, 0xE8) + 0x48;
                do {
                    var_v1_3 -= 1;
                    *var_a0_6 = FIELD(var_a1_5, s16, 0);
                    var_a1_5 += 2;
                    var_a0_6 = (s16 *)((u8 *)var_a0_6 + 2);
                } while (var_v1_3 > 0);
                var_a1_6 = F2_D_00565B28;
                var_a0_7 = (s16 *)(frame + 0xC0);
                var_v1_4 = 7;
                FIELD(frame, s16, 0xD8) = FIELD(frame, s16, 0xD8) + 0x48;
                do {
                    var_v1_4 -= 1;
                    *var_a0_7 = FIELD(var_a1_6, s16, 0);
                    var_a1_6 += 2;
                    var_a0_7 = (s16 *)((u8 *)var_a0_7 + 2);
                } while (var_v1_4 > 0);
                var_a1_7 = F2_D_00565B36;
                var_a0_8 = (s16 *)(frame + 0xB0);
                var_v1_5 = 7;
                FIELD(frame, s16, 0xC8) = FIELD(frame, s16, 0xC8) + 0x48;
                do {
                    var_v1_5 -= 1;
                    *var_a0_8 = FIELD(var_a1_7, s16, 0);
                    var_a1_7 += 2;
                    var_a0_8 = (s16 *)((u8 *)var_a0_8 + 2);
                } while (var_v1_5 > 0);
                FIELD(frame, s16, 0xB8) = FIELD(frame, s16, 0xB8) + 0x48;
            }
            temp_s3 = (s8)(F2_func_00549B10(FIELD(arg0, s32, 0x10), (s32) FIELD(var_s0, u16, 2)));
            temp_s1 = (s8)(F2_func_00549B40(FIELD(arg0, s32, 0x10), (s32) FIELD(var_s0, u16, 2)));
            if ((temp_s1 != 0) || (temp_s3 != 0)) {
                FIELD(frame, s16, 0xE0) = FIELD(var_s0, s16, 4);
                temp_v1_3 = FIELD(arg0, s32, 0x10);
                if (temp_v1_3 != 4) {
                    if (temp_v1_3 != 3) {
                        if (temp_v1_3 != 2) {
                            if (temp_v1_3 != 1) {
                                if (temp_v1_3 != 0) {

                                } else {
                                    var_v0_5 = FIELD(frame, s16, 0xE0) + 1;
                                    goto block_53;
                                }
                            } else {
                                var_v0_5 = FIELD(frame, s16, 0xE0) + 0x92;
                                goto block_53;
                            }
                        } else {
                            var_v0_5 = FIELD(frame, s16, 0xE0) + 0xDA;
                            goto block_53;
                        }
                    } else {
                        var_v0_5 = FIELD(frame, s16, 0xE0) + 0x16C;
                        goto block_53;
                    }
                } else {
                    var_v0_5 = FIELD(frame, s16, 0xE0) + 0x17A;
block_53:
                    FIELD(frame, s16, 0xE0) = var_v0_5;
                }
                F2_func_0054BDB0((frame + 0xE0), (s32) F2_D_00565FE0, 1, -1);
            } else {
                FIELD(frame, s16, 0xE0) = 0;
                F2_func_0054BDB0((frame + 0xE0), (s32) F2_D_00565FE0, 1, -1);
            }
            FIELD(frame, s16, 0xE6) = FIELD(frame, s16, 0xE6) + 0x48;
            if (temp_s1 != 0) {
                F2_func_0054BDB0((frame + 0xB0), (s32) F2_D_00565540, 1, -1);
            }
            FIELD(frame, s16, 0xB6) = FIELD(frame, s16, 0xB6) + 0x48;
            F2_func_0054BDB0((frame + 0xD0), (s32) F2_D_00565540, 1, -1);
            var_s6 = var_s2 + 1;
            FIELD(frame, s16, 0xD6) = FIELD(frame, s16, 0xD6) + 0x48;
            if (var_s6 >= 0x3E7) {
                var_s6 = 0x3E7;
            }
            temp_fp = FIELD(frame, s16, 0xC6);
            var_s1 = 0x64;
            var_s3 = 0;
            do {
                FIELD(frame, s16, 0xC0) = ((s32) (var_s6 / var_s1) % 10) + 0x24;
                F2_func_0054BDB0((frame + 0xC0), (s32) F2_D_00565540, 1, -1);
                var_s3 += 1;
                var_s1 = var_s1 / 10;
                FIELD(frame, s16, 0xC6) += 8;
            } while (var_s3 < 3);
            var_s4 += 1;
            var_s2 += 1;
            var_s0 = (u8 *)((u8 *)var_s0 + 8);
            FIELD(frame, s16, 0xC6) = ((s16)((s64) temp_fp)) + 0x48;
            goto loop_63;
        }
    }
}


void F2_func_0054B8E0(u8 *arg0) {
    u8 frame[0x40];
    s16 *var_a1;
    s32 var_s1;
    s32 var_v1;

    u8 *var_a2;

    var_a2 = F2_D_005659F4;
    var_a1 = (s16 *)(frame + 0x30);
    var_v1 = 7;
    do {
        var_v1 -= 1;
        *var_a1 = FIELD(var_a2, s16, 0);
        var_a2 += 2;
        var_a1 = (s16 *)((u8 *)var_a1 + 2);
    } while (var_v1 > 0);
    var_s1 = FIELD(arg0, s32, 0x24);
    if (var_s1 < 0) {
        var_s1 = 0;
    }
    do {
        FIELD(frame, s16, 0x30) = (var_s1 % 10) + 0x15;
        F2_func_0054BDB0((frame + 0x30), (s32)F2_D_00565540, 1, -1);
        var_s1 /= 10;
        FIELD(frame, s16, 0x36) -= 0x10;
    } while (var_s1 > 0);
}


void F2_func_0054BC60(u8 *arg0, s32 arg1) {
    u8 frame[0x20];
    s16 var_a7;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a6;
    s32 temp_v0;
    s32 var_v1;
    u16 temp_a3;
    u16 temp_a5;
    u16 temp_v1;

    u32 temp_a1;

    if (FIELD(arg0, s32, 0x78) != 0) {
        temp_v0 = arg1 * 8;
        temp_a2 = FIELD(arg0, s32, 0x70);
        temp_a3 = FIELD((F2_D_00568894 + temp_v0), u16, 0);
        if (temp_a2 >= 4) {
            var_v1 = 0;
        } else {
            temp_a1 = temp_a3 & 0xFFFF;
            var_v1 = (temp_a1 - (((temp_a1 >> 2) * temp_a2) & 0xFFFF)) & 0xFFFF;
        }
        temp_v1 = var_v1 & 0xFFFF;
        temp_a6 = FIELD(arg0, s32, 0x74);
        temp_a5 = FIELD((F2_D_00568896 + temp_v0), u16, 0);
        if (temp_a6 >= 3) {
            var_a7 = 2;
        } else {
            temp_a2_2 = temp_a5 & 0xFFFF;
            var_a7 = (temp_a2_2 - (((temp_a2_2 / 3) * temp_a6) & 0xFFFF)) & 0xFFFF;
        }
        FIELD(frame, u16, 0x1A) = temp_v1;
        FIELD(frame, s16, 0x16) = (((((u32)(temp_a3 & 0xFFFF) >> 1) + FIELD((F2_D_00568890 + temp_v0), u16, 0)) & 0xFFFF) - (temp_v1 >> 1)) & 0xFFFF;
        FIELD(frame, s16, 0x1C) = var_a7;
        FIELD(frame, s16, 0x18) = ((((u32)(temp_a5 & 0xFFFF) >> 1) + FIELD((F2_D_00568892 + temp_v0), u16, 0)) & 0xFFFF) - ((u32)(var_a7 & 0xFFFF) >> 1);
        FIELD(frame, s16, 0x10) = 0;
        FIELD(frame, s8, 0x12) = 1;
        FIELD(frame, s8, 0x13) = 0;
        F2_func_0054BDB0((frame + 0x10), (s32)F2_D_00565540, 1, (FIELD(arg0, s32, 0x78) << 0x18) | 0xFFFFFF);
    }
}


void F2_func_0054BDB0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 frame[0xD0];
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 var_v0;
    s32 temp_v0;
    s32 var_s1;
    u8 *temp_s2;

    u8 *var_s5;

    var_s5 = arg0;
    var_s1 = 0;
    while (var_s1 < arg2) {
        switch (FIELD(var_s5, s8, 2)) {
        case 0:
            temp_s2 = (u8 *)(arg1 + (FIELD(var_s5, s16, 0) * 0xC));
            temp_v0 = func_001D04D0(FIELD(temp_s2, s32, 0) + 0x2600);
            FIELD(frame, s32, 0xCC) = temp_v0;
            if (temp_v0 != 0) {
                func_001AE430(4, 5);
                func_001AE9C0(0x63, 0);
                func_001AE9C0(0x6C, 0);
                func_0019CD60(1, (s32 *)(frame + 0xCC));
                func_001AE9C0(4, (u32)FIELD(frame, s32, 0xCC));
                FIELD((frame + 0xA0), s16, 0) = (s16)FIELD(var_s5, s16, 6);
                FIELD((frame + 0xA0), s16, 2) = (s16)FIELD(var_s5, s16, 8);
                FIELD((frame + 0xA0), s16, 4) = (s16)FIELD(var_s5, s16, 0xA);
                FIELD((frame + 0xA0), s16, 6) = (s16)FIELD(var_s5, s16, 0xC);
                FIELD((frame + 0xA0), s32, 8) = arg3;
                if (FIELD(var_s5, s8, 3) != 0) {
                    FIELD((frame + 0xA0), u16, 0xC) = (u16)((FIELD(temp_s2, u16, 4) + FIELD(temp_s2, u16, 8)) - 1);
                    FIELD((frame + 0xA0), u16, 0x10) = (u16)FIELD(temp_s2, u16, 4);
                    FIELD((frame + 0xA0), u16, 0xE) = (u16)FIELD(temp_s2, u16, 6);
                    var_v0 = (FIELD(temp_s2, u16, 6) + FIELD(temp_s2, u16, 0xA)) - 1;
                } else {
                    FIELD((frame + 0xA0), u16, 0xC) = (u16)FIELD(temp_s2, u16, 4);
                    FIELD((frame + 0xA0), u16, 0x10) = (u16)((FIELD(temp_s2, u16, 4) + FIELD(temp_s2, u16, 8)) - 1);
                    FIELD((frame + 0xA0), u16, 0xE) = (u16)FIELD(temp_s2, u16, 6);
                    var_v0 = (FIELD(temp_s2, u16, 6) + FIELD(temp_s2, u16, 0xA)) - 1;
                }
                FIELD((frame + 0xA0), s16, 0x12) = var_v0;
                func_001AAB10((frame + 0xA0));
            }
            break;
        case 1:
            func_001AE430(4, 5);
            func_001AE9C0(0x6C, 0);
            temp_v0_2 = FIELD(var_s5, s16, 6);
            FIELD(frame, s16, 0xC0) = temp_v0_2;
            FIELD(frame, s16, 0xC2) = FIELD(var_s5, s16, 8);
            FIELD(frame, s16, 0xC4) = temp_v0_2 + FIELD(var_s5, s16, 0xA);
            FIELD(frame, s16, 0xC6) = FIELD(frame, s16, 0xC2) + FIELD(var_s5, s16, 0xC);
            FIELD(frame, s32, 0xC8) = arg3;
            func_001AAE10((frame + 0xC0));
            break;
        case 2:
            func_001AE430(4, 1);
            func_001AE9C0(0x6C, 1);
            temp_v0_3 = FIELD(var_s5, s16, 6);
            FIELD(frame, s16, 0xC0) = temp_v0_3;
            FIELD(frame, s16, 0xC2) = FIELD(var_s5, s16, 8);
            FIELD(frame, s16, 0xC4) = temp_v0_3 + FIELD(var_s5, s16, 0xA);
            FIELD(frame, s16, 0xC6) = FIELD(frame, s16, 0xC2) + FIELD(var_s5, s16, 0xC);
            FIELD(frame, s32, 0xC8) = arg3;
            F2_func_0054E4B0((frame + 0xC0), -0x10);
            break;
        }
        var_s1 += 1;
        var_s5 = (u8 *)((u8 *)var_s5 + 0xE);
    }
    func_001AE9C0(0x63, 0x10000);
}


void F2_func_0054C050(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 frame[0xD0];
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 var_v0;
    s32 temp_v0;
    s32 var_s1;
    u8 *temp_s2;

    u8 *var_s5;

    var_s5 = arg0;
    var_s1 = 0;
    while (var_s1 < arg2) {
        switch (FIELD(var_s5, s8, 2)) {
        case 0:
            temp_s2 = (u8 *)(arg1 + (FIELD(var_s5, s16, 0) * 0xC));
            temp_v0 = func_001D04D0(FIELD(temp_s2, s32, 0));
            FIELD(frame, s32, 0xCC) = temp_v0;
            if (temp_v0 != 0) {
                func_001AE430(4, 5);
                func_001AE9C0(0x6C, 0);
                func_001AE9C0(0x63, 0);
                func_0019CD60(1, (s32 *)(frame + 0xCC));
                func_001AE9C0(4, (u32)FIELD(frame, s32, 0xCC));
                FIELD((frame + 0xA0), s16, 0) = (s16)FIELD(var_s5, s16, 6);
                FIELD((frame + 0xA0), s16, 2) = (s16)FIELD(var_s5, s16, 8);
                FIELD((frame + 0xA0), s16, 4) = (s16)FIELD(var_s5, s16, 0xA);
                FIELD((frame + 0xA0), s16, 6) = (s16)FIELD(var_s5, s16, 0xC);
                FIELD((frame + 0xA0), s32, 8) = arg3;
                if (FIELD(var_s5, s8, 3) != 0) {
                    FIELD((frame + 0xA0), u16, 0xC) = (u16)((FIELD(temp_s2, u16, 4) + FIELD(temp_s2, u16, 8)) - 1);
                    FIELD((frame + 0xA0), u16, 0x10) = (u16)FIELD(temp_s2, u16, 4);
                    FIELD((frame + 0xA0), u16, 0xE) = (u16)FIELD(temp_s2, u16, 6);
                    var_v0 = (FIELD(temp_s2, u16, 6) + FIELD(temp_s2, u16, 0xA)) - 1;
                } else {
                    FIELD((frame + 0xA0), u16, 0xC) = (u16)FIELD(temp_s2, u16, 4);
                    FIELD((frame + 0xA0), u16, 0x10) = (u16)((FIELD(temp_s2, u16, 4) + FIELD(temp_s2, u16, 8)) - 1);
                    FIELD((frame + 0xA0), u16, 0xE) = (u16)FIELD(temp_s2, u16, 6);
                    var_v0 = (FIELD(temp_s2, u16, 6) + FIELD(temp_s2, u16, 0xA)) - 1;
                }
                FIELD((frame + 0xA0), s16, 0x12) = var_v0;
                func_001AAB10((frame + 0xA0));
            }
            break;
        case 1:
            func_001AE430(4, 5);
            func_001AE9C0(0x6C, 0);
            temp_v0_2 = FIELD(var_s5, s16, 6);
            FIELD(frame, s16, 0xC0) = temp_v0_2;
            FIELD(frame, s16, 0xC2) = FIELD(var_s5, s16, 8);
            FIELD(frame, s16, 0xC4) = temp_v0_2 + FIELD(var_s5, s16, 0xA);
            FIELD(frame, s16, 0xC6) = FIELD(frame, s16, 0xC2) + FIELD(var_s5, s16, 0xC);
            FIELD(frame, s32, 0xC8) = arg3;
            func_001AAE10((frame + 0xC0));
            break;
        case 2:
            func_001AE430(4, 1);
            func_001AE9C0(0x6C, 1);
            temp_v0_3 = FIELD(var_s5, s16, 6);
            FIELD(frame, s16, 0xC0) = temp_v0_3;
            FIELD(frame, s16, 0xC2) = FIELD(var_s5, s16, 8);
            FIELD(frame, s16, 0xC4) = temp_v0_3 + FIELD(var_s5, s16, 0xA);
            FIELD(frame, s16, 0xC6) = FIELD(frame, s16, 0xC2) + FIELD(var_s5, s16, 0xC);
            FIELD(frame, s32, 0xC8) = arg3;
            F2_func_0054E4B0((frame + 0xC0), -0x10);
            break;
        }
        var_s1 += 1;
        var_s5 = (u8 *)((u8 *)var_s5 + 0xE);
    }
    func_001AE9C0(0x63, 0x10000);
}


void F2_func_0054C2F0(u8 *arg0, u8 *arg4, s64 arg5) {
    s16 *var_a1;
    s16 temp_a0;
    s16 temp_a0_3;
    s16 temp_a1_3;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a2;
    s32 temp_s1;
    s32 var_a3;
    s32 var_s0;
    s32 var_v1;
    s64 temp_a0_2;
    s64 temp_a5;
    s64 temp_v1;
    s64 var_a2;
    s64 var_v1_2;
    s8 temp_a2_2;
    u16 temp_s2;
    u8 *var_s3;
    u8 *temp_a1;
    u8 *temp_a1_2;

    u8 *temp_a4;

    var_a3 = 0;
    do {
        temp_a2 = var_a3 & 0xFFFF;
        var_a3 = (var_a3 + 1) & 0xFFFF;
        temp_a1 = (u8 *)(u8 *)arg0 + (temp_a2 * 0x128);
        FIELD(temp_a1, s16, 0x2C0) = -1;
        FIELD(temp_a1, s16, 0x2C2) = 0;
    } while (var_a3 < 7);
    FIELD(arg0, s32, 0x4C) = 0;
    FIELD(arg0, s32, 0x50) = 0;
    FIELD(arg0, s32, 0x54) = 0;
    var_s3 = F2_D_00564FC0;
    FIELD(arg0, s32, 0x58) = 0;
    temp_s2 = F2_D_0056493C;
    var_s0 = 0;
loop_16:
    temp_s1 = var_s0 & 0xFFFF;
    var_a1 = (s16 *)((u8 *)(u8 *)arg0 + 0x2C0);
    if (temp_s1 < (s32)temp_s2) {
        var_v1 = var_s0 + 1;
        if (F2_func_00549A20(2, (s32)FIELD(var_s3, u16, 2)) != 0) {
            var_v1_2 = 0;
loop_9:
            if ((var_v1_2 & 0xFFFF) < 7) {
                temp_a4 = (u8 *)(u8 *)arg0 + ((var_v1_2 & 0xFFFF) * 0x128);
                temp_a0 = FIELD(temp_a4, s16, 0x2C0);
                temp_a2_2 = FIELD((F2_D_00567F00 + (FIELD(var_s3, s16, 6) * 5)), s8, 0);
                if ((temp_a0 == temp_a2_2) || (temp_a0 == -1)) {
                    FIELD(temp_a4, s16, 0x2C0) = (s16)(s8)(s64)temp_a2_2;
                } else {
                    var_v1_2 = (var_v1_2 + 1) & 0xFFFF;
                    goto loop_9;
                }
            }
            temp_v1 = (s16)((s64)var_v1_2);
            if (temp_v1 != 7) {
                temp_a1_2 = (u8 *)(u8 *)arg0 + (temp_v1 * 0x128);
                temp_a1_3 = FIELD(temp_a1_2, s16, 0x2C2);
                if (temp_s1 == FIELD(arg0, s32, 0x18)) {
                    FIELD(arg0, s32, 0x4C) = (s32)temp_v1;
                    FIELD(arg0, s32, 0x50) = (s32)temp_a1_3;
                }
                temp_a5 = (s16)((s64)(s64)temp_a1_3);
                FIELD(((u8 *)(u8 *)arg0 + (temp_v1 * 0x128) + (temp_a5 * 2)), s16, 0x2C4) = (s16)FIELD(var_s3, s16, 6);
                FIELD(temp_a1_2, s16, 0x2C2) = (s16)(temp_a5 + 1);
            }
            var_v1 = var_s0 + 1;
        }
        var_s3 += 8;
        var_s0 = var_v1 & 0xFFFF;
        goto loop_16;
    }
    var_a2 = 0;
loop_20:
    if ((var_a2 & 0xFFFF) < 7) {
        if (*var_a1 != -1) {
            var_a1 = (s16 *)((u8 *)var_a1 + 0x128);
            var_a2 = (var_a2 + 1) & 0xFFFF;
            goto loop_20;
        }
    }
    temp_a0_2 = (s16)((s64)var_a2);
    if (temp_a0_2 < 4) {
        FIELD(arg0, s32, 0x54) = 0;
    } else {
        temp_a1_4 = FIELD(arg0, s32, 0x4C);
        if ((temp_a0_2 - temp_a1_4) >= 4) {
            FIELD(arg0, s32, 0x54) = temp_a1_4;
        } else {
            FIELD(arg0, s32, 0x54) = (s32)(temp_a0_2 - 4);
        }
    }
    FIELD(arg0, s32, 0x5C) = (s32)(s16)temp_a0_2;
    temp_a0_3 = FIELD(((FIELD(arg0, s32, 0x4C) * 0x128) + (u8 *)arg0), s16, 0x2C2);
    if (temp_a0_3 < 4) {
        FIELD(arg0, s32, 0x58) = 0;
        return;
    }
    temp_a1_5 = FIELD(arg0, s32, 0x50);
    if ((temp_a0_3 - temp_a1_5) >= 4) {
        FIELD(arg0, s32, 0x58) = temp_a1_5;
        return;
    }
    FIELD(arg0, s32, 0x58) = (s32)(temp_a0_3 - 4);
}


void F2_func_0054C590(u8 *arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;

    u32 temp_a3;

    temp_a3 = FIELD(arg0, u32, 8);
    switch (temp_a3) {
    case 0:
        FIELD(arg0, u32, 8) = (u32)(temp_a3 + 1);
        FIELD(arg0, s32, 0xC) = 0;
        FIELD(arg0, s32, 0x1C) = 5;
        FIELD(arg0, s32, 0x78) = 0;
        FIELD(arg0, s32, 0x7C) = 0;
        F2_func_0054C2F0(arg0, (u8 *) arg1, (s64)F2_D_0056BF70);
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1;
        if (temp_v1 <= 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            FIELD(arg0, s32, 0xC) = 0;
            return;
        }
        break;
    case 2:
        temp_v0 = FIELD(arg0, s32, 0xC);
        if (temp_v0 == 0) {
            FIELD(arg0, s32, 0xC) = (s32)(temp_v0 + 1);
            FIELD(arg0, s32, 0x6C) = 0;
        }
        if (F2_func_0054AB90(arg0, 0) != 0) {
            FIELD(arg0, u32, 8) = 8;
            FIELD(arg0, s32, 0xC) = 0;
        }
        break;
    case 3:
        temp_a0 = arg1 & 0xFFFF;
        if (temp_a0 & 1) {
            temp_v1_2 = FIELD(arg0, s32, 0x4C);
            if (temp_v1_2 > 0) {
                FIELD(arg0, s32, 0x4C) = (s32)(temp_v1_2 - 1);
                func_001B6EF0(0);
            } else {
                FIELD(arg0, s32, 0x4C) = 0;
            }
            temp_a0_2 = FIELD(arg0, s32, 0x54);
            if (FIELD(arg0, s32, 0x4C) < temp_a0_2) {
                temp_v1_3 = temp_a0_2 - 1;
                FIELD(arg0, s32, 0x54) = temp_v1_3;
                if (temp_v1_3 < 0) {
                    FIELD(arg0, s32, 0x54) = 0;
                }
            }
        } else if (temp_a0 & 2) {
            temp_v1_4 = FIELD(arg0, s32, 0x4C);
            temp_a0_3 = FIELD(arg0, s32, 0x5C) - 1;
            if (temp_v1_4 < temp_a0_3) {
                FIELD(arg0, s32, 0x4C) = (s32)(temp_v1_4 + 1);
                func_001B6EF0(0);
            } else {
                FIELD(arg0, s32, 0x4C) = temp_a0_3;
            }
            temp_a1 = FIELD(arg0, s32, 0x54);
            if (FIELD(arg0, s32, 0x4C) >= (temp_a1 + 4)) {
                FIELD(arg0, s32, 0x54) = (s32)(temp_a1 + 1);
            }
        }
        if (D_003063E0.pressed & 0x20) {
            FIELD(arg0, u32, 8) = 8;
            FIELD(arg0, s32, 0x58) = 0;
            FIELD(arg0, s32, 0x50) = 0;
            func_001B6EF0(1);
            return;
        }
        if (D_003063E0.pressed & 0x10) {
            func_001B6EF0(7);
            FIELD(arg0, u32, 8) = 0xA;
            FIELD(arg0, s32, 0xC) = 0;
            FIELD(arg0, s32, 0x1C) = 5;
        }
        break;
    case 8:
        temp_a0_4 = arg1 & 0xFFFF;
        if (temp_a0_4 & 1) {
            temp_v1_5 = FIELD(arg0, s32, 0x50);
            if (temp_v1_5 > 0) {
                FIELD(arg0, s32, 0x50) = (s32)(temp_v1_5 - 1);
                func_001B6EF0(0);
            } else {
                FIELD(arg0, s32, 0x50) = 0;
            }
            temp_a0_5 = FIELD(arg0, s32, 0x58);
            if (FIELD(arg0, s32, 0x50) < temp_a0_5) {
                temp_v1_6 = temp_a0_5 - 1;
                FIELD(arg0, s32, 0x58) = temp_v1_6;
                if (temp_v1_6 < 0) {
                    FIELD(arg0, s32, 0x58) = 0;
                }
            }
        } else if (temp_a0_4 & 2) {
            temp_v1_7 = FIELD(arg0, s32, 0x50);
            temp_a0_6 = FIELD(((FIELD(arg0, s32, 0x4C) * 0x128) + (u8 *)arg0), s16, 0x2C2) - 1;
            if (temp_v1_7 < temp_a0_6) {
                FIELD(arg0, s32, 0x50) = (s32)(temp_v1_7 + 1);
                func_001B6EF0(0);
            } else {
                FIELD(arg0, s32, 0x50) = temp_a0_6;
            }
            temp_a1_2 = FIELD(arg0, s32, 0x58);
            if (FIELD(arg0, s32, 0x50) >= (temp_a1_2 + 4)) {
                FIELD(arg0, s32, 0x58) = (s32)(temp_a1_2 + 1);
            }
        }
        if (D_003063E0.pressed & 0x20) {
            func_001AECB0((s32)F2_func_005442B0);
            func_001AECB0((s32)F2_func_00549DA0);
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            FIELD(arg0, s32, 0xC) = 0;
            FIELD(arg0, s32, 0x7C) = 1;
            func_001B6EF0(1);
            return;
        }
        if (D_003063E0.pressed & 0x10) {
            FIELD(arg0, u32, 8) = 3;
            FIELD(arg0, s32, 0xC) = 0;
            func_001B6EF0(7);
        }
        break;
    case 9:
        F2_func_0054C930(arg0);
        break;
    case 0xA:
        temp_v1_8 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_8;
        if (temp_v1_8 <= 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            FIELD(arg0, s32, 0xC) = 0;
        }
        break;
    case 0xB:
        temp_v0_2 = FIELD(arg0, s32, 0xC);
        if (temp_v0_2 == 0) {
            FIELD(arg0, s32, 0xC) = (s32)(temp_v0_2 + 1);
            FIELD(arg0, s32, 0x6C) = 0;
        }
        FIELD(arg0, s8, 0xB0) = 0;
        FIELD(arg0, s8, 0x1B0) = 0;
        if (F2_func_0054AB90(arg0, 1) != 0) {
            F2_func_005447C0(arg0);
        }
        break;
    }
}


void F2_func_0054C930(u8 *arg0) {
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    u8 *temp_v0;

    switch (FIELD(arg0, u32, 0xC)) {
    case 0:
        F2_func_005485F0(0);
        F2_D_0024B07C = (s32)FIELD(((FIELD(arg0, s32, 0x50) * 2) + ((FIELD(arg0, s32, 0x4C) * 0x128) + (u8 *)arg0)), s16, 0x2C4);
        F2_func_001AEFE0(1);
        func_001AD470();
        FIELD(arg0, s32, 0x98) = 0;
        FIELD(arg0, s32, 0x9C) = 0;
        FIELD(arg0, u32, 0xC) += 1;
        FIELD(arg0, s32, 0x1C) = 0xA;
        FIELD(F2_D_0024B074, s32, 0x22E0) = 0;
        temp_v0 = F2_D_00567F00 + (F2_D_0024B07C * 5);
        F2_func_0054EA60((u16)FIELD(temp_v0, u8, 1), (s32)FIELD(temp_v0, u8, 2), (s32)FIELD(temp_v0, u8, 3), (s32)FIELD(temp_v0, u8, 4));
        break;
    case 1:
        temp_v1_2 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_2;
        if (temp_v1_2 == 0) {
            FIELD(arg0, u32, 0xC) += 1;
            return;
        }
        break;
    case 2:
        if (F2_func_0055BF40(F2_D_00567F00 + (F2_D_0024B07C * 5) + 1) == -1) {
            FIELD(arg0, u32, 0xC) = 6;
            return;
        }
        FIELD(arg0, u32, 0xC) += 1;
        FIELD(arg0, s32, 0x1C) = 0;
        break;
    case 3:
        if (func_00549550() != 0) {
            FIELD(arg0, u32, 0xC) += 1;
            return;
        }
        FIELD(arg0, s32, 0x1C) += 1;
        if (FIELD(arg0, s32, 0x1C) >= 0x97) {
            func_00549640();
            FIELD(arg0, s32, 0x1C) = 0xA;
            FIELD(arg0, u32, 0xC) = 4;
        }
        break;
    case 4:
        F2_func_0054F130();
        if (func_00549470() != 0) {
            FIELD(arg0, s32, 0x1C) = 0xA;
            FIELD(arg0, u32, 0xC) += 1;
            return;
        }
        if (((F2_D_0024B07C == 0) && ((((s32)FIELD(F2_D_0024B074, s32, 0x22E0) / 60) * 0x1E) >= 0x1848)) || (D_003063E0.pressed & 0x30)) {
            func_001B3960();
            func_001AECB0((s32)F2_D_001B3FA0);
            func_00549640();
            FIELD(arg0, s32, 0x1C) = 0xA;
            FIELD(arg0, u32, 0xC) += 1;
        }
        break;
    case 5:
        temp_v1_3 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_3;
        if (temp_v1_3 == 0) {
            if (F2_D_0024B07C == 0x89) {
                F2_func_0054EA60((u16)FIELD(F2_D_00249698, u8, 1), (s32)FIELD(F2_D_00249698, u8, 2), (s32)FIELD(F2_D_00249698, u8, 3), (s32)FIELD(F2_D_00249698, u8, 4));
                if (F2_func_0055BF40(F2_D_00249699) == -1) {
                    FIELD(arg0, u32, 0xC) += 1;
                    FIELD(arg0, s32, 0x1C) = 0x10;
                } else {
                    FIELD(arg0, u32, 0xC) = 3;
                    FIELD(arg0, s32, 0x1C) = 0;
                }
                F2_D_0024B07C = -1;
                return;
            }
            FIELD(arg0, u32, 0xC) += 1;
            FIELD(arg0, s32, 0x1C) = 0x10;
        }
        break;
    case 6:
        temp_v1_4 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_4;
        if (temp_v1_4 == 0) {
            func_001B3960();
            func_001AECB0((s32)F2_D_001B3FA0);
            func_001B39B0(7);
            func_001AEC40((s32)F2_func_005442B0);
            func_001AEC40((s32)F2_func_00549DA0);
            D_00306590.unk1A = 0xFFFF;
            func_001A9510((u32)D_00306590.unk1A);
            FIELD(arg0, s32, 8) = 8;
            FIELD(arg0, u32, 0xC) = 0;
            F2_func_001AEFE0(0);
            func_001B1910(0x400);
            FIELD(F2_D_0024B074, s32, 0xE8) = 0;
            F2_func_00547C50(0);
            D_00306590.unk0 = 0;
        }
        break;
    }
}


void F2_func_0054CCB0(u8 *arg0, s32 arg1) {
    s16 temp_a0_6;
    s16 temp_v1_5;
    s16 temp_v1_6;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    u32 temp_a3;
    u8 *temp_a0_4;
    u8 *temp_a0_5;
    u8 *temp_a1_2;

    u8 *temp_v0_2;

    temp_a3 = FIELD(arg0, u32, 8);
    switch (temp_a3) {
    case 0:
        FIELD(arg0, u32, 8) = (u32)(temp_a3 + 1);
        FIELD(arg0, s32, 0xC) = 0;
        FIELD(arg0, s32, 0x1C) = 5;
        FIELD(arg0, s32, 0x78) = 0;
        FIELD(arg0, s32, 0x7C) = 0;
        FIELD(arg0, s32, 0x90) = 0;
        F2_func_0054E2C0(arg0, arg1);
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1;
        if (temp_v1 <= 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            FIELD(arg0, s32, 0xC) = 0;
            return;
        }
        break;
    case 2:
        temp_v0 = FIELD(arg0, s32, 0xC);
        if (temp_v0 == 0) {
            FIELD(arg0, s32, 0xC) = (s32)(temp_v0 + 1);
            FIELD(arg0, s32, 0x6C) = 0;
        }
        if (F2_func_0054AB90(arg0, 0) != 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            FIELD(arg0, s32, 0xC) = 0;
        }
        break;
    case 3:
        temp_a0 = FIELD(arg0, s32, 0xC);
        switch (temp_a0) {
        default:
            temp_s0 = arg1 & 0xFFFF;
            if (temp_a0 != 0) {
                return;
            }
            if (temp_s0 & 1) {
                temp_v1_2 = FIELD(arg0, s32, 0x60);
                if (temp_v1_2 > 0) {
                    FIELD(arg0, s32, 0x60) = (s32)(temp_v1_2 - 1);
                    func_001B6EF0(0);
                } else {
                    FIELD(arg0, s32, 0x60) = 0;
                }
                temp_a0_2 = FIELD(arg0, s32, 0x64);
                temp_v1_3 = temp_a0_2 - 1;
                if (FIELD(arg0, s32, 0x60) < temp_a0_2) {
                    FIELD(arg0, s32, 0x64) = temp_v1_3;
                    if (temp_v1_3 < 0) {
                        FIELD(arg0, s32, 0x64) = 0;
                    }
                }
            } else if (temp_s0 & 2) {
                temp_v1_4 = FIELD(arg0, s32, 0x60);
                temp_a0_3 = FIELD(arg0, s32, 0x68) - 1;
                if (temp_v1_4 < temp_a0_3) {
                    FIELD(arg0, s32, 0x60) = (s32)(temp_v1_4 + 1);
                    func_001B6EF0(0);
                } else {
                    FIELD(arg0, s32, 0x60) = temp_a0_3;
                }
                temp_a1 = FIELD(arg0, s32, 0x64);
                if (FIELD(arg0, s32, 0x60) >= (temp_a1 + 4)) {
                    FIELD(arg0, s32, 0x64) = (s32)(temp_a1 + 1);
                }
            }
            temp_s1 = F2_D_00568440[FIELD(((FIELD(arg0, s32, 0x60) * 4) + (u8 *)arg0), s16, 0xAD8)];
            if (temp_s0 & 4) {
                func_001B6EF0(2);
                temp_a0_4 = (FIELD(arg0, s32, 0x60) * 4) + (u8 *)arg0;
                temp_v1_5 = FIELD(temp_a0_4, s16, 0xADA) - 1;
                FIELD(temp_a0_4, s16, 0xADA) = temp_v1_5;
                if (temp_v1_5 < 0) {
                    FIELD(((FIELD(arg0, s32, 0x60) * 4) + (u8 *)arg0), s16, 0xADA) = (s16)(FIELD(temp_s1, s16, 0) - 1);
                }
            } else if (temp_s0 & 8) {
                func_001B6EF0(2);
                temp_a0_5 = (FIELD(arg0, s32, 0x60) * 4) + (u8 *)arg0;
                temp_v1_6 = FIELD(temp_a0_5, s16, 0xADA) + 1;
                FIELD(temp_a0_5, s16, 0xADA) = temp_v1_6;
                if (temp_v1_6 >= FIELD(temp_s1, s16, 0)) {
                    FIELD(((FIELD(arg0, s32, 0x60) * 4) + (u8 *)arg0), s16, 0xADA) = 0;
                }
            }
            if (D_003063E0.pressed & 0x20) {
                func_001B6EF0(1);
                FIELD(arg0, s32, 0x7C) = 1;
                temp_a1_2 = (FIELD(arg0, s32, 0x60) * 4) + (u8 *)arg0;
                temp_a0_6 = FIELD(temp_a1_2, s16, 0xAD8);
                temp_v1_7 = F2_D_00568440[temp_a0_6];
                if (temp_a0_6 < 6) {
                    FIELD(arg0, s32, 0xC) += 1;
                    FIELD(arg0, s32, 0x90) = 1;
                    func_001AD680(0, 0, 0xA);
                    FIELD(arg0, s32, 0x1C) = 0xF;
                    return;
                }
                func_001B89E0(FIELD(temp_v1_7, s16, 2), FIELD((temp_v1_7 + ((FIELD(temp_a1_2, s16, 0xADA) + 2) * 2)), s16, 0));
                return;
            }
            if (D_003063E0.pressed & 0x10) {
                func_001B6EF0(7);
                FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
                FIELD(arg0, s32, 0xC) = 0;
                FIELD(arg0, s32, 0x1C) = 5;
                return;
            }
            break;
        case 1:
            temp_v1_8 = FIELD(arg0, s32, 0x1C) - 1;
            FIELD(arg0, s32, 0x1C) = temp_v1_8;
            if (temp_v1_8 <= 0) {
                FIELD(arg0, s32, 0xC) += 1;
                temp_v0_2 = (FIELD(arg0, s32, 0x60) * 4) + (u8 *)arg0;
                temp_v1_9 = F2_D_00568440[FIELD(temp_v0_2, s16, 0xAD8)];
                func_001B89E0(FIELD(temp_v1_9, s16, 2), FIELD((temp_v1_9 + ((FIELD(temp_v0_2, s16, 0xADA) + 2) * 2)), s16, 0), F2_D_0056BFC0, temp_a3);
                return;
            }
            break;
        case 2:
            if (D_003063E0.pressed & 0x30) {
                FIELD(arg0, s32, 0xC) = (s32)(temp_a0 + 1);
                FIELD(arg0, s32, 0x1C) = 0xF;
                func_001AD680(0, 0, 0x14);
                return;
            }
            break;
        case 3:
            temp_v1_10 = FIELD(arg0, s32, 0x1C) - 1;
            FIELD(arg0, s32, 0x1C) = temp_v1_10;
            if (temp_v1_10 <= 0) {
                FIELD(arg0, s32, 0xC) = 0;
                FIELD(arg0, s32, 0x90) = 0;
                return;
            }
            break;
        }
        break;
    case 4:
        temp_v1_11 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_11;
        if (temp_v1_11 <= 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            FIELD(arg0, s32, 0xC) = 0;
            if (FIELD(arg0, s32, 0x7C) != 0) {
                func_001B89E0(-1, 0, F2_D_0056BFC0, temp_a3);
            }
        }
        break;
    case 5:
        temp_v0_3 = FIELD(arg0, s32, 0xC);
        if (temp_v0_3 == 0) {
            FIELD(arg0, s32, 0xC) = (s32)(temp_v0_3 + 1);
            FIELD(arg0, s32, 0x6C) = 0;
        }
        FIELD(arg0, s8, 0xB0) = 0;
        FIELD(arg0, s8, 0x1B0) = 0;
        if (F2_func_0054AB90(arg0, 1) != 0) {
            F2_func_005447C0(arg0);
        }
        break;
    }
}


void F2_func_0054D140(s32 arg0, u32 arg1) {
    s32 temp_s0;

    if (arg1 < (u32)FIELD(F2_D_0024B074, u32, 0x2264)) {
        temp_s0 = FIELD(F2_D_0024B074, s32, 0x2260) + (arg1 * 0x88);
        func_001BFFB0((char *)(temp_s0 + 8), (char *)(arg0 + 0xB0));
        func_001BFFB0((char *)(temp_s0 + 0x48), (char *)(arg0 + 0x1B0));
    }
}


void F2_func_0054D1B0(u8 *arg0) {
    u8 frame[0x150];
    s16 *var_a0;
    s16 *var_a0_2;
    s16 var_v0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 var_v1;
    s32 var_v1_2;
    s64 var_v0;
    u32 var_s1;
    u8 *var_a1;
    u8 *var_a1_2;

    u8 *temp_s0;

    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4300(0x10);
    switch (FIELD(arg0, s32, 0x80)) {
    case 1:
        F2_func_0054BDB0(F2_D_00565D90, (s32)F2_D_00565540, 0xB, -1);
        break;
    case 2:
        F2_func_0054BDB0(F2_D_00565D90, (s32)F2_D_00565540, 3, -1);
        if (FIELD(arg0, s32, 0x90) == 0) {
            var_a0 = (s16 *)(frame + 0x140);
            var_a1 = F2_D_00565E7E;
            var_v1 = 7;
            do {
                var_v1 -= 1;
                *var_a0 = FIELD(var_a1, s16, 0);
                var_a1 += 2;
                var_a0 = (s16 *)((u8 *)var_a0 + 2);
            } while (var_v1 > 0);
            FIELD(frame, s16, 0x148) += (s16)(((FIELD(arg0, s32, 0x60) - FIELD(arg0, s32, 0x64)) * 0x18));
            func_00557AF0((frame + 0x140), (s32)F2_D_00565540, 1, 0, -0x10000, 0, -0x10000);
            var_a0_2 = (s16 *)(frame + 0x140);
            var_a1_2 = F2_D_00565F96;
            var_v1_2 = 7;
            do {
                var_v1_2 -= 1;
                *var_a0_2 = FIELD(var_a1_2, s16, 0);
                var_a1_2 += 2;
                var_a0_2 = (s16 *)((u8 *)var_a0_2 + 2);
            } while (var_v1_2 > 0);
            FIELD(frame, s16, 0x148) += (s16)(((FIELD(arg0, s32, 0x60) - FIELD(arg0, s32, 0x64)) * 0x18));
            func_00557AF0((frame + 0x140), (s32)F2_D_00565540, 1, -0x10000, 0, -0x10000, 0);
        }
        F2_func_0054BDB0(F2_D_00565DBA, (s32)F2_D_00565540, 8, -1);
        var_v0 = FIELD(arg0, s32, 0x68) - 4;
        if (var_v0 < 0) {
            var_v0 = 0;
        }
        F2_func_0054AE10((s32)arg0, 0x204, 0xB8, 7, (s32)(s16)var_v0, (s32)(s16)FIELD(arg0, s16, 0x64), 0x38);
        var_s1 = 0;
loop_21:
        if (var_s1 < 4) {
            temp_v1 = FIELD(arg0, s32, 0x64) + var_s1;
            if (temp_v1 < FIELD(arg0, s32, 0x68)) {
                temp_s0 = (u8 *)(u8 *)arg0 + (temp_v1 * 4);
                F2_func_0054D140((s32)arg0, (u32)FIELD(temp_s0, s16, 0xAD8));
                strcpy((char *)(frame + 0x40), (const char *)((u8 *)(u8 *)arg0 + 0xB0));
                temp_v0 = F2_func_001B6150((char *)(frame + 0x40));
                if (temp_v0 != 0) {
                    temp_v0_2 = 0x280 - (temp_v0 * 8);
                    func_001B4320(((temp_v0_2 < 0) ? (s32)(temp_v0_2 + 1) >> 1 : temp_v0_2 >> 1) - 0x3C, (var_s1 * 0x18) + 0xAA);
                    func_001B43C0((u8 *) (frame + 0x40));
                }
                var_v0_2 = FIELD(temp_s0, s16, 0xADA);
                if (var_v0_2 < 0) {
                    var_v0_2 = 0;
                }
                sprintf((char *)(frame + 0x40), (const char *)F2_D_0056BFD8, var_v0_2 + 1);
                func_001B4320(0x186, (var_s1 * 0x18) + 0xAA);
                func_001B43C0((u8 *) (frame + 0x40));
                var_s1 += 1;
                goto loop_21;
            }
        }
        F2_func_0054BDB0(F2_D_00565EC4, (s32)F2_D_00565540, 4, -1);
        strcpy((char *)(frame + 0x40), (const char *)F2_D_0056849C);
        func_001B4320(0xA2, 0x108);
        func_001B43C0((u8 *) (frame + 0x40));
        strcpy((char *)(frame + 0x40), (const char *)F2_D_005684A0);
        func_001B4320(0x128, 0x108);
        func_001B43C0((u8 *) (frame + 0x40));
        strcpy((char *)(frame + 0x40), (const char *)F2_D_005684C8);
        func_001B4320(0xAA, 0x118);
        func_001B43C0((u8 *) (frame + 0x40));
        strcpy((char *)(frame + 0x40), (const char *)F2_D_005684A8);
        func_001B4320(0x154, 0x118);
        func_001B43C0((u8 *) (frame + 0x40));
        break;
    }
}


void F2_func_0054D550(u8 *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;

    u32 temp_a1;

    temp_a1 = FIELD(arg0, u32, 8);
    switch (temp_a1) {
    case 0:
        FIELD(arg0, u32, 8) = (u32)(temp_a1 + 1);
        FIELD(arg0, s32, 0xC) = 0;
        FIELD(arg0, s32, 0x14) = 1;
        FIELD(arg0, s32, 0x1C) = 5;
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1;
        if (temp_v1 <= 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            return;
        }
        break;
    case 2:
        temp_v0 = FIELD(arg0, s32, 0xC);
        if (temp_v0 == 0) {
            FIELD(arg0, s32, 0xC) = (s32)(temp_v0 + 1);
            FIELD(arg0, s32, 0x6C) = 0;
        }
        if (F2_func_0054AB90(arg0, 0) != 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
block_25:
            FIELD(arg0, s32, 0xC) = 0;
        }
        break;
    case 3:
        if (D_003063E0.pressed & 0xC) {
            FIELD(arg0, s32, 0x14) = (s32)(FIELD(arg0, s32, 0x14) ^ 1);
            func_001B6EF0(0);
        }
        if (D_003063E0.pressed & 0x20) {
            if (FIELD(arg0, s32, 0x14) != 0) {
                FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
                FIELD(arg0, s32, 0xC) = 0;
                FIELD(arg0, s32, 0x1C) = 5;
                func_001B6EF0(7);
                return;
            }
            FIELD(arg0, u32, 8) = 6;
            FIELD(arg0, s32, 0xC) = 0;
            FIELD(arg0, s32, 0x1C) = 0x1E;
            func_001AD680(0, 0, 0xA);
            func_001B6EF0(1);
            func_001BA7A0(7);
            return;
        }
        if (D_003063E0.pressed & 0x10) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            FIELD(arg0, s32, 0xC) = 0;
            FIELD(arg0, s32, 0x1C) = 5;
            func_001B6EF0(7);
        }
        break;
    case 4:
        temp_v1_2 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_2;
        if (temp_v1_2 <= 0) {
            FIELD(arg0, u32, 8) = (u32)(FIELD(arg0, u32, 8) + 1);
            goto block_25;
        }
        break;
    case 5:
        temp_v0_2 = FIELD(arg0, s32, 0xC);
        if (temp_v0_2 == 0) {
            FIELD(arg0, s32, 0xC) = (s32)(temp_v0_2 + 1);
            FIELD(arg0, s32, 0x6C) = 0;
        }
        if (F2_func_0054AB90(arg0, 1) != 0) {
            F2_func_005447C0(arg0);
        }
        break;
    case 6:
        temp_v1_3 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_3;
        if (temp_v1_3 <= 0) {
            FIELD(arg0, s32, 4) = 7;
            FIELD(arg0, u32, 8) = 0;
            goto block_25;
        }
        break;
    }
}


void F2_func_0054D770(u32 arg0) {
    u8 *temp_a0;

    u8 *temp_a3;

    if (arg0 < (u32)FIELD(F2_D_0024B074, u32, 0x224C)) {
        temp_a3 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x2248) + (arg0 * 0x160));
        temp_a0 = &F2_D_00311D38[FIELD(temp_a3, u8, 0xC)];
        *temp_a0 |= (1 << (FIELD(temp_a3, u8, 0xD) - 1)) & 0xFF;
    }
}


void F2_func_0054D7E0(u32 arg0) {
    s32 var_a2_2;
    s32 var_a6;
    s32 var_t4;
    s32 var_v1;

    u16 (*var_a2)[6];
    u16 temp_v1;
    u8 *temp_a0;
    u8 *temp_a2;
    u8 *var_a5;

    if (arg0 < (u32)FIELD(F2_D_0024B074, u32, 0x224C)) {
        var_t4 = 0;
        temp_a2 = (u8 *)(FIELD(F2_D_0024B074, s32, 0x2248) + (arg0 * 0x160));
        var_a5 = (u8 *)temp_a2 + 0xC;
        while (var_t4 < FIELD(temp_a2, s32, 4)) {
            var_a2 = F2_D_0035A080;
            var_a6 = 0;
loop_5:
            temp_v1 = var_a2[0][0];
            if (temp_v1 != 0x3E7) {
                if (temp_v1 != FIELD(var_a5, u8, 2)) {
                    var_a2 += 1;
                    var_a6 += 1;
                    goto loop_5;
                }
            }
            if (temp_v1 != 0x3E7) {
                var_v1 = var_a6 & 0x1F;
                if (var_a6 < 0) {
                    var_a2_2 = 1 << var_v1;
                    if (var_v1 != 0) {
                        var_v1 -= 0x20;
                        goto block_10;
                    }
                } else {
block_10:
                    var_a2_2 = 1 << var_v1;
                }
                temp_a0 = D_00301D60 + ((var_a6 >> 5) * 4);
                FIELD(temp_a0, s32, 0x10) = (s32)(FIELD(temp_a0, s32, 0x10) | var_a2_2);
            }
            var_a5 = (u8 *)((u8 *)var_a5 + 4);
            var_t4 += 1;
        }
    }
}


void F2_func_0054D8C0(s32 arg0) {
    F2_D_00311D55 |= (1 << arg0) & 0xFF;
}


void F2_func_0054D8F0(s32 arg0) {
    F2_D_00311D53 |= arg0 & 0xFF;
}


void F2_func_0054D910(s32 arg0) {
    s32 *temp_a0;
    s32 *temp_a1;
    s32 temp_a3;
    s32 var_a1;

    s32 var_v1;

    var_a1 = arg0 & 0x1F;
    if (arg0 < 0) {
        var_v1 = arg0 >> 5;
        if (var_a1 != 0) {
            var_a1 -= 0x20;
            goto block_3;
        }
    } else {
block_3:
        var_v1 = arg0 >> 5;
    }
    temp_a3 = 1 << var_a1;
    temp_a1 = &F2_D_003130BC[var_v1];
    temp_a0 = (s32 *)(F2_D_00312758 + (var_v1 * 4));
    *temp_a1 |= temp_a3;
    *temp_a0 |= temp_a3;
}


void F2_func_0054D970(u32 arg0) {
    switch (arg0) {
    case 0:
        F2_func_0054D8C0(2);
        break;
    case 1:
        F2_func_0054D8C0(3);
        break;
    case 2:
        F2_func_0054D8F0(4);
        break;
    case 3:
        F2_func_0054D8F0(1);
        break;
    case 4:
        F2_func_0054D8F0(8);
        break;
    case 5:
        F2_func_0054D910(6);
        break;
    case 6:
        F2_func_0054D910(7);
        break;
    case 7:
        F2_func_0054D910(8);
        break;
    case 8:
        F2_func_0054D910(9);
        break;
    case 9:
        F2_func_0054D910(0xA);
        break;
    case 0xA:
        F2_func_0054D910(0xB);
        break;
    }
}


void F2_func_0054DA50(u8 *arg0) {
    s32 temp_a0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_s3;
    s32 var_s3_2;

    s32 var_s4;

    temp_a0 = FIELD(arg0, s32, 8);
    switch (temp_a0) {
    default:
        var_s4 = 0;
        if (temp_a0 != 0) {
            return;
        }
        var_s3 = 0;
        do {
            var_s1 = var_s4 * 0x20;
loop_7:
            if (F2_func_00549A20(1, var_s1) != 0) {
                if (var_s1 < 0x16) {
                    F2_func_0054D770((u32)var_s1);
                } else {
                    F2_func_0054D7E0((u32)var_s1);
                }
            }
            var_s3 += 1;
            var_s1 = var_s3 + (var_s4 << 5);
            if (var_s3 < 0x20) {
                goto loop_7;
            }
            var_s4 += 1;
            var_s3 = 0;
        } while (var_s4 < 5);
        var_s2 = 0;
        var_s1_2 = 0;
        do {
            var_s3_2 = var_s2 * 0x20;
loop_15:
            if (F2_func_00549A20(4, var_s3_2) != 0) {
                F2_func_0054D970((u32)var_s3_2);
            }
            var_s1_2 += 1;
            var_s3_2 = var_s1_2 + (var_s2 << 5);
            if (var_s1_2 < 0x20) {
                goto loop_15;
            }
            var_s2 += 1;
            var_s1_2 = 0;
        } while (var_s2 < 5);
        if (FIELD(arg0, s32, 0x94) != 0) {
            FIELD(arg0, s32, 8) = (s32)(FIELD(arg0, s32, 8) + 1);
            func_001AECB0((s32)F2_func_00549DA0);
            func_001AECB0((s32)F2_func_005442B0);
            func_001AECB0((s32)F2_func_00544B50);
            func_001AEC40((s32)F2_func_001BC200);
            func_001BA7A0(8);
            FIELD(arg0, s32, 0x1C) = 0x10;
            return;
        }
        F2_func_005445A0();
        break;
    case 1:
        temp_v1 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1;
        if (temp_v1 == 0) {
            func_001B39B0(6);
            func_001C0940(1, 1);
            FIELD(arg0, s32, 8) = (s32)(FIELD(arg0, s32, 8) + 1);
        }
        break;
    case 2:
        if (F2_func_001C2E20() == 0) {
            func_001BA7A0(7);
            FIELD(arg0, s32, 0x1C) = 0x14;
            FIELD(arg0, s32, 8) = (s32)(FIELD(arg0, s32, 8) + 1);
        }
        break;
    case 3:
        temp_v1_2 = FIELD(arg0, s32, 0x1C) - 1;
        FIELD(arg0, s32, 0x1C) = temp_v1_2;
        if (temp_v1_2 <= 0) {
            func_001AECB0((s32)F2_func_001BC200);
            F2_func_005445A0();
        }
        break;
    }
}


void F2_func_0054DC70(s32 arg0, u32 arg1) {
    s32 temp_s0;

    if (arg1 < (u32)FIELD(F2_D_0024B074, u32, 0x225C)) {
        temp_s0 = FIELD(F2_D_0024B074, s32, 0x2258) + (arg1 * 0x88);
        func_001BFFB0((char *)(temp_s0 + 8), (char *)(arg0 + 0xB0));
        func_001BFFB0((char *)(temp_s0 + 0x48), (char *)(arg0 + 0x1B0));
    }
}


void F2_func_0054DCE0(u8 *arg0) {
    u8 frame[0x150];
    s16 *var_a0;
    s16 *var_a0_2;
    s16 *var_a0_3;
    s16 *var_a0_4;
    s16 temp_v1;
    s32 temp_a0_3;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_s1;
    s32 var_s2;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_5;
    s32 var_v1_6;
    s64 var_v0;
    s64 var_v0_2;
    u8 *var_a1;
    u8 *var_a1_2;
    u8 *var_a1_3;
    u8 *var_a1_4;

    u8 *temp_v1_2;

    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4300(0x10);
    switch (FIELD(arg0, s32, 0x80)) {
    case 1:
        F2_func_0054BDB0(F2_D_00565E2A, (s32)F2_D_00565540, 3, -1);
        break;
    case 2:
        F2_func_0054BDB0(F2_D_00565E2A, (s32)F2_D_00565540, 3, -1);
        switch (FIELD(arg0, s32, 8)) {
        case 3:
        case 0xA:
            var_v0 = FIELD(arg0, s32, 0x5C) - 4;
            if (var_v0 < 0) {
                var_v0 = 0;
            }
            F2_func_0054AE10((s32)arg0, 0x204, 0xB8, 7, (s32)(s16)var_v0, (s32)FIELD(arg0, s16, 0x54), 0x38);
            temp_s1 = (s32)FIELD(arg0, s32, 0x54);
            var_s2 = 0;
loop_15:
            if (var_s2 < 4) {
                temp_v1 = FIELD(((u8 *)(u8 *)arg0 + ((temp_s1 + var_s2) * 0x128)), s16, 0x2C0);
                if (temp_v1 != -1) {
                    strcpy((char *)(frame + 0x40), (const char *)((s8 *) F2_D_00568510[temp_v1]));
                    temp_v0 = F2_func_001B6150((char *)(frame + 0x40));
                    if (temp_v0 != 0) {
                        temp_v0_2 = 0x280 - (temp_v0 * 8);
                        func_001B4320(((temp_v0_2 < 0) ? (s32)(temp_v0_2 + 1) >> 1 : temp_v0_2 >> 1) - 0x14, (var_s2 * 0x18) + 0xAA);
                        func_001B43C0((u8 *) (frame + 0x40));
                    }
                    var_s2 += 1;
                    goto loop_15;
                }
            }
            var_a0 = (s16 *)(frame + 0x140);
            var_a1 = F2_D_00565E7E;
            var_v1_2 = 7;
            do {
                var_v1_2 -= 1;
                *var_a0 = FIELD(var_a1, s16, 0);
                var_a1 += 2;
                var_a0 = (s16 *)((u8 *)var_a0 + 2);
            } while (var_v1_2 > 0);
            FIELD(frame, s16, 0x148) += (s16)(((FIELD(arg0, s32, 0x4C) - (s32)FIELD(arg0, s32, 0x54)) * 0x18));
            func_00557AF0((frame + 0x140), (s32)F2_D_00565540, 1, 0, -0x10000, 0, -0x10000);
            var_a0_2 = (s16 *)(frame + 0x140);
            var_a1_2 = F2_D_00565F96;
            var_v1_3 = 7;
            do {
                var_v1_3 -= 1;
                *var_a0_2 = FIELD(var_a1_2, s16, 0);
                var_a1_2 += 2;
                var_a0_2 = (s16 *)((u8 *)var_a0_2 + 2);
            } while (var_v1_3 > 0);
            FIELD(frame, s16, 0x148) += (s16)(((FIELD(arg0, s32, 0x4C) - (s32)FIELD(arg0, s32, 0x54)) * 0x18));
            func_00557AF0((frame + 0x140), (s32)F2_D_00565540, 1, -0x10000, 0, -0x10000, 0);
            F2_func_0054BDB0(F2_D_00565E8C, (s32)F2_D_00565540, 2, -1);
            strcpy((char *)(frame + 0x40), (const char *)F2_D_005684AC);
            func_001B4320(0xA2, 0x108);
            func_001B43C0((u8 *) (frame + 0x40));
            strcpy((char *)(frame + 0x40), (const char *)F2_D_005684A0);
            func_001B4320(0x128, 0x108);
            func_001B43C0((u8 *) (frame + 0x40));
            break;
        case 8:
            var_v0_2 = FIELD(((FIELD(arg0, s32, 0x4C) * 0x128) + (u8 *)arg0), s16, 0x2C2) - 4;
            if (var_v0_2 < 0) {
                var_v0_2 = 0;
            }
            F2_func_0054AE10((s32)arg0, 0x204, 0xB8, 7, (s32)(s16)var_v0_2, (s32)FIELD(arg0, s16, 0x58), 0x38);
            temp_s2 = (s32)FIELD(arg0, s32, 0x58);
            var_s1 = 0;
loop_31:
            if (var_s1 < 4) {
                temp_a0_3 = temp_s2 + var_s1;
                temp_v1_2 = (u8 *)(u8 *)arg0 + (FIELD(arg0, s32, 0x4C) * 0x128);
                if (temp_a0_3 < FIELD(temp_v1_2, s16, 0x2C2)) {
                    F2_func_0054DC70((s32)arg0, (u32)FIELD(((u8 *)temp_v1_2 + (temp_a0_3 * 2)), s16, 0x2C4));
                    strcpy((char *)(frame + 0x40), (const char *)((u8 *)(u8 *)arg0 + 0x1B0));
                    temp_v0_3 = F2_func_001B6150((char *)(frame + 0x40));
                    if (temp_v0_3 != 0) {
                        temp_v0_4 = 0x280 - (temp_v0_3 * 8);
                        func_001B4320(((temp_v0_4 < 0) ? (s32)(temp_v0_4 + 1) >> 1 : temp_v0_4 >> 1) - 0x14, (var_s1 * 0x18) + 0xAA);
                        func_001B43C0((u8 *) (frame + 0x40));
                    }
                    var_s1 += 1;
                    goto loop_31;
                }
            }
            var_a0_3 = (s16 *)(frame + 0x140);
            var_a1_3 = F2_D_00565E7E;
            var_v1_5 = 7;
            do {
                var_v1_5 -= 1;
                *var_a0_3 = FIELD(var_a1_3, s16, 0);
                var_a1_3 += 2;
                var_a0_3 = (s16 *)((u8 *)var_a0_3 + 2);
            } while (var_v1_5 > 0);
            FIELD(frame, s16, 0x148) += (s16)(((FIELD(arg0, s32, 0x50) - (s32)FIELD(arg0, s32, 0x58)) * 0x18));
            func_00557AF0((frame + 0x140), (s32)F2_D_00565540, 1, 0, -0x10000, 0, -0x10000);
            var_a0_4 = (s16 *)(frame + 0x140);
            var_a1_4 = F2_D_00565F96;
            var_v1_6 = 7;
            do {
                var_v1_6 -= 1;
                *var_a0_4 = FIELD(var_a1_4, s16, 0);
                var_a1_4 += 2;
                var_a0_4 = (s16 *)((u8 *)var_a0_4 + 2);
            } while (var_v1_6 > 0);
            FIELD(frame, s16, 0x148) += (s16)(((FIELD(arg0, s32, 0x50) - (s32)FIELD(arg0, s32, 0x58)) * 0x18));
            func_00557AF0((frame + 0x140), (s32)F2_D_00565540, 1, -0x10000, 0, -0x10000, 0);
            F2_func_0054BDB0(F2_D_00565EA8, (s32)F2_D_00565540, 4, -1);
            strcpy((char *)(frame + 0x40), (const char *)F2_D_0056849C);
            func_001B4320(0xA2, 0x108);
            func_001B43C0((u8 *) (frame + 0x40));
            strcpy((char *)(frame + 0x40), (const char *)F2_D_005684B0);
            func_001B4320(0x128, 0x108);
            func_001B43C0((u8 *) (frame + 0x40));
            strcpy((char *)(frame + 0x40), (const char *)F2_D_005684A4);
            func_001B4320(0xE0, 0x118);
            func_001B43C0((u8 *) (frame + 0x40));
            strcpy((char *)(frame + 0x40), (const char *)F2_D_005684A8);
            func_001B4320(0x154, 0x118);
            func_001B43C0((u8 *) (frame + 0x40));
            break;
        }
        break;
    }
}


void F2_func_0054E2C0(u8 *arg0, s32 arg2) {
    s32 temp_a0;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 var_s0;
    s32 var_s1;
    s32 var_v1;
    s32 var_v1_2;
    u8 *temp_a1;

    u8 *temp_s3;

    var_s1 = 0;
    FIELD(arg0, s32, 0x60) = 0;
    var_s0 = 0;
    var_v1 = 0 & 0xFFFF;
    do {
        temp_s3 = F2_D_00565450 + (var_v1 * 8);
        var_v1_2 = var_s1 + 1;
        if (F2_func_00549A20(3, (s32)FIELD(temp_s3, u16, 2)) != 0) {
            temp_a2 = var_s0 & 0xFFFF;
            temp_a1 = (u8 *)(u8 *)arg0 + (temp_a2 * 4);
            FIELD(temp_a1, s16, 0xAD8) = (s16)FIELD(temp_s3, s16, 6);
            FIELD(temp_a1, s16, 0xADA) = 0;
            if ((var_s1 & 0xFFFF) == FIELD(arg0, s32, 0x18)) {
                FIELD(arg0, s32, 0x60) = temp_a2;
            }
            var_s0 = (var_s0 + 1) & 0xFFFF;
            var_v1_2 = var_s1 + 1;
        }
        var_s1 = var_v1_2 & 0xFFFF;
        var_v1 = var_s1 & 0xFFFF;
    } while (var_s1 < 0xE);
    temp_a0 = var_s0 & 0xFFFF;
    FIELD(arg0, s32, 0x68) = temp_a0;
    if (temp_a0 < 4) {
        FIELD(arg0, s32, 0x64) = 0;
        return;
    }
    temp_a1_2 = FIELD(arg0, s32, 0x60);
    if ((temp_a0 - temp_a1_2) >= 4) {
        FIELD(arg0, s32, 0x64) = temp_a1_2;
        return;
    }
    FIELD(arg0, s32, 0x64) = (s32)(temp_a0 - 4);
}


void func_00557AF0(u8 *arg0, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 a6) {
    u8 frame[0xC0];
    s16 temp_v0;
    s32 var_s6;

    u8 *var_s5;

    var_s6 = 0;
    var_s5 = arg0;
    while (var_s6 < arg3) {
        temp_v0 = FIELD(var_s5, s16, 6);
        FIELD(frame, s16, 0xA0) = temp_v0;
        FIELD(frame, s16, 0xA2) = FIELD(var_s5, s16, 8);
        FIELD(frame, s16, 0xA4) = temp_v0 + FIELD(var_s5, s16, 0xA);
        FIELD(frame, s16, 0xA6) = FIELD(frame, s16, 0xA2) + FIELD(var_s5, s16, 0xC);
        FIELD(frame, s32, 0xA8) = arg4;
        FIELD(frame, s32, 0xAC) = arg5;
        FIELD(frame, s32, 0xB0) = arg6;
        FIELD(frame, s32, 0xB4) = a6;
        func_001AB0A0((frame + 0xA0));
        var_s6 += 1;
        var_s5 = (u8 *)((u8 *)var_s5 + 0xE);
    }
}


void F2_func_0054E4B0(u8 *arg0, s64 arg1) {
    f32 temp_f2;
    s32 temp_a4;
    s32 temp_a5;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_s2;
    s64 temp_a2;
    s64 temp_s1;
    s64 temp_s3;

    u32 temp_v0;

    if (*D_002821A4 == 0) {
        temp_v1 = 0x1000 - *D_00281DBC;
        temp_a5 = ((temp_v1 < 0) ? (s32)(temp_v1 + 1) >> 1 : temp_v1 >> 1) * 0x10;
        temp_v1_2 = 0x1000 - *D_00281DC0;
        temp_a4 = ((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 1) >> 1 : temp_v1_2 >> 1) * 0x10;
        var_s2 = FIELD(arg0, s16, 2) * 0x10;
        temp_f2 = (f32) *D_00281DBC / 640.0f;
        var_s0 = FIELD(arg0, s16, 6) * 0x10;
        if (D_00281DB4 == 0) {
            var_s2 = var_s2 >> 1;
            var_s0 = var_s0 >> 1;
        }
        temp_s3 = (s32)(16.0f * ((f32)FIELD(arg0, s16, 0) * temp_f2)) + temp_a5;
        temp_s1 = (s32)(16.0f * ((f32)FIELD(arg0, s16, 4) * temp_f2)) + temp_a5;
        func_00189618((u128 *)F2_D_005688C0, (u128 *)PS2_SPR(0x70000000), 3);
        temp_v0 = func_001982C0(FIELD(arg0, u32, 8), 1);
        temp_a2 = ((u64)((s64)arg1 << 0x20) >> 0x20) << 0x20;
        (*(s64 *)PS2_SPR(0x70000028)) = (((temp_v0 >> 0x18) & 0xFF) << 0x18) | (((temp_v0 & 0xFF) << 0x10) | (((temp_v0 >> 0x10) & 0xFF) | (((temp_v0 >> 8) & 0xFF) << 8))) | ((s64)1 << 0x20);
        (*(s64 *)PS2_SPR(0x70000030)) = temp_a2 | (((s64)((s64)temp_s3 << 0x20) >> 0x20) | (((s64)((s64)(var_s2 + temp_a4) << 0x20) >> 0x20) << 0x10));
        (*(s64 *)PS2_SPR(0x70000038)) = temp_a2 | (((s64)((s64)temp_s1 << 0x20) >> 0x20) | (((s64)((s64)(var_s0 + temp_a4) << 0x20) >> 0x20) << 0x10));
        func_001937B0((u32 *)PS2_SPR(0x70000000));
    }
}


void F2_func_0054E6B0(u8 *arg0, f32 fparg0) {
    f32 temp_f2;
    s32 temp_s1;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s32 var_v1_2;
    s64 temp_s2;
    s64 temp_s3;

    u32 temp_v0;

    if (*D_002821A4 == 0) {
        temp_v1 = 0x1000 - *D_00281DBC;
        var_v0 = temp_v1 >> 1;
        if (temp_v1 < 0) {
            var_v0 = (s32)(temp_v1 + 1) >> 1;
        }
        temp_v1_2 = 0x1000 - *D_00281DC0;
        var_v0_2 = temp_v1_2 >> 1;
        if (temp_v1_2 < 0) {
            var_v0_2 = (s32)(temp_v1_2 + 1) >> 1;
        }
        var_s2 = FIELD(arg0, s16, 2) * 0x10;
        temp_f2 = (f32) *D_00281DBC / 640.0f;
        temp_s1 = (s32)(16.0f * ((f32)FIELD(arg0, s16, 4) * temp_f2));
        var_s0 = FIELD(arg0, s16, 6) * 0x10;
        if (D_00281DB4 == 0) {
            var_s2 = var_s2 >> 1;
            var_s0 = var_s0 >> 1;
        }
        temp_s3 = (s32)(16.0f * ((f32)FIELD(arg0, s16, 0) * temp_f2)) + (var_v0 * 0x10);
        temp_s2 = var_s2 + (var_v0_2 * 0x10);
        func_00189618((u128 *)F2_D_00568900, (u128 *)PS2_SPR(0x70000000), 3);
        temp_v0 = func_001982C0(FIELD(arg0, u32, 8), 0);
        (*(s64 *)PS2_SPR(0x70000028)) = (((temp_v0 >> 0x18) & 0xFF) << 0x18) | (((temp_v0 & 0xFF) << 0x10) | (((temp_v0 >> 0x10) & 0xFF) | (((temp_v0 >> 8) & 0xFF) << 8))) | ((s64)1 << 0x20);
        (*(s64 *)PS2_SPR(0x70000030)) = ((s64)((s64)((s32)(16.0f * fparg0) + 8) << 0x20) >> 0x20) | (((s64)((s64)((FIELD(arg0, s16, 0xE) * 0x10) + 8) << 0x20) >> 0x20) << 0x10);
        if (!(D_00281DF4 >= 2.1474836e9f)) {
            var_v1 = (s32)D_00281DF4;
        } else {
            var_v1 = (s32)(D_00281DF4 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000038)) = (((u64)((s64)(s64)var_v1 << 0x20) >> 0x20) << 0x20) | (((s64)((s64)temp_s3 << 0x20) >> 0x20) | (((s64)((s64)temp_s2 << 0x20) >> 0x20) << 0x10));
        (*(s64 *)PS2_SPR(0x70000040)) = ((s64)((s64)((s32)(16.0f * ((f32)0x1FF + fparg0)) + 8) << 0x20) >> 0x20) | (((s64)((s64)((FIELD(arg0, s16, 0x12) * 0x10) + 8) << 0x20) >> 0x20) << 0x10);
        if (!(D_00281DF4 >= 2.1474836e9f)) {
            var_v1_2 = (s32)D_00281DF4;
        } else {
            var_v1_2 = (s32)(D_00281DF4 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000048)) = (((u64)((s64)(s64)var_v1_2 << 0x20) >> 0x20) << 0x20) | (((s64)((temp_s3 + temp_s1) << 0x20) >> 0x20) | (((s64)((temp_s2 + var_s0) << 0x20) >> 0x20) << 0x10));
        func_001937B0((u32 *)PS2_SPR(0x70000000));
    }
}


void F2_func_0054E9F0(s32 *arg0) {
    u8 frame[0x120];

    sprintf((char *)(frame + 0x20), (const char *)F2_D_0056C030, F2_D_0056C040, D_00306590.unk1A);
    if (func_001CFBB0((const char *)(frame + 0x20), arg0, 0x10001, 0) <= 0) {
        *arg0 = 0;
    }
}


void F2_func_0054EA60(u16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 frame[0x1C0];
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_v1;
    u8 *temp_s0;
    u8 *temp_s2;
    u8 *temp_s2_2;

    u8 *temp_v1;

    var_s3 = arg1;
    var_s2 = arg2;
    var_s1 = arg3;
    if (arg0 == 1) {
        if (var_s3 != 1) {
            F2_func_001C28B0(var_s1);
            FIELD(F2_D_0024B074, u8 *, 0x22D4) = (u8 *)1;
            goto block_33;
        }
    } else {
        FIELD(F2_D_0024B074, u8 *, 0x22D4) = NULL;
        FIELD(frame, s32, 0x80) = 0;
        FIELD(frame, s32, 0x84) = 0;
        FIELD(frame, s32, 0x88) = 0;
        FIELD(frame, s32, 0x8C) = 0;
        FIELD(frame, s32, 0x90) = D_00306590.unk4C;
        memset((u8 *) FIELD(frame, s32, 0x90), 0, 0x3000);
        D_00306590.unk1A = arg0;
        var_s0 = 0;
        if (arg0 == 6) {
            if (var_s3 == 1) {
                if (var_s2 == 0) {
                    FIELD(F2_D_0024B074, s32, 0x22E0) = 0x28;
                }
            }
            if (var_s3 == 9) {
                if (var_s2 != 2) {
                    goto block_11;
                }
                goto block_13;
            }
block_11:
            if (var_s3 == 0xA) {
                if (var_s2 == 1) {
block_13:
                    var_s0 = 1;
                }
            }
        }
        if (arg0 == 2) {
            if (var_s3 == 0) {
                D_00306590.unk1A = 0x28;
            }
            if (var_s3 == 1) {
                var_s3 = 1;
                var_s2 = 3;
                D_00306590.unk1A = 6;
                var_s1 = 0;
            }
        }
        temp_s2 = (u8 *)(D_00306590.unk4C + 0x10000);
        sprintf((char *)(frame + 0xC0), (const char *)F2_D_0056C050, var_s3, var_s2, var_s1 + 0x61);
        if (func_001CFBB0((const char *)(frame + 0xC0), temp_s2, 0x10001, 0) != 0) {
            var_s3_2 = 0;
            if (F2_func_0054EE50(temp_s2, (frame + 0xA0)) == 0) {
                F2_func_0054ED50((frame + 0xA0), (frame + 0x80));
                var_s3_2 = 0;
            }
loop_30:
            if (var_s3_2 >= var_s0) {
                temp_s0 = FIELD(F2_D_0024B074, u8 *, 0x22D8);
                memset(temp_s0, 0, 0x8000);
                memcpy(temp_s0, (u8 *) FIELD(frame, s32, 0x90), FIELD(frame, s32, 0x84) * 0x18);
                if (FIELD(frame, s32, 0x84) != 0) {
                    FIELD(F2_D_0024B074, u8 *, 0x22D4) = temp_s0;
                    F2_func_0054E9F0(FIELD(F2_D_0024B074, s32 *, 0x22DC));
block_33:;
                }
                func_001B39B0(6);
                func_001B3920();
            } else {
                temp_v1 = F2_D_00568950 + (var_s3_2 * 0xC);
                temp_s2_2 = (u8 *)(D_00306590.unk4C + 0x10000);
                var_v1 = FIELD(temp_v1, s32, 8);
                if (var_v1 == -1) {
                    var_v1 = var_s1;
                }
                sprintf((char *)(frame + 0xC0), (const char *)F2_D_0056C050, FIELD(temp_v1, s32, 0), FIELD(temp_v1, s32, 4), var_v1 + 0x61);
                if (func_001CFBB0((const char *)(frame + 0xC0), temp_s2_2, 0x10001, 0) != 0) {
                    if (F2_func_0054EE50(temp_s2_2, (frame + 0xA0)) == 0) {
                        F2_func_0054ED50((frame + 0xA0), (frame + 0x80));
                    }
                    var_s3_2 += 1;
                    goto loop_30;
                }
            }
        }
    }
}


s32 F2_func_0054ED50(u8 *arg0, u8 *arg1) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s2;
    s32 var_s1;
    s8 *var_s0;

    u16 temp_v1;

    temp_s2 = FIELD(arg1, s32, 0);
    FIELD(arg1, s32, 0) = (s32)(temp_s2 + FIELD(arg0, s32, 0));
    temp_a0 = FIELD(arg1, s32, 4);
    var_s0 = (s8 *)(FIELD(arg1, s32, 0x10) + (temp_a0 * 0x18));
    if (temp_a0 != 0) {
        var_s1 = 0;
        if (FIELD(var_s0, u16, -0x16) == 0xFFFF) {
            var_s0 -= 0x18;
            FIELD(arg1, s32, 4) = (s32)(temp_a0 - 1);
            goto block_3;
        }
    } else {
block_3:
        var_s1 = 0;
    }
loop_8:
    temp_a0_2 = FIELD(arg0, s32, 4);
    if (var_s1 < temp_a0_2) {
        func_0018D630(var_s0, (s8 *)(FIELD(arg0, s32, 0x10) + (var_s1 * 0x18)), 0x18);
        temp_v1 = FIELD(var_s0, u16, 2);
        if (temp_v1 != 0xFFFF) {
            FIELD(var_s0, u16, 2) = (u16)(temp_v1 + (temp_s2 & 0xFFFF));
        }
        var_s1 += 1;
        var_s0 += 0x18;
        goto loop_8;
    }
    FIELD(arg1, s32, 4) = (s32)(FIELD(arg1, s32, 4) + temp_a0_2);
    return 0;
}


s32 F2_func_0054EE50(u8 *arg0, u8 *arg1) {
    s32 *var_a0;
    s32 temp_v1;
    s32 var_a5;

    s32 var_a6;

    var_a6 = 0;
    FIELD(arg1, s32, 0) = (s32)FIELD(arg0, s32, 0x20);
    temp_v1 = FIELD(arg0, s32, 0x24);
    var_a0 = (s32 *)((u8 *)(u8 *)arg0 + 0x28 + ((temp_v1 * 0x10) & ~3));
loop_3:
    var_a5 = 0;
    if (var_a6 < (temp_v1 - 1)) {
        do {
            var_a5 += 1;
            var_a0 = (s32 *)((u8 *)var_a0 + 4 + ((*var_a0 * 0x38) & ~3));
        } while (var_a5 < 2);
        var_a6 += 1;
        goto loop_3;
    }
    FIELD(arg1, s32, 4) = (s32) *var_a0;
    FIELD(arg1, u8 *, 0x10) = (u8 *) ((u8 *)var_a0 + 4);
    return 0;
}


void F2_func_0054EED0(void) {
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 *temp_s0;
    s32 *temp_s0_2;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_v1;
    s32 var_a0_2;
    s32 var_s2;
    u16 var_a0;
    u16 var_a1;

    u8 *var_s4;

    var_s4 = FIELD(F2_D_0024B074, u8 *, 0x22D4);
    if (var_s4 == (u8 *)1) {
        F2_func_001C2920();
        FIELD(F2_D_0024B074, u8 *, 0x22D4) = (u8 *)2;
        return;
    }
    if (var_s4 == (u8 *)2) {
        func_001B2D00();
        F2_func_001C2930();
        return;
    }
    if (var_s4 != NULL) {
        var_a1 = FIELD(F2_D_0024B074, u16, 0x22E0);
        var_a0 = FIELD(var_s4, u16, 2);
        if (D_00306590.unkC != 0) {
            var_a0 = (var_a0 >> 1) & 0xFFFF;
            var_a1 = (var_a1 >> 1) & 0xFFFF;
        }
        if ((var_a0 & 0xFFFF) == (var_a1 & 0xFFFF)) {
            temp_s1 = FIELD(F2_D_0024B074, s32, 0x22DC);
            temp_s0 = (s32 *)(temp_s1 + 4);
            memset((void *)(F2_D_0024B074 + 0x22C0), 0, 0x14);
            if (*temp_s0 != 0) {
                if (D_00306590.unkC != 0) {
                    temp_v1 = FIELD(var_s4, s32, 8);
                    var_a0_2 = temp_v1 >> 1;
                    if (temp_v1 < 0) {
                        var_a0_2 = (s32)(temp_v1 + 1) >> 1;
                    }
                } else {
                    var_a0_2 = FIELD(var_s4, s32, 8);
                }
                FIELD((u8 *) F2_D_0024B074, s16, 0x22C8) = (s16)var_a0_2;
                var_s2 = 0;
                FIELD(F2_D_0024B074, s32, 0x22C4) = (s32)FIELD(var_s4, s16, 6);
                FIELD(F2_D_0024B074, s32, 0x22D0) = (s32)(temp_s1 + FIELD(((u8 *)temp_s0 + (FIELD(F2_D_0024B074, s32, 0x22C4) * 8)), s32, 0));
                temp_s3 = FIELD(((FIELD(F2_D_0024B074, s32, 0x22C4) * 8) + (u8 *)temp_s0), s32, 4);
                temp_s0_2 = (s32 *)((F2_D_002496A0 + (temp_s3 * 4)) - 4);
                while (var_s2 < temp_s3) {
                    func_001B3720(0, 0, *temp_s0_2 + (var_s2 * 0x16), (s32)FIELD(F2_D_0024B074, s16, 0x22C8), 0x18, (u8 *)(temp_s1 + FIELD((FIELD(F2_D_0024B074, s32, 0x22D0) + (var_s2 * 4)), s32, 0)));
                    var_s2 += 1;
                }
            }
            var_s4 = (u8 *)((u8 *)var_s4 + 0x18);
            if (FIELD(var_s4, u16, 2) == 0xFFFF) {
                temp_v1_2 = FIELD(F2_D_0024B074, s16, 0x22C8);
                var_s4 = NULL;
                if (temp_v1_2 != 0) {
                    FIELD(F2_D_0024B074, s16, 0x22C8) = (s16)(temp_v1_2 * 2);
                }
            }
        }
        FIELD(F2_D_0024B074, u8 *, 0x22D4) = var_s4;
    }
    if (var_s4 == NULL) {
        temp_v1_3 = FIELD(F2_D_0024B074, s16, 0x22C8);
        if (temp_v1_3 != 0) {
            FIELD(F2_D_0024B074, s16, 0x22C8) = (s16)(temp_v1_3 - 1);
        }
        if (FIELD(F2_D_0024B074, s16, 0x22C8) == 0) {
            func_001B3960();
            func_001AECB0((s32)F2_D_001B3FA0);
        }
    } else {
        func_001B2D00();
    }
}


void F2_func_0054F130(void) {
    s16 temp_v1;
    s16 temp_v1_2;
    s32 var_v0;

    u8 *temp_a0;

    if (D_00306590.unkC != 0) {
        var_v0 = FIELD(F2_D_0024B074, s32, 0x22E0) + 2;
    } else {
        var_v0 = FIELD(F2_D_0024B074, s32, 0x22E0) + 1;
    }
    FIELD((u8 *) F2_D_0024B074, s32, 0x22E0) = var_v0;
    F2_func_0054EED0();
    temp_a0 = (u8 *)(F2_D_0024B074 + 0x22C0);
    temp_v1 = FIELD(F2_D_0024B074, s16, 0x22C8);
    if (temp_v1 != 0) {
        temp_v1_2 = temp_v1 - 1;
        FIELD(temp_a0, s16, 8) = temp_v1_2;
        if (temp_v1_2 <= 0) {
            FIELD(temp_a0, s16, 8) = 0;
            FIELD(temp_a0, s32, 0x10) = 0;
        }
    }
}


void F2_func_0054F1C0(u8 *arg0) {
    FIELD(arg0, s8, 1) = 3;
    FIELD(arg0, s8, 2) = 0;
    FIELD(arg0, s8, 3) = 0;
    FIELD(arg0, s16, 8) = 0;
    FIELD(arg0, s16, 0xA) = 0;
    FIELD(arg0, s32, 0x60) = 0;
}


void F2_func_0054F3D0(void) {
    s32 sp1C;

    sp1C = func_001D04D0(0xB);
    if (sp1C != 0) {
        func_001AE290();
        func_001AE9C0(0xD, 0);
        func_001AE9C0(0x5F, 5);
        func_001AE9C0(0x60, 0);
        func_001AE9C0(0x63, 0);
        func_001AE9C0(0x6C, 0);
        func_0019CD60(1, &sp1C);
        func_001AE9C0(4, (u32)sp1C);
        func_001AE430(4, 5);
        func_001AAB10(F2_D_00568AB0);
        func_001AAB10(F2_D_00568AC4);
    }
}


void F2_func_0054F480(u8 *arg0) {
    u8 frame[0xA0];
    s32 *var_a0;
    s32 temp_v0;
    s32 var_s4;
    s32 var_v1;
    s8 **temp_s0;
    u8 *var_a1;

    u8 *var_s3;

    temp_v0 = func_001D04D0(0xC);
    FIELD(frame, s32, 0x9C) = temp_v0;
    if (temp_v0 != 0) {
        func_001AE290();
        func_001AE9C0(0xD, 0);
        func_001AE9C0(0x5F, 5);
        func_001AE9C0(0x60, 0);
        func_001AE9C0(0x63, 0);
        func_001AE9C0(0x6C, 0);
        func_0019CD60(1, (s32 *)(frame + 0x9C));
        func_001AE9C0(4, (u32)FIELD(frame, s32, 0x9C));
        func_001AE430(4, 5);
        var_s4 = 0;
        var_s3 = F2_D_00568AE0;
        var_a0 = (s32 *)(frame + 0x80);
        do {
            var_v1 = 5;
            var_a1 = var_s3;
loop_3:
            var_v1 -= 1;
            *var_a0 = FIELD(var_a1, s32, 0);
            var_a1 += 4;
            var_a0 = (s32 *)((u8 *)var_a0 + 4);
            if (var_v1 > 0) {
                goto loop_3;
            }
            var_s3 += 0x14;
            FIELD(frame, s16, 0x90) += FIELD(frame, s16, 0x8C);
            FIELD(frame, s16, 0x92) += FIELD(frame, s16, 0x8E);
            func_001AAB10((frame + 0x80));
            var_s4 += 1;
            var_a0 = (s32 *)(frame + 0x80);
        } while (var_s4 < 0xF);
    }
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4320(0x64, 0x14A);
    temp_s0 = (s8 **)F2_func_001C1D40();
    if (FIELD(arg0, u8, 0xC) == 0) {
        func_001B43C0(FIELD(temp_s0, u8 *, 0x1C));
        func_001B43C0(FIELD(temp_s0, u8 *, 0x20));
        func_001B43C0(FIELD(temp_s0, u8 *, 0x24));
        return;
    }
    func_001B43C0(FIELD(temp_s0, u8 *, 0x28));
    func_001B43C0(FIELD(temp_s0, u8 *, 0x2C));
    func_001B43C0(FIELD(temp_s0, u8 *, 0x30));
}


void F2_func_0054FE60(u8 *arg0) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s8 temp_a2;

    s8 var_v0;

    temp_a2 = FIELD(arg0, s8, 2);
    switch (temp_a2) {
    case 0:
        FIELD(arg0, s8, 2) = (s8)(temp_a2 + 1);
        if (func_001B6980(0xE) != 0) {
            FIELD(arg0, s16, 8) = 1;
        } else {
            FIELD(arg0, s16, 8) = 0x96;
            F2_func_0034E310();
            func_001ADA60(0, 0, (s32)F2_D_0056C110, 0);
        }
        func_001BA7A0(8);
        break;
    case 1:
        FIELD(arg0, s16, 8) = (s16)(FIELD(arg0, s16, 8) - 1);
        if (func_001B6980(0xE) != 0) {
            if (FIELD(arg0, s16, 8) <= 0) {
                FIELD(arg0, s16, 8) = 0x3C0;
                var_v0 = FIELD(arg0, s8, 2) + 1;
                goto block_12;
            }
        } else if ((func_0034A290() == 2) || (FIELD(arg0, s16, 8) <= 0)) {
            func_001ADC30(0);
            FIELD(arg0, s16, 8) = 0x1842;
            var_v0 = FIELD(arg0, s8, 2) + 1;
block_12:
            FIELD(arg0, s8, 2) = var_v0;
        }
        func_001BA7A0(8);
        break;
    case 2:
        if (FIELD(arg0, s32, 0x5C) != 0) {
            temp_v1 = FIELD(arg0, s16, 8);
            if (temp_v1 >= 0x15) {
                FIELD(arg0, s16, 8) = 0x14;
                func_001AD680(0, 0, 0x14);
                func_001BA7A0(7);
            } else if (temp_v1 < 2) {
                FIELD(arg0, s16, 8) = 1;
            }
            FIELD(arg0, s8, 2) = 4;
            return;
        }
        if ((FIELD(arg0, s16, 8) < 2) || (func_00540CB0(arg0) == 0)) {
            FIELD(arg0, s16, 8) = (s16)(FIELD(arg0, s16, 8) - 1);
            if (FIELD(arg0, s16, 8) == 0) {
                func_005411F0(arg0);
                FIELD(arg0, s8, 2) = (s8)(FIELD(arg0, s8, 2) + 1);
                return;
            }
        }
        break;
    case 3:
        if (func_0034A2F0() == 0) {
            func_001AD470();
            func_001BA870();
            func_00540C60(arg0);
        }
        break;
    case 4:
        temp_v1_2 = FIELD(arg0, s16, 8) - 1;
        FIELD(arg0, s16, 8) = temp_v1_2;
        if (temp_v1_2 <= 0) {
            func_001AD470();
            func_005411F0(arg0);
            FIELD(arg0, s16, 8) = 2;
            FIELD(arg0, s8, 2) = (s8)(FIELD(arg0, s8, 2) + 1);
        }
        break;
    case 5:
        temp_v1_3 = FIELD(arg0, s16, 8) - 1;
        FIELD(arg0, s16, 8) = temp_v1_3;
        if (temp_v1_3 <= 0) {
            func_001BA870();
            func_00540C60(arg0);
        }
        break;
    }
}


s32 F2_func_00550AD0(u8 *arg0) {
    s32 temp_v0;
    s32 var_a2;
    s32 var_a2_2;
    s8 temp_v1;

    u8 *temp_a1;

    if ((u32)F2_D_00311D34 < 0xC3501) {
        return 0;
    }
    temp_v1 = FIELD(arg0, s8, 0x225);
    switch (temp_v1) {
    case 0:
        FIELD(arg0, s8, 0x225) = (s8)(temp_v1 + 1);
        memset(F2_D_0056CA80, 0, 5);
    case 1:
        var_a2 = 0;
        if (FIELD(arg0, u16, 0x52) != 0) {
            do {
                temp_a1 = F2_D_0056CA80 + (var_a2 * 2);
                var_a2 += 1;
                FIELD(temp_a1, u16, 0) = (u16)FIELD(temp_a1, u16, 2);
            } while (var_a2 < 4);
            var_a2_2 = 0;
            F2_D_0056CA88 = FIELD(arg0, u16, 0x52);
loop_14:
            temp_v0 = var_a2_2 * 2;
            if (var_a2_2 >= 5) {
                FIELD(arg0, s8, 0x225) += 1;
                func_001B6EF0(0x1A);
                F2_func_001B0300();
                FIELD(arg0, s8, 0x225) = 0;
                return 1;
            }
            if (FIELD((F2_D_0056CA80 + temp_v0), u16, 0) != FIELD((F2_D_00568C10 + temp_v0), u16, 0)) {
                return 0;
            }
            var_a2_2 += 1;
            goto loop_14;
        }
    case 2:
        return 0;
    }
}


void F2_func_00550C90(u8 *arg0) {
    switch (FIELD(arg0, s8, 2)) {
    case 0:
        func_001AEC00();
        F2_func_0055BAE0();
        FIELD(arg0, s8, 2) = (s8)(FIELD(arg0, s8, 2) + 1);
        break;
    case 1:
        F2_func_0055BC70(arg0);
        break;
    }
}


void F2_func_00550D00(void) {
    s32 temp_s0;

    s8 temp_v1;

    temp_s0 = D_0023BE34;
    temp_v1 = FIELD(temp_s0, s8, 1);
    if ((temp_v1 != 0) && (temp_v1 < 3)) {
        func_00541CB0((u8 *) temp_s0);
        F2_func_0054F480((u8 *) temp_s0);
    }
}


void func_005423B0(void *w) {
    FIELD(w, s32, 0x70) = 1;
}


void F2_func_00551070(u8 *arg0) {
    s32 *var_a1_2;
    s32 *var_a1_3;
    s32 *var_a1_4;
    s32 temp_a0_3;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a1_5;
    s32 var_a2_4;
    s32 var_s0;
    s8 temp_a0;
    s8 var_v1_2;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a2_3;
    u8 *temp_a0_2;
    u8 *temp_v1;
    u8 *var_v1;

    u8 *var_v1_3;

    temp_a0 = FIELD(arg0, s8, 2);
    switch (temp_a0) {
    default:
        var_a1 = 0;
        if (temp_a0 == 0) {
            do {
                temp_a0_2 = (u8 *)(u8 *)arg0 + var_a1;
                temp_v1 = (u8 *)(u8 *)arg0 + (var_a1 * 4);
                var_a1 += 1;
                FIELD(temp_v1, s32, 0x84) = 0;
                FIELD(temp_a0_2, s8, 0x74) = 0;
            } while (var_a1 < 0x10);
            var_a2 = D_005580BC;
            var_a1_2 = (s32 *)((u8 *)(u8 *)arg0 + 0x100);
            var_a0 = 5;
            FIELD(arg0, s32, 0x90) = (s32)FIELD(((D_00558073 * 4) + (u8 *)arg0), s32, 0x10);
            do {
                var_a0 -= 1;
                *var_a1_2 = FIELD(var_a2, s32, 0);
                var_a2 += 4;
                var_a1_2 = (s32 *)((u8 *)var_a1_2 + 4);
            } while (var_a0 > 0);
            FIELD(arg0, s32, 0x108) = -1;
            FIELD(arg0, s8, 0x77) = 1;
            var_a2_2 = F2_D_00568A88;
            var_a1_3 = (s32 *)((u8 *)(u8 *)arg0 + 0x114);
            var_a0_2 = 5;
            FIELD(arg0, s32, 0x94) = (s32)FIELD(((F2_D_0056896E * 4) + (u8 *)arg0), s32, 0x10);
            do {
                var_a0_2 -= 1;
                *var_a1_3 = FIELD(var_a2_2, s32, 0);
                var_a2_2 += 4;
                var_a1_3 = (s32 *)((u8 *)var_a1_3 + 4);
            } while (var_a0_2 > 0);
            FIELD(arg0, s32, 0x11C) = 0xFF555555;
            FIELD(arg0, s8, 0x78) = 1;
            var_a2_3 = F2_D_00568A9C;
            var_a1_4 = (s32 *)((u8 *)(u8 *)arg0 + 0x128);
            var_a0_3 = 5;
            FIELD(arg0, s32, 0x98) = (s32)FIELD(((F2_D_0056896F * 4) + (u8 *)arg0), s32, 0x10);
            do {
                var_a0_3 -= 1;
                *var_a1_4 = FIELD(var_a2_3, s32, 0);
                var_a2_3 += 4;
                var_a1_4 = (s32 *)((u8 *)var_a1_4 + 4);
            } while (var_a0_3 > 0);
            FIELD(arg0, s32, 0x130) = 0xFF555555;
            FIELD(arg0, s8, 0x79) = 1;
            FIELD(arg0, s16, 0x204) = (s16)FIELD(arg0, u8, 0xC);
            FIELD(arg0, s16, 0x206) = 0;
            FIELD(arg0, s8, 2) = 1;
        }
        break;
    case 1:
        FIELD(arg0, s16, 0x206) += 1;
        if (FIELD(arg0, s16, 0x206) & 1) {
            var_a1_5 = -1;
            var_v1 = (FIELD(arg0, s16, 0x204) * 0x14) + (u8 *)arg0;
        } else {
            var_a1_5 = 0xFF555555;
            var_v1 = (FIELD(arg0, s16, 0x204) * 0x14) + (u8 *)arg0;
        }
        FIELD(var_v1, s32, 0x11C) = var_a1_5;
        if (FIELD(arg0, s16, 0x206) == 5) {
            FIELD(((FIELD(arg0, s16, 0x204) * 0x14) + (u8 *)arg0), s32, 0x11C) = -1;
            var_v1_2 = FIELD(arg0, s8, 2) + 1;
            goto block_21;
        }
        break;
    case 2:
                var_a2_4 = 4;
                if (FIELD(arg0, s16, 0x204) != FIELD(arg0, u8, 0xC)) {
                    do {
                        temp_v1_2 = var_a2_4 * 0x14;
                        var_a2_4 += 1;
                        FIELD(((u8 *)(u8 *)arg0 + temp_v1_2), s32, 0xCC) = 0xFF555555;
                    } while (var_a2_4 < 6);
                    FIELD(arg0, s16, 0x204) = (s16)FIELD(arg0, u8, 0xC);
                    FIELD(arg0, s16, 0x206) = 0;
                    var_v1_2 = FIELD(arg0, s8, 2) - 1;
        block_21:
                    FIELD(arg0, s8, 2) = var_v1_2;
                }
        break;
    }
    var_s0 = 0;
    var_v1_3 = arg0;
    do {
        if (FIELD(var_v1_3, u8, 0x74) != 0) {
            temp_a0_3 = FIELD(((u8 *)(u8 *)arg0 + (var_s0 * 4)), s32, 0x84);
            if (temp_a0_3 != 0) {
                func_005415E0(temp_a0_3, (u8 *)(u8 *)arg0 + (var_s0 * 0x14) + 0xC4);
            }
        }
        var_s0 += 1;
        var_v1_3 = (u8 *)(u8 *)arg0 + var_s0;
    } while (var_s0 < 6);
}


void func_00542460(void) {
    s8 temp_v1;

    temp_v1 = FIELD(D_0023BE34, s8, 1);
    if ((temp_v1 != 0) && (temp_v1 < 3)) {
        F2_func_00551070((u8 *) D_0023BE34);
    }
}


void func_00542490(void *w) {
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 var_v1;
    s32 temp_v1;
    s32 temp_a0;
    s32 temp_a0_2;

    temp_v1 = FIELD(w, s8, 1);
    switch (temp_v1) {
    case 0:
        memset(D_002F88B0, 0, 0x36U);
        FIELD(w, s8, 6) = 1;
        FIELD(w, u8, 0xC) = (u8) FIELD(w, s32, 0x68);
        FIELD(w, s16, 8) = 0;
        func_001AEC40((s32) func_00542460);
        FIELD(w, s8, 1) = (s8) (FIELD(w, s8, 1) + 1);

    case 1:
        temp_v1_2 = FIELD(w, s16, 8) + 1;
        FIELD(w, s16, 8) = temp_v1_2;
        if (((s16)((s64) temp_v1_2)) >= 0xA) {
            FIELD(w, s8, 1) = (s8) (FIELD(w, s8, 1) + 1);
            FIELD(w, s16, 8) = 0;
            return;
        }
    default:
        return;
    case 2:
        temp_v1_3 = FIELD(w, s16, 8) + 1;
        FIELD(w, s16, 8) = temp_v1_3;
        if (((s16)((s64) temp_v1_3)) < 0x708) {
            if (FIELD(w, u16, 0x52) & 0x10) {
                goto block_8;
            }
            if (FIELD(w, u16, 0x50) != 0) {
                FIELD(w, s16, 8) = 0;
            }
            if (FIELD(w, u16, 0x52) & 0x20) {
                FIELD(w, s8, 1) = (s8) (FIELD(w, s8, 1) + 1);
                FIELD(w, s16, 8) = 0x14;
                FIELD(w, s8, 2) = 0;
                FIELD(w, s8, 3) = 0;
                FIELD(w, s32, 0x68) = (s32) FIELD(w, u8, 0xC);
                func_001B6EF0(4);
                func_001BA7A0(7);
                return;
            }
            temp_a0 = FIELD(w, u16, 0x5A);
            var_v1 = temp_a0 & 1;
            if (temp_a0 & 2) {
                if (FIELD(w, u8, 0xC) == 0) {
                    FIELD(w, u8, 0xC) = 1U;
                    func_001B6EF0(2);
                    return;
                }
                var_v1 = temp_a0 & 1;
                goto block_17;
            }
block_17:
            if ((var_v1 != 0) && (FIELD(w, u8, 0xC) == 1)) {
                FIELD(w, u8, 0xC) = 0U;
                func_001B6EF0(2);
                return;
            }
        } else {
block_8:
            func_001B6EF0(1);
            FIELD(w, s8, 1) = 6;
            FIELD(w, s16, 8) = 0x14;
            func_001BA7A0(7);
            return;
        }
        break;
    case 3:
        temp_v1_4 = FIELD(w, s16, 8) - 1;
        FIELD(w, s16, 8) = temp_v1_4;
        if (((s16)((s64) temp_v1_4)) == 0) {
            func_005411F0(w);
            func_001AECB0((s32) func_00542460);
            FIELD(w, s16, 8) = 5;
            FIELD(w, s8, 1) = (s8) (FIELD(w, s8, 1) + 1);
        case 4:
            temp_v1_5 = FIELD(w, s16, 8) - 1;
            FIELD(w, s16, 8) = temp_v1_5;
            if (((s16)((s64) temp_v1_5)) == 0) {
                FIELD(w, s8, 1) = (s8) (FIELD(w, s8, 1) + 1);
            case 5:
                temp_a0_2 = FIELD(w, u8, 0xC);
                if (temp_a0_2 != 1) {
                    if (temp_a0_2 != 0) {
                        return;
                    }
                    F2_func_00544370(w);
                    return;
                }
                F2_func_00543F50(w);
                return;
            }
        }
        break;
    case 6:
        temp_v1_6 = FIELD(w, s16, 8) - 1;
        FIELD(w, s16, 8) = temp_v1_6;
        if (((s16)((s64) temp_v1_6)) == 0) {
            func_00349E20();
            FIELD(w, s8, 1) = (s8) (FIELD(w, s8, 1) + 1);
            FIELD(w, s16, 8) = 0xA;
            return;
        }
        break;
    case 7:
        temp_v1_7 = FIELD(w, s16, 8) - 1;
        FIELD(w, s16, 8) = temp_v1_7;
        if (((s16)((s64) temp_v1_7)) == 0) {
            func_001B9140(3);
            func_001BA870();
            func_005403B0(w);
            func_001AECB0((s32) func_00542460);
        }
        break;
    }
}


void func_00542540(void *w) {
    func_00549690(w);
}


void func_00542550(void *w) {
    func_0054D800(w);
}


s32 F2_func_00551690(s32 arg0, s32 arg1) {
    s32 var_a0;

    var_a0 = arg1 & 0x1F;
    if ((arg1 < 0) && (var_a0 != 0)) {
        var_a0 -= 0x20;
    }
    return FIELD((((arg1 >> 5) * 4) + (F2_D_00312758 + (arg0 * 0x964))), s32, 0) & (1 << var_a0);
}


s32 F2_func_005516E0(s32 arg0) {
    return F2_D_00311D55 & (1 << arg0);
}


s32 F2_func_00551700(s32 arg0, s32 arg1) {
    return FIELD((((arg1 >> 5) * 4) + (F2_D_00311D80 + (arg0 * 8))), s32, 0) & (1 << (arg1 & 0x1F));
}


u16 F2_func_00551780(s32 arg0, s32 arg1, s32 arg2) {
    return FIELD(((arg2 * 2) + ((arg1 * 0x90) + (F2_D_00311E20 + (arg0 * 0x964)))), u16, 0);
}


s32 F2_func_005517C0(s32 arg0) {
    s32 var_a1;

    s32 var_v0;

    var_v0 = arg0 >> 5;
    if (arg0 < 0) {
        var_v0 = (s32)(arg0 + 0x1F) >> 5;
    }
    var_a1 = arg0 & 0x1F;
    if ((arg0 < 0) && (var_a1 != 0)) {
        var_a1 -= 0x20;
    }
    return F2_D_00311D58[var_v0] & (1 << var_a1);
}


s32 F2_func_00551810(void) {
    return F2_D_00311D53 & 1;
}


s32 F2_func_00551820(void) {
    return F2_D_00311D53 & 8;
}


s32 F2_func_00551830(void) {
    return F2_D_00311D53 & 4;
}


void F2_func_005518F0(u8 *arg0, u8 *arg1, s32 arg2) {
    FIELD(arg0, s32, 0x30) = (s32)FIELD(arg1, u8, 0);
    FIELD(arg0, s32, 0x34) = (s32)FIELD(arg1, u8, 1);
    FIELD(arg0, s16, 0x38) = (s16)FIELD(arg1, u8, 2);
    FIELD(arg0, s16, 0x3A) = (s16)FIELD(arg1, u8, 3);
    FIELD(arg0, s16, 0x20) = (s16)FIELD(arg1, s16, 4);
    FIELD(arg0, s16, 0x22) = (s16)FIELD(arg1, s16, 6);
    FIELD(arg0, s16, 0x24) = (s16)FIELD(arg1, s16, 8);
    FIELD(arg0, s16, 0x26) = (s16)FIELD(arg1, s16, 0xA);
    FIELD(arg0, s16, 0x28) = (s16)FIELD(arg1, s16, 0xC);
    FIELD(arg0, s16, 0x2A) = (s16)FIELD(arg1, s16, 0xE);
    FIELD(arg0, s16, 0x2C) = (s16)FIELD(arg1, s16, 0x10);
    FIELD(arg0, s16, 0x2E) = (s16)FIELD(arg1, s16, 0x12);
    FIELD(arg0, s16, 0x3C) = (s16)FIELD(arg0, s16, 0x20);
    FIELD(arg0, s16, 0x3E) = (s16)FIELD(arg0, s16, 0x22);
    FIELD(arg0, s16, 0x40) = (s16)FIELD(arg0, s16, 0x24);
    FIELD(arg0, s16, 0x42) = (s16)FIELD(arg0, s16, 0x26);
    FIELD(arg0, s32, 0x44) = arg2;
}


void F2_func_00551FC0(u8 *arg0, s32 arg1) {
    u8 *var_a1;

    switch (arg1) {
    case 0:
        var_a1 = F2_D_00569AC0 + 0x14;
        if ((*var_a1 != 0xFF) && (FIELD(arg0, s16, 0x4850) == 1)) {
            F2_func_005518F0((u8 *)(u8 *)arg0 + 0x2D98 + 0x1AB8, var_a1, -1);
        }
        break;
    case 1:
        var_a1 = F2_D_00569B30;
        if ((*var_a1 != 0xFF) && (FIELD(arg0, s16, 0x4850) == 1)) {
            F2_func_005518F0((u8 *)(u8 *)arg0 + 0x2D98 + 0x1AB8, var_a1, -1);
        }
        break;
    case 2:
        var_a1 = F2_D_00569B30 + 0x14;
        if ((*var_a1 != 0xFF) && (FIELD(arg0, s16, 0x4850) == 1)) {
            F2_func_005518F0((u8 *)(u8 *)arg0 + 0x2D98 + 0x1AB8, var_a1, -1);
        }
        break;
    }
}


s32 F2_func_00552060(s32 arg0) {
    s32 var_a2;
    s32 var_v0;

    u8 *temp_v1;

    var_v0 = 0;
    var_a2 = 0;
    do {
        temp_v1 = (u8 *)(arg0 + (var_a2 * 4));
        var_a2 += 1;
        var_v0 += FIELD(temp_v1, s32, 0x8B40);
    } while (var_a2 < 8);
    return var_v0;
}


void F2_func_005520A0(s32 arg0, s32 arg1, s32 arg2) {
    s32 *var_a4;
    s32 temp_v1;
    s32 var_a5;

    u8 *temp_a0;

    var_a5 = 0;
    var_a4 = (s32 *)(arg0 + (arg1 << 7) + 0x8740);
loop_5:
    if (var_a5 < 0x20) {
        temp_v1 = *var_a4;
        if (temp_v1 != arg2) {
            if (temp_v1 == -1) {
                temp_a0 = (u8 *)((arg1 * 4) + arg0);
                *var_a4 = arg2;
                FIELD(temp_a0, s32, 0x8B40) += 1;
                return;
            }
            var_a4 = (s32 *)((u8 *)var_a4 + 4);
            var_a5 += 1;
            goto loop_5;
        }
    }
}


s32 F2_func_00552120(s32 arg0) {
    s32 var_a1;

    var_a1 = arg0 & 0x1F;
    if ((arg0 < 0) && (var_a1 != 0)) {
        var_a1 -= 0x20;
    }
    return F2_D_00311D40[arg0 >> 5] & (1 << var_a1);
}


void F2_func_00552160(u8 *arg0) {
    s32 temp_v1;
    s32 var_a2;
    s32 var_a4;
    s32 var_a5;

    u8 *temp_v1_2;

    var_a5 = 0;
    do {
        var_a4 = 0;
loop_2:
        temp_v1 = (var_a4 + (var_a5 << 5)) * 4;
        var_a4 += 1;
        FIELD(((u8 *)(u8 *)arg0 + 0x8740 + temp_v1), s32, 0) = -1;
        if (var_a4 < 0x20) {
            goto loop_2;
        }
        temp_v1_2 = (u8 *)(u8 *)arg0 + (var_a5 * 4);
        var_a5 += 1;
        FIELD(temp_v1_2, s32, 0x8B40) = 0;
    } while (var_a5 < 8);
    FIELD(arg0, s32, 0x7598) = 0;
    if ((FIELD(arg0, s8, 8) != 0xA) || (FIELD(arg0, s32, 0x759C) != 0)) {
        var_a2 = 0;
        do {
            if (F2_func_00552120(var_a2) != 0) {
                FIELD(((u8 *)(u8 *)arg0 + (FIELD(arg0, s32, 0x7598) * 4)), s32, 0x75A0) = var_a2;
                FIELD(arg0, s32, 0x7598) += 1;
                F2_func_005520A0((s32)arg0, (s32)FIELD(F2_D_0035A080[var_a2], u8, 2), var_a2);
            }
            var_a2 += 1;
        } while (var_a2 < 0x80);
    }
}


void F2_func_00552250(u8 *arg0) {
    s32 var_a3;
    s32 var_a4;
    s32 var_a4_2;
    s32 var_a5;
    s32 var_a7;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u8 *temp_a5;
    u8 *temp_v1;
    u8 *temp_v1_2;
    u8 *temp_v1_3;

    u8 *temp_v1_4;

    var_a5 = 0;
    var_v1 = 0 << 5;
    do {
        var_a4 = 0;
loop_2:
        temp_v1 = (u8 *)(u8 *)arg0 + var_v1 + (var_a4 * 4);
        var_a4 += 1;
        FIELD(temp_v1, s32, 0x7914) = -1;
        if (var_a4 < 8) {
            goto loop_2;
        }
        temp_v1_2 = (u8 *)(u8 *)arg0 + (var_a5 * 4);
        var_a5 += 1;
        FIELD(temp_v1_2, s32, 0x7A14) = 1;
        var_v1 = var_a5 << 5;
    } while (var_a5 < 8);
    var_a4_2 = 0;
    if ((FIELD(arg0, s8, 8) != 0xA) || (FIELD(arg0, s32, 0x759C) != 0)) {
        var_v1_2 = 0 << 5;
        do {
            temp_a5 = (u8 *)(u8 *)arg0 + var_v1_2;
            var_a7 = 1;
            FIELD(temp_a5, s32, 0x7914) = 0;
            var_a3 = 1;
            var_v1_3 = 0;
loop_8:
            if (FIELD(&D_00301D60[var_a4_2], u8, 8) & (1 << var_v1_3)) {
                temp_v1_3 = (u8 *)temp_a5 + (var_a7 * 4);
                var_a7 += 1;
                FIELD(temp_v1_3, s32, 0x7914) = var_a3;
            }
            var_a3 += 1;
            var_v1_3 = var_a3 - 1;
            if (var_a3 < 8) {
                goto loop_8;
            }
            temp_v1_4 = (u8 *)(u8 *)arg0 + (var_a4_2 * 4);
            var_a4_2 += 1;
            FIELD(temp_v1_4, s32, 0x7A14) = var_a7;
            var_v1_2 = var_a4_2 << 5;
        } while (var_a4_2 < 8);
    }
}


void F2_func_00552BD0(u8 *arg0) {
    FIELD(arg0, s8, 8) = 0xC;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xA) = 0;
}


void F2_func_00552BF0(u8 *arg0) {
    FIELD(arg0, s8, 8) = 0xD;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xA) = 0;
}


void F2_func_00552C10(u8 *arg0) {
    func_001AECB0((s32)F2_func_00554870);
    func_001B9140(3);
    func_001BA870();
    func_00542F70(arg0);
    FIELD(arg0, s32, 0x70) = 1;
}


void F2_func_00552C60(u8 *arg0) {
    FIELD(arg0, s8, 8) = 0xF;
    FIELD(arg0, s8, 9) = 0;
    FIELD(arg0, s8, 0xA) = 0;
}


void F2_func_00552C80(u8 *arg0) {
    func_001AECB0((s32)F2_func_00553420);
    func_001AECB0((s32)F2_func_00554870);
    func_001AECB0((s32)F2_func_00557110);
    func_001AECB0((s32)F2_func_00557DC0);
    func_001B9140(3);
    func_001BA870();
    func_00542F70(arg0);
}


s32 F2_func_005533E0(u8 *arg0) {
    switch (FIELD(arg0, s8, 9)) {
    case 3:
        return 1;
    case 6:
        return 2;
    default:
        return 0;
    }
}


void F2_func_00553420(void) {
    u8 frame[0xB0];
    s16 *var_a2_2;
    s32 temp_v0_3;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1_4;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 var_a0;
    s32 var_a2;
    s32 var_a3_2;
    s32 var_a3_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s3;
    s32 var_v0;
    s8 *var_s1_4;
    u8 *temp_a0_3;
    u8 *var_a1_2;
    u8 *var_a1_3;
    u8 *var_a4;
    u8 *temp_a1;
    u8 *temp_a1_2;
    u8 *temp_a1_3;
    u8 *var_a0_2;
    u8 *var_a0_3;
    u8 *var_a1;
    u8 *var_a3;

    temp_s0 = F2_D_0024B080;
    temp_a0 = temp_s0;
    temp_v0 = F2_func_005533E0((u8 *) temp_a0);
    if (temp_v0 != 0) {
        if (temp_v0 == 1) {
            FIELD(temp_s0, s16, 0x1C72) = 1;
            FIELD(temp_s0, s16, 0x1CB2) = (s16) FIELD(((FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC) * 2) + temp_s0), s16, 0x845C);
            temp_a1 = (u8 *)(temp_s0 + 0x1C70);
            if (FIELD(temp_s0, s16, 0x1CB2) != 0) {
                FIELD(temp_a1, s16, 0x3E) = (s16) ((FIELD(((FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC) * 2) + temp_s0), s16, 0x84A2) * FIELD(temp_s0, s32, 0x8574)) + 0x9A);
                func_00548A00((u8 *) temp_a0, temp_a1, 1);
                goto block_4;
            }
        } else {
block_4:
            if (temp_v0 == 2) {
                FIELD(temp_s0, s16, 0x1C72) = 1;
                FIELD(temp_s0, s16, 0x1CB2) = (s16) FIELD(((FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC) * 2) + temp_s0), s16, 0x84E8);
                temp_a1_2 = (u8 *)(temp_s0 + 0x1C70);
                if (FIELD(temp_s0, s16, 0x1CB2) != 0) {
                    FIELD(temp_a1_2, s16, 0x3E) = (s16) ((FIELD(((FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC) * 2) + temp_s0), s16, 0x852E) * FIELD(temp_s0, s32, 0xACE8)) + 0x9A);
                    func_00548A00((u8 *) temp_s0, temp_a1_2, 1);
                }
            }
        }
        FIELD(temp_s0, s16, 0x1C72) = 0;
        var_a1 = (u8 *)(temp_s0 + 0x22E8);
        var_a2 = 0;
        do {
            if (FIELD((temp_s0 + (FIELD((temp_s0 + (FIELD(temp_s0, s32, 0x264) * 4)), s32, 0xBC) * 8) + var_a2), u8, 0x8604) != 0) {
                FIELD(var_a1, s32, 0x44) = -1;
            } else {
                FIELD(var_a1, s32, 0x44) = 0xFF404040;
            }
            var_a2 += 1;
            var_a1 = (u8 *)((u8 *)var_a1 + 0x48);
        } while (var_a2 < 8);
        func_00548A00((u8 *) temp_s0, (void *)(temp_s0 + 0x2570), 1);
    }
    var_s3 = FIELD(temp_s0, s32, 0x264) - 2;
    var_s1 = 0;
    if (var_s3 < 0) {
        var_s3 += 0x23;
        var_s1 = 0;
    }
    var_v0 = var_s3 * 8;
    do {
        temp_a1_3 = (u8 *)(temp_s0 + ((var_v0 + var_s3) * 8) + 0x998);
        if (F2_func_005533E0((u8 *) temp_s0) != 0) {
            FIELD(temp_a1_3, s16, 2) = 0;
        } else {
            if (FIELD(temp_a1_3, s32, 0x30) == 0) {
                var_a2_2 = (s16 *)(frame + 0x60);
                var_a0 = 9;
                var_a3 = temp_a1_3;
                FIELD(temp_a1_3, s16, 0xE) = (s16) ((FIELD(temp_a1_3, s16, 0xE) + 1) & 7);
                do {
                    var_a0 -= 1;
                    temp_v0_2 = FIELD(var_a3, s32, 4);
                    FIELD(var_a2_2, s32, 0) = (s32) FIELD(var_a3, s32, 0);
                    var_a3 = (u8 *)((u8 *)var_a3 + 8);
                    FIELD(var_a2_2, s32, 4) = temp_v0_2;
                    var_a2_2 = (s16 *)((u8 *)var_a2_2 + 8);
                } while (var_a0 > 0);
                FIELD(frame, s32, 0x90) = FIELD(temp_a1_3, s16, 0xE) + 0xC;
                func_00548A00((u8 *) temp_s0, (frame + 0x60), 1);
            } else {
                func_00548A00((u8 *) temp_s0, temp_a1_3, 1);
            }
            var_s3 += 1;
            if (var_s3 == 0x23) {
                var_s3 = 0;
            }
        }
        var_s1 += 1;
        var_v0 = var_s3 * 8;
    } while (var_s1 < 6);
    if (F2_func_005533E0((u8 *) temp_s0) == 0) {
        if (FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC) == 0) {
            var_a4 = F2_D_00569FBE;
            var_a0_2 = (u8 *)(temp_s0 + 0x1448);
            var_a1_2 = F2_D_00568DB0;
            var_a3_2 = 0;
            do {
                F2_func_005518F0(var_a0_2, var_a1_2, -1);
                FIELD(var_a0_2, s16, 0) = 1;
                temp_v0_3 = FIELD(var_a4, s16, 0);
                if (temp_v0_3 != 0) {
                    FIELD(var_a0_2, s16, 0x3C) = temp_v0_3;
                    FIELD(var_a0_2, s16, 2) = 1;
                } else {
                    FIELD(var_a0_2, s16, 2) = 0;
                }
                var_a3_2 += 1;
                var_a4 += 2;
                var_a0_2 = (u8 *)((u8 *)var_a0_2 + 0x48);
                var_a1_2 += 0x14;
            } while (var_a3_2 < 4);
        } else {
            var_a0_3 = (u8 *)(temp_s0 + 0x1448);
            var_a1_3 = F2_D_00568DB0;
            var_a3_3 = 0;
            do {
                F2_func_005518F0(var_a0_3, var_a1_3, -1);
                var_a3_3 += 1;
                FIELD(var_a0_3, s16, 0) = 1;
                var_a1_3 += 0x14;
                FIELD(var_a0_3, s16, 2) = 1;
                var_a0_3 = (u8 *)((u8 *)var_a0_3 + 0x48);
            } while (var_a3_3 < 4);
        }
    }
    func_00548A00((u8 *) temp_s0, (void *)(temp_s0 + 0x1370), 0x41);
    if (FIELD(temp_s0, s32, 0x264) < 0xC) {
        func_001B4340(-2);
        func_001B4370(0);
        func_001B4300(0x14);
        func_001B4380(0x80808080U);
        if (F2_func_005533E0((u8 *) temp_s0) != 0) {
            func_001B4380(0x80806080U);
            func_001B4300(0x20);
            func_001B4320(0x38, 0x48);
            temp_s1 = FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC);
            func_001B43C0((u8 *)F2_func_001C1EC0(temp_s1));
            func_001B43C0(F2_D_0056C360);
            func_001B4300(0x14);
            func_001B4320((F2_func_001B6150(F2_func_001C1EC0(temp_s1)) * 0x10) + 0x42, 0x50);
            func_001B43C0((u8 *)F2_func_001C1EF0(temp_s1));
            func_001B4300(0x14);
            func_001B4380(0x80808080U);
            if (FIELD(temp_s0, s8, 9) == 3) {
                if (FIELD(((FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC) * 4) + temp_s0), s32, 0x83D0) == 0) {
                    func_001B4300(0x14);
                    func_001B4320(0x90, 0xEA);
                    func_001B43C0((u8 *)(*F2_func_001C1DC0()));
                } else {
                    func_001B4300(0x14);
                    var_s1_2 = FIELD(temp_s0, s32, 0x8574);
                    var_s2 = 0x90;
loop_48:
                    if (var_s1_2 >= FIELD((temp_s0 + (FIELD((temp_s0 + (FIELD(temp_s0, s32, 0x264) * 4)), s32, 0xBC) * 4)), s32, 0x83D0)) {

                    } else if ((var_s1_2 - FIELD(temp_s0, s32, 0x8574)) < 0xC) {
                        func_001B4320(0x90, var_s2);
                        temp_a0_2 = FIELD((temp_s0 + (FIELD(temp_s0, s32, 0x264) * 4)), s32, 0xBC);
                        func_001B43C0((u8 *)(func_001C02A0(temp_a0_2, (s32) FIELD((temp_s0 + (temp_a0_2 << 6) + var_s1_2), u8, 0x7A84))));
                        var_s2 += 0x14;
                        var_s1_2 += 1;
                        goto loop_48;
                    }
                    func_001B4320(0x1F4, 0x6E);
                    sprintf((char *)(frame + 0x50), (const char *)F2_D_0056C368, FIELD(((FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC) * 4) + temp_s0), s32, 0x8578));
                    func_001B43C0((u8 *) (frame + 0x50));
                }
            } else {
                func_001B4300(0x16);
                func_001B4380(0x80808080U);
                func_001B4320(0x40, 0x6C);
                func_001B43C0(FIELD(F2_func_001C1DC0(), u8 *, 4));
                func_001B4300(0x14);
                if (FIELD(((FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC) * 4) + temp_s0), s32, 0xAC5C) == 0) {
                    func_001B4320(0x90, 0xEA);
                    func_001B43C0(FIELD(F2_func_001C1DC0(), u8 *, 8));
                } else {
                    var_s2_2 = FIELD(temp_s0, s32, 0xACE8);
                    var_s1_3 = 0x90;
loop_60:
                    temp_a1_4 = FIELD((temp_s0 + (FIELD(temp_s0, s32, 0x264) * 4)), s32, 0xBC);
                    if (var_s2_2 >= FIELD((temp_s0 + (temp_a1_4 * 4)), s32, 0xAC5C)) {
                        return;
                    }
                    if ((var_s2_2 - FIELD(temp_s0, s32, 0xACE8)) < 0xC) {
                        temp_s3 = FIELD((temp_s0 + (temp_a1_4 * 0xF0) + (var_s2_2 * 4)), s32, 0x8B8C);
                        if (temp_s3 != -1) {
                            func_001B4320(0x90, var_s1_3);
                            func_001B43C0((u8 *)func_001C02F0(temp_s3));
                            var_s1_3 += 0x14;
                            var_s2_2 += 1;
                            goto loop_60;
                        }
                    }
                }
            }
        } else {
            func_001B4300(0x14);
            func_001B4320(0x54, 0x12A);
            var_s1_4 = (s8 *)(F2_func_001C1A40(FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC)));
            if (var_s1_4 != NULL) {
                temp_v0_4 = FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC);
                var_s2_3 = 1;
                if (temp_v0_4 > 0) {
                    if (temp_v0_4 < 6) {
                        var_s2_3 = 0;
                    } else {
                        var_s2_3 = 1;
                    }
                }
                func_001B4380((u32) F2_D_00569FC8[var_s2_3]);
                while (FIELD(var_s1_4, u8 *, 0) != NULL) {
                    temp_a0_3 = FIELD(var_s1_4, u8 *, 0);
                    var_s1_4 += 4;
                    func_001B43C0(temp_a0_3);
                    if (var_s2_3 != 0) {
                        func_001B4380((u32) *F2_D_00569FC8);
                    }
                }
                func_001B4380(0x80808080U);
            }
            if (func_001B6980(0) != 0) {
                func_001B43C0((u8 *) F2_D_00568C40[FIELD(((FIELD(temp_s0, s32, 0x264) * 4) + temp_s0), s32, 0xBC)]);
            }
        }
    }
}


s32 F2_func_00554830(u8 *arg0) {
    switch (FIELD(arg0, s8, 9)) {
    case 6:
        return 1;
    case 7:
        return 2;
    default:
        return 0;
    }
}


void F2_func_00554870(void) {
    s8 temp_a2;

    u8 *temp_a0;

    temp_a2 = FIELD(F2_D_0024B080, s8, 8);
    temp_a0 = FIELD(F2_D_0024B080, u8 *, 4);
    if ((temp_a2 == 9) || (temp_a2 == 0xA) || (temp_a2 == 0xF)) {
        if (FIELD(F2_D_0024B080, s8, 8) == 0xF) {
            F2_func_00555450(temp_a0, (u8 *) F2_D_0024B080);
            return;
        }
        F2_func_005548E0(temp_a0, (u8 *) F2_D_0024B080);
    }
}


void F2_func_005548E0(u8 *arg0, u8 *arg1) {
    u8 frame[0xA0];
    s16 temp_a0_2;
    s16 temp_s3_2;
    s16 temp_s6;
    s16 temp_v0_2;
    s32 temp_a0;
    s32 temp_a0_3;
    s32 temp_a1_2;
    s32 temp_a3;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s3;
    s32 temp_v0;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a2;
    s32 var_a3;
    s32 var_a6;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s4;
    s32 var_v1;
    s8 **temp_s5;
    s8 **temp_s5_2;
    u8 *var_a1;
    u8 *var_s2_3;
    u8 temp_a6;
    u8 temp_a6_2;
    u8 temp_v1;
    u8 var_a3_2;
    u8 *temp_a1;
    u8 *temp_a1_3;
    u8 *var_a1_2;
    u8 *var_s1;
    u8 *var_s1_2;
    u8 *var_v1_2;

    u8 *var_v1_3;

    if (FIELD(arg1, s8, 8) != 0xA) {
        F2_func_005518F0((u8 *)(u8 *)arg1 + 0x3410, F2_D_00569B60, -1);
    } else {
        F2_func_005518F0((u8 *)(u8 *)arg1 + 0x3410, F2_D_00569B74, -1);
    }
    temp_v0 = F2_func_00554830(arg1);
    var_v1 = 0;
    if (temp_v0 != 0) {
        temp_a1 = (u8 *)(u8 *)arg1 + 0x3F08;
        FIELD(arg1, s16, 0x3F0A) = 1;
        if (temp_v0 == 1) {
            FIELD(temp_a1, s16, 0x42) = (s16)FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 2) + (u8 *)arg1), s16, 0x845C);
            if (FIELD(temp_a1, s16, 0x42) != 0) {
                FIELD(temp_a1, s16, 0x3E) = (s16)((FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 2) + (u8 *)arg1), s16, 0x84A2) * FIELD(arg1, s32, 0x8574)) + 0x9A);
                goto block_7;
            }
        } else {
block_7:
            if (temp_v0 == 2) {
                FIELD(temp_a1, s16, 0x42) = (s16)FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 2) + (u8 *)arg1), s16, 0x84E8);
                if (FIELD(temp_a1, s16, 0x42) != 0) {
                    FIELD(temp_a1, s16, 0x3E) = (s16)((FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 2) + (u8 *)arg1), s16, 0x852E) * FIELD(arg1, s32, 0xACE8)) + 0x9A);
                    goto block_10;
                }
            } else {
block_10:
                func_00548A00(arg1, temp_a1, 1);
            }
        }
        FIELD(arg1, s16, 0x3F0A) = 0;
        var_s1 = (u8 *)(u8 *)arg1 + 0x3DA0;
        var_s3 = 0x39;
        do {
            if (var_s3 >= 0x55) {
                if (var_s3 >= 0x5D) {
                    goto block_15;
                }
            } else {
block_15:
                func_00548A00(arg1, var_s1, 1);
            }
            var_s3 += 1;
            var_s1 = (u8 *)((u8 *)var_s1 + 0x48);
        } while (var_s3 < 0x5E);
        var_s1_2 = (u8 *)(u8 *)arg1 + 0x4580;
        var_s3_2 = 0;
        do {
            if (FIELD(((u8 *)(u8 *)arg1 + (FIELD(arg1, s32, 0x264) * 8) + var_s3_2), u8, 0x8604) != 0) {
                FIELD(var_s1_2, s32, 0x44) = -1;
            } else {
                FIELD(var_s1_2, s32, 0x44) = 0xFF404040;
            }
            func_00548A00(arg1, var_s1_2, 1);
            var_s3_2 += 1;
            var_s1_2 = (u8 *)((u8 *)var_s1_2 + 0x48);
        } while (var_s3_2 < 8);
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x4B68, 1);
        func_001B4380(0x80806080);
        func_001B4300(0x20);
        func_001B4320(0x38, 0x48);
        temp_s1 = FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC);
        func_001B43C0((u8 *)F2_func_001C1EC0(temp_s1));
        func_001B43C0(F2_D_0056C360);
        func_001B4300(0x14);
        func_001B4320((F2_func_001B6150(F2_func_001C1EC0(temp_s1)) * 0x10) + 0x42, 0x50);
        func_001B43C0((u8 *)F2_func_001C1EF0(temp_s1));
        func_001B4300(0x14);
        func_001B4380(0x80808080);
        if (FIELD(arg1, s8, 9) == 6) {
            if (FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 4) + (u8 *)arg1), s32, 0x83D0) == 0) {
                func_001B4300(0x14);
                func_001B4320(0x90, 0xEA);
                func_001B43C0((u8 *)(*F2_func_001C1DC0()));
            } else {
                func_001B4300(0x14);
                var_s1_3 = FIELD(arg1, s32, 0x8574);
                var_s2 = 0x90;
loop_31:
                if (var_s1_3 >= FIELD(((u8 *)(u8 *)arg1 + (FIELD(((u8 *)(u8 *)arg1 + (FIELD(arg1, s32, 0x264) * 4)), s32, 0xBC) * 4)), s32, 0x83D0)) {
                } else if ((var_s1_3 - FIELD(arg1, s32, 0x8574)) < 0xC) {
                    func_001B4320(0x90, var_s2);
                    temp_a0 = FIELD(((u8 *)(u8 *)arg1 + (FIELD(arg1, s32, 0x264) * 4)), s32, 0xBC);
                    func_001B43C0((u8 *)(func_001C02A0(temp_a0, (s32)FIELD(((u8 *)(u8 *)arg1 + (temp_a0 << 6) + var_s1_3), u8, 0x7A84))));
                    var_s2 += 0x14;
                    var_s1_3 += 1;
                    goto loop_31;
                }
                func_001B4320(0x1F4, 0x6E);
                sprintf((char *)(frame + 0x90), (const char *)F2_D_0056C368, FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 4) + (u8 *)arg1), s32, 0x8578));
                func_001B43C0((u8 *) (frame + 0x90));
            }
        } else {
            func_001B4300(0x16);
            func_001B4380(0x80808080);
            func_001B4320(0x40, 0x6C);
            func_001B43C0(FIELD(F2_func_001C1DC0(), u8 *, 4));
            func_001B4300(0x14);
            if (FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 4) + (u8 *)arg1), s32, 0xAC5C) == 0) {
                func_001B4320(0x90, 0xEA);
                func_001B43C0(FIELD(F2_func_001C1DC0(), u8 *, 8));
            } else {
                var_s2_2 = FIELD(arg1, s32, 0xACE8);
                var_s1_4 = 0x90;
loop_43:
                temp_a1_2 = FIELD(((u8 *)(u8 *)arg1 + (FIELD(arg1, s32, 0x264) * 4)), s32, 0xBC);
                if (var_s2_2 >= FIELD(((u8 *)(u8 *)arg1 + (temp_a1_2 * 4)), s32, 0xAC5C)) {
                    return;
                }
                if ((var_s2_2 - FIELD(arg1, s32, 0xACE8)) < 0xC) {
                    temp_s3 = FIELD(((u8 *)(u8 *)arg1 + (temp_a1_2 * 0xF0) + (var_s2_2 * 4)), s32, 0x8B8C);
                    if (temp_s3 != -1) {
                        func_001B4320(0x90, var_s1_4);
                        func_001B43C0((u8 *)func_001C02F0(temp_s3));
                        var_s1_4 += 0x14;
                        var_s2_2 += 1;
                        goto loop_43;
                    }
                }
            }
        }
    } else {
        var_a3 = 0;
loop_51:
        if (var_v1 < 8) {
            if (FIELD(((u8 *)(u8 *)arg1 + (var_v1 * 4)), s32, 0x7A14) >= 2) {
                var_a3 = 1;
            } else {
                var_v1 += 1;
                goto loop_51;
            }
        }
        if (F2_func_00552060((s32)arg1) >= 2) {
            var_a3 = 1;
        }
        var_v1_2 = (u8 *)(u8 *)arg1 + 0x34E8;
        if (*D_002F88B6 == 0) {
            var_a1 = F2_D_00569FB4;
        } else if (var_a3 == 0) {
            var_a1 = (u8 *) F2_D_00569FA0;
        } else {
            var_a1 = (u8 *) F2_D_00569FAA;
        }
        var_a0 = 0;
        do {
            temp_v0_2 = FIELD(var_a1, s16, 0);
            if (temp_v0_2 == 0) {
                FIELD(var_v1_2, s16, 2) = 0;
            } else {
                FIELD(var_v1_2, s16, 0x3C) = temp_v0_2;
            }
            var_a0 += 1;
            var_v1_2 = (u8 *)((u8 *)var_v1_2 + 0x48);
            var_a1 += 2;
        } while (var_a0 < 5);
        if ((FIELD(arg1, s32, 0x28) == 1) || (FIELD(arg1, s8, 9) < 3)) {
            if (FIELD(arg1, s8, 9) == 0) {
                goto block_68;
            }
            temp_a3 = FIELD(arg1, s32, 0x790C);
            temp_a1_3 = (u8 *)(u8 *)arg1 + 0x32F0;
            if ((s32)FIELD(arg0, u8, 0xC) < 8) {
                FIELD(temp_a1_3, s32, 0x30) = (s32)F2_D_0056941C;
                FIELD(temp_a1_3, s32, 0x30) += FIELD(arg0, u8, 0xC);
                FIELD(temp_a1_3, s16, 2) = 1;
            } else {
                FIELD(temp_a1_3, s16, 2) = 0;
            }
            var_v1_3 = (u8 *)(u8 *)arg1 + 0x2D98;
            if (FIELD(arg1, s32, 0xACF8) != 0) {
                FIELD(temp_a1_3, s16, 2) = 0;
                var_v1_3 = (u8 *)(u8 *)arg1 + 0x2D98;
            }
            var_a0_2 = 0;
            do {
                var_a0_2 += 1;
                FIELD(var_v1_3, s16, 2) = 0;
                var_v1_3 = (u8 *)((u8 *)var_v1_3 + 0x48);
            } while (var_a0_2 < 9);
            var_a1_2 = (u8 *)(u8 *)arg1 + 0x3020;
            var_a2 = 0;
            while (var_a2 < temp_a3) {
                FIELD(var_a1_2, s16, 0x3C) = (s16)((s16)(s64)(s32)FIELD(((u8 *)(u8 *)arg1 + (var_a2 * 4)), f32, 0x786C) - 0x23);
                FIELD(var_a1_2, s16, 2) = 1;
                if (FIELD(var_a1_2, s16, 0x3C) >= 0x2A8) {
                    FIELD(var_a1_2, s16, 2) = 0;
                }
                if (FIELD(var_a1_2, s16, 0x3C) < -0x27) {
                    FIELD(var_a1_2, s16, 2) = 0;
                }
                var_a6 = var_a2 - 2;
                if (FIELD(arg1, s8, 9) == 2) {
                    goto block_97;
                }
                if (var_a6 < 0) {
                    var_a6 += temp_a3;
                }
                if (var_a6 == FIELD(arg0, u8, 0xC)) {
                    FIELD(var_a1_2, s32, 0x44) = -1;
                    temp_a6 = FIELD(arg0, u8, 0xC);
                    if ((s32)temp_a6 < 9) {
                        FIELD(((u8 *)(u8 *)arg1 + (temp_a6 * 0x48)), s16, 0x2D9A) = 1;
                    }
                    if (FIELD(var_a1_2, s32, 0x30) == 0x16) {
                        temp_a6_2 = FIELD(arg0, u8, 0xC);
                        if ((s32)temp_a6_2 < 9) {
                            FIELD(((u8 *)(u8 *)arg1 + (temp_a6_2 * 0x48)), s16, 0x2D9A) = 0;
                        }
                        if (FIELD(arg1, s32, 0x873C) != 0) {
                            FIELD(var_a1_2, s16, 0x28) = (s16)FIELD(F2_D_00569E14, s16, 0xC);
                            FIELD(var_a1_2, s16, 0x2A) = (s16)FIELD(F2_D_00569E14, s16, 0xE);
                        }
                    }
                } else {
block_97:
                    FIELD(var_a1_2, s32, 0x44) = 0xFF808080;
                }
                var_a2 += 1;
                var_a1_2 = (u8 *)((u8 *)var_a1_2 + 0x48);
            }
            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x2D98, 0x37);
            func_001B4340(-2);
            func_001B4370(0);
            var_a3_2 = FIELD(arg0, u8, 0xC);
            var_s2_3 = F2_D_00568C20;
            if ((var_a3_2 == 8) && (F2_func_00552060((s32)arg1) == 0)) {
                var_a3_2 = 9;
            }
            var_s4 = 0;
            do {
                temp_s3_2 = FIELD(var_s2_3, s16, 0);
                temp_s6 = FIELD(var_s2_3, s16, 2);
                temp_a0_2 = FIELD(var_s2_3, s16, 4);
                var_s2_3 += 6;
                func_001B4300((s32)temp_a0_2);
                temp_s5 = (s8 **)F2_func_001C1CE0();
                func_001B4380(0x80000000);
                func_001B4320(temp_s3_2 + 2, temp_s6 + 2);
                temp_s5_2 = &temp_s5[var_s4 + (var_a3_2 * 5)];
                func_001B43C0((u8 *) *temp_s5_2);
                func_001B4380(0x80808080);
                func_001B4320((s32)temp_s3_2, (s32)temp_s6);
                func_001B43C0((u8 *) *temp_s5_2);
                var_s4 += 1;
            } while (var_s4 < 5);
            FIELD(arg1, s16, 0x480A) = 1;
            FIELD(arg1, s16, 0x48E2) = 1;
            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x4808, 1);
            FIELD(arg1, s16, 0x490A) = (s16)FIELD(arg1, s16, 0x8734);
            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x48E0, 1);
            FIELD(arg1, s16, 0x4852) = 1;
            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x4850, 1);
            func_001AE9C0(0x6C, 0);
            if ((FIELD(arg1, s8, 9) != 2) && (*D_002F88B6 != 0)) {
                temp_a0_3 = FIELD(arg1, s32, 0x8B80);
                if (temp_a0_3 != -1) {
                    if ((s32)FIELD(arg0, u8, 0xC) < temp_a0_3) {
                        goto block_110;
                    }
                } else {
block_110:
                    if (temp_a0_3 != -1) {
                        if ((s32)FIELD(arg0, u8, 0xC) < temp_a0_3) {
                            goto block_113;
                        }
                    } else {
block_113:
                        if (temp_a0_3 != -1) {
                            var_a0_3 = temp_a0_3 + 1;
                        } else {
                            var_a0_3 = 8;
                        }
                        temp_v1 = FIELD(arg0, u8, 0xC);
                        if (((s32)temp_v1 < var_a0_3) && (FIELD(((temp_v1 * 4) + (u8 *)arg1), s32, 0x7A14) >= 2)) {
                            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x3D10, 2);
                            func_001B4320((s32)F2_D_002496A8, (s32)F2_D_002496AA);
                            func_001B4300(0x12);
                            temp_s0 = FIELD(((FIELD(arg0, u8, 0xD) * 4) + ((FIELD(arg0, u8, 0xC) << 5) + (u8 *)arg1)), s32, 0x7914);
                            if (temp_s0 >= 0) {
                                func_001B43C0(FIELD((F2_func_001C1CC0() + (temp_s0 * 4)), u8 *, 0));
                            }
                        }
                    }
                }
            }
            return;
        }
block_68:
        if (FIELD(arg1, s32, 0xACF8) == 0) {
            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x32F0, 1);
        }
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x3338, 1);
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x3380, 1);
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x33C8, 1);
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x3410, 1);
    }
}


s32 F2_func_005553D0(s32 arg0, s32 arg1, s32 arg2) {
    return FIELD((((arg2 + (arg1 << 5)) * 4) + arg0), s32, 0x8740);
}


s32 F2_func_005553F0(s32 arg1, s32 a1) {
    s32 temp_a1;
    s32 var_v0;

    u16 (*var_a2)[6];
    u16 temp_a0;

    temp_a1 = a1 - 1;
    if (temp_a1 < 0) {
        return -1;
    }
    var_v0 = 0;
    var_a2 = F2_D_0035A080;
loop_6:
    temp_a0 = var_a2[0][0];
    if (temp_a0 == 0x3E7) {
        return -1;
    }
    if ((temp_a0 & 0xFFFF) == temp_a1) {
        return var_v0;
    }
    var_a2 += 1;
    var_v0 += 1;
    goto loop_6;
}


void F2_func_00555450(u8 *arg0, u8 *arg1) {
    u8 frame[0xA0];
    s16 temp_a0_2;
    s16 temp_s0;
    s16 temp_s1_2;
    s16 temp_s3_2;
    s16 temp_s4;
    s16 temp_v0_2;
    s32 temp_a0;
    s32 temp_a1_2;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_5;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a1_2;
    s32 var_a3;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_3;
    s32 var_s2_4;
    s32 var_s5;
    s32 var_v1;
    s32 var_v1_4;
    s8 **temp_s7;
    s8 **temp_v0_4;
    u8 *var_a1;
    u8 *var_s2_5;
    u8 temp_a1_3;
    u8 *temp_a1;
    u8 *var_s1;
    u8 *var_s1_2;
    u8 *var_v0;
    u8 *var_v1_2;

    u8 *var_v1_3;

    if (FIELD(arg1, s8, 8) != 0xA) {
        F2_func_005518F0((u8 *)(u8 *)arg1 + 0x3410, F2_D_00569B60, -1);
    } else {
        F2_func_005518F0((u8 *)(u8 *)arg1 + 0x3410, F2_D_00569B74, -1);
    }
    temp_v0 = F2_func_00554830(arg1);
    var_v1 = 0;
    if (temp_v0 != 0) {
        temp_a1 = (u8 *)(u8 *)arg1 + 0x3F08;
        FIELD(arg1, s16, 0x3F0A) = 1;
        if (temp_v0 == 1) {
            FIELD(temp_a1, s16, 0x42) = (s16)FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 2) + (u8 *)arg1), s16, 0x845C);
            if (FIELD(temp_a1, s16, 0x42) != 0) {
                FIELD(temp_a1, s16, 0x3E) = (s16)((FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 2) + (u8 *)arg1), s16, 0x84A2) * FIELD(arg1, s32, 0x8574)) + 0x9A);
                goto block_7;
            }
        } else {
block_7:
            if (temp_v0 == 2) {
                FIELD(temp_a1, s16, 0x42) = (s16)FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 2) + (u8 *)arg1), s16, 0x84E8);
                if (FIELD(temp_a1, s16, 0x42) != 0) {
                    FIELD(temp_a1, s16, 0x3E) = (s16)((FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 2) + (u8 *)arg1), s16, 0x852E) * FIELD(arg1, s32, 0xACE8)) + 0x9A);
                    goto block_10;
                }
            } else {
block_10:
                func_00548A00(arg1, temp_a1, 1);
            }
        }
        FIELD(arg1, s16, 0x3F0A) = 0;
        var_s1 = (u8 *)(u8 *)arg1 + 0x3DA0;
        var_s2 = 0x39;
        do {
            if (var_s2 >= 0x55) {
                if (var_s2 >= 0x5D) {
                    goto block_15;
                }
            } else {
block_15:
                func_00548A00(arg1, var_s1, 1);
            }
            var_s2 += 1;
            var_s1 = (u8 *)((u8 *)var_s1 + 0x48);
        } while (var_s2 < 0x5E);
        var_s1_2 = (u8 *)(u8 *)arg1 + 0x4580;
        var_s2_2 = 0;
        do {
            if (FIELD(((u8 *)(u8 *)arg1 + (FIELD(arg1, s32, 0x264) * 8) + var_s2_2), u8, 0x8604) != 0) {
                FIELD(var_s1_2, s32, 0x44) = -1;
            } else {
                FIELD(var_s1_2, s32, 0x44) = 0xFF404040;
            }
            func_00548A00(arg1, var_s1_2, 1);
            var_s2_2 += 1;
            var_s1_2 = (u8 *)((u8 *)var_s1_2 + 0x48);
        } while (var_s2_2 < 8);
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x4B68, 1);
        func_001B4380(0x80806080);
        func_001B4300(0x20);
        func_001B4320(0x38, 0x48);
        temp_s1 = FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC);
        func_001B43C0((u8 *)F2_func_001C1EC0(temp_s1));
        func_001B43C0(F2_D_0056C360);
        func_001B4300(0x14);
        func_001B4320((F2_func_001B6150(F2_func_001C1EC0(temp_s1)) * 0x10) + 0x42, 0x50);
        func_001B43C0((u8 *)F2_func_001C1EF0(temp_s1));
        func_001B4300(0x14);
        func_001B4380(0x80808080);
        if (FIELD(arg1, s8, 9) == 6) {
            if (FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 4) + (u8 *)arg1), s32, 0x83D0) == 0) {
                func_001B4300(0x14);
                func_001B4320(0x90, 0xEA);
                func_001B43C0((u8 *)(*F2_func_001C1DC0()));
            } else {
                func_001B4300(0x14);
                var_s1_3 = FIELD(arg1, s32, 0x8574);
                var_s2_3 = 0x90;
loop_31:
                if (var_s1_3 >= FIELD(((u8 *)(u8 *)arg1 + (FIELD(((u8 *)(u8 *)arg1 + (FIELD(arg1, s32, 0x264) * 4)), s32, 0xBC) * 4)), s32, 0x83D0)) {
                } else if ((var_s1_3 - FIELD(arg1, s32, 0x8574)) < 0xC) {
                    func_001B4320(0x90, var_s2_3);
                    temp_a0 = FIELD(((u8 *)(u8 *)arg1 + (FIELD(arg1, s32, 0x264) * 4)), s32, 0xBC);
                    func_001B43C0((u8 *)(func_001C02A0(temp_a0, (s32)FIELD(((u8 *)(u8 *)arg1 + (temp_a0 << 6) + var_s1_3), u8, 0x7A84))));
                    var_s2_3 += 0x14;
                    var_s1_3 += 1;
                    goto loop_31;
                }
                func_001B4320(0x1F4, 0x6E);
                sprintf((char *)(frame + 0x90), (const char *)F2_D_0056C368, FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 4) + (u8 *)arg1), s32, 0x8578));
                func_001B43C0((u8 *) (frame + 0x90));
            }
        } else {
            func_001B4300(0x16);
            func_001B4380(0x80808080);
            func_001B4320(0x40, 0x6C);
            func_001B43C0(FIELD(F2_func_001C1DC0(), u8 *, 4));
            func_001B4300(0x14);
            if (FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 4) + (u8 *)arg1), s32, 0xAC5C) == 0) {
                func_001B4320(0x90, 0xEA);
                func_001B43C0(FIELD(F2_func_001C1DC0(), u8 *, 8));
            } else {
                var_s2_4 = FIELD(arg1, s32, 0xACE8);
                var_s1_4 = 0x90;
loop_43:
                temp_a1_2 = FIELD(((u8 *)(u8 *)arg1 + (FIELD(arg1, s32, 0x264) * 4)), s32, 0xBC);
                if (var_s2_4 >= FIELD(((u8 *)(u8 *)arg1 + (temp_a1_2 * 4)), s32, 0xAC5C)) {
                    return;
                }
                if ((var_s2_4 - FIELD(arg1, s32, 0xACE8)) < 0xC) {
                    temp_s3 = FIELD(((u8 *)(u8 *)arg1 + (temp_a1_2 * 0xF0) + (var_s2_4 * 4)), s32, 0x8B8C);
                    if (temp_s3 != -1) {
                        func_001B4320(0x90, var_s1_4);
                        func_001B43C0((u8 *)func_001C02F0(temp_s3));
                        var_s1_4 += 0x14;
                        var_s2_4 += 1;
                        goto loop_43;
                    }
                }
            }
        }
    } else {
        var_a3 = 0;
loop_51:
        if (var_v1 < 8) {
            if (FIELD(((u8 *)(u8 *)arg1 + (var_v1 * 4)), s32, 0x7A14) >= 2) {
                var_a3 = 1;
            } else {
                var_v1 += 1;
                goto loop_51;
            }
        }
        if (F2_func_00552060((s32)arg1) >= 2) {
            var_a3 = 1;
        }
        var_v1_2 = (u8 *)(u8 *)arg1 + 0x34E8;
        if (*D_002F88B6 == 0) {
            var_a1 = F2_D_00569FB4;
        } else if (var_a3 == 0) {
            var_a1 = (u8 *) F2_D_00569FA0;
        } else {
            var_a1 = (u8 *) F2_D_00569FAA;
        }
        var_a0 = 0;
        do {
            temp_v0_2 = FIELD(var_a1, s16, 0);
            if (temp_v0_2 == 0) {
                FIELD(var_v1_2, s16, 2) = 0;
            } else {
                FIELD(var_v1_2, s16, 0x3C) = temp_v0_2;
            }
            var_a0 += 1;
            var_v1_2 = (u8 *)((u8 *)var_v1_2 + 0x48);
            var_a1 += 2;
        } while (var_a0 < 5);
        if ((FIELD(arg1, s32, 0x28) == 1) || (FIELD(arg1, s8, 9) < 3)) {
            if (FIELD(arg1, s8, 9) == 0) {
                goto block_68;
            }
            FIELD(arg1, s16, 0x32F2) = 0;
            var_v1_3 = (u8 *)(u8 *)arg1 + 0x2D98;
            var_a0_2 = 0;
            do {
                var_a0_2 += 1;
                FIELD(var_v1_3, s16, 2) = 0;
                var_v1_3 = (u8 *)((u8 *)var_v1_3 + 0x48);
            } while (var_a0_2 < 9);
            var_v0 = (u8 *)(u8 *)arg1 + 0x3020;
            var_v1_4 = 0;
            do {
                FIELD(var_v0, s16, 0x3C) = (s16)((s16)(s64)(s32)FIELD(((u8 *)(u8 *)arg1 + (var_v1_4 * 4)), f32, 0x786C) - 0x23);
                FIELD(var_v0, s16, 2) = 1;
                if (FIELD(var_v0, s16, 0x3C) >= 0x2A8) {
                    FIELD(var_v0, s16, 2) = 0;
                }
                if (FIELD(var_v0, s16, 0x3C) < -0x27) {
                    FIELD(var_v0, s16, 2) = 0;
                }
                var_a1_2 = var_v1_4 - 2;
                if (FIELD(arg1, s8, 9) == 2) {
                    goto block_84;
                }
                if (var_a1_2 < 0) {
                    var_a1_2 += 8;
                }
                if (var_a1_2 == FIELD(arg0, u8, 0xC)) {
                    FIELD(var_v0, s32, 0x44) = 0xFF000000;
                    temp_a1_3 = FIELD(arg0, u8, 0xC);
                    if ((s32)temp_a1_3 < 9) {
                        FIELD(((u8 *)(u8 *)arg1 + (temp_a1_3 * 0x48)), s16, 0x2D9A) = 1;
                    }
                } else {
block_84:
                    FIELD(var_v0, s32, 0x44) = 0xFF000000;
                }
                var_v1_4 += 1;
                var_v0 = (u8 *)((u8 *)var_v0 + 0x48);
            } while (var_v1_4 < 8);
            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x2D98, 0x37);
            func_001B4340(-2);
            func_001B4370(0);
            var_s2_5 = F2_D_00568C20;
            temp_v0_3 = F2_func_005553D0((s32)arg1, (s32)FIELD(arg0, u8, 0xC), (s32)FIELD(arg0, u8, 0xD));
            if (temp_v0_3 != -1) {
                var_s5 = 0;
                do {
                    temp_s4 = FIELD(var_s2_5, s16, 0);
                    temp_s3_2 = FIELD(var_s2_5, s16, 2);
                    temp_a0_2 = FIELD(var_s2_5, s16, 4);
                    var_s2_5 += 6;
                    func_001B4300((s32)temp_a0_2);
                    temp_s7 = (s8 **)F2_func_001C1CE0();
                    if (var_s5 == 0) {
                        func_001B4380(0x80000000);
                        func_001B4320(temp_s4 + 2, temp_s3_2 + 2);
                        func_001B43C0((u8 *)F2_func_001C1800(temp_v0_3));
                        func_001B4380(0x80808080);
                        func_001B4320((s32)temp_s4, (s32)temp_s3_2);
                        func_001B43C0((u8 *)F2_func_001C1800(temp_v0_3));
                    }
                    func_001B4380(0x80000000);
                    func_001B4320(temp_s4 + 2, temp_s3_2 + 2);
                    temp_v0_4 = &temp_s7[var_s5];
                    func_001B43C0(FIELD(temp_v0_4, u8 *, 0xC8));
                    func_001B4380(0x80808080);
                    func_001B4320((s32)temp_s4, (s32)temp_s3_2);
                    func_001B43C0(FIELD(temp_v0_4, u8 *, 0xC8));
                    var_s5 += 1;
                } while (var_s5 < 5);
            }
            FIELD(arg1, s16, 0x480A) = 1;
            FIELD(arg1, s16, 0x48E2) = 1;
            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x4808, 1);
            FIELD(arg1, s16, 0x490A) = (s16)FIELD(arg1, s16, 0x8734);
            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x48E0, 1);
            FIELD(arg1, s16, 0x4852) = 1;
            func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x4850, 1);
            func_001AE9C0(0x6C, 0);
            if ((FIELD(arg1, s8, 9) != 2) && (*D_002F88B6 != 0)) {
                temp_s2 = F2_func_005553D0((s32)arg1, (s32)FIELD(arg0, u8, 0xC), (s32)FIELD(arg0, u8, 0xD));
                if (FIELD(((FIELD(arg0, u8, 0xC) * 4) + (u8 *)arg1), s32, 0x8B40) >= 2) {
                    func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x3D10, 2);
                }
                temp_s1_2 = F2_D_002496A8;
                temp_s0 = F2_D_002496AA;
                temp_v0_5 = 0x48 - (F2_func_001B6150(F2_func_001C1800(temp_s2)) * 9);
                func_001B4320(temp_s1_2 - 9 + ((temp_v0_5 < 0) ? (s32)(temp_v0_5 + 1) >> 1 : temp_v0_5 >> 1), (s32)temp_s0);
                func_001B4300(0x12);
                func_001B43C0((u8 *)F2_func_001C1800(temp_s2));
            }
            return;
        }
block_68:
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x3338, 1);
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x3380, 1);
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x33C8, 1);
        func_00548A00(arg1, (u8 *)(u8 *)arg1 + 0x3410, 1);
    }
}


s32 F2_func_00555E70(u8 *arg0, u8 *arg1) {
    s32 temp_a3;
    u8 temp_a1;
    u8 temp_v0;

    u8 var_a4;

    temp_a3 = FIELD(arg1, s32, 0x790C);
    FIELD(arg0, s8, 0xD) = 0;
    var_a4 = FIELD(arg0, u8, 0xC);
    if (var_a4 == 9) {
        return 0;
    }
    if ((var_a4 == 8) && (F2_func_00552060((s32)arg1) == 0)) {
        return 0;
    }
    if ((var_a4 != *F2_D_00308078) || (*F2_D_00308080 != 0)) {
        if (var_a4 == *F2_D_00308088) {
            if ((*F2_D_0030808C == 0) && (F2_D_00308075 != 0)) {
                goto block_10;
            }
            if (FIELD(arg1, s32, 0xACF4) != 0) {
                if (var_a4 == 6) {
                    func_00545A70(arg1);
                    func_001B6EF0(5);
                    FIELD(arg1, s8, 0xB) = 0;
                    F2_func_0055B3B0(arg0, (s32)arg1);
                    FIELD(arg1, s32, 0x14) = 8;
                    FIELD(arg1, s32, 0x7910) = 0;
                    return 1;
                }
                return 0;
            }
            
            return 0;
        }
        if (FIELD(arg1, s32, 0xACF4) != 0) {
            if (var_a4 == 6) {
                func_00545A70(arg1);
                func_001B6EF0(5);
                FIELD(arg1, s8, 0xB) = 0;
                F2_func_0055B3B0(arg0, (s32)arg1);
                FIELD(arg1, s32, 0x14) = 8;
                FIELD(arg1, s32, 0x7910) = 0;
                return 1;
            }
            return 0;
        }

        return 0;
    }
block_10:
    temp_a1 = var_a4;
loop_11:
    if (FIELD(arg1, s8, 0xA) == 0) {
        var_a4 += 1;
        if ((temp_a3 - 1) < (s32)var_a4) {
            var_a4 = 0;
        }
    } else {
        var_a4 -= 1;
        if ((s32)var_a4 < 0) {
            var_a4 = temp_a3 - 1;
        }
    }
    if (temp_a1 == var_a4) {
        return 0;
    }
    temp_v0 = FIELD(arg0, u8, 0xC);
    if (var_a4 != temp_v0) {
        if (var_a4 != temp_v0) {
            func_00545A70(arg1);
            func_001B6EF0(5);
            FIELD(arg1, s8, 0xB) = 0;
            F2_func_0055B3B0(arg0, (s32)arg1);
            FIELD(arg1, s32, 0x14) = 8;
            FIELD(arg1, s32, 0x7910) = 0;
            return 1;
        }
        return 0;
    }
    goto loop_11;
}


void F2_func_00556020(u8 *arg0, s32 arg1) {
    u8 *var_at;

    F2_func_00552160(arg0);
    switch (arg1) {
    case 0:
        FIELD(arg0, s32, 0xACF4) = 0;
        if (*D_002F88B6 == 0) {
            FIELD(arg0, s32, 0x790C) = 8;
            var_at = (u8 *)(u8 *)arg0 + 0x10000;
            goto block_10;
        }
        FIELD(arg0, s32, 0x790C) = 8;
        if (F2_func_00552060((s32)arg0) != 0) {
            FIELD(arg0, s32, 0x8B80) = (s32)FIELD(arg0, s32, 0x790C);
            FIELD(arg0, s32, 0x790C) += 1;
        } else {
            var_at = (u8 *)(u8 *)arg0 + 0x10000;
block_10:
            FIELD(var_at, s32, -0x7480) = -1;
        }
        break;
    case 1:
        if (*F2_D_0030808C == 0x5B) {
            FIELD(arg0, s32, 0xACF4) = 0;
        }
        if (*F2_D_00308080 != 0) {
            F2_func_00558FB0((s32)arg0, (s32) *F2_D_00308078, 0, F2_func_005553F0((s32)arg0, (s32) *F2_D_00308080));
        }
        if (FIELD(arg0, s32, 0xACF4) != 0) {
            F2_func_00558FB0((s32)arg0, 6, 0, F2_func_005553F0((s32)arg0, 0x5B));
        }
    default:
block_27:
        if (*D_002F88B6 != 0) {
            FIELD(arg0, s32, 0x790C) = 8;
            if (F2_func_00552060((s32)arg0) != 0) {
                FIELD(arg0, s32, 0x8B80) = (s32)FIELD(arg0, s32, 0x790C);
                FIELD(arg0, s32, 0x790C) += 1;
            } else {
                FIELD(arg0, s32, 0x8B80) = -1;
            }
            if (FIELD(arg0, s32, 0x759C) != 0) {
                FIELD(arg0, s32, 0x790C) += 1;
                return;
            }
        } else {
            FIELD(arg0, s32, 0x790C) = 8;
            FIELD(arg0, s32, 0x8B80) = -1;
        }
        break;
    case 3:
    case 2:
        if (F2_D_0030808E == 0x5B) {
            FIELD(arg0, s32, 0xACF4) = 0;
        }
        if (*F2_D_00308080 != 0) {
            F2_func_00558FB0((s32)arg0, (s32) *F2_D_00308078, 0, F2_func_005553F0((s32)arg0, (s32) *F2_D_00308080));
        }
        if (*F2_D_0030808C != 0) {
            F2_func_00558FB0((s32)arg0, (s32) *F2_D_00308088, 0, F2_func_005553F0((s32)arg0, (s32) *F2_D_0030808C));
        }
        if (FIELD(arg0, s32, 0xACF4) != 0) {
            F2_func_00558FB0((s32)arg0, 6, 0, F2_func_005553F0((s32)arg0, 0x5B));
        }
        goto block_27;
        break;
    }
}


void F2_func_00557110(void) {
    u8 frame[0xE0];
    s16 *var_a1;
    s16 *var_a1_2;
    s16 *var_a1_3;
    s16 *var_a1_4;
    s16 *var_a1_5;
    s16 *var_a1_6;
    s16 *var_a1_7;
    s16 *var_a1_8;
    s16 *var_a1_9;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_6;
    s32 var_a0_7;
    s32 var_a0_8;
    s32 var_a0_9;
    s32 var_a3;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4_2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v1;
    s8 **temp_s2;
    s8 **temp_s3;
    u8 *temp_a1_2;
    u8 *var_s6;
    u8 temp_a0;
    u8 *temp_a1;
    u8 *temp_s1;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a2_3;
    u8 *var_a2_4;
    u8 *var_a2_5;
    u8 *var_a2_6;
    u8 *var_a2_7;
    u8 *var_a2_8;
    u8 *var_a2_9;
    u8 *var_s2_2;

    u8 *var_s4;

    var_a3 = 0;
    temp_s0 = F2_D_0024B080;
    temp_s1 = FIELD(temp_s0, u8 *, 4);
    var_v0 = 0 * 4;
    do {
        temp_a1 = (u8 *)(temp_s0 + var_v0);
        if (FIELD(temp_a1, s32, 0x7A34) == 1) {
            temp_f2 = FIELD(temp_a1, f32, 0x7A54);
            if (temp_f2 < 1.0f) {
                temp_f0 = temp_f2 + F2_D_002491B0;
                FIELD(temp_a1, f32, 0x7A54) = temp_f0;
                if (!(temp_f0 < 1.0f)) {
                    FIELD(temp_a1, f32, 0x7A54) = 1.0f;
                }
            }
        }
        if (FIELD(temp_a1, s32, 0x7A34) == 2) {
            temp_f2_2 = FIELD(temp_a1, f32, 0x7A54);
            if (!(temp_f2_2 <= 0.0f)) {
                temp_f0_2 = temp_f2_2 - F2_D_002491B0;
                FIELD(temp_a1, f32, 0x7A54) = temp_f0_2;
                if (temp_f0_2 <= 0.0f) {
                    FIELD(temp_a1, f32, 0x7A54) = 0.0f;
                }
            }
        }
        var_a3 += 1;
        var_v0 = var_a3 * 4;
    } while (var_a3 < 8);
    FIELD(temp_s0, s32, 0x7A74) -= 1;
    temp_v0 = FIELD(temp_s0, s32, 0x7A74);
    var_s4 = (u8 *)(temp_s0 + 0x5198);
    if (temp_v0 < 0) {
        FIELD(temp_s0, s32, 0x7A74) = (s32)(temp_v0 + 0x20);
    }
    var_s2 = 0;
    do {
        if (((*F2_D_00308080 == 0) || (var_s2 != 0)) && (FIELD(var_s4, s16, 2) != 0)) {
            if (var_s2 == 0) {
                var_a1 = (s16 *)(frame + 0x90);
                var_a0 = 9;
                var_a2 = var_s4;
                do {
                    var_a0 -= 1;
                    temp_v0_2 = FIELD(var_a2, s32, 4);
                    FIELD(var_a1, s32, 0) = (s32)FIELD(var_a2, s32, 0);
                    var_a2 = (u8 *)((u8 *)var_a2 + 8);
                    FIELD(var_a1, s32, 4) = temp_v0_2;
                    var_a1 = (s16 *)((u8 *)var_a1 + 8);
                } while (var_a0 > 0);
                FIELD(frame, s32, 0xC0) += *F2_D_00308078;
                func_00548A00((u8 *) temp_s0, (frame + 0x90), 1);
            } else {
                func_00548A00((u8 *) temp_s0, var_s4, 1);
            }
        }
        var_s2 += 1;
        var_s4 = (u8 *)((u8 *)var_s4 + 0x48);
    } while (var_s2 < 5);
    var_s2_2 = (u8 *)(temp_s0 + 0x5588);
    var_s6 = F2_D_00569CBC;
    var_s3 = 0xE;
    do {
        temp_v1 = var_s3 - 0xE;
        temp_a1_2 = var_s6;
        if ((temp_v1 == 1) || (temp_v1 == 2)) {
            var_s6 = temp_a1_2 + 0x14;
            F2_func_005518F0(var_s2_2, temp_a1_2, -1);
            var_a1_2 = (s16 *)(frame + 0x90);
            var_a0_2 = 9;
            var_a2_2 = var_s2_2;
            do {
                var_a0_2 -= 1;
                temp_v0_3 = FIELD(var_a2_2, s32, 4);
                FIELD(var_a1_2, s32, 0) = (s32)FIELD(var_a2_2, s32, 0);
                var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
                FIELD(var_a1_2, s32, 4) = temp_v0_3;
                var_a1_2 = (s16 *)((u8 *)var_a1_2 + 8);
            } while (var_a0_2 > 0);
            FIELD(frame, s16, 0x92) = 1;
            temp_f1 = 255.0f * FIELD((temp_s0 + (var_s3 * 4)), f32, 0x7A1C);
            if (!(temp_f1 >= 2.1474836e9f)) {
                var_v1 = (s32)temp_f1;
            } else {
                var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
            }
            FIELD(frame, s32, 0xD4) = (var_v1 << 0x18) | 0xFFFFFF;
        } else {
            var_a1_3 = (s16 *)(frame + 0x90);
            var_a0_3 = 9;
            var_a2_3 = var_s2_2;
            do {
                var_a0_3 -= 1;
                temp_v0_4 = FIELD(var_a2_3, s32, 4);
                FIELD(var_a1_3, s32, 0) = (s32)FIELD(var_a2_3, s32, 0);
                var_a2_3 = (u8 *)((u8 *)var_a2_3 + 8);
                FIELD(var_a1_3, s32, 4) = temp_v0_4;
                var_a1_3 = (s16 *)((u8 *)var_a1_3 + 8);
            } while (var_a0_3 > 0);
            FIELD(frame, s16, 0x92) = 1;
            FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD((temp_s0 + (var_s3 * 4)), f32, 0x7A1C));
        }
        func_00548A00((u8 *) temp_s0, (frame + 0x90), 1);
        var_s3 += 1;
        var_s2_2 = (u8 *)((u8 *)var_s2_2 + 0x48);
    } while (var_s3 < 0x11);
    var_a2_4 = (u8 *)(temp_s0 + 0x56F0);
    if (FIELD(temp_s0, s8, 9) == 5) {
        var_a2_5 = (u8 *)(temp_s0 + 0x53D8);
        var_a1_4 = (s16 *)(frame + 0x90);
        var_a0_4 = 9;
        do {
            var_a0_4 -= 1;
            temp_v0_5 = FIELD(var_a2_5, s32, 4);
            FIELD(var_a1_4, s32, 0) = (s32)FIELD(var_a2_5, s32, 0);
            var_a2_5 = (u8 *)((u8 *)var_a2_5 + 8);
            FIELD(var_a1_4, s32, 4) = temp_v0_5;
            var_a1_4 = (s16 *)((u8 *)var_a1_4 + 8);
        } while (var_a0_4 > 0);
        FIELD(frame, s16, 0x92) = 1;
        FIELD(frame, s16, 0xCE) = FIELD(((FIELD(temp_s1, u8, 0xE) * 0x90) + temp_s0), s16, 0x572E) + 4;
        FIELD(frame, s32, 0xD4) = 0xFF804000;
        FIELD(frame, s32, 0xC4) = 1;
        FIELD(frame, s16, 0xB8) = (s16)FIELD(temp_s0, s32, 0x7A74);
        func_00548A00((u8 *) temp_s0, (frame + 0x90), 1);
        var_a2_4 = (u8 *)(temp_s0 + 0x56F0);
    }
    var_a1_5 = (s16 *)(frame + 0x90);
    var_a0_5 = 9;
    do {
        var_a0_5 -= 1;
        temp_v0_6 = FIELD(var_a2_4, s32, 4);
        FIELD(var_a1_5, s32, 0) = (s32)FIELD(var_a2_4, s32, 0);
        var_a2_4 = (u8 *)((u8 *)var_a2_4 + 8);
        FIELD(var_a1_5, s32, 4) = temp_v0_6;
        var_a1_5 = (s16 *)((u8 *)var_a1_5 + 8);
    } while (var_a0_5 > 0);
    FIELD(frame, s16, 0x92) = 1;
    FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD(temp_s0, f32, 0x7A60));
    func_00548A00((u8 *) temp_s0, (frame + 0x90), 1);
    var_a2_6 = (u8 *)(temp_s0 + 0x5780);
    var_a1_6 = (s16 *)(frame + 0x90);
    var_a0_6 = 9;
    do {
        var_a0_6 -= 1;
        temp_v0_7 = FIELD(var_a2_6, s32, 4);
        FIELD(var_a1_6, s32, 0) = (s32)FIELD(var_a2_6, s32, 0);
        var_a2_6 = (u8 *)((u8 *)var_a2_6 + 8);
        FIELD(var_a1_6, s32, 4) = temp_v0_7;
        var_a1_6 = (s16 *)((u8 *)var_a1_6 + 8);
    } while (var_a0_6 > 0);
    FIELD(frame, s16, 0x92) = 1;
    FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD(temp_s0, f32, 0x7A64));
    func_00548A00((u8 *) temp_s0, (frame + 0x90), 1);
    var_a2_7 = (u8 *)(temp_s0 + 0x5810);
    var_a1_7 = (s16 *)(frame + 0x90);
    var_a0_7 = 9;
    do {
        var_a0_7 -= 1;
        temp_v0_8 = FIELD(var_a2_7, s32, 4);
        FIELD(var_a1_7, s32, 0) = (s32)FIELD(var_a2_7, s32, 0);
        var_a2_7 = (u8 *)((u8 *)var_a2_7 + 8);
        FIELD(var_a1_7, s32, 4) = temp_v0_8;
        var_a1_7 = (s16 *)((u8 *)var_a1_7 + 8);
    } while (var_a0_7 > 0);
    FIELD(frame, s16, 0x92) = 1;
    FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD(temp_s0, f32, 0x7A68));
    func_00548A00((u8 *) temp_s0, (frame + 0x90), 1);
    var_a2_8 = (u8 *)(temp_s0 + 0x58A0);
    var_a1_8 = (s16 *)(frame + 0x90);
    var_a0_8 = 9;
    do {
        var_a0_8 -= 1;
        temp_v0_9 = FIELD(var_a2_8, s32, 4);
        FIELD(var_a1_8, s32, 0) = (s32)FIELD(var_a2_8, s32, 0);
        var_a2_8 = (u8 *)((u8 *)var_a2_8 + 8);
        FIELD(var_a1_8, s32, 4) = temp_v0_9;
        var_a1_8 = (s16 *)((u8 *)var_a1_8 + 8);
    } while (var_a0_8 > 0);
    FIELD(frame, s16, 0x92) = 1;
    FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD(temp_s0, f32, 0x7A6C));
    func_00548A00((u8 *) temp_s0, (frame + 0x90), 1);
    var_a2_9 = (u8 *)(temp_s0 + 0x5420);
    if (FIELD(temp_s0, s8, 9) == 5) {
        var_a1_9 = (s16 *)(frame + 0x90);
        var_a0_9 = 9;
        do {
            var_a0_9 -= 1;
            temp_v0_10 = FIELD(var_a2_9, s32, 4);
            FIELD(var_a1_9, s32, 0) = (s32)FIELD(var_a2_9, s32, 0);
            var_a2_9 = (u8 *)((u8 *)var_a2_9 + 8);
            FIELD(var_a1_9, s32, 4) = temp_v0_10;
            var_a1_9 = (s16 *)((u8 *)var_a1_9 + 8);
        } while (var_a0_9 > 0);
        FIELD(frame, s16, 0x92) = 1;
        FIELD(frame, s16, 0xCE) = FIELD(((FIELD(temp_s1, u8, 0xE) * 0x90) + temp_s0), s16, 0x572E);
        func_00548A00((u8 *) temp_s0, (frame + 0x90), 1);
    }
    temp_s3 = (s8 **)F2_func_001C1D00();
    if (FIELD(temp_s0, s8, 9) == 5) {
        func_001B4340(-2);
        func_001B4370(0);
        func_001B4300(0x18);
        func_001B4380(0x80808080);
        var_s4_2 = 0xB0;
        var_s0 = 0;
loop_61:
        temp_a0 = FIELD(temp_s1, u8, 0xF);
        if (var_s0 < (s32)temp_a0) {
            var_v0_2 = var_s0 * 4;
            if (var_s0 == (temp_a0 - 1)) {
                if ((temp_a0 == 3) && (F2_D_00311D55 & 8)) {
                    var_s0 += 1;
                }
                var_v0_2 = var_s0 * 4;
            }
            temp_s2 = (s8 **)((u8 *)temp_s3 + var_v0_2);
            temp_v1_2 = 0x100 - (F2_func_001B6150((char *)(*temp_s2)) * 0xC);
            func_001B4320(((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 1) >> 1 : temp_v1_2 >> 1) + 0x38, var_s4_2 + 6);
            func_001B43C0((u8 *) *temp_s2);
            var_s4_2 += 0x30;
            var_s0 += 1;
            goto loop_61;
        }
    }
}


void F2_func_005577A0(u8 *arg0, u8 *arg1) {
    s32 temp_a0_5;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_9;
    s32 var_a0;
    s32 var_v1;
    s32 var_v1_2;
    u16 temp_a0_2;
    u16 temp_a0_4;
    u8 temp_a0_3;
    u8 temp_v1_6;
    u8 *temp_a0;
    u8 *var_a1;

    switch (FIELD(arg1, s8, 9)) {
    case 0:
        FIELD(arg1, s32, 0x28) = 0;
        FIELD(arg0, u8, 0xE) = 1;
        FIELD(arg0, u8, 0xF) = 2;
        if (F2_func_005516E0(2) != 0) {
            FIELD(arg0, u8, 0xF) += 1;
        }
        var_a1 = (u8 *)(u8 *)arg1 + 0x5198;
        if (F2_func_005516E0(3) != 0) {
            FIELD(arg0, u8, 0xF) += 1;
            var_a1 = (u8 *)(u8 *)arg1 + 0x5198;
        }
        var_a0 = 0;
        do {
            var_a0 += 1;
            FIELD(var_a1, s16, 2) = 1;
            var_a1 = (u8 *)((u8 *)var_a1 + 0x48);
        } while (var_a0 < 8);
        var_v1 = 0;
        do {
            temp_a0 = (u8 *)(u8 *)arg1 + (var_v1 * 4);
            var_v1 += 1;
            FIELD(temp_a0, s32, 0x7A34) = 0;
            FIELD(temp_a0, s32, 0x7A54) = 0;
        } while (var_v1 < 8);
        FIELD(arg1, s32, 0x7A34) = 1;
        FIELD(arg1, s32, 0x24) = 3;
        FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        func_001AECB0((s32)F2_func_00554870);
        func_001AEC40((s32)F2_func_00557110);
        break;
    case 1:
        temp_v1_2 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_2;
        if (temp_v1_2 == 0) {
            FIELD(arg1, s32, 0x7A40) = 1;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            FIELD(arg1, s32, 0xACF8) = 0;
            return;
        }
        break;
    case 2:
        temp_v1_3 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_3;
        if (temp_v1_3 == 0) {
            FIELD(arg1, s32, 0x7A44) = 1;
            FIELD(arg1, s32, 0x7A38) = 1;
            FIELD(arg1, s32, 0x7A3C) = 1;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            if ((s32)FIELD(arg0, u8, 0xF) < 3) {
                FIELD(arg1, s8, 9) = 5;
            }
        }
        break;
    case 3:
        temp_v1_4 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_4;
        if (temp_v1_4 == 0) {
            FIELD(arg1, s32, 0x7A48) = 1;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            if ((s32)FIELD(arg0, u8, 0xF) < 4) {
                FIELD(arg1, s8, 9) = 5;
            }
        }
        break;
    case 4:
        temp_v1_5 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_5;
        if (temp_v1_5 == 0) {
            FIELD(arg1, s32, 0x7A4C) = 1;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 5:
        temp_a0_2 = FIELD(arg1, u16, 0x10);
        var_v1_2 = temp_a0_2 & 2;
        if (temp_a0_2 & 1) {
            temp_v1_6 = FIELD(arg0, u8, 0xE);
            if (temp_v1_6 != 0) {
                FIELD(arg0, u8, 0xE) = (u8)(temp_v1_6 - 1);
                func_001B6EF0(2);
                return;
            }
            var_v1_2 = temp_a0_2 & 2;
            goto block_25;
        }
block_25:
        if (var_v1_2 != 0) {
            temp_a0_3 = FIELD(arg0, u8, 0xE);
            if (temp_a0_3 != (FIELD(arg0, u8, 0xF) - 1)) {
                FIELD(arg0, u8, 0xE) = (u8)(temp_a0_3 + 1);
                func_001B6EF0(2);
                return;
            }
        }
        temp_a0_4 = FIELD(arg1, u16, 0xE);
        if (temp_a0_4 & 0x20) {
            func_001B6EF0(4);
            switch (FIELD(arg0, u8, 0xF)) {
            case 2:
                FIELD(arg1, s32, 0x7A44) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 8;
                return;
            case 3:
                FIELD(arg1, s32, 0x7A48) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 7;
                return;
            default:
                FIELD(arg1, s32, 0x7A4C) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
                return;
            }
        } else if (temp_a0_4 & 0x10) {
            func_001B6EF0(1);
            FIELD(arg1, s32, 0x28) = 1;
            switch (FIELD(arg0, u8, 0xF)) {
            case 2:
                FIELD(arg1, s32, 0x7A44) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 8;
                return;
            case 3:
                FIELD(arg1, s32, 0x7A48) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 7;
                return;
            default:
                FIELD(arg1, s32, 0x7A4C) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            }
        }
        break;
    case 6:
        temp_v1_9 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_9;
        if (temp_v1_9 == 0) {
            FIELD(arg1, s32, 0x7A48) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 7:
        temp_v1_10 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_10;
        if (temp_v1_10 == 0) {
            FIELD(arg1, s32, 0x7A44) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 8:
        temp_v1_11 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_11;
        if (temp_v1_11 == 0) {
            FIELD(arg1, s32, 0x7A40) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 9:
        temp_v1_12 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_12;
        if (temp_v1_12 == 0) {
            FIELD(arg1, s32, 0x7A34) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 0xA:
        temp_v1_13 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_13;
        if (temp_v1_13 == 0) {
            if (FIELD(arg1, s32, 0x28) != 0) {
                if (F2_D_00308075 == 0) {
                    FIELD(arg1, s32, 0x7A78) = 1;
                    func_00544310(arg1);
                    return;
                }
                if (F2_D_00308075 == 2) {
                    FIELD(arg1, s32, 0x7A80) = 1;
                } else {
                    FIELD(arg1, s32, 0x7A7C) = 1;
                }
                func_00544330(arg1);
                return;
            }
            F2_D_00308072 = FIELD(arg0, u8, 0xE);
            if (FIELD(arg0, u8, 0xE) == 2) {
                if ((FIELD(arg0, u8, 0xF) == 3) && (F2_D_00311D55 & 8)) {
                    F2_D_00308072 += 1;
                }
            }
            temp_a0_5 = FIELD(arg1, s32, 0xACEC);
            if ((temp_a0_5 == 0) && (FIELD(arg1, s32, 0xACF0) == 0)) {
                func_001AD680(0, 0, 0x1C);
                FIELD(arg1, s32, 0x24) = 0x14;
                func_001BA7A0(7);
                FIELD(arg1, s8, 9) = 0xB;
                return;
            }
            if (temp_a0_5 != 0) {
                F2_func_00552BD0(arg1);
                return;
            }
            F2_func_00552BF0(arg1);
        }
        break;
    case 0xB:
        temp_v1_14 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_14;
        if (temp_v1_14 == 0) {
            func_001AECB0((s32)F2_func_00557110);
            func_00349E20();
            FIELD(arg1, s32, 0x24) = 5;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 0xC:
        temp_v1_15 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_15;
        if (temp_v1_15 == 0) {
            F2_func_00552C10(arg0);
        }
        break;
    }
}


void F2_func_00557DC0(void) {
    u8 frame[0xE0];
    s16 *var_a1;
    s16 *var_a1_2;
    s16 *var_a1_3;
    s16 *var_a1_4;
    s16 *var_a1_5;
    s16 *var_a1_6;
    s16 *var_a1_7;
    s16 *var_a1_8;
    s16 *var_a1_9;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_5;
    s32 var_a0_6;
    s32 var_a0_7;
    s32 var_a0_8;
    s32 var_a0_9;
    s32 var_a3;
    s32 var_s0;
    s32 var_s0_3;
    s32 var_s1;
    s32 var_s2_2;
    s32 var_v0;
    s32 var_v1;
    s8 *temp_v0_11;
    u8 *temp_a1_2;
    u8 *var_s5;
    u8 *temp_a1;
    u8 *temp_s6;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a2_3;
    u8 *var_a2_4;
    u8 *var_a2_5;
    u8 *var_a2_6;
    u8 *var_a2_7;
    u8 *var_a2_8;
    u8 *var_a2_9;
    u8 *var_s0_2;

    u8 *var_s2;

    var_a3 = 0;
    temp_s4 = F2_D_0024B080;
    temp_s6 = FIELD(temp_s4, u8 *, 4);
    var_v0 = 0 * 4;
    do {
        temp_a1 = (u8 *)(temp_s4 + var_v0);
        if (FIELD(temp_a1, s32, 0x7A34) == 1) {
            temp_f2 = FIELD(temp_a1, f32, 0x7A54);
            if (temp_f2 < 1.0f) {
                temp_f0 = temp_f2 + F2_D_002491B0;
                FIELD(temp_a1, f32, 0x7A54) = temp_f0;
                if (!(temp_f0 < 1.0f)) {
                    FIELD(temp_a1, f32, 0x7A54) = 1.0f;
                }
            }
        }
        if (FIELD(temp_a1, s32, 0x7A34) == 2) {
            temp_f2_2 = FIELD(temp_a1, f32, 0x7A54);
            if (!(temp_f2_2 <= 0.0f)) {
                temp_f0_2 = temp_f2_2 - F2_D_002491B0;
                FIELD(temp_a1, f32, 0x7A54) = temp_f0_2;
                if (temp_f0_2 <= 0.0f) {
                    FIELD(temp_a1, f32, 0x7A54) = 0.0f;
                }
            }
        }
        var_a3 += 1;
        var_v0 = var_a3 * 4;
    } while (var_a3 < 8);
    FIELD(temp_s4, s32, 0x7A74) -= 1;
    temp_v0 = FIELD(temp_s4, s32, 0x7A74);
    var_s2 = (u8 *)(temp_s4 + 0x5198);
    if (temp_v0 < 0) {
        FIELD(temp_s4, s32, 0x7A74) = (s32)(temp_v0 + 0x20);
    }
    var_s0 = 0;
    do {
        if (((*F2_D_00308080 == 0) || (var_s0 != 0)) && (FIELD(var_s2, s16, 2) != 0)) {
            if (var_s0 == 0) {
                var_a1 = (s16 *)(frame + 0x90);
                var_a0 = 9;
                var_a2 = var_s2;
                do {
                    var_a0 -= 1;
                    temp_v0_2 = FIELD(var_a2, s32, 4);
                    FIELD(var_a1, s32, 0) = (s32)FIELD(var_a2, s32, 0);
                    var_a2 = (u8 *)((u8 *)var_a2 + 8);
                    FIELD(var_a1, s32, 4) = temp_v0_2;
                    var_a1 = (s16 *)((u8 *)var_a1 + 8);
                } while (var_a0 > 0);
                FIELD(frame, s32, 0xC0) += *F2_D_00308078;
                func_00548A00((u8 *) temp_s4, (frame + 0x90), 1);
            } else {
                func_00548A00((u8 *) temp_s4, var_s2, 1);
            }
        }
        var_s0 += 1;
        var_s2 = (u8 *)((u8 *)var_s2 + 0x48);
    } while (var_s0 < 5);
    var_s0_2 = (u8 *)(temp_s4 + 0x5588);
    if (FIELD(temp_s4, s8, 8) == 0xC) {
        var_s5 = F2_D_00569DAC;
    } else {
        var_s5 = F2_D_00569DD4;
    }
    var_s1 = 0xE;
    do {
        temp_v1 = var_s1 - 0xE;
        temp_a1_2 = var_s5;
        if ((temp_v1 == 1) || (temp_v1 == 2)) {
            var_s5 = temp_a1_2 + 0x14;
            F2_func_005518F0(var_s0_2, temp_a1_2, -1);
            var_a1_2 = (s16 *)(frame + 0x90);
            var_a0_2 = 9;
            var_a2_2 = var_s0_2;
            do {
                var_a0_2 -= 1;
                temp_v0_3 = FIELD(var_a2_2, s32, 4);
                FIELD(var_a1_2, s32, 0) = (s32)FIELD(var_a2_2, s32, 0);
                var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
                FIELD(var_a1_2, s32, 4) = temp_v0_3;
                var_a1_2 = (s16 *)((u8 *)var_a1_2 + 8);
            } while (var_a0_2 > 0);
            FIELD(frame, s16, 0x92) = 1;
            temp_f1 = 255.0f * FIELD((temp_s4 + (var_s1 * 4)), f32, 0x7A1C);
            if (!(temp_f1 >= 2.1474836e9f)) {
                var_v1 = (s32)temp_f1;
            } else {
                var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
            }
            FIELD(frame, s32, 0xD4) = (var_v1 << 0x18) | 0xFFFFFF;
        } else {
            var_a1_3 = (s16 *)(frame + 0x90);
            var_a0_3 = 9;
            var_a2_3 = var_s0_2;
            do {
                var_a0_3 -= 1;
                temp_v0_4 = FIELD(var_a2_3, s32, 4);
                FIELD(var_a1_3, s32, 0) = (s32)FIELD(var_a2_3, s32, 0);
                var_a2_3 = (u8 *)((u8 *)var_a2_3 + 8);
                FIELD(var_a1_3, s32, 4) = temp_v0_4;
                var_a1_3 = (s16 *)((u8 *)var_a1_3 + 8);
            } while (var_a0_3 > 0);
            FIELD(frame, s16, 0x92) = 1;
            FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD((temp_s4 + (var_s1 * 4)), f32, 0x7A1C));
        }
        func_00548A00((u8 *) temp_s4, (frame + 0x90), 1);
        var_s1 += 1;
        var_s0_2 = (u8 *)((u8 *)var_s0_2 + 0x48);
    } while (var_s1 < 0x11);
    var_a2_4 = (u8 *)(temp_s4 + 0x56F0);
    if (FIELD(temp_s4, s8, 9) == 5) {
        var_a2_5 = (u8 *)(temp_s4 + 0x53D8);
        var_a1_4 = (s16 *)(frame + 0x90);
        var_a0_4 = 9;
        do {
            var_a0_4 -= 1;
            temp_v0_5 = FIELD(var_a2_5, s32, 4);
            FIELD(var_a1_4, s32, 0) = (s32)FIELD(var_a2_5, s32, 0);
            var_a2_5 = (u8 *)((u8 *)var_a2_5 + 8);
            FIELD(var_a1_4, s32, 4) = temp_v0_5;
            var_a1_4 = (s16 *)((u8 *)var_a1_4 + 8);
        } while (var_a0_4 > 0);
        FIELD(frame, s16, 0x92) = 1;
        FIELD(frame, s16, 0xCE) = FIELD(((FIELD(temp_s6, u8, 0xE) * 0x90) + temp_s4), s16, 0x572E) + 4;
        FIELD(frame, s32, 0xD4) = 0xFF804000;
        FIELD(frame, s32, 0xC4) = 1;
        FIELD(frame, s16, 0xB8) = (s16)FIELD(temp_s4, s32, 0x7A74);
        func_00548A00((u8 *) temp_s4, (frame + 0x90), 1);
        var_a2_4 = (u8 *)(temp_s4 + 0x56F0);
    }
    var_a1_5 = (s16 *)(frame + 0x90);
    var_a0_5 = 9;
    do {
        var_a0_5 -= 1;
        temp_v0_6 = FIELD(var_a2_4, s32, 4);
        FIELD(var_a1_5, s32, 0) = (s32)FIELD(var_a2_4, s32, 0);
        var_a2_4 = (u8 *)((u8 *)var_a2_4 + 8);
        FIELD(var_a1_5, s32, 4) = temp_v0_6;
        var_a1_5 = (s16 *)((u8 *)var_a1_5 + 8);
    } while (var_a0_5 > 0);
    FIELD(frame, s16, 0x92) = 1;
    FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD(temp_s4, f32, 0x7A60));
    func_00548A00((u8 *) temp_s4, (frame + 0x90), 1);
    var_a2_6 = (u8 *)(temp_s4 + 0x5780);
    var_a1_6 = (s16 *)(frame + 0x90);
    var_a0_6 = 9;
    do {
        var_a0_6 -= 1;
        temp_v0_7 = FIELD(var_a2_6, s32, 4);
        FIELD(var_a1_6, s32, 0) = (s32)FIELD(var_a2_6, s32, 0);
        var_a2_6 = (u8 *)((u8 *)var_a2_6 + 8);
        FIELD(var_a1_6, s32, 4) = temp_v0_7;
        var_a1_6 = (s16 *)((u8 *)var_a1_6 + 8);
    } while (var_a0_6 > 0);
    FIELD(frame, s16, 0x92) = 1;
    FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD(temp_s4, f32, 0x7A64));
    func_00548A00((u8 *) temp_s4, (frame + 0x90), 1);
    var_a2_7 = (u8 *)(temp_s4 + 0x5810);
    var_a1_7 = (s16 *)(frame + 0x90);
    var_a0_7 = 9;
    do {
        var_a0_7 -= 1;
        temp_v0_8 = FIELD(var_a2_7, s32, 4);
        FIELD(var_a1_7, s32, 0) = (s32)FIELD(var_a2_7, s32, 0);
        var_a2_7 = (u8 *)((u8 *)var_a2_7 + 8);
        FIELD(var_a1_7, s32, 4) = temp_v0_8;
        var_a1_7 = (s16 *)((u8 *)var_a1_7 + 8);
    } while (var_a0_7 > 0);
    FIELD(frame, s16, 0x92) = 1;
    FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD(temp_s4, f32, 0x7A68));
    func_00548A00((u8 *) temp_s4, (frame + 0x90), 1);
    var_a2_8 = (u8 *)(temp_s4 + 0x58A0);
    var_a1_8 = (s16 *)(frame + 0x90);
    var_a0_8 = 9;
    do {
        var_a0_8 -= 1;
        temp_v0_9 = FIELD(var_a2_8, s32, 4);
        FIELD(var_a1_8, s32, 0) = (s32)FIELD(var_a2_8, s32, 0);
        var_a2_8 = (u8 *)((u8 *)var_a2_8 + 8);
        FIELD(var_a1_8, s32, 4) = temp_v0_9;
        var_a1_8 = (s16 *)((u8 *)var_a1_8 + 8);
    } while (var_a0_8 > 0);
    FIELD(frame, s16, 0x92) = 1;
    FIELD(frame, s16, 0xD0) = (s16)(s32)((f32)FIELD(frame, s16, 0xD0) * FIELD(temp_s4, f32, 0x7A6C));
    func_00548A00((u8 *) temp_s4, (frame + 0x90), 1);
    var_a2_9 = (u8 *)(temp_s4 + 0x5420);
    if (FIELD(temp_s4, s8, 9) == 5) {
        var_a1_9 = (s16 *)(frame + 0x90);
        var_a0_9 = 9;
        do {
            var_a0_9 -= 1;
            temp_v0_10 = FIELD(var_a2_9, s32, 4);
            FIELD(var_a1_9, s32, 0) = (s32)FIELD(var_a2_9, s32, 0);
            var_a2_9 = (u8 *)((u8 *)var_a2_9 + 8);
            FIELD(var_a1_9, s32, 4) = temp_v0_10;
            var_a1_9 = (s16 *)((u8 *)var_a1_9 + 8);
        } while (var_a0_9 > 0);
        FIELD(frame, s16, 0x92) = 1;
        FIELD(frame, s16, 0xCE) = FIELD(((FIELD(temp_s6, u8, 0xE) * 0x90) + temp_s4), s16, 0x572E);
        func_00548A00((u8 *) temp_s4, (frame + 0x90), 1);
    }
    if (FIELD(temp_s4, s8, 9) == 5) {
        func_001B4340(-2);
        func_001B4370(0);
        func_001B4300(0x18);
        func_001B4380(0x80808080);
        var_s2_2 = 0xB0;
        var_s0_3 = 0;
        while (var_s0_3 < (s32)FIELD(temp_s6, u8, 0xF)) {
            temp_v0_11 = (s8 *)F2_func_001C17A0(var_s0_3);
            temp_v1_2 = 0x100 - (F2_func_001B6150((char *)temp_v0_11) * 0xC);
            func_001B4320(((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 1) >> 1 : temp_v1_2 >> 1) + 0x38, var_s2_2 + 6);
            func_001B43C0((u8 *) temp_v0_11);
            var_s2_2 += 0x30;
            var_s0_3 += 1;
        }
    }
}


void F2_func_00558430(u8 *arg0, u8 *arg1) {
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_9;
    s32 var_a0;
    s32 var_v1;
    s32 var_v1_2;
    u16 temp_a0_2;
    u16 temp_a0_4;
    u8 temp_a0_3;
    u8 temp_v1_6;
    u8 *temp_a0;
    u8 *var_a1;

    switch (FIELD(arg1, s8, 9)) {
    case 0:
        FIELD(arg1, s32, 0x28) = 0;
        FIELD(arg0, u8, 0xE) = 1;
        FIELD(arg0, u8, 0xF) = 2;
        var_a1 = (u8 *)(u8 *)arg1 + 0x5198;
        var_a0 = 0;
        do {
            var_a0 += 1;
            FIELD(var_a1, s16, 2) = 1;
            var_a1 = (u8 *)((u8 *)var_a1 + 0x48);
        } while (var_a0 < 8);
        var_v1 = 0;
        do {
            temp_a0 = (u8 *)(u8 *)arg1 + (var_v1 * 4);
            var_v1 += 1;
            FIELD(temp_a0, s32, 0x7A34) = 0;
            FIELD(temp_a0, s32, 0x7A54) = 0;
        } while (var_v1 < 8);
        FIELD(arg1, s32, 0x7A34) = 1;
        FIELD(arg1, s32, 0x24) = 3;
        FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        func_001AECB0((s32)F2_func_00557110);
        func_001AEC40((s32)F2_func_00557DC0);
        break;
    case 1:
        temp_v1_2 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_2;
        if (temp_v1_2 == 0) {
            FIELD(arg1, s32, 0x7A40) = 1;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            return;
        }
        break;
    case 2:
        temp_v1_3 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_3;
        if (temp_v1_3 == 0) {
            FIELD(arg1, s32, 0x7A44) = 1;
            FIELD(arg1, s32, 0x7A38) = 1;
            FIELD(arg1, s32, 0x7A3C) = 1;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            if ((s32)FIELD(arg0, u8, 0xF) < 3) {
                FIELD(arg1, s8, 9) = 5;
            }
        }
        break;
    case 3:
        temp_v1_4 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_4;
        if (temp_v1_4 == 0) {
            FIELD(arg1, s32, 0x7A48) = 1;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            if ((s32)FIELD(arg0, u8, 0xF) < 4) {
                FIELD(arg1, s8, 9) = 5;
            }
        }
        break;
    case 4:
        temp_v1_5 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_5;
        if (temp_v1_5 == 0) {
            FIELD(arg1, s32, 0x7A4C) = 1;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 5:
        temp_a0_2 = FIELD(arg1, u16, 0x10);
        var_v1_2 = temp_a0_2 & 2;
        if (temp_a0_2 & 1) {
            temp_v1_6 = FIELD(arg0, u8, 0xE);
            if (temp_v1_6 != 0) {
                FIELD(arg0, u8, 0xE) = (u8)(temp_v1_6 - 1);
                func_001B6EF0(2);
                return;
            }
            var_v1_2 = temp_a0_2 & 2;
            goto block_21;
        }
block_21:
        if (var_v1_2 != 0) {
            temp_a0_3 = FIELD(arg0, u8, 0xE);
            if (temp_a0_3 != (FIELD(arg0, u8, 0xF) - 1)) {
                FIELD(arg0, u8, 0xE) = (u8)(temp_a0_3 + 1);
                func_001B6EF0(2);
                return;
            }
        }
        temp_a0_4 = FIELD(arg1, u16, 0xE);
        if (temp_a0_4 & 0x20) {
            func_001B6EF0(4);
            switch (FIELD(arg0, u8, 0xF)) {
            case 2:
                FIELD(arg1, s32, 0x7A44) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 8;
                return;
            case 3:
                FIELD(arg1, s32, 0x7A48) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 7;
                return;
            default:
                FIELD(arg1, s32, 0x7A4C) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
                return;
            }
        } else if (temp_a0_4 & 0x10) {
            func_001B6EF0(1);
            FIELD(arg1, s32, 0x28) = 1;
            switch (FIELD(arg0, u8, 0xF)) {
            case 2:
                FIELD(arg1, s32, 0x7A44) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 8;
                return;
            case 3:
                FIELD(arg1, s32, 0x7A48) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 7;
                return;
            default:
                FIELD(arg1, s32, 0x7A4C) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            }
        }
        break;
    case 6:
        temp_v1_9 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_9;
        if (temp_v1_9 == 0) {
            FIELD(arg1, s32, 0x7A48) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 7:
        temp_v1_10 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_10;
        if (temp_v1_10 == 0) {
            FIELD(arg1, s32, 0x7A44) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 8:
        temp_v1_11 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_11;
        if (temp_v1_11 == 0) {
            FIELD(arg1, s32, 0x7A40) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 9:
        temp_v1_12 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_12;
        if (temp_v1_12 == 0) {
            FIELD(arg1, s32, 0x7A34) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 0xA:
        temp_v1_13 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_13;
        if (temp_v1_13 == 0) {
            if (FIELD(arg1, s32, 0x28) != 0) {
                func_00544350(arg1);
                func_001AECB0((s32)F2_func_00557DC0);
                func_001AEC40((s32)F2_func_00557110);
                return;
            }
            F2_D_00308090 = FIELD(arg0, u8, 0xE) ^ 1;
            if (FIELD(arg1, s32, 0xACF0) == 0) {
                func_001AD680(0, 0, 0x1C);
                FIELD(arg1, s32, 0x24) = 0x14;
                func_001BA7A0(7);
                FIELD(arg1, s8, 9) = 0xB;
                return;
            }
            F2_func_00552BF0(arg1);
        }
        break;
    case 0xB:
        temp_v1_14 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_14;
        if (temp_v1_14 == 0) {
            func_001AECB0((s32)F2_func_00557DC0);
            func_00349E20();
            FIELD(arg1, s32, 0x24) = 5;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 0xC:
        temp_v1_15 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_15;
        if (temp_v1_15 == 0) {
            F2_func_00552C10(arg0);
        }
        break;
    }
}


void F2_func_00558970(u8 *arg0, u8 *arg1) {
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_15;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_9;
    s32 var_a0;
    s32 var_v1;
    s32 var_v1_2;
    u16 temp_a0_2;
    u16 temp_a0_4;
    u8 temp_a0_3;
    u8 temp_v1_6;
    u8 *temp_a0;
    u8 *var_a1;

    switch (FIELD(arg1, s8, 9)) {
    case 0:
        FIELD(arg1, s32, 0x28) = 0;
        FIELD(arg0, u8, 0xE) = 1;
        FIELD(arg0, u8, 0xF) = 2;
        var_a1 = (u8 *)(u8 *)arg1 + 0x5198;
        var_a0 = 0;
        do {
            var_a0 += 1;
            FIELD(var_a1, s16, 2) = 1;
            var_a1 = (u8 *)((u8 *)var_a1 + 0x48);
        } while (var_a0 < 8);
        var_v1 = 0;
        do {
            temp_a0 = (u8 *)(u8 *)arg1 + (var_v1 * 4);
            var_v1 += 1;
            FIELD(temp_a0, s32, 0x7A34) = 0;
            FIELD(temp_a0, s32, 0x7A54) = 0;
        } while (var_v1 < 8);
        FIELD(arg1, s32, 0x7A34) = 1;
        FIELD(arg1, s32, 0x24) = 3;
        FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        func_001AECB0((s32)F2_func_00557110);
        func_001AEC40((s32)F2_func_00557DC0);
        break;
    case 1:
        temp_v1_2 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_2;
        if (temp_v1_2 == 0) {
            FIELD(arg1, s32, 0x7A40) = 1;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            return;
        }
        break;
    case 2:
        temp_v1_3 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_3;
        if (temp_v1_3 == 0) {
            FIELD(arg1, s32, 0x7A44) = 1;
            FIELD(arg1, s32, 0x7A38) = 1;
            FIELD(arg1, s32, 0x7A3C) = 1;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            if ((s32)FIELD(arg0, u8, 0xF) < 3) {
                FIELD(arg1, s8, 9) = 5;
            }
        }
        break;
    case 3:
        temp_v1_4 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_4;
        if (temp_v1_4 == 0) {
            FIELD(arg1, s32, 0x7A48) = 1;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            if ((s32)FIELD(arg0, u8, 0xF) < 4) {
                FIELD(arg1, s8, 9) = 5;
            }
        }
        break;
    case 4:
        temp_v1_5 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_5;
        if (temp_v1_5 == 0) {
            FIELD(arg1, s32, 0x7A4C) = 1;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 5:
        temp_a0_2 = FIELD(arg1, u16, 0x10);
        var_v1_2 = temp_a0_2 & 2;
        if (temp_a0_2 & 1) {
            temp_v1_6 = FIELD(arg0, u8, 0xE);
            if (temp_v1_6 != 0) {
                FIELD(arg0, u8, 0xE) = (u8)(temp_v1_6 - 1);
                func_001B6EF0(2);
                return;
            }
            var_v1_2 = temp_a0_2 & 2;
            goto block_21;
        }
block_21:
        if (var_v1_2 != 0) {
            temp_a0_3 = FIELD(arg0, u8, 0xE);
            if (temp_a0_3 != (FIELD(arg0, u8, 0xF) - 1)) {
                FIELD(arg0, u8, 0xE) = (u8)(temp_a0_3 + 1);
                func_001B6EF0(2);
                return;
            }
        }
        temp_a0_4 = FIELD(arg1, u16, 0xE);
        if (temp_a0_4 & 0x20) {
            func_001B6EF0(4);
            func_001AD680(0, 0, 0x1C);
            switch (FIELD(arg0, u8, 0xF)) {
            case 2:
                FIELD(arg1, s32, 0x7A44) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 8;
                return;
            case 3:
                FIELD(arg1, s32, 0x7A48) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 7;
                return;
            default:
                FIELD(arg1, s32, 0x7A4C) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
                return;
            }
        } else if (temp_a0_4 & 0x10) {
            func_001B6EF0(1);
            FIELD(arg1, s32, 0x28) = 1;
            switch (FIELD(arg0, u8, 0xF)) {
            case 2:
                FIELD(arg1, s32, 0x7A44) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 8;
                return;
            case 3:
                FIELD(arg1, s32, 0x7A48) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = 7;
                return;
            default:
                FIELD(arg1, s32, 0x7A4C) = 2;
                FIELD(arg1, s32, 0x7A3C) = 2;
                FIELD(arg1, s32, 0x7A38) = 2;
                FIELD(arg1, s32, 0x24) = 3;
                FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            }
        }
        break;
    case 6:
        temp_v1_9 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_9;
        if (temp_v1_9 == 0) {
            FIELD(arg1, s32, 0x7A48) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 7:
        temp_v1_10 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_10;
        if (temp_v1_10 == 0) {
            FIELD(arg1, s32, 0x7A44) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 8:
        temp_v1_11 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_11;
        if (temp_v1_11 == 0) {
            FIELD(arg1, s32, 0x7A40) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 9:
        temp_v1_12 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_12;
        if (temp_v1_12 == 0) {
            FIELD(arg1, s32, 0x7A34) = 2;
            FIELD(arg1, s32, 0x24) = 3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 0xA:
        temp_v1_13 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_13;
        if (temp_v1_13 == 0) {
            if (FIELD(arg1, s32, 0x28) != 0) {
                if (FIELD(arg1, s32, 0xACEC) == 0) {
                    func_00544350(arg1);
                    func_001AECB0((s32)F2_func_00557DC0);
                    func_001AEC40((s32)F2_func_00557110);
                    return;
                }
                F2_func_00552BD0(arg1);
                return;
            }
            F2_D_00308091 = FIELD(arg0, u8, 0xE) ^ 1;
            FIELD(arg1, s32, 0x24) = 0x14;
            func_001BA7A0(7);
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 0xB:
        temp_v1_14 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_14;
        if (temp_v1_14 == 0) {
            func_001AECB0((s32)F2_func_00557DC0);
            func_00349E20();
            FIELD(arg1, s32, 0x24) = 5;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 0xC:
        temp_v1_15 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_15;
        if (temp_v1_15 == 0) {
            F2_func_00552C10(arg0);
        }
        break;
    }
}


s32 F2_func_00558EB0(u8 *arg0, u8 *arg1) {
    u8 temp_v1;

    u8 var_a0;

    FIELD(arg0, s8, 0xD) = 0;
    temp_v1 = FIELD(arg0, u8, 0xC);
    var_a0 = temp_v1;
    if (FIELD(((temp_v1 * 4) + (u8 *)arg1), s32, 0x8B40) == 0) {
loop_2:
        if (FIELD(arg1, s8, 0xA) == 0) {
            var_a0 += 1;
            if ((s32)var_a0 >= 8) {
                var_a0 = 0;
            }
        } else {
            var_a0 -= 1;
            if ((s32)var_a0 < 0) {
                var_a0 = 7;
            }
        }
        if (temp_v1 == var_a0) {
            return 0;
        }
        if (var_a0 != temp_v1) {
            if (var_a0 != temp_v1) {
                func_00545A70(arg1);
                func_001B6EF0(5);
                FIELD(arg1, s8, 0xB) = 0;
                F2_func_0055B3B0(arg0, (s32)arg1);
                FIELD(arg1, s32, 0x14) = 8;
                FIELD(arg1, s32, 0x7910) = 0;
                return 1;
            }
            FIELD(arg1, s32, 0x8B60) = (s32)FIELD((((temp_v1 & 0xFF) * 4) + (u8 *)arg1), s32, 0x8B40);
            return 0;
        }
        goto loop_2;
    }
    FIELD(arg1, s32, 0x8B60) = (s32)FIELD((((temp_v1 & 0xFF) * 4) + (u8 *)arg1), s32, 0x8B40);
    return 0;
}


void F2_func_00558FB0(s32 arg0, s32 arg1, s32 arg3, s32 a3) {
    s32 *var_a0;
    s32 temp_a4;
    s32 var_a1;
    s32 var_v1;

    u8 *temp_v1;

    temp_v1 = (u8 *)((arg1 * 4) + arg0);
    temp_a4 = FIELD(temp_v1, s32, 0x8B40);
    if (temp_a4 > 0) {
        var_a1 = 0;
        var_a0 = (s32 *)(arg0 + (arg1 << 7) + 0x8740);
loop_4:
        if (var_a1 < temp_a4) {
            if (*var_a0 != a3) {
                var_a0 = (s32 *)((u8 *)var_a0 + 4);
                var_a1 += 1;
                goto loop_4;
            }
        }
        var_v1 = temp_a4 - 1;
        if (var_a1 == temp_a4) {
            return;
        }
        while (var_a1 < var_v1) {
            var_a1 += 1;
            FIELD(var_a0, s32, 0) = FIELD(var_a0, s32, 4);
            var_a0 = (s32 *)((u8 *)var_a0 + 4);
            var_v1 = temp_a4 - 1;
        }
        FIELD(var_a0, s32, 0) = -1;
        FIELD(temp_v1, s32, 0x8B40) -= 1;
    }
}


void F2_func_00559050(u8 *arg0, u8 *arg1, s32 arg2, u8 *arg3) {
    s16 *temp_a4;
    s16 *temp_a6;
    s32 temp_v1;
    s32 temp_a0_2;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_a5;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0_2;
    s32 var_a1;
    s32 var_a1_3;
    s32 var_a1_4;
    s32 var_a2;
    s32 var_s0;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 temp_v1_2;
    s32 temp_a0;
    s32 temp_a0_10;
    s32 temp_a0_4;
    s32 temp_a0_8;
    s32 temp_a0_9;
    u8 *var_a2_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 var_a1_2;
    s32 var_v1;
    u8 *temp_a0_5;
    u8 *temp_a1_2;
    u8 *temp_a1_3;
    u8 *temp_s2;
    u8 *temp_v1_7;
    u8 *var_a0;

    FIELD(arg1, s16, 0x8734) = (s16) (FIELD(arg1, s16, 0x8734) - 1);
    temp_v1 = FIELD(arg1, s16, 0x8734);
    if (temp_v1 < 0) {
        FIELD(arg1, s16, 0x8734) = (s16) (temp_v1 + 0x20);
    }
    FIELD(arg1, s32, 0x7910) = (s32) (FIELD(arg1, s32, 0x7910) + 1);
    temp_v1_2 = FIELD(arg1, s8, 9);
    switch (temp_v1_2) {
    case 0:
        FIELD(arg1, s32, 0x790C) = 8;
        FIELD(arg1, s32, 0x8B80) = -1;
        FIELD(arg1, s32, 0x28) = 0;
        FIELD(arg0, u8, 0xC) = 0U;
        FIELD(arg0, u8, 0xD) = 0U;
        func_00545A70(arg1);
        var_a0 = (u8 *)(u8 *)arg1 + 0x3020;
        var_a1 = 9;
        do {
            var_a1 += 1;
            FIELD(var_a0, s16, 2) = 0;
            var_a0 = (u8 *)((u8 *)var_a0 + 0x48);
        } while (var_a1 < 0x13);
        while (var_a1 < 0x39) {
            FIELD(var_a0, s16, 2) = 1;
            var_a1 += 1;
            var_a0 = (u8 *)((u8 *)var_a0 + 0x48);
        }
        FIELD(arg1, s32, 0x7A78) = 0;
        F2_func_0055B260(arg0, arg1);
        F2_func_0055B7C0(arg0, arg1);
        FIELD(arg1, s32, 0x24) = 8;
        FIELD(arg1, s32, 0x7910) = 0;
        FIELD(arg1, s8, 0xA) = 1;
        FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) + 1);
        if (F2_func_00558EB0(arg0, arg1) != 0) {
            FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) + 1);
            return;
        }
    default:
        return;
    case 1:
        temp_v1_3 = FIELD(arg1, s32, 0x24);
        if (temp_v1_3 != 0) {
            FIELD(arg1, s32, 0x24) = (s32) (temp_v1_3 - 1);
            return;
        }
        if (FIELD(arg1, u16, 0xE) & 0x200) {
            FIELD(arg1, s8, 9) = 6;
            F2_func_0055ADF0(arg1);
            func_001B6EF0(2);
            return;
        }
        temp_a0 = FIELD(arg1, u16, 0x10);
        var_a1_2 = FIELD(arg0, u8, 0xC);
        if (temp_a0 & 4) {
            var_a1_2 += 1;
            if ((s32) var_a1_2 >= 8) {
                var_a1_2 = 0;
            }
            FIELD(arg1, s8, 0xA) = 0;
        } else if (temp_a0 & 8) {
            var_a1_2 -= 1;
            if ((s32) var_a1_2 < 0) {
                var_a1_2 = 7;
            }
            FIELD(arg1, s8, 0xA) = 1;
        }
        if (var_a1_2 != FIELD(arg0, u8, 0xC)) {
            func_00545A70(arg1);
            func_001B6EF0(5);
            FIELD(arg1, s8, 0xB) = 0;
            F2_func_0055B3B0(arg0, (s32) arg1);
            FIELD(arg1, s32, 0x14) = 8;
            FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) + 1);
            FIELD(arg1, s32, 0x7910) = 0;
            return;
        }
        temp_a0_2 = FIELD(arg1, s32, 0x8B60);
        if (FIELD(arg1, u16, 0x10) & 1) {
            temp_a1 = FIELD(arg0, u8, 0xD);
            var_v1 = temp_a0_2 - 1;
            if (temp_a1 != 0) {
                var_v1 = temp_a1 - 1;
            }
            FIELD(arg0, u8, 0xD) = var_v1;
            if (temp_a1 != FIELD(arg0, u8, 0xD)) {
                func_001B6EF0(2);
                return;
            }
            goto block_32;
        }
block_32:
        if (FIELD(arg1, u16, 0x10) & 2) {
            temp_a0_3 = FIELD(arg0, u8, 0xD);
            if (temp_a0_3 != (temp_a0_2 - 1)) {
                FIELD(arg0, u8, 0xD) = (u8) (temp_a0_3 + 1);
            } else {
                FIELD(arg0, u8, 0xD) = 0U;
            }
            if (temp_a0_3 != FIELD(arg0, u8, 0xD)) {
                func_001B6EF0(2);
                return;
            }
            goto block_38;
        }
block_38:
        temp_a0_4 = FIELD(arg1, u16, 0xE);
        if (temp_a0_4 & 0x10) {
            func_00545A70(arg1);
            func_001B6EF0(1);
            FIELD(arg1, s32, 0x28) = 1;
            FIELD(arg1, s8, 9) = 4;
            FIELD(arg1, s32, 0x24) = 1;
            return;
        }
        if (temp_a0_4 & 0x20) {
            func_00545A70(arg1);
            func_001B6EF0(0x19);
            FIELD(arg1, s8, 9) = 4;
            func_001BA7A0(4);
            FIELD(arg1, s32, 0x24) = 1;
            return;
        }
        if (FIELD(arg1, s8, 9) == 1) {
            func_00545840((u8 *)(u8 *)arg1 + 0x3458, 0x18);
            func_00545840((u8 *)(u8 *)arg1 + 0x34A0, 0x19);
            var_s0 = 0;
            FIELD(arg1, s16, 0x345A) = 1;
            FIELD(arg1, s16, 0x34A2) = 1;
            do {
                temp_s2 = (u8 *)(u8 *)arg1 + (var_s0 * 0x48);
                func_00545840((u8 *)temp_s2 + 0x2D98, var_s0);
                var_s0 += 1;
                FIELD(temp_s2, s16, 0x2D9A) = 1;
            } while (var_s0 < 8);
            return;
        }
        break;
    case 2:
        temp_v0 = FIELD(arg1, s32, 0x790C);
        temp_v1_4 = FIELD(arg1, s32, 0x14) - 1;
        FIELD(arg1, s32, 0x14) = temp_v1_4;
        if (temp_v1_4 == 0) {
            if (FIELD(arg1, s8, 0xA) == 0) {
                var_v1_2 = FIELD(arg0, u8, 0xC) - 1;
                if (var_v1_2 < 0) {
                    var_v1_2 += temp_v0;
                }
                FIELD(arg0, u8, 0xC) = (u8) var_v1_2;
                var_a2 = 0;
                while (var_a2 < temp_v0) {
                    temp_a1_2 = (u8 *)(u8 *)arg1 + (var_a2 * 4);
                    FIELD(temp_a1_2, s32, 0x77CC) = (s32) (FIELD(temp_a1_2, s32, 0x77CC) + 1);
                    if ((temp_v0 - 1) < FIELD(temp_a1_2, s32, 0x77CC)) {
                        FIELD(temp_a1_2, s32, 0x77CC) = 0;
                    }
                    var_a2 += 1;
                }
            } else {
                var_a0_2 = FIELD(arg0, u8, 0xC) + 1;
                if (var_a0_2 >= temp_v0) {
                    var_a0_2 = 0;
                }
                FIELD(arg0, u8, 0xC) = (u8) var_a0_2;
                var_a1_3 = 0;
                while (var_a1_3 < temp_v0) {
                    temp_a0_5 = (u8 *)(u8 *)arg1 + (var_a1_3 * 4);
                    FIELD(temp_a0_5, s32, 0x77CC) = (s32) (FIELD(temp_a0_5, s32, 0x77CC) - 1);
                    temp_v1_5 = FIELD(temp_a0_5, s32, 0x77CC);
                    if (temp_v1_5 < 0) {
                        FIELD(temp_a0_5, s32, 0x77CC) = (s32) (temp_v1_5 + temp_v0);
                    }
                    var_a1_3 += 1;
                }
            }
            if (F2_func_00558EB0(arg0, arg1) == 0) {
                FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) - 1);
                return;
            }
        } else {
            func_00545530(arg0, arg1);
            return;
        }
        break;
    case 3:
    case 4:
        FIELD(arg1, s32, 0xACF8) = 1;
        temp_v1_6 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_6;
        if (temp_v1_6 == 0) {
            if (FIELD(arg1, s32, 0x28) == 1) {
                temp_a0_6 = FIELD(arg1, s32, 0x8B64);
                if (temp_a0_6 != 2) {
                    if (temp_a0_6 != 1) {
                        if (temp_a0_6 != 0) {

                        } else {
                            FIELD(arg1, s32, 0x7A78) = 1;
                            func_00544310(arg1);
                        }
                    } else {
                        FIELD(arg1, s32, 0x7A7C) = 1;
                        func_00544330(arg1);
                    }
                } else {
                    FIELD(arg1, s32, 0x7A80) = 1;
                    func_00544330(arg1);
                }
                return;
            }
            temp_a5 = FIELD(arg1, s32, 0x8B64);
            temp_v0_2 = F2_func_005553D0((s32) arg1, (s32) FIELD(arg0, u8, 0xC), (s32) FIELD(arg0, u8, 0xD));
            F2_func_00558FB0((s32) arg1, (s32) FIELD(arg0, u8, 0xC), (s32) FIELD(arg0, u8, 0xD), temp_v0_2);
            if (temp_a5 == 0) {
                F2_D_00308078[temp_a5] = FIELD((F2_D_0035A082 + (temp_v0_2 * 0xC)), u8, 0);
                temp_a4 = &F2_D_00308080[temp_a5];
                F2_D_0030807C[temp_a5] = 0;
                *temp_a4 = *F2_D_0035A080[temp_v0_2] + 1;
                F2_D_00308075 = 0;
                var_a1_4 = 0;
                if (*temp_a4 == 0x5B) {
                    FIELD(arg1, s32, 0xACF4) = 1;
                    var_a1_4 = 0;
                }
                var_a2_2 = D_002F88B0;
                do {
                    var_a2_2[0x18] = 0;
                    temp_v1_7 = D_002F88B0 + (var_a1_4 * 2);
                    var_a2_2[0x1A] = 0;
                    var_a1_4 += 1;
                    FIELD(temp_v1_7, s16, 0x1C) = 0;
                    var_a2_2 = &D_002F88B0[var_a1_4];
                } while (var_a1_4 < 4);
            } else {
                temp_a6 = (s16 *)(F2_D_0030808A + (temp_a5 * 2));
                F2_D_00308075 += 1;
                F2_D_00308087[temp_a5] = FIELD((F2_D_0035A082 + (temp_v0_2 * 0xC)), u8, 0);
                F2_D_00308089[temp_a5] = 0;
                *temp_a6 = *F2_D_0035A080[temp_v0_2] + 1;
                if (*temp_a6 == 0x5B) {
                    FIELD(arg1, s32, 0xACF4) = 1;
                }
            }
            temp_a1_3 = (temp_a5 * 4) + (u8 *)arg1;
            FIELD(temp_a1_3, s32, 0x8B68) = (s32) FIELD(arg0, u8, 0xC);
            FIELD(temp_a1_3, s32, 0x8B74) = (s32) FIELD(arg0, u8, 0xD);
            if (temp_a5 != 2) {
                if (temp_a5 != 1) {
                    if (temp_a5 != 0) {

                    } else if (F2_func_0034E530((s32) F2_D_00308073) == 1) {
                        func_00544350(arg1);
                    } else {
                        func_00544330(arg1);
                    }
                } else {
                    func_00544330(arg1);
                }
            } else {
                func_00544350(arg1);
            }
            return;
        }
        break;
    case 6:
        temp_a0_7 = func_0034B0C0(FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC));
        if ((FIELD(arg1, u16, 0xE) & 0x200) && (FIELD(arg1, s32, 0x264) != 0) && (F2_func_0034E530(temp_a0_7) == 0)) {
            FIELD(arg1, s8, 9) = 7;
            FIELD(arg1, s32, 0xACE8) = 0;
            F2_func_0055AF40(arg1);
            func_001B6EF0(2);
            return;
        }
        if (FIELD(arg1, u16, 0xE) & 0x10) {
            FIELD(arg1, s8, 9) = 1;
            F2_func_0055ADC0(arg1);
            func_001B6EF0(1);
            return;
        }
        temp_a0_8 = FIELD(arg1, u16, 0x10);
        if (temp_a0_8 & 1) {
            temp_v1_8 = FIELD(arg1, s32, 0x8574);
            if (temp_v1_8 > 0) {
                FIELD(arg1, s32, 0x8574) = (s32) (temp_v1_8 - 1);
                func_001B6EF0(2);
                return;
            }
        } else if (temp_a0_8 & 2) {
            temp_a1_4 = FIELD(arg1, s32, 0x8574);
            if ((temp_a1_4 + 0xC) < FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 4) + (u8 *)arg1), s32, 0x83D0)) {
                FIELD(arg1, s32, 0x8574) = (s32) (temp_a1_4 + 1);
                func_001B6EF0(2);
                return;
            }
        }
        break;
    case 7:
        temp_a0_9 = FIELD(arg1, u16, 0xE);
        var_v1_3 = temp_a0_9 & 0x10;
        if (temp_a0_9 & 0x200) {
            if (FIELD(arg1, s32, 0x264) != 0) {
                FIELD(arg1, s8, 9) = 6;
                F2_func_0055AF50(arg1);
                func_001B6EF0(2);
                return;
            }
            var_v1_3 = temp_a0_9 & 0x10;
            goto block_118;
        }
block_118:
        if (var_v1_3 != 0) {
            FIELD(arg1, s8, 9) = 1;
            F2_func_0055ADC0(arg1);
            func_001B6EF0(1);
            return;
        }
        temp_a0_10 = FIELD(arg1, u16, 0x10);
        if (temp_a0_10 & 1) {
            temp_v1_9 = FIELD(arg1, s32, 0xACE8);
            if (temp_v1_9 > 0) {
                FIELD(arg1, s32, 0xACE8) = (s32) (temp_v1_9 - 1);
                func_001B6EF0(2);
                return;
            }
        } else if (temp_a0_10 & 2) {
            temp_a1_5 = FIELD(arg1, s32, 0xACE8);
            if ((temp_a1_5 + 0xC) < FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + (u8 *)arg1), s32, 0xBC) * 4) + (u8 *)arg1), s32, 0xAC5C)) {
                FIELD(arg1, s32, 0xACE8) = (s32) (temp_a1_5 + 1);
                func_001B6EF0(2);
            }
        }
        break;
    }
}


void F2_func_0055AAF0(u8 *arg0) {
    s32 var_a0;
    s32 var_a1_3;
    s32 var_a2;
    u8 *var_a1;
    u8 *var_a1_2;

    u8 *var_a2_2;

    func_00543A40(arg0);
    var_a1 = (u8 *)(u8 *)arg0 + 0x13B8;
    var_a2 = 0;
    while (var_a2 < FIELD(arg0, s32, 0x260)) {
        FIELD(var_a1, s16, 2) = 1;
        var_a2 += 1;
        var_a1 = (u8 *)((u8 *)var_a1 + 0x48);
    }
    while (var_a2 < 0x23) {
        FIELD(var_a1, s16, 2) = 0;
        var_a2 += 1;
        var_a1 = (u8 *)((u8 *)var_a1 + 0x48);
    }
    while (var_a2 < 0x3B) {
        FIELD(var_a1, s16, 2) = 1;
        var_a2 += 1;
        var_a1 = (u8 *)((u8 *)var_a1 + 0x48);
    }
    var_a1_2 = (u8 *)(u8 *)arg0 + 0x1B08;
    var_a0 = 0x3E;
    do {
        var_a0 += 1;
        FIELD(var_a1_2, s16, 2) = 0;
        var_a1_2 = (u8 *)((u8 *)var_a1_2 + 0x48);
    } while (var_a0 < 0x63);
    FIELD(arg0, s16, 0x2572) = 0;
    var_a2_2 = (u8 *)(u8 *)arg0 + 0x1370;
    var_a1_3 = 0x23;
    do {
        var_a1_3 += 1;
        FIELD(var_a2_2, s16, 2) = 1;
        var_a2_2 = (u8 *)((u8 *)var_a2_2 + 0x48);
    } while (var_a1_3 < 0x3E);
    FIELD(arg0, s16, 0x13BA) = 0;
    FIELD(arg0, s16, 0x1402) = 0;
}


void F2_func_0055ABE0(u8 *arg0) {
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_5;
    s32 var_a1;
    s32 var_a5;
    u8 *temp_a0;
    u8 *var_a0;
    u8 *var_a0_4;
    u8 *var_a1_2;
    u8 *var_a1_3;
    u8 *var_a1_4;

    var_a0 = (u8 *)(u8 *)arg0 + 0x1370;
    var_a1 = 0x23;
    do {
        var_a1 += 1;
        FIELD(var_a0, s16, 2) = 0;
        var_a0 = (u8 *)((u8 *)var_a0 + 0x48);
    } while (var_a1 < 0x3E);
    var_a1_2 = (u8 *)(u8 *)arg0 + 0x998;
    var_a0_2 = 0;
    do {
        var_a0_2 += 1;
        FIELD(var_a1_2, s16, 2) = 0;
        var_a1_2 = (u8 *)((u8 *)var_a1_2 + 0x48);
    } while (var_a0_2 < 0xD);
    var_a1_3 = (u8 *)(u8 *)arg0 + 0x13B8;
    var_a0_3 = 0x24;
    do {
        var_a0_3 += 1;
        FIELD(var_a1_3, s16, 2) = 0;
        var_a1_3 = (u8 *)((u8 *)var_a1_3 + 0x48);
    } while (var_a0_3 < 0x3B);
    var_a0_4 = (u8 *)(u8 *)arg0 + 0x1B08;
    var_a5 = 0x3E;
    do {
        if (var_a5 == 0x3F) {
            F2_func_005518F0(var_a0_4, F2_D_00568C70 + 0x334, -1);
            FIELD(var_a0_4, s16, 0) = 1;
        }
        if (FIELD(((u8 *)(u8 *)arg0 + (FIELD(arg0, s32, 0x264) * 4)), s32, 0xBC) >= 6) {
            if (var_a5 == 0x3E) {
                FIELD(var_a0_4, s16, 2) = 0;
            } else if (var_a5 == 0x3F) {
                FIELD(var_a0_4, s16, 2) = 1;
                FIELD(var_a0_4, s16, 0x3C) = (s16) (FIELD(var_a0_4, s16, 0x3C) - 0x50);
            } else {
                goto block_15;
            }
        } else {
block_15:
            FIELD(var_a0_4, s16, 2) = 1;
        }
        var_a5 += 1;
        var_a0_4 = (u8 *)((u8 *)var_a0_4 + 0x48);
    } while (var_a5 < 0x63);
    temp_a0 = (u8 *)(u8 *)arg0 + 0x2570;
    F2_func_005518F0(temp_a0, F2_D_00568C70 + 0x604, -1);
    FIELD(arg0, s16, 0x2570) = 1;
    FIELD(temp_a0, s16, 2) = 1;
    var_a1_4 = (u8 *)(u8 *)arg0 + 0x20F0;
    if (FIELD(((FIELD(arg0, s32, 0x264) * 4) + (u8 *)arg0), s32, 0xBC) >= 6) {
        FIELD(temp_a0, s16, 0x3C) = (s16) (FIELD(temp_a0, s16, 0x3C) - 0x50);
    }
    var_a0_5 = 0x53;
    do {
        var_a0_5 += 1;
        FIELD(var_a1_4, s16, 2) = 0;
        var_a1_4 = (u8 *)((u8 *)var_a1_4 + 0x48);
    } while (var_a0_5 < 0x58);
    FIELD(arg0, s16, 0x1CB2) = (s16) FIELD(((FIELD(((FIELD(arg0, s32, 0x264) * 4) + (u8 *)arg0), s32, 0xBC) * 2) + (u8 *)arg0), s16, 0x845C);
    FIELD(arg0, s32, 0x8574) = 0;
}


void F2_func_0055ADA0(u8 *arg0) {
    FIELD(arg0, s16, 0x22A2) = 0;
}


void F2_func_0055ADB0(u8 *arg0) {
    FIELD(arg0, s16, 0x22A2) = 1;
}


void F2_func_0055ADC0(u8 *arg0) {
    s32 var_a2;

    u8 *var_a1;

    var_a1 = (u8 *)(u8 *)arg0 + 0x3DA0;
    var_a2 = 0x39;
    do {
        var_a2 += 1;
        FIELD(var_a1, s16, 2) = 0;
        var_a1 = (u8 *)((u8 *)var_a1 + 0x48);
    } while (var_a2 < 0x5E);
    FIELD(arg0, s16, 0x4B6A) = 0;
}


void F2_func_0055ADF0(u8 *arg0) {
    s32 var_a0_2;
    s32 var_a5;
    u8 *temp_a0;
    u8 *var_a0;
    u8 *var_a1;

    var_a0 = (u8 *)(u8 *)arg0 + 0x3DA0;
    var_a5 = 0x39;
    do {
        if (var_a5 == 0x3A) {
            F2_func_005518F0(var_a0, F2_D_005692A0 + 0x488, -1);
            FIELD(var_a0, s16, 0) = 1;
        }
        if (FIELD(((u8 *)(u8 *)arg0 + (FIELD(arg0, s32, 0x264) * 4)), s32, 0xBC) >= 6) {
            if (var_a5 == 0x39) {
                FIELD(var_a0, s16, 2) = 0;
            } else if (var_a5 == 0x3A) {
                FIELD(var_a0, s16, 2) = 1;
                FIELD(var_a0, s16, 0x3C) = (s16) (FIELD(var_a0, s16, 0x3C) - 0x50);
            } else {
                goto block_9;
            }
        } else {
block_9:
            FIELD(var_a0, s16, 2) = 1;
        }
        var_a5 += 1;
        var_a0 = (u8 *)((u8 *)var_a0 + 0x48);
    } while (var_a5 < 0x5E);
    temp_a0 = (u8 *)(u8 *)arg0 + 0x4B68;
    F2_func_005518F0(temp_a0, F2_D_005692A0 + 0x7F8, -1);
    FIELD(arg0, s16, 0x4B68) = 1;
    FIELD(temp_a0, s16, 2) = 1;
    var_a1 = (u8 *)(u8 *)arg0 + 0x4388;
    if (FIELD(((FIELD(arg0, s32, 0x264) * 4) + (u8 *)arg0), s32, 0xBC) >= 6) {
        FIELD(temp_a0, s16, 0x3C) = (s16) (FIELD(temp_a0, s16, 0x3C) - 0x50);
    }
    var_a0_2 = 0x4E;
    do {
        var_a0_2 += 1;
        FIELD(var_a1, s16, 2) = 0;
        var_a1 = (u8 *)((u8 *)var_a1 + 0x48);
    } while (var_a0_2 < 0x53);
    FIELD(arg0, s16, 0x3F4A) = (s16) FIELD(((FIELD(((FIELD(arg0, s32, 0x264) * 4) + (u8 *)arg0), s32, 0xBC) * 2) + (u8 *)arg0), s16, 0x845C);
    FIELD(arg0, s32, 0x8574) = 0;
}


void F2_func_0055AF40(u8 *arg0) {
    FIELD(arg0, s16, 0x453A) = 0;
}


void F2_func_0055AF50(u8 *arg0) {
    FIELD(arg0, s16, 0x453A) = 1;
}


void F2_func_0055B260(u8 *arg0, u8 *arg1) {
    s32 temp_a0;
    s32 temp_a6_2;
    s32 temp_a7;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a3;
    s32 var_a4;
    s32 var_a7;
    u8 *var_t6;
    u8 temp_a6;
    u8 *temp_a2;

    u8 *var_a5;

    temp_a0 = FIELD(arg1, s32, 0x790C);
    var_a3 = FIELD(arg0, u8, 0xC) - 2;
    if (var_a3 < 0) {
        var_a3 += temp_a0;
    }
    var_a5 = (u8 *)(u8 *)arg1 + 0x3020;
    FIELD(var_a5, s16, 2) = 0;
    var_a4 = 9;
loop_15:
    if (var_a4 < (temp_a0 + 9)) {
        var_a7 = var_a3 + 9;
        if (FIELD(arg1, s32, 0x759C) != 0) {
            if (((FIELD(arg1, s32, 0x790C) - 1) == var_a3) && (FIELD(arg1, s8, 8) == 0xA) && (*D_002F88B6 != 0)) {
                var_t6 = F2_D_00569E00;
            } else {
                var_a7 = var_a3 + 9;
                goto block_10;
            }
        } else {
block_10:
            var_t6 = F2_D_005692A0 + (var_a7 * 0x14);
        }
        temp_a6 = FIELD(var_t6, u8, 0);
        if (temp_a6 != 0xFF) {
            FIELD(var_a5, s32, 0x30) = (s32)temp_a6;
            var_a3 += 1;
            FIELD(var_a5, s16, 0x24) = (s16)FIELD(var_t6, s16, 8);
            FIELD(var_a5, s16, 0x26) = (s16)FIELD(var_t6, s16, 0xA);
            FIELD(var_a5, s16, 0x28) = (s16)FIELD(var_t6, s16, 0xC);
            FIELD(var_a5, s16, 0x2A) = (s16)FIELD(var_t6, s16, 0xE);
            FIELD(var_a5, s16, 0x2C) = (s16)FIELD(var_t6, s16, 0x10);
            FIELD(var_a5, s16, 0x2E) = (s16)FIELD(var_t6, s16, 0x12);
            var_a5 = (u8 *)((u8 *)var_a5 + 0x48);
            if (var_a3 >= temp_a0) {
                var_a3 = 0;
            }
            temp_a7 = var_a4 - 9;
            temp_a6_2 = temp_a7 * 4;
            var_a4 += 1;
            FIELD(((u8 *)(u8 *)arg1 + temp_a6_2), s32, 0x77CC) = temp_a7;
            goto loop_15;
        }
    }
    var_a0 = 0;
    FIELD(arg1, s32, 0x3320) = (s32)F2_D_0056941C;
    do {
        temp_v1 = var_a0 * 0x48;
        var_a0 += 1;
        temp_a2 = (u8 *)(u8 *)arg1 + temp_v1;
        FIELD(temp_a2, s8, 0x2D9C) = 0;
        FIELD(temp_a2, s16, 0x2D9A) = 0;
    } while (var_a0 < 9);
}


void F2_func_0055B3B0(u8 *arg1, s32 a1) {
    f32 var_f1;
    f32 var_f3;
    s32 *var_t6;
    s32 temp_a0;
    s32 temp_v1;
    s32 var_a2;
    s32 var_a3;
    s32 var_t4;

    u8 *var_t7;

    temp_v1 = FIELD(a1, s32, 0x790C);
    var_a2 = 0;
    temp_a0 = temp_v1 - 1;
    while (var_a2 < temp_v1) {
        if (FIELD(a1, s8, 0xA) == 0) {
            var_t7 = (u8 *)(a1 + (var_a2 * 4));
            var_a3 = FIELD(var_t7, s32, 0x77CC);
            var_t4 = var_a3 + 1;
            var_t6 = (s32 *)((u8 *)var_t7 + 0x77CC);
            if (temp_a0 < var_t4) {
                var_t4 = 0;
            }
        } else {
            var_t7 = (u8 *)(a1 + (var_a2 * 4));
            var_a3 = FIELD(var_t7, s32, 0x77CC);
            var_t4 = var_a3 - 1;
            var_t6 = (s32 *)((u8 *)var_t7 + 0x77CC);
            if (var_t4 < 0) {
                var_t4 = temp_a0;
            }
        }
        FIELD(var_t7, f32, 0x77F4) = (f32) *F2_D_00569F70[var_a3];
        FIELD(var_t7, f32, 0x781C) = (f32) *F2_D_00569F70[var_t4];
        FIELD(var_t7, s32, 0x7844) = 0;
        if (FIELD(a1, s8, 0xA) == 0) {
            if (*var_t6 == temp_a0) {
                FIELD(a1, s8, 0xB) = 1;
                var_f3 = (680.0f - FIELD(var_t7, f32, 0x77F4)) + (40.0f + FIELD(var_t7, f32, 0x781C));
            } else {
                var_f3 = FIELD(var_t7, f32, 0x781C) - FIELD(var_t7, f32, 0x77F4);
            }
            var_f1 = 2.0f * (var_f3 / 8.0f);
        } else {
            if (*var_t6 == 0) {
                FIELD(a1, s8, 0xB) = 1;
                var_f3 = FIELD(var_t7, f32, 0x77F4) + (40.0f + (680.0f - FIELD(var_t7, f32, 0x781C)));
            } else {
                var_f3 = FIELD(var_t7, f32, 0x77F4) - FIELD(var_t7, f32, 0x781C);
            }
            var_f1 = -1.0f * (2.0f * (var_f3 / 8.0f));
        }
        FIELD(var_t7, f32, 0x78BC) = var_f1;
        if (!(var_f3 < 100.0f)) {
            FIELD(var_t7, s32, 0x78E4) = 0;
        } else {
            FIELD(var_t7, s32, 0x78E4) = 1;
        }
        FIELD(var_t7, s32, 0x7894) = 0x1000;
        var_a2 += 1;
    }
    FIELD(a1, s16, 0x345A) = 0;
    FIELD(a1, s16, 0x34A2) = 0;
}


void F2_func_0055B7C0(u8 *arg0, u8 *arg1) {
    s32 temp_a5;
    s32 temp_v1;
    s32 var_a3;
    s32 var_a7;
    u8 var_a4;

    u8 *temp_a2;

    temp_a5 = FIELD(arg1, s32, 0x790C);
    var_a7 = 0;
    FIELD(arg0, u8, 0xC) = 0;
    FIELD(arg0, s8, 0xD) = 0;
    while (var_a7 < temp_a5) {
        temp_a2 = (u8 *)(u8 *)arg1 + (var_a7 * 4);
        FIELD(temp_a2, s32, 0x77CC) = (s32)(var_a7 - FIELD(arg0, u8, 0xC));
        temp_v1 = FIELD(temp_a2, s32, 0x77CC);
        if (temp_v1 < 0) {
            FIELD(temp_a2, s32, 0x77CC) = (s32)(temp_v1 + temp_a5);
        }
        var_a7 += 1;
    }
    var_a4 = FIELD(arg0, u8, 0xC);
    var_a3 = 0;
    while (var_a3 < temp_a5) {
        var_a4 += 1;
        FIELD(((u8 *)(u8 *)arg1 + (var_a3 * 4)), f32, 0x786C) = (f32) *F2_D_00569F70[var_a3];
        if ((temp_a5 - 1) < (s32)var_a4) {
            var_a4 = 0;
        }
        var_a3 += 1;
    }
}


void F2_func_0055BAE0(void) {
    u8 *temp_s0;

    func_001AE8E0(0);
    temp_s0 = D_00306590.unk6C;
    memset(temp_s0, 0, 0xAD00);
    F2_D_0024B080 = (s32)temp_s0;
}


void F2_func_0055BB20(void) {
    u8 frame[0x90];
    s32 *var_a0;
    s32 var_s5;
    s32 var_v1;
    u8 *var_a1;

    u8 *var_s4;

    F2_func_001BC200();
    FIELD(frame, s32, 0x8C) = func_001D04D0(0xC);
    if (FIELD(frame, s32, 0x8C) != 0) {
        func_001AE290();
        func_001AE9C0(0xD, 0);
        func_001AE9C0(0x5F, 5);
        func_001AE9C0(0x60, 0);
        func_001AE9C0(0x63, 0);
        func_001AE9C0(0x6C, 0);
        func_0019CD60(1, (s32 *)(frame + 0x8C));
        func_001AE9C0(4, (u32)FIELD(frame, s32, 0x8C));
        func_001AE430(4, 5);
        var_s5 = 0;
        var_s4 = F2_D_0056A030;
        var_a0 = (s32 *)(frame + 0x70);
        do {
            var_v1 = 5;
            var_a1 = var_s4;
loop_3:
            var_v1 -= 1;
            *var_a0 = FIELD(var_a1, s32, 0);
            var_a1 += 4;
            var_a0 = (s32 *)((u8 *)var_a0 + 4);
            if (var_v1 > 0) {
                goto loop_3;
            }
            var_s4 += 0x14;
            FIELD(frame, s16, 0x80) += FIELD(frame, s16, 0x7C);
            FIELD(frame, s16, 0x82) += FIELD(frame, s16, 0x7E);
            func_001AAB10((frame + 0x70));
            var_s5 += 1;
            var_a0 = (s32 *)(frame + 0x70);
        } while (var_s5 < 0xF);
    }
}


void F2_func_0055BC70(u8 *arg0) {
    s32 temp_s0;
    s32 temp_v1;
    s32 temp_v1_2;

    s8 temp_a2;

    temp_s0 = F2_D_0024B080;
    FIELD(temp_s0, s16, 0xC) = (s16) *D_003063E8;
    FIELD(temp_s0, u16, 0xE) = (u16)D_003063E0.pressed;
    FIELD(temp_s0, s16, 0x10) = (s16)(FIELD(D_003063F8, u16, 0) | FIELD(temp_s0, u16, 0xE));
    temp_a2 = FIELD(temp_s0, s8, 8);
    switch (temp_a2) {
    case 0:
        D_00306658[0] = 0;
        func_001BA7A0(0xA);
        FIELD(temp_s0, s32, 0x14) = 0xA;
        FIELD(temp_s0, s8, 8) = (s8)(FIELD(temp_s0, s8, 8) + 1);
        func_001AEC40((s32)F2_func_0055BB20);
        break;
    case 1:
        temp_v1 = FIELD(temp_s0, s32, 0x14) - 1;
        FIELD(temp_s0, s32, 0x14) = temp_v1;
        if (temp_v1 == 0) {
            func_001C0940(3, 2);
            FIELD(temp_s0, s8, 8) = (s8)(FIELD(temp_s0, s8, 8) + 1);
        }
        break;
    case 2:
        if (F2_func_001C2E20() == 0) {
            FIELD(temp_s0, s8, 8) = 0xC;
        }
        break;
    case 0xC:
        FIELD(temp_s0, s8, 8) = (s8)(temp_a2 + 1);
        FIELD(temp_s0, s32, 0x24) = 0x14;
        func_001BA7A0(7);
        break;
    case 0xD:
        temp_v1_2 = FIELD(temp_s0, s32, 0x24) - 1;
        FIELD(temp_s0, s32, 0x24) = temp_v1_2;
        if (temp_v1_2 == 0) {
            func_001AECB0((s32)F2_func_0055BB20);
            func_001BA870();
            if (*D_00306658 == 0) {
                func_005403B0(arg0);
                return;
            }
            D_00306658[0] = 0;
            D_002F88D0 = 1;
            FIELD(arg0, s32, 0x70) = 1;
        }
        break;
    }
}


void F2_func_0055BE10(s32 arg0, u8 *arg1) {
    u8 frame[0x90];

    s32 temp_v0;

    D_00306590.unk3C = 2;
    switch (arg0) {
    case 0:
        func_001ADA60(0, 0, (s32)F2_D_0056C4A0, 0);
        F2_func_0034E310();
        D_0023BE38 = 2;
        break;
    case 1:
        if (FIELD(arg1, s8, 1) == 1) {
            func_001ADA60(0, 0, (s32)F2_D_0056C4C0, 0);
            F2_func_0034DC50(0);
        } else {
            F2_func_0034DC50(FIELD(arg1, s8, 3) + 1);
        }
        D_0023BE38 = 2;
        break;
    case 2:
        if (FIELD(arg1, s8, 1) == 0) {
            func_00349D00(0);
            strcpy((char *)(frame + 0x10), (const char *)F2_D_0056C4E0);
        } else {
            func_00349D00(1);
            strcpy((char *)(frame + 0x10), (const char *)F2_D_0056C500);
        }
        D_0023BE38 = 0;
        temp_v0 = func_001AA5C0((const char *)(frame + 0x10));
        if (temp_v0 >= 0) {
            func_0012A3F8(*D_0029B0B8, 3, temp_v0);
            func_001ADD00(0);
            func_001AD190(0);
            D_0023BE38 = 1;
        }
        break;
    }
}


s32 F2_func_0055BF40(u8 *arg0) {
    u8 frame[0xA0];
    s32 temp_v0_2;
    s8 temp_s0;
    s8 temp_v1;

    u8 *temp_v0;

    D_0023BE3C = 0;
    temp_v1 = FIELD(arg0, s8, 0);
    if (temp_v1 == -1) {
        return -1;
    }
    D_00306590.unk1A = (u16)temp_v1;
    if ((func_0034B080((s32)D_00306590.unk1A) == -1) || ((s32)D_00306590.unk1A < 6)) {
        F2_func_0055BE10((s32)D_00306590.unk1A, arg0);
    } else {
        F2_func_001AAD20();
        func_001AA600((s32)D_00306590.unk1A);
        if (D_00306590.unk1A == 6) {
            if ((FIELD(arg0, s8, 1) == 9) && (FIELD(arg0, s8, 2) == 2)) {
                D_0048BF60.unk3B = 2;
                D_0048BF60.msgs[0][0] = (u8)FIELD(arg0, s8, 1);
                D_0048BF60.msgs[0][1] = (u8)FIELD(arg0, s8, 2);
                D_0048BF60.msgs[0][2] = (u8)FIELD(arg0, s8, 3);
                D_0048BF60.msgs[1][0] = 0x17;
                D_0048BF60.msgs[1][1] = 0;
                D_0048BF60.msgs[1][2] = (u8)FIELD(arg0, s8, 3);
            } else {
                goto block_10;
            }
        } else {
block_10:
            if (D_00306590.unk1A == 6) {
                if (FIELD(arg0, s8, 1) == 0xA) {
                    D_0048BF60.unk3B = 2;
                    D_0048BF60.msgs[0][0] = (u8)FIELD(arg0, s8, 1);
                    D_0048BF60.msgs[0][1] = (u8)FIELD(arg0, s8, 2);
                    D_0048BF60.msgs[1][0] = 0x17;
                    D_0048BF60.msgs[0][2] = 0;
                    D_0048BF60.msgs[1][1] = 0;
                    D_0048BF60.msgs[1][2] = (u8)FIELD(arg0, s8, 3);
                } else {
                    goto block_14;
                }
            } else {
block_14:
                D_0048BF60.unk3B = 1;
                D_0048BF60.msgs[0][0] = (u8)FIELD(arg0, s8, 1);
                D_0048BF60.msgs[0][1] = (u8)FIELD(arg0, s8, 2);
                D_0048BF60.msgs[0][2] = (u8)FIELD(arg0, s8, 3);
            }
        }
        D_00306590.unk0 = 1;
        D_00306590.unk3C = 1;
        func_00349B40();
        D_0023BE38 = 0;
        sprintf((char *)(frame + 0x20), (const char *)F2_D_0056C520, FIELD(arg0, s8, 0), FIELD(arg0, s8, 1), FIELD(arg0, s8, 2));
        temp_s0 = FIELD(arg0, s8, 3);
        temp_v0 = (u8 *)(strlen((const char *)(frame + 0x20)) + (s32)frame);
        FIELD(temp_v0, s8, 0x20) = (s8)(temp_s0 + 0x61);
        FIELD(temp_v0, s8, 0x21) = 0;
        strcat((char *)(frame + 0x20), (const char *)F2_D_0056C538);
        temp_v0_2 = func_001AA5C0((const char *)(frame + 0x20));
        if (temp_v0_2 >= 0) {
            func_0012A3F8(*D_0029B0B8, 3, temp_v0_2);
            func_001ADD00(0);
            func_001AD190(0);
            D_0023BE38 = 1;
        }
    }
    return 0;
}


s32 func_00549470(void) {
    switch (D_0023BE38) {
    case 0:
    case 1:
        if (func_0034A2F0() == 0) {
            D_0023BE38 = 0;
            func_001ADD90(0);
            return 1;
        }
    default:
        return 0;
    case 2:
        if (func_0034A2F0() == 0) {
            D_0023BE38 = 0;
            F2_func_001ADB80(0);
            return 1;
        }
        return 0;
    }
}


s32 func_00549550(void) {
    switch (D_0023BE38) {
    case 0:
    case 1:
        if (func_0034A290() == 2) {
            if (D_0023BE38 != 0) {
                func_001AD1E0(0);
            }
            return 1;
        }
    default:
        return 0;
    case 2:
        switch (D_0023BE3C) {
        case 0:
            if (func_001ADBA0(0) != 0) {
                D_0023BE3C += 1;
            case 1:
                if (func_0034A290() == 2) {
                    func_001ADC30(0);
                    D_0023BE3C += 1;
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        break;
    }
}


void func_00549640(void) {
    if (D_0023BE38 == 2) {
        F2_func_001ADB80(0);
    } else if (D_0023BE38 != 0) {
        D_0023BE38 = 0;
        func_001ADD90(0);
    }
    func_00349E20();
}


void func_00549690(u8 *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;

    s8 temp_a0;

    temp_f1 = F2_D_0024B098 + F2_D_00249198;
    F2_D_0024B098 = temp_f1;
    if (!(temp_f1 < 512.0f)) {
        F2_D_0024B098 = temp_f1 - 512.0f;
    }
    temp_f1_2 = F2_D_0024B09C + F2_D_002491EC;
    F2_D_0024B09C = temp_f1_2;
    if (!(temp_f1_2 < 512.0f)) {
        F2_D_0024B09C = temp_f1_2 - 512.0f;
    }
    temp_a0 = FIELD(arg0, s8, 1);
    switch (temp_a0) {
    case 0:
        D_0023BE40 = (s32)((u8 *)(u8 *)arg0 + 0x228);
        D_0030665C[0] = 0;
        memset((u8 *) D_0023BE40, 0, 0x624);
        func_005498E0();
        FIELD(D_0023BE40, s32, 0x20) = (s32)FIELD(arg0, s32, 0x18);
        FIELD(D_0023BE40, s32, 0x24) = (s32)FIELD(arg0, s32, 0x1C);
        FIELD(D_0023BE40, s32, 0x28) = (s32)FIELD(arg0, s32, 0x24);
        FIELD(D_0023BE40, s32, 0x2C) = (s32)FIELD(arg0, s32, 0x28);
        FIELD(D_0023BE40, s32, 0x30) = (s32)FIELD(arg0, s32, 0x2C);
        FIELD(D_0023BE40, s32, 0x34) = (s32)FIELD(arg0, s32, 0x30);
        FIELD(D_0023BE40, s32, 0x194) = (s32)D_00306590.unk3D;
        FIELD(D_0023BE40, s32, 0x190) = (s32)D_00306590.unk3D;
        func_001B39B0(7);
        if (func_001B6980(0x52) != 0) {
            FIELD(D_0023BE40, s32, 0x170) = 6;
        } else if ((s32)D_00306590.unk10[1] >= 2) {
            FIELD(D_0023BE40, s32, 0x170) = 8;
            FIELD(D_0023BE40, s32, 0x174) = 1;
        } else {
            FIELD(D_0023BE40, s32, 0x170) = 7;
            FIELD(D_0023BE40, s32, 0x174) = 0;
        }
        FIELD(arg0, s8, 1) = (s8)(FIELD(arg0, s8, 1) + 1);
        break;
    case 1:
        func_00549B00(arg0, (s32)FIELD(arg0, u16, 0x58), (s32)FIELD(arg0, u16, 0x5A));
        if (func_001B6980(0x52) == 0) {
            FIELD(D_0023BE40, s32, 0x184) = 0;
            FIELD(D_0023BE40, s32, 0x188) = 0;
        }
        break;
    case 2:
        if (*D_0030665C != 0) {
            FIELD(arg0, s8, 1) = (s8)(temp_a0 + 1);
            func_001C0940(1, 1);
            return;
        }
        func_0054BFE0();
        func_005403B0(arg0);
        break;
    case 3:
        if (F2_func_001C2E20() == 0) {
            func_0054BFE0();
            func_005403B0(arg0);
        }
        break;
    }
}


void func_005498E0(void) {
    s8 temp_v1;
    s8 temp_v1_2;

    u8 temp_v1_3;

    FIELD(D_0023BE40, u8, 0x17) = (u8)D_00306590.unk2C;
    FIELD(D_0023BE40, u8, 0x18) = (u8)D_00306590.vibration;
    FIELD(D_0023BE40, u8, 0x14) = (u8)D_00306590.sound;
    FIELD(D_0023BE40, u8, 0x16) = (u8)D_00306590.seVol;
    FIELD(D_0023BE40, u8, 0x15) = (u8)D_00306590.bgmVol;
    FIELD(D_0023BE40, s8, 0x1A) = (s8)D_00306590.adjustX;
    FIELD(D_0023BE40, s8, 0x1B) = (s8)D_00306590.adjustY;
    FIELD(D_0023BE40, u8, 0x19) = (u8)D_00306590.brightness;
    FIELD(D_0023BE40, u8, 0x1C) = (u8)D_00306590.unk3D;
    if ((s32)FIELD(D_0023BE40, u8, 0x17) >= 6) {
        FIELD(D_0023BE40, u8, 0x17) = 0;
    }
    FIELD(D_0023BE40, u8, 0x18) = (u8)(FIELD(D_0023BE40, u8, 0x18) & 1);
    FIELD(D_0023BE40, u8, 0x14) = (u8)(FIELD(D_0023BE40, u8, 0x14) & 1);
    if ((s32)FIELD(D_0023BE40, u8, 0x15) >= 8) {
        FIELD(D_0023BE40, u8, 0x15) = 7;
    }
    if ((s32)FIELD(D_0023BE40, u8, 0x16) >= 8) {
        FIELD(D_0023BE40, u8, 0x16) = 7;
    }
    temp_v1 = FIELD(D_0023BE40, s8, 0x1A);
    if ((temp_v1 < -0xA) || (temp_v1 >= 0xB)) {
        FIELD(D_0023BE40, s8, 0x1A) = 0;
    }
    temp_v1_2 = FIELD(D_0023BE40, s8, 0x1B);
    if ((temp_v1_2 < -0xA) || (temp_v1_2 >= 0xB)) {
        FIELD(D_0023BE40, s8, 0x1B) = 0;
    }
    temp_v1_3 = FIELD(D_0023BE40, u8, 0x19);
    if (((s32)temp_v1_3 < 0x38) || ((s32)temp_v1_3 >= 0xA5)) {
        FIELD(D_0023BE40, u8, 0x19) = 0x80;
    }
    func_00549A50();
}


void func_00549A50(void) {
    D_00306590.unk2C = FIELD(D_0023BE40, u8, 0x17);
    D_00306590.vibration = FIELD(D_0023BE40, u8, 0x18);
    D_00306590.sound = FIELD(D_0023BE40, u8, 0x14);
    D_00306590.seVol = FIELD(D_0023BE40, u8, 0x16);
    D_00306590.bgmVol = FIELD(D_0023BE40, u8, 0x15);
    D_00306590.adjustX = FIELD(D_0023BE40, s8, 0x1A);
    D_00306590.adjustY = FIELD(D_0023BE40, s8, 0x1B);
    D_00306590.brightness = FIELD(D_0023BE40, u8, 0x19);
    D_00306590.unk3D = (u8)FIELD(D_0023BE40, s8, 0x1C);
}


void func_00549AC0(void) {
    FIELD(D_0023BE40, s8, 3) = 0;
    FIELD(D_0023BE40, s8, 2) = 0;
    FIELD(D_0023BE40, s8, 1) = 0;
    FIELD(D_0023BE40, s16, 0xA) = 0;
    FIELD(D_0023BE40, s16, 8) = 0;
    FIELD(D_0023BE40, s16, 6) = 0;
}


void func_00549B00(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a0_2;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_v1;
    s32 var_v1_2;
    u16 temp_a0;
    u16 temp_v1_4;
    u16 temp_v1_5;

    u8 temp_v1;

    temp_v1 = FIELD(D_0023BE40, u8, 1);
    if (temp_v1 >= 6) {
        return;
    }
    switch (temp_v1) {
    case 0: goto sw1_0;
    case 1: goto sw1_1;
    case 2: goto sw1_2;
    case 3: goto sw1_3;
    case 4: goto sw1_4;
    case 5: goto sw1_5;
    }
sw1_0:;
    func_001BA7A0(8);
    FIELD(D_0023BE40, s32, 0x15C) = 0x14;
    FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 2);
    func_001AEC40((s32)F2_func_00564340);
    func_001AEC40((s32)F2_func_0055CB80);
    return;
sw1_1:;
    temp_v0 = FIELD(D_0023BE40, s32, 0x15C) - 1;
    FIELD(D_0023BE40, s32, 0x15C) = temp_v0;
    if (temp_v0 != 0) {
        func_001BA7A0(8);
        return;
    }
    FIELD(D_0023BE40, s32, 0x15C) = 0x14;
    FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 1);
    func_001BA7A0(8);
    return;
sw1_2:;
    temp_v1_2 = FIELD(D_0023BE40, s32, 0x15C) - 1;
    FIELD(D_0023BE40, s32, 0x15C) = temp_v1_2;
    if (temp_v1_2 != 0) {
        return;
    }
    FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 1);
    return;
sw1_3:;
    temp_s0 = arg1 & 0xFFFF;
    var_v1 = temp_s0 & 0x20;
    if (!(temp_s0 & 0x10)) {
        if (var_v1 == 0) {
            temp_a0_2 = temp_s0 | (arg2 & 0xFFFF);
            if (!(temp_a0_2 & 1)) {
                goto block_18;
            }
            var_v1_2 = temp_a0_2 & 2;
            if (FIELD(D_0023BE40, u16, 4) == 0) {
                if (var_v1_2 == 0) {
                    return;
                }
                if (FIELD(D_0023BE40, u16, 4) == (FIELD(D_0023BE40, s32, 0x170) - 1)) {
                    return;
                }
                func_001B6EF0(2);
                FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) + 1);
                return;
            }
            func_001B6EF0(2);
            FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) - 1);
            return;
        }
        func_001B6EF0(4);
        FIELD(D_0023BE40, s32, 0x15C) = 0xA;
        func_001BA7A0(9);
        FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 1);
        FIELD(D_0023BE40, s8, 2) = 0;
        return;
    }
    func_001B6EF0(1);
    temp_a0 = FIELD(D_0023BE40, s32, 0x170) - 1;
    if (FIELD(D_0023BE40, u16, 4) == temp_a0) {
        FIELD(D_0023BE40, s32, 0x15C) = 0x14;
        func_001BA7A0(7);
        FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 1);
        FIELD(D_0023BE40, s8, 2) = 0;
        return;
    }
    FIELD(D_0023BE40, u16, 4) = temp_a0;
    var_v1 = temp_s0 & 0x20;
    if (var_v1 == 0) {
        temp_a0_2 = temp_s0 | (arg2 & 0xFFFF);
        if (!(temp_a0_2 & 1)) {
            goto block_18;
        }
        var_v1_2 = temp_a0_2 & 2;
        if (FIELD(D_0023BE40, u16, 4) == 0) {
            if (var_v1_2 == 0) {
                return;
            }
            if (FIELD(D_0023BE40, u16, 4) == (FIELD(D_0023BE40, s32, 0x170) - 1)) {
                return;
            }
            func_001B6EF0(2);
            FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) + 1);
            return;
        }
        func_001B6EF0(2);
        FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) - 1);
        return;
    }
    func_001B6EF0(4);
    FIELD(D_0023BE40, s32, 0x15C) = 0xA;
    func_001BA7A0(9);
    FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 1);
    FIELD(D_0023BE40, s8, 2) = 0;
    return;
    FIELD(D_0023BE40, s32, 0x15C) = 0x14;
    func_001BA7A0(7);
    FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 1);
    FIELD(D_0023BE40, s8, 2) = 0;
    return;
    var_v1 = temp_s0 & 0x20;
    if (var_v1 == 0) {
        temp_a0_2 = temp_s0 | (arg2 & 0xFFFF);
        if (!(temp_a0_2 & 1)) {
            goto block_18;
        }
        var_v1_2 = temp_a0_2 & 2;
        if (FIELD(D_0023BE40, u16, 4) == 0) {
            if (var_v1_2 == 0) {
                return;
            }
            if (FIELD(D_0023BE40, u16, 4) == (FIELD(D_0023BE40, s32, 0x170) - 1)) {
                return;
            }
            func_001B6EF0(2);
            FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) + 1);
            return;
        }
        func_001B6EF0(2);
        FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) - 1);
        return;
    }
    func_001B6EF0(4);
    FIELD(D_0023BE40, s32, 0x15C) = 0xA;
    func_001BA7A0(9);
    FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 1);
    FIELD(D_0023BE40, s8, 2) = 0;
    return;
    temp_a0_2 = temp_s0 | (arg2 & 0xFFFF);
    if (!(temp_a0_2 & 1)) {
        goto block_18;
    }
    var_v1_2 = temp_a0_2 & 2;
    if (FIELD(D_0023BE40, u16, 4) == 0) {
        if (var_v1_2 == 0) {
            return;
        }
        if (FIELD(D_0023BE40, u16, 4) == (FIELD(D_0023BE40, s32, 0x170) - 1)) {
            return;
        }
        func_001B6EF0(2);
        FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) + 1);
        return;
    }
    func_001B6EF0(2);
    FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) - 1);
    return;
block_18:
    var_v1_2 = temp_a0_2 & 2;
    if (var_v1_2 == 0) {
        return;
    }
    if (FIELD(D_0023BE40, u16, 4) == (FIELD(D_0023BE40, s32, 0x170) - 1)) {
        return;
    }
    func_001B6EF0(2);
    FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) + 1);
    return;
sw1_4:;
    temp_v1_3 = FIELD(D_0023BE40, s32, 0x15C) - 1;
    FIELD(D_0023BE40, s32, 0x15C) = temp_v1_3;
    if (temp_v1_3 != 0) {
        return;
    }
    func_001AECB0((s32)F2_func_0055CB80);
    if (FIELD(D_0023BE40, u16, 4) != (FIELD(D_0023BE40, s32, 0x170) - 1)) {
        FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 1);
        return;
    }
    func_001AECB0((s32)F2_func_00564340);
    func_001B9140(3);
    func_001BA870();
    FIELD(arg0, s8, 1) = (s8)(FIELD(arg0, s8, 1) + 1);
    return;
    FIELD(D_0023BE40, u8, 1) = (u8)(FIELD(D_0023BE40, u8, 1) + 1);
    return;
sw1_5:;
    if (FIELD(D_0023BE40, s32, 0x174) != 0) {
        goto block_35;
    }
    temp_v1_4 = FIELD(D_0023BE40, u16, 4);
    if (temp_v1_4 >= 7) {
        return;
    }
    switch (temp_v1_4) {
    case 0: goto sw2_0;
    case 1: goto sw2_1;
    case 2: goto sw2_2;
    case 3: goto sw2_3;
    case 4: goto sw2_4;
    case 5: goto sw2_5;
    }
sw2_0:;
    F2_func_0055D520((s32)arg0, arg1, arg2);
    return;
sw2_1:;
    func_0054ADF0((s32)arg0, arg1, arg2);
    return;
sw2_2:;
    F2_func_0055CE10((s32)arg0, arg1, arg2);
    return;
sw2_3:;
    func_0054B3A0((s32)arg0, arg1, arg2);
    return;
sw2_4:;
    func_0054B7E0((s32)arg0, arg1, arg2);
    return;
sw2_5:;
    F2_func_0055F4C0((s32)arg0, arg1);
    return;
block_35:
    temp_v1_5 = FIELD(D_0023BE40, u16, 4);
    if (temp_v1_5 >= 8) {
        return;
    }
    switch (temp_v1_5) {
    case 0: goto sw3_0;
    case 1: goto sw3_1;
    case 2: goto sw3_2;
    case 3: goto sw3_3;
    case 4: goto sw3_4;
    case 5: goto sw3_5;
    case 6: goto sw3_6;
    }
sw3_0:;
    F2_func_0055D520((s32)arg0, arg1, arg2);
    return;
sw3_1:;
    func_0054ADF0((s32)arg0, arg1, arg2);
    return;
sw3_2:;
    F2_func_0055CE10((s32)arg0, arg1, arg2);
    return;
sw3_3:;
    func_0054B3A0((s32)arg0, arg1, arg2);
    return;
sw3_4:;
    func_0054B7E0((s32)arg0, arg1, arg2);
    return;
sw3_5:;
    F2_func_0055F4C0((s32)arg0, arg1);
    return;
sw3_6:;
    F2_func_0055EF20((s32)arg0, arg1);
    return;
}


void F2_func_0055CB80(void) {
    u8 frame[0xA0];
    s16 *var_v0_2;
    s16 temp_v0;
    s32 temp_a1;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s1;
    s32 var_v0;
    s8 **var_s0;
    s8 *temp_a0;
    u8 *var_a1;
    u8 *var_a2;

    u8 *var_s2;

    func_0054BFF0(F2_D_0056A4C0, 6, -1);
    var_a1 = (frame + 0x90);
    var_a2 = F2_D_0056A508;
    var_a0 = 3;
    do {
        var_a0 -= 1;
        temp_v0 = FIELD(var_a2, s16, 2);
        FIELD(var_a1, s16, 0) = (s16)FIELD(var_a2, s16, 0);
        var_a2 += 4;
        FIELD(var_a1, s16, 2) = temp_v0;
        var_a1 += 4;
    } while (var_a0 > 0);
    if (FIELD(D_0023BE40, s32, 0x174) == 0) {
        var_s2 = F2_D_0056A520;
    } else {
        var_s2 = F2_D_0056A570;
    }
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    var_s0 = (s8 **)F2_func_001C1BC0();
    var_s1 = 0;
loop_25:
    temp_a1 = FIELD(D_0023BE40, s32, 0x170);
    if (var_s1 < (temp_a1 + 1)) {
        if (FIELD(D_0023BE40, s32, 0x174) == 0) {
            if (var_s1 == temp_a1) {
                var_s0 = (s8 **)((u8 *)var_s0 + 4);
            }
        }
        temp_s4 = (var_s1 != 0) ? 0x14 : 0x18;
        func_001B4300(temp_s4);
        temp_v0_2 = F2_func_001B6150((char *)(*var_s0));
        temp_s4_2 = temp_v0_2 * ((temp_s4 < 0) ? (s32)(temp_s4 + 1) >> 1 : temp_s4 >> 1);
        if (var_s1 != 0) {
            temp_v1 = 0x280 - (temp_s4_2 + 0x28);
            var_v0 = temp_v1 >> 1;
            FIELD(frame, s16, 0x96) = FIELD(var_s2, s16, 2);
            FIELD(frame, s16, 0x9A) = FIELD(var_s2, s16, 6);
            var_s2 += 8;
            if (temp_v1 < 0) {
                var_v0 = (s32)(temp_v1 + 1) >> 1;
            }
            FIELD(frame, s16, 0x94) = (s16)var_v0;
            FIELD(frame, s16, 0x98) = temp_s4_2 + 0x28;
            if (((var_s1 - 1) == FIELD(D_0023BE40, u16, 4)) && (FIELD(D_0023BE40, u8, 1) != 0)) {
                func_0054BFF0((frame + 0x90), 1, D_0023A44C);
            } else {
                func_0054BFF0((frame + 0x90), 1, D_0023A448);
            }
        }
        temp_v0_3 = 0x280 - temp_s4_2;
        var_a0_2 = temp_v0_3 >> 1;
        if (temp_v0_3 < 0) {
            var_a0_2 = (s32)(temp_v0_3 + 1) >> 1;
        }
        if (FIELD(D_0023BE40, s32, 0x174) == 0) {
            var_v0_2 = &F2_D_0056A560[var_s1];
        } else {
            var_v0_2 = &F2_D_0056A5B0[var_s1];
        }
        func_001B4320(var_a0_2, (s32) *var_v0_2);
        temp_a0 = *var_s0;
        var_s0 = (s8 **)((u8 *)var_s0 + 4);
        func_001B43C0((u8 *) temp_a0);
        var_s1 += 1;
        goto loop_25;
    }
}


void func_0054A0C0(void) {
    memcpy(D_00306390, (const void *)(D_0023BE40 + 0x14), 0x10);
    func_001B9410();
}


void F2_func_0055CE10(s32 arg1, s32 arg2, s32 a2) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 var_v1;
    s32 var_v1_2;
    u8 temp_a0_4;
    u8 temp_v1_3;
    u8 temp_v1_4;

    switch (FIELD(D_0023BE40, u8, 2)) {
    case 0:
        FIELD(D_0023BE40, s32, 0x164) = 0;
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(0xA);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        func_001AEC40((s32)F2_func_0055D0C0);
        break;
    case 1:
        temp_v1_2 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_2;
        if (temp_v1_2 == 0) {
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
            return;
        }
        break;
    case 2:
        FIELD(D_0023BE40, s8, 0x1E) = 0;
        FIELD(D_0023BE40, u8, 0x1D) = (u8)D_00306590.brightness;
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        break;
    case 3:
        temp_a0 = arg2 & 0xFFFF;
        if (temp_a0 & 0x10) {
            func_001B6EF0(1);
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
            return;
        }
        if (temp_a0 & 0x4000) {
            func_001B6EF0(4);
            FIELD(D_0023BE40, u8, 0x19) = 0x80;
            return;
        }
        temp_a0_2 = (a2 & 0xFFFF) | temp_a0;
        if (temp_a0_2 & 4) {
            temp_v1_3 = FIELD(D_0023BE40, u8, 0x19);
            temp_a1 = temp_v1_3 - 0x80;
            if (temp_a1 == 0) {
                var_v1 = temp_v1_3 - 2;
                goto block_19;
            }
            if (temp_a1 > 0) {
                var_v1 = temp_v1_3 - 1;
                if (var_v1 >= 0x39) {
                    goto block_19;
                }
            } else {
                var_v1 = temp_v1_3 - 2;
                if (var_v1 >= 0x39) {
block_19:
                    FIELD(D_0023BE40, u8, 0x19) = (u8)var_v1;
                }
            }
            if (temp_a1 != (FIELD(D_0023BE40, u8, 0x19) - 0x80)) {
                func_001B6EF0(2);
                return;
            }
        } else if (temp_a0_2 & 8) {
            temp_v1_4 = FIELD(D_0023BE40, u8, 0x19);
            temp_a0_3 = temp_v1_4 - 0x80;
            if (temp_a0_3 == 0) {
                var_v1_2 = temp_v1_4 + 1;
                goto block_30;
            }
            if (temp_a0_3 > 0) {
                var_v1_2 = temp_v1_4 + 1;
                if (var_v1_2 < 0xA4) {
                    goto block_30;
                }
            } else {
                var_v1_2 = temp_v1_4 + 2;
                if (var_v1_2 < 0xA4) {
block_30:
                    FIELD(D_0023BE40, u8, 0x19) = (u8)var_v1_2;
                }
            }
            if (temp_a0_3 != (FIELD(D_0023BE40, u8, 0x19) - 0x80)) {
                func_001B6EF0(2);
            }
        }
        break;
    case 4:
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(9);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        break;
    case 5:
        temp_v1_5 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_5;
        if (temp_v1_5 == 0) {
            func_001AECB0((s32)F2_func_0055D0C0);
            temp_a0_4 = FIELD(D_0023BE40, u8, 0x1D);
            if (temp_a0_4 != D_00306590.brightness) {
                D_00306590.brightness = FIELD(D_0023BE40, u8, 0x19);
                func_0054A0C0();
                D_0030665C[0] = 1;
                func_00549AC0();
                return;
            }
            D_00306590.brightness = temp_a0_4;
            func_00549AC0();
        }
        break;
    }
}


s32 func_0054A610(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a0;
    s32 temp_v1;
    s32 var_s0;

    s32 var_v0;

    temp_v1 = arg0 & 0xFFFF;
    var_s0 = arg1;
    temp_a0 = var_s0;
    if (temp_v1 & 1) {
        var_v0 = temp_v1 & 2;
        if ((var_s0 - arg3) >= 0) {
            var_s0 -= arg3;
            goto block_3;
        }
    } else {
block_3:
        var_v0 = temp_v1 & 2;
    }
    if ((var_v0 != 0) && ((var_s0 + arg3) < arg2)) {
        var_s0 += arg3;
    }
    if (var_s0 != temp_a0) {
        func_001B6EF0(2);
    }
    return var_s0;
}


s32 func_0054A680(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a0;
    s32 temp_v1;
    s32 var_s0;

    s32 var_v0;

    temp_v1 = arg0 & 0xFFFF;
    var_s0 = arg1;
    temp_a0 = var_s0;
    if (temp_v1 & 4) {
        var_s0 -= arg3;
        var_v0 = temp_v1 & 8;
        if (var_s0 < 0) {
            var_s0 += arg2;
            goto block_3;
        }
    } else {
block_3:
        var_v0 = temp_v1 & 8;
    }
    if (var_v0 != 0) {
        var_s0 += arg3;
        if (var_s0 >= arg2) {
            var_s0 -= arg2;
        }
    }
    if (var_s0 != temp_a0) {
        func_001B6EF0(2);
    }
    return var_s0;
}


s32 func_0054A700(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a0;
    s32 temp_v1;
    s32 var_s0;

    s32 var_v0;

    temp_v1 = arg0 & 0xFFFF;
    var_s0 = arg1;
    temp_a0 = var_s0;
    if (temp_v1 & 4) {
        var_v0 = temp_v1 & 8;
        if ((var_s0 - arg3) >= 0) {
            var_s0 -= arg3;
            goto block_3;
        }
    } else {
block_3:
        var_v0 = temp_v1 & 8;
    }
    if ((var_v0 != 0) && ((var_s0 + arg3) < arg2)) {
        var_s0 += arg3;
    }
    if (var_s0 != temp_a0) {
        func_001B6EF0(2);
    }
    return var_s0;
}


void F2_func_0055D520(s32 arg1, s32 arg2, s32 a2) {
    s32 temp_a3_2;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_3;
    u16 temp_v1_2;
    u8 temp_a2;

    switch (FIELD(D_0023BE40, u8, 2)) {
    case 0:
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(0xA);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        func_001AEC40((s32)F2_func_0055D7A0);
        break;
    case 1:
        temp_v1 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1;
        if (temp_v1 == 0) {
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        }
        break;
    case 2:
        temp_a3_2 = arg2 & 0xFFFF;
        if (temp_a3_2 & 0x10) {
            func_001B6EF0(1);
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
            return;
        }
        if (temp_a3_2 & 0x4000) {
            func_001B6EF0(4);
            FIELD(D_0023BE40, u8, 0x17) = 0;
            FIELD(D_0023BE40, u8, 0x18) = 1;
            return;
        }
        temp_s0 = (a2 & 0xFFFF) | temp_a3_2;
        temp_v0 = func_0054A610(temp_s0 & 0xFFFF, (s32)FIELD(D_0023BE40, u16, 6), 2, 1);
        temp_v1_2 = FIELD(D_0023BE40, u16, 6);
        if (temp_v0 != temp_v1_2) {
            FIELD(D_0023BE40, u16, 6) = (u16)temp_v0;
            return;
        }
        switch (temp_v1_2) {
        case 0:
            temp_v0_2 = func_0054A680(temp_s0 & 0xFFFF, (s32)FIELD(D_0023BE40, u8, 0x17), 6, 1);
            if (temp_v0_2 != FIELD(D_0023BE40, u8, 0x17)) {
                FIELD(D_0023BE40, u8, 0x17) = (u8)temp_v0_2;
                return;
            }
            break;
        case 1:
            temp_v0_3 = func_0054A700(temp_s0 & 0xFFFF, (s32)FIELD(D_0023BE40, u8, 0x18), 2, 1);
            if (temp_v0_3 != FIELD(D_0023BE40, u8, 0x18)) {
                FIELD(D_0023BE40, u8, 0x18) = (u8)temp_v0_3;
                if (FIELD(D_0023BE40, u8, 0x18) == 1) {
                    func_001B8E60(0, 2);
                    return;
                }
            }
            break;
        }
        break;
    case 3:
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(9);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        break;
    case 4:
        temp_v1_3 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_3;
        if (temp_v1_3 == 0) {
            func_001AECB0((s32)F2_func_0055D7A0);
            temp_a2 = FIELD(D_0023BE40, u8, 0x17);
            if ((D_00306590.unk2C != temp_a2) || (D_00306590.vibration != FIELD(D_0023BE40, u8, 0x18))) {
                D_00306590.unk2C = temp_a2;
                D_00306590.vibration = FIELD(D_0023BE40, u8, 0x18);
                func_0054A0C0();
                D_0030665C[0] = 1;
                func_00549AC0();
                return;
            }
            func_00549AC0();
        }
        break;
    }
}


void F2_func_0055D7A0(void) {
    u8 frame[0x90];
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s5_2;
    s32 temp_s5_3;
    s32 temp_s5_4;
    s32 temp_s6_2;
    s32 var_s1_2;
    s32 temp_v0_2;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s4;
    s32 var_v0;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s8 **temp_s2;
    s8 **temp_s6;
    s8 *temp_s1;
    s8 *temp_s3_3;
    s8 *temp_s4_2;
    s8 *temp_s4_3;
    u8 *var_s0;
    u8 *temp_a0;
    u8 *temp_v0;
    u8 *temp_v0_3;
    u8 *temp_v0_5;
    u8 *temp_v1;

    var_s1 = 0;
    var_s0 = F2_D_0056A650;
    do {
        if ((var_s1 != 0x2C) && (var_s1 != 0x2E)) {
            if (var_s1 == 0xD) {
                if (FIELD(D_0023BE40, u8, 0x18) != 0) {
                    goto block_6;
                }
            } else {
block_6:
                if ((var_s1 != 0xE) || (FIELD(D_0023BE40, u8, 0x18) != 1)) {
                    if (FIELD(var_s0, s8, 2) == 0) {
                        func_0054BFF0(var_s0, 1, -1);
                    } else {
                        var_v0 = var_s1 < 0x11;
                        if (var_s1 >= 7) {
                            if (var_s1 < 9) {
                                if ((var_s1 - 7) == FIELD(D_0023BE40, u16, 6)) {
                                    func_0054BFF0(var_s0, 1, D_0023A44C);
                                } else {
                                    func_0054BFF0(var_s0, 1, D_0023A448);
                                }
                            } else {
                                var_v0 = var_s1 < 0x11;
                                goto block_17;
                            }
                        } else {
block_17:
                            if ((var_v0 == 0) && (var_s1 < 0x1E)) {
                                func_0054BFF0(var_s0, 1, F2_D_0056A8C0[FIELD(D_0023BE40, u8, 0x17)]);
                            } else {
                                func_0054BFF0(var_s0, 1, D_0023A448);
                            }
                        }
                    }
                }
            }
        }
        var_s1 += 1;
        var_s0 += 0xC;
    } while (var_s1 < 0x34);
    temp_s2 = (s8 **)F2_func_001C1BE0();
    temp_s6 = (s8 **)F2_func_001C1C00();
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4300(0x14);
    func_001B4380(0x80808080U);
    var_s0_2 = 0;
    var_v1 = 0 * 4;
    do {
        temp_s1 = FIELD(((u8 *)temp_s2 + var_v1), s8 *, 0);
        temp_v0 = F2_D_0056A5D0 + (var_s0_2 * 6);
        temp_s4 = FIELD(temp_v0, s16, 0);
        temp_s3 = FIELD(temp_v0, s16, 2);
        temp_s5 = FIELD(temp_v0, s16, 4);
        temp_v0_2 = temp_s5 - (F2_func_001B6150((char *)temp_s1) * 0xA);
        var_v1_2 = temp_v0_2 >> 1;
        if (temp_v0_2 < 0) {
            var_v1_2 = (s32) (temp_v0_2 + 1) >> 1;
        }
        func_001B4320(temp_s4 + var_v1_2, temp_s3 + 2);
        func_001B43C0((u8 *) temp_s1);
        var_s0_2 += 1;
        var_v1 = var_s0_2 * 4;
    } while (var_s0_2 < 8);
    temp_s4_2 = temp_s6[FIELD(D_0023BE40, u8, 0x17)];
    while (var_s0_2 < 0xB) {
        temp_v1 = F2_D_0056A5D0 + (var_s0_2 * 6);
        temp_v0_3 = (u8 *)(temp_s4_2 + (var_s0_2 * 4));
        temp_s1_2 = FIELD(temp_v1, s16, 0);
        temp_s5_2 = FIELD(temp_v1, s16, 2);
        temp_s6_2 = FIELD(temp_v1, s16, 4);
        temp_v0_4 = temp_s6_2 - (F2_func_001B6150((char *)FIELD(temp_v0_3, s8 *, -0x20)) * 0xA);
        var_v1_3 = temp_v0_4 >> 1;
        if (temp_v0_4 < 0) {
            var_v1_3 = (s32) (temp_v0_4 + 1) >> 1;
        }
        func_001B4320(temp_s1_2 + var_v1_3, temp_s5_2 + 2);
        func_001B43C0(FIELD(((u8 *)temp_v0_3 - 0x20), u8 *, 0));
        var_s0_2 += 1;
    }
    while (var_s0_2 < 0xD) {
        temp_s4_3 = FIELD(&temp_s2[var_s0_2], s8 *, -0xC);
        temp_v0_5 = F2_D_0056A5D0 + (var_s0_2 * 6);
        temp_s3_2 = FIELD(temp_v0_5, s16, 0);
        temp_s1_3 = FIELD(temp_v0_5, s16, 2);
        temp_s5_3 = FIELD(temp_v0_5, s16, 4);
        temp_v0_6 = temp_s5_3 - (F2_func_001B6150((char *)temp_s4_3) * 0xA);
        var_v1_4 = temp_v0_6 >> 1;
        if (temp_v0_6 < 0) {
            var_v1_4 = (s32) (temp_v0_6 + 1) >> 1;
        }
        func_001B4320(temp_s3_2 + var_v1_4, temp_s1_3 + 2);
        func_001B43C0((u8 *) temp_s4_3);
        var_s0_2 += 1;
    }
    while (var_s0_2 < 0x15) {
        temp_s3_3 = FIELD(&temp_s2[var_s0_2], s8 *, -0xC);
        if (((var_s0_2 != 0x11) || (FIELD(D_0023BE40, u8, 0x18) != 0)) && ((var_s0_2 != 0x12) || (FIELD(D_0023BE40, u8, 0x18) != 1))) {
            temp_a0 = F2_D_0056A5D0 + (var_s0_2 * 6);
            temp_s5_4 = FIELD(temp_a0, s16, 2);
            var_s1_2 = FIELD(temp_a0, s16, 0);
            if ((var_s0_2 - 3) == 0xA) {
                var_s4 = 0x18;
                temp_v0_7 = 0x280 - (F2_func_001B6150((char *)temp_s3_3) * 0xC);
                var_s1_2 = (temp_v0_7 >> 1);
                if (temp_v0_7 < 0) {
                    var_s1_2 = ((s32) (temp_v0_7 + 1) >> 1);
                }
            } else {
                var_s4 = 0x14;
            }
            func_001B4300(var_s4);
            func_001B4320((s32) var_s1_2, (s32) temp_s5_4);
            if (var_s0_2 == 0xF) {
                FIELD(frame, u8, 0x88) = (s8) FIELD(D_0023BE40, u8, 0x17) + 0x41;
                FIELD(frame, s8, 0x89) = 0;
                func_001B43C0((frame + 0x88));
            } else {
                func_001B43C0((u8 *) temp_s3_3);
            }
        }
        var_s0_2 += 1;
    }
}


void func_0054ADF0(s32 arg1, s32 arg2, s32 a2) {
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1_2;
    s32 temp_v1_3;
    u16 temp_a0_2;
    u8 temp_a2;

    switch (FIELD(D_0023BE40, u8, 2)) {
    case 0:
        FIELD(D_0023BE40, s32, 0x168) = 0x14;
        func_001BA7A0(8);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        func_001AEC40((s32)F2_func_0055DF80);
        break;
    case 1:
        temp_v1_2 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_2;
        if (temp_v1_2 == 0) {
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
            return;
        }
        break;
    case 2:
        func_001B87F0(0, 1, 0);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
    case 3:
        temp_a0 = arg2 & 0xFFFF;
        if (temp_a0 & 0x10) {
            func_001B6EF0(1);
            func_001AD470();
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
            return;
        }
        if (temp_a0 & 0x4000) {
            func_001B6EF0(4);
            FIELD(D_0023BE40, u8, 0x14) = 0;
            FIELD(D_0023BE40, u8, 0x16) = 7;
            FIELD(D_0023BE40, u8, 0x15) = 7;
            func_001B6D70((s32)FIELD(D_0023BE40, u8, 0x14));
            func_001B6E30((s32)FIELD(D_0023BE40, u8, 0x15));
            func_001B6DA0((s32)FIELD(D_0023BE40, u8, 0x16));
            return;
        }
        temp_s0 = (a2 & 0xFFFF) | temp_a0;
        temp_v0 = func_0054A610(temp_s0 & 0xFFFF, (s32)FIELD(D_0023BE40, u16, 6), 3, 1);
        temp_a0_2 = FIELD(D_0023BE40, u16, 6);
        if (temp_v0 != temp_a0_2) {
            FIELD(D_0023BE40, u16, 6) = (u16)temp_v0;
            return;
        }
        if (temp_a0_2 != 3) {
            switch (temp_a0_2) {
            default:
                if (temp_a0_2 != 0) {
                    return;
                }
                temp_v0_2 = func_0054A680(temp_s0 & 0xFFFF, (s32)FIELD(D_0023BE40, u8, 0x14), 2, 1);
                if (temp_v0_2 != FIELD(D_0023BE40, u8, 0x14)) {
                    FIELD(D_0023BE40, u8, 0x14) = (u8)temp_v0_2;
                    func_001B6D70((s32)FIELD(D_0023BE40, u8, 0x14));
                    return;
                }
                break;
            case 1:
                temp_v0_3 = func_0054A700(temp_s0 & 0xFFFF, (s32)FIELD(D_0023BE40, u8, 0x15), 8, 1);
                if (FIELD(D_0023BE40, u8, 0x15) != temp_v0_3) {
                    FIELD(D_0023BE40, u8, 0x15) = (u8)temp_v0_3;
                    func_001B6E30((s32)FIELD(D_0023BE40, u8, 0x15));
                    return;
                }
                break;
            case 2:
                temp_v0_4 = func_0054A700(temp_s0 & 0xFFFF, (s32)FIELD(D_0023BE40, u8, 0x16), 8, 1);
                if (FIELD(D_0023BE40, u8, 0x16) != temp_v0_4) {
                    F2_func_001B9A70(0, 0);
                    FIELD(D_0023BE40, u8, 0x16) = (u8)temp_v0_4;
                    func_001B6DA0((s32)FIELD(D_0023BE40, u8, 0x16));
                    return;
                }
                break;
            }
        }
        break;
    case 4:
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(9);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        break;
    case 5:
        temp_v1_3 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_3;
        if (temp_v1_3 == 0) {
            func_001AECB0((s32)F2_func_0055DF80);
            func_001AD470();
            temp_a2 = FIELD(D_0023BE40, u8, 0x14);
            if ((D_00306590.sound != temp_a2) || (D_00306590.seVol != FIELD(D_0023BE40, u8, 0x16)) || (D_00306590.bgmVol != FIELD(D_0023BE40, u8, 0x15))) {
                D_00306590.sound = temp_a2;
                D_00306590.seVol = FIELD(D_0023BE40, u8, 0x16);
                D_00306590.bgmVol = FIELD(D_0023BE40, u8, 0x15);
                func_0054A0C0();
                D_0030665C[0] = 1;
                func_00549AC0();
                return;
            }
            func_00549AC0();
        }
        break;
    }
}


void F2_func_0055DF80(void) {
    u8 frame[0x80];
    s32 temp_s4;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s5;
    s32 temp_s3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v1;
    s8 **temp_s1;
    s8 **temp_s2;
    u32 var_s0;
    u8 *var_a1;
    u8 *var_a1_2;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_s1;
    u8 *temp_v0_3;

    temp_s2 = (s8 **)F2_func_001C1C60();
    var_s1 = F2_D_0056AB10;
    var_s3 = 0;
    do {
        if (FIELD(var_s1, s8, 2) == 0) {
            func_0054BFF0(var_s1, 1, -1);
        } else if ((var_s3 >= 8) && (var_s3 < 0xB)) {
            if ((var_s3 - 8) == FIELD(D_0023BE40, u16, 6)) {
                func_0054BFF0(var_s1, 1, D_0023A44C);
            } else {
                func_0054BFF0(var_s1, 1, D_0023A448);
            }
        } else {
            func_0054BFF0(var_s1, 1, D_0023A448);
        }
        var_s3 += 1;
        var_s1 += 0xC;
    } while (var_s3 < 0xD);
loop_24:
    var_a1 = (frame + 0x70);
    if (var_s3 < 0x14) {
        var_a0 = 3;
        var_a2 = var_s1;
        do {
            var_a0 -= 1;
            temp_v0 = FIELD(var_a2, s16, 2);
            FIELD(var_a1, s16, 0) = (s16) FIELD(var_a2, s16, 0);
            var_a2 += 4;
            FIELD(var_a1, s16, 2) = temp_v0;
            var_a1 += 4;
        } while (var_a0 > 0);
        if ((var_s3 - 0xD) < (s32) FIELD(D_0023BE40, u8, 0x15)) {
            func_0054BFF0((frame + 0x70), 1, -1);
        } else {
            func_0054BFF0((frame + 0x70), 1, -0xBFBFC0);
        }
        FIELD(frame, s16, 0x76) += 0x30;
        func_0054BFF0((frame + 0x70), 1, -0xBFBFC0);
        if ((var_s3 - 0xD) < (s32) FIELD(D_0023BE40, u8, 0x16)) {
            func_0054BFF0((frame + 0x70), 1, -1);
        } else {
            func_0054BFF0((frame + 0x70), 1, -0xBFBFC0);
        }
        var_s3 += 1;
        var_s1 += 0xC;
        goto loop_24;
    }
loop_30:
    var_a1_2 = (frame + 0x70);
    if (var_s3 < 0x16) {
        var_a0_2 = 3;
        var_a2_2 = var_s1;
        do {
            var_a0_2 -= 1;
            temp_v0_2 = FIELD(var_a2_2, s16, 2);
            FIELD(var_a1_2, s16, 0) = (s16) FIELD(var_a2_2, s16, 0);
            var_a2_2 += 4;
            FIELD(var_a1_2, s16, 2) = temp_v0_2;
            var_a1_2 += 4;
        } while (var_a0_2 > 0);
        func_0054BFF0((frame + 0x70), 1, -1);
        var_s3 += 1;
        var_s1 += 0xC;
        goto loop_30;
    }
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080U);
    var_s0 = 0;
    do {
        temp_s3 = (var_s0 != 0) ? 0x14 : 0x18;
        if (var_s0 == 2) {
            if (FIELD(D_0023BE40, u8, 0x14) == 0) {
                goto block_35;
            }
        } else {
block_35:
            if ((var_s0 != 3) || (FIELD(D_0023BE40, u8, 0x14) != 0)) {
                temp_s1 = &temp_s2[var_s0];
                temp_v0_3 = F2_D_0056AC20 + (var_s0 * 4);
                var_s5 = FIELD(temp_v0_3, s16, 0);
                temp_s4 = FIELD(temp_v0_3, s16, 2);
                temp_v0_4 = F2_func_001B6150((char *)(*temp_s1));
                var_v1 = temp_s3 >> 1;
                if (temp_s3 < 0) {
                    var_v1 = (s32) (temp_s3 + 1) >> 1;
                }
                temp_v0_5 = temp_v0_4 * var_v1;
                switch (var_s0) {
                case 0:
                    temp_v0_6 = 0x280 - temp_v0_5;
                    var_s5 = (temp_v0_6 >> 1);
                    if (temp_v0_6 < 0) {
                        var_s5 = ((s32) (temp_v0_6 + 1) >> 1);
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    temp_v1 = 0x68 - temp_v0_5;
                    var_v0 = temp_v1 >> 1;
                    if (temp_v1 < 0) {
                        var_v0 = (s32) (temp_v1 + 1) >> 1;
                    }
block_48:
                    var_s5 += var_v0;
                    break;
                case 4:
                case 5:
                    temp_v1_2 = 0xBC - temp_v0_5;
                    var_v0 = temp_v1_2 >> 1;
                    if (temp_v1_2 < 0) {
                        var_v0 = (s32) (temp_v1_2 + 1) >> 1;
                    }
                    goto block_48;
                }
                func_001B4300(temp_s3);
                func_001B4320((s32) var_s5, (s32) temp_s4);
                func_001B43C0((u8 *) *temp_s1);
            }
        }
        var_s0 += 1;
    } while ((s32) var_s0 < 0xC);
}


void func_0054B3A0(s32 arg1, s32 arg2, s32 a2) {
    s32 temp_s0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s8 temp_a2_2;
    s8 temp_v0;
    s8 temp_v0_2;
    s8 temp_v0_3;
    s8 temp_v0_4;

    u8 temp_a2;

    temp_a2 = FIELD(D_0023BE40, u8, 2);
    switch (temp_a2) {
    default:
        temp_v1 = arg2 & 0xFFFF;
        switch (temp_a2) {
        case 0:
            FIELD(D_0023BE40, s32, 0x164) = 0;
            FIELD(D_0023BE40, s32, 0x168) = 0xA;
            func_001BA7A0(0xA);
            func_001AEC40((s32)F2_func_0055E5B0);
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
            break;
        case 1:
            temp_v1_2 = FIELD(D_0023BE40, s32, 0x168) - 1;
            FIELD(D_0023BE40, s32, 0x168) = temp_v1_2;
            if (temp_v1_2 == 0) {
                FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
                return;
            }
            break;
        case 2:
            if (temp_v1 & 0x10) {
                func_001B6EF0(1);
                FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
                return;
            }
            if (temp_v1 & 0x4000) {
                func_001B6EF0(4);
                FIELD(D_0023BE40, s8, 0x1A) = 0;
                FIELD(D_0023BE40, s8, 0x1B) = 0;
            }
            temp_s0 = a2 & 0xFFFF;
            var_v0 = temp_s0 & 4;
            if (temp_s0 & 8) {
                temp_v0 = FIELD(D_0023BE40, s8, 0x1A);
                if (temp_v0 < 0xA) {
                    FIELD(D_0023BE40, s8, 0x1A) = (s8)(temp_v0 + 1);
                    func_001B6EF0(2);
                }
                var_v0 = temp_s0 & 4;
            }
            var_v0_2 = temp_s0 & 2;
            if (var_v0 != 0) {
                temp_v0_2 = FIELD(D_0023BE40, s8, 0x1A);
                if (temp_v0_2 >= -9) {
                    FIELD(D_0023BE40, s8, 0x1A) = (s8)(temp_v0_2 - 1);
                    func_001B6EF0(2);
                }
                var_v0_2 = temp_s0 & 2;
            }
            var_v0_3 = temp_s0 & 1;
            if (var_v0_2 != 0) {
                temp_v0_3 = FIELD(D_0023BE40, s8, 0x1B);
                if (temp_v0_3 < 0xA) {
                    FIELD(D_0023BE40, s8, 0x1B) = (s8)(temp_v0_3 + 2);
                    func_001B6EF0(2);
                }
                var_v0_3 = temp_s0 & 1;
            }
            if (var_v0_3 != 0) {
                temp_v0_4 = FIELD(D_0023BE40, s8, 0x1B);
                if (temp_v0_4 >= -9) {
                    FIELD(D_0023BE40, s8, 0x1B) = (s8)(temp_v0_4 - 2);
                    func_001B6EF0(2);
                }
            }
            func_001AE9D0((s32)FIELD(D_0023BE40, s8, 0x1A), (s32)FIELD(D_0023BE40, s8, 0x1B));
            break;
        }
        break;
    case 3:
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(9);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        break;
    case 4:
        temp_v1_3 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_3;
        if (temp_v1_3 == 0) {
            func_001AECB0((s32)F2_func_0055E5B0);
            temp_a2_2 = FIELD(D_0023BE40, s8, 0x1A);
            if ((temp_a2_2 != D_00306590.adjustX) || (FIELD(D_0023BE40, s8, 0x1B) != D_00306590.adjustY)) {
                D_00306590.adjustX = temp_a2_2;
                D_00306590.adjustY = FIELD(D_0023BE40, s8, 0x1B);
                func_0054A0C0();
                D_0030665C[0] = 1;
                func_00549AC0();
                return;
            }
            func_00549AC0();
        }
        break;
    }
}


void F2_func_0055E5B0(void) {
    u8 frame[0x80];
    s32 temp_s5;
    s32 var_s3;
    s32 temp_s2;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_v1;
    s8 **temp_s4;
    s32 temp_a2;
    s32 temp_v0_4;
    u8 *var_s0;
    u8 *temp_v0;

    temp_s4 = (s8 **)F2_func_001C1C40();
    var_s0 = F2_D_0056A9F0;
    var_s1 = 0;
    do {
        if (FIELD(var_s0, s8, 2) == 0) {
            func_0054BFF0(var_s0, 1, -1);
        } else {
            func_0054BFF0(var_s0, 1, D_0023A448);
        }
        var_s1 += 1;
        var_s0 += 0xC;
    } while (var_s1 < 0x16);
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080U);
    var_s0_2 = 0;
    do {
        temp_s2 = (var_s0_2 != 0) ? 0x14 : 0x18;
        temp_v0 = F2_D_0056AAF8 + (var_s0_2 * 4);
        temp_s5 = FIELD(temp_v0, s16, 2);
        var_s3 = FIELD(temp_v0, s16, 0);
        if (var_s0_2 == 0) {
            temp_v0_2 = F2_func_001B6150((char *)temp_s4[var_s0_2]);
            var_v1 = temp_s2 >> 1;
            if (temp_s2 < 0) {
                var_v1 = (s32) (temp_s2 + 1) >> 1;
            }
            temp_v0_3 = 0x280 - (temp_v0_2 * var_v1);
            var_s3 = (temp_v0_3 >> 1);
            if (temp_v0_3 < 0) {
                var_s3 = ((s32) (temp_v0_3 + 1) >> 1);
            }
        }
        func_001B4300(temp_s2);
        func_001B4320((s32) var_s3, (s32) temp_s5);
        func_001B43C0((u8 *) temp_s4[var_s0_2]);
        var_s0_2 += 1;
    } while (var_s0_2 < 3);
    func_001B4320(0x120, 0xE8);
    temp_a2 = FIELD(D_0023BE40, s8, 0x1A);
    if (temp_a2 == 0) {
        strcpy((char *)(frame + 0x70), (const char *)F2_D_0056C608);
    } else if (temp_a2 > 0) {
        sprintf((char *)(frame + 0x70), (const char *)F2_D_0056C610, temp_a2);
    } else {
        sprintf((char *)(frame + 0x70), (const char *)F2_D_0056C618, temp_a2);
    }
    func_001B43C0((u8 *) (frame + 0x70));
    func_001B4320(0x120, 0x108);
    temp_v0_4 = FIELD(D_0023BE40, s8, 0x1B);
    if (temp_v0_4 == 0) {
        strcpy((char *)(frame + 0x70), (const char *)F2_D_0056C620);
    } else {
        var_a2 = temp_v0_4 >> 1;
        if (temp_v0_4 > 0) {
            var_a2_2 = temp_v0_4 >> 1;
            if (temp_v0_4 < 0) {
                var_a2_2 = (s32) (temp_v0_4 + 1) >> 1;
            }
            sprintf((char *)(frame + 0x70), (const char *)F2_D_0056C628, var_a2_2);
        } else {
            if (temp_v0_4 < 0) {
                var_a2 = (s32) (temp_v0_4 + 1) >> 1;
            }
            sprintf((char *)(frame + 0x70), (const char *)F2_D_0056C630, var_a2);
        }
    }
    func_001B43C0((u8 *) (frame + 0x70));
}


void func_0054B7E0(s32 arg1, s32 arg2, s32 a2) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    u16 temp_a0_2;
    u16 temp_v1_3;

    switch (FIELD(D_0023BE40, u8, 2)) {
    case 0:
        FIELD(D_0023BE40, s32, 0x164) = 0;
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(0xA);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        func_001AEC40((s32)F2_func_0055EB50);
        break;
    case 1:
        temp_v1_2 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_2;
        if (temp_v1_2 == 0) {
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
            return;
        }
        break;
    case 2:
        temp_a1 = arg2 & 0xFFFF;
        if (temp_a1 & 0x10) {
            func_001B6EF0(1);
            FIELD(D_0023BE40, u8, 2) = 8;
            return;
        }
        temp_a0 = a2 & 0xFFFF;
        if (temp_a1 & 0x20) {
            temp_a0_2 = FIELD(D_0023BE40, u16, 6);
            if (temp_a0_2 != 2) {
                if (temp_a0_2 != 1) {
                    if (temp_a0_2 != 0) {
                        return;
                    }
                    func_001B6EF0(4);
                    FIELD(D_0023BE40, u8, 2) = 3;
                    FIELD(D_0023BE40, s8, 3) = 0;
                    return;
                }
                func_001B6EF0(4);
                FIELD(D_0023BE40, u8, 2) = 4;
                FIELD(D_0023BE40, s8, 3) = 1;
                return;
            }
        } else if (temp_a0 & 1) {
            temp_v1_3 = FIELD(D_0023BE40, u16, 6);
            if (temp_v1_3 != 0) {
                FIELD(D_0023BE40, u16, 6) = (u16)(temp_v1_3 - 1);
                func_001B6EF0(2);
                return;
            }
        } else if (temp_a0 & 2) {
            if ((s32)FIELD(D_0023BE40, u16, 6) <= 0) {
                func_001B6EF0(2);
                FIELD(D_0023BE40, u16, 6) = (u16)(FIELD(D_0023BE40, u16, 6) + 1);
                return;
            }
        } else if (FIELD(D_0023BE40, u16, 6) == 2) {
            if (temp_a1 & 8) {
                if (*D_00306646 == 0) {
                    D_00306646[0] = 1;
                    func_001B6EF0(2);
                    FIELD(D_0023BE40, u8, 2) = 6;
                    return;
                }
            } else if ((temp_a1 & 4) && (*D_00306646 == 1)) {
                D_0030665C[0] = 1;
                D_00306646[0] = 0;
                func_001B6EF0(2);
            }
        }
        break;
    case 3:
        func_001C0940(1, 1);
        FIELD(D_0023BE40, u8, 2) = 5;
        break;
    case 4:
        func_001C0940(1, 2);
        FIELD(D_0023BE40, u8, 2) = 7;
        break;
    case 5:
        if (F2_func_001C2E20() == 0) {
            func_005498E0();
            FIELD(D_0023BE40, u8, 2) = 2;
        }
        break;
    case 6:
        func_001C0940(1, 3);
        FIELD(D_0023BE40, u8, 2) = 5;
        break;
    case 7:
        if (F2_func_001C2E20() == 0) {
            func_005498E0();
            FIELD(D_0023BE40, s32, 0x190) = (s32)D_00306590.unk3D;
            FIELD(D_0023BE40, u8, 2) = 0xA;
            func_001D99A0();
        }
        break;
    case 8:
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(9);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        break;
    case 9:
        temp_v1_4 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_4;
        if (temp_v1_4 == 0) {
            func_001AECB0((s32)F2_func_0055EB50);
            func_00549AC0();
        }
        break;
    case 0xA:
        if (F2_func_001DD9C0((u8 *) F2_D_00313890, (u8 *) F2_D_00313894, (u8 *) F2_D_00313898) != 0) {
            FIELD(D_0023BE40, u8, 2) = 2;
            F2_func_001C69D0();
        }
        break;
    }
}


void F2_func_0055EB50(void) {
    u8 frame[0x90];
    s32 temp_s0;
    s32 temp_s6;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s5;
    s32 temp_s2;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1_2;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s8 **temp_s1;
    s8 **temp_s4;
    u8 *var_a1;
    u8 *var_a2;
    u8 *var_s1;
    s32 temp_v1;
    u8 *temp_v0_3;

    temp_v1 = FIELD(D_0023BE40, u8, 2);
    temp_s4 = (s8 **)F2_func_001C1C80();
    switch (temp_v1) {
    case 0:
    case 1:
    case 2:
    case 8:
    case 9:
        func_0054BFF0(F2_D_0056AC50, 6, -1);
        var_s2 = 6;
        var_s1 = F2_D_0056AC98;
        var_a1 = (frame + 0x80);
        do {
            var_a0 = 3;
            var_a2 = var_s1;
loop_4:
            var_a0 -= 1;
            temp_v0 = FIELD(var_a2, s16, 2);
            FIELD(var_a1, s16, 0) = (s16) FIELD(var_a2, s16, 0);
            var_a2 += 4;
            FIELD(var_a1, s16, 2) = temp_v0;
            var_a1 += 4;
            if (var_a0 > 0) {
                goto loop_4;
            }
            var_s1 += 0xC;
            var_v0 = F2_func_001B6150((char *)FIELD(&temp_s4[var_s2], s8 *, -0x14));
            var_a0_2 = var_v0 * 4;
            if (var_s2 == 8) {
                var_s3 = var_v0;
                var_v0 += 6;
                var_a0_2 = var_v0 * 4;
            }
            temp_v0_2 = ((var_a0_2 + var_v0) * 2) + 0x28;
            temp_v1_2 = 0x280 - temp_v0_2;
            FIELD(frame, s16, 0x88) = temp_v0_2;
            var_v0_2 = temp_v1_2 >> 1;
            if (temp_v1_2 < 0) {
                var_v0_2 = (s32) (temp_v1_2 + 1) >> 1;
            }
            FIELD(frame, s16, 0x84) = (s16) var_v0_2;
            if (var_s2 == 8) {
                var_s3 = FIELD(frame, s16, 0x84) + (((var_s3 + 2) * 0xC) + 0xC);
            }
            if ((var_s2 - 6) == FIELD(D_0023BE40, u16, 6)) {
                func_0054BFF0((frame + 0x80), 1, D_0023A44C);
            } else {
                func_0054BFF0((frame + 0x80), 1, D_0023A448);
            }
            var_s2 += 1;
            var_a1 = (frame + 0x80);
        } while (var_s2 < 8);
        func_0054BFF0(F2_D_0056ACD4, 1, -1);
        func_001B4340(-2);
        func_001B4370(0);
        func_001B4380(0x80808080U);
        var_s0 = 0;
        do {
            temp_s2 = (var_s0 != 0) ? 0x14 : 0x18;
            if ((var_s0 < 3) || (var_s0 >= 6)) {
                temp_s1 = &temp_s4[var_s0];
                temp_v0_3 = F2_D_0056ADA0 + (var_s0 * 4);
                var_s5 = FIELD(temp_v0_3, s16, 0);
                temp_s6 = FIELD(temp_v0_3, s16, 2);
                temp_v0_4 = F2_func_001B6150((char *)(*temp_s1));
                switch (var_s0) {
                case 0:
                case 1:
                case 2:
                    var_v1 = temp_s2 >> 1;
                    if (temp_s2 < 0) {
                        var_v1 = (s32) (temp_s2 + 1) >> 1;
                    }
                    temp_v0_5 = 0x280 - (temp_v0_4 * var_v1);
                    var_s5 = (temp_v0_5 >> 1);
                    if (temp_v0_5 < 0) {
                        var_s5 = ((s32) (temp_v0_5 + 1) >> 1);
                    }
                    break;
                case 3:
                    var_a1_2 = temp_s2 >> 1;
                    if (temp_s2 < 0) {
                        var_a1_2 = (s32) (temp_s2 + 1) >> 1;
                    }
                    temp_v1_3 = 0x280 - ((temp_v0_4 + 6) * var_a1_2);
                    var_s5 = (temp_v1_3 >> 1);
                    if (temp_v1_3 < 0) {
                        var_s5 = ((s32) (temp_v1_3 + 1) >> 1);
                    }
                    var_s3 = var_s5 + ((temp_v0_4 + 2) * var_a1_2);
                    break;
                case 4:
                case 5:
                    var_v1_2 = temp_s2 >> 1;
                    if (temp_s2 < 0) {
                        var_v1_2 = (s32) (temp_s2 + 1) >> 1;
                    }
                    temp_v1_4 = 0x30 - (temp_v0_4 * var_v1_2);
                    var_v0_3 = temp_v1_4 >> 1;
                    if (temp_v1_4 < 0) {
                        var_v0_3 = (s32) (temp_v1_4 + 1) >> 1;
                    }
                    var_s5 = var_s3 + var_v0_3;
                    break;
                }
                func_001B4300(temp_s2);
                func_001B4320((s32) var_s5, (s32) temp_s6);
                func_001B43C0((u8 *) *temp_s1);
            }
            var_s0 += 1;
        } while (var_s0 < 7);
        return;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
        func_0054BFF0(F2_D_0056ACE0, 0xF, -1);
        func_001B4340(-2);
        func_001B4300(0x18);
        func_001B4370(0);
        func_001B4380(0x80808080U);
        temp_s0 = F2_D_0056ADA2;
        temp_v0_6 = F2_func_001B6150((char *)(FIELD(&temp_s4[FIELD(D_0023BE40, u16, 6)], s8 *, 4))) * 0x18;
        var_v1_3 = temp_v0_6 >> 1;
        if (temp_v0_6 < 0) {
            var_v1_3 = (s32) (temp_v0_6 + 1) >> 1;
        }
        temp_v0_7 = 0x280 - var_v1_3;
        var_a0_3 = temp_v0_7 >> 1;
        if (temp_v0_7 < 0) {
            var_a0_3 = (s32) (temp_v0_7 + 1) >> 1;
        }
        func_001B4320(var_a0_3, (s32) temp_s0);
        func_001B43C0(FIELD(&temp_s4[FIELD(D_0023BE40, u16, 6)], u8 *, 4));

    default:
        return;
    }
}


void F2_func_0055EF20(s32 arg1, s32 a1) {
    s32 temp_a1;
    s32 temp_v1;
    s32 temp_v1_2;

    switch (FIELD(D_0023BE40, u8, 2)) {
    case 0:
        func_001AD470();
        FIELD(D_0023BE40, s32, 0x164) = 0;
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(0xA);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        func_001AEC40((s32)F2_func_0055F0D0);
        break;
    case 1:
        temp_v1 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1;
        if (temp_v1 == 0) {
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        }
        break;
    case 2:
        temp_a1 = a1 & 0xFFFF;
        if (temp_a1 & 0x10) {
            func_001B6EF0(1);
            func_001BC600((s32)D_00306647);
            FIELD(D_0023BE40, u8, 2) = 3;
            return;
        }
        if (temp_a1 & 8) {
            if (D_00306647 == 1) {
                func_001B6EF0(2);
                D_00306647 = 0;
                return;
            }
        } else if ((temp_a1 & 4) && (D_00306647 == 0)) {
            func_001B6EF0(2);
            D_00306647 = 1;
        }
        break;
    case 3:
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(9);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        break;
    case 4:
        temp_v1_2 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_2;
        if (temp_v1_2 == 0) {
            func_001AECB0((s32)F2_func_0055F0D0);
            func_00549AC0();
        }
        break;
    }
}


void F2_func_0055F0D0(void) {
    s32 var_s1;
    s8 **temp_s0;

    u8 *temp_v0;

    temp_s0 = (s8 **)F2_func_001C1CA0();
    func_0054BFF0(F2_D_0056B020, 6, -1);
    func_0054BFF0(F2_D_0056B068, 1, D_0023A44C);
    if (D_00306647 == 0) {
        func_0054BFF0(F2_D_0056B074, 1, -1);
    } else {
        func_0054BFF0(F2_D_0056B080, 1, -1);
    }
    func_0054BFF0(F2_D_0056B08C, 0xA, -1);
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
    var_s1 = 0;
    do {
        if (D_00306647 == 1) {
            if (var_s1 != 1) {
                goto block_8;
            }
        } else if (var_s1 != 2) {
block_8:
            temp_v0 = F2_D_0056B010 + (var_s1 * 4);
            func_001B4320((s32)FIELD(temp_v0, s16, 0), (s32)FIELD(temp_v0, s16, 2));
            func_001B43C0((u8 *) temp_s0[var_s1]);
        }
        var_s1 += 1;
    } while (var_s1 < 4);
    func_001B4300(0x14);
    func_001B4320(0x88, 0xD4);
    func_001B43C0(FIELD(((D_00306647 * 8) + (u8 *)temp_s0), u8 *, 0x10));
    func_001B43C0(FIELD(((D_00306647 * 8) + (u8 *)temp_s0), u8 *, 0x14));
}


void F2_func_0055F250(void) {
    u8 frame[0xD0];
    s16 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s0;
    s32 var_s2;
    s32 var_s3;
    s32 var_s3_2;

    s8 **temp_s1;

    func_0054BFF0(F2_D_0056B020, 6, -1);
    temp_s1 = (s8 **)F2_func_001C1CA0();
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_001B4300(0x14);
    temp_v0 = 0x280 - (F2_func_001B6150((char *)FIELD(temp_s1, s8 *, 0x20)) * 0xA);
    func_001B4320(((temp_v0 < 0) ? (s32)(temp_v0 + 1) >> 1 : temp_v0 >> 1), (s32)F2_D_0056B012);
    func_001B43C0((u8 *) FIELD(temp_s1, s8 *, 0x20));
    func_001B4300(0x14);
    temp_v0_2 = 0x280 - (F2_func_001B6150((char *)FIELD(temp_s1, s8 *, 0x24)) * 0xA);
    var_s3 = temp_v0_2 >> 1;
    if (temp_v0_2 < 0) {
        var_s3 = (s32)(temp_v0_2 + 1) >> 1;
    }
    temp_s2 = F2_D_0056B016;
    func_001B4320(var_s3, (s32)temp_s2);
    func_001B43C0((u8 *) FIELD(temp_s1, s8 *, 0x24));
    func_001B4320(var_s3, temp_s2 + 0x14);
    func_001B43C0(FIELD(temp_s1, u8 *, 0x28));
    sprintf((char *)(frame + 0x50), (const char *)F2_D_0056C6C0, F2_func_001C1770(0), F2_func_001C1770(1));
    func_001B4320(var_s3 + 0xA0, temp_s2 + 0x28);
    if (FIELD(D_0023BE40, u8, 3) == 0) {
        func_001B4380(0x80808080);
    } else {
        func_001B4380(0x80000080);
    }
    func_001B43C0((u8 *)F2_func_001C1770(0));
    func_001B4380(0x80808080);
    func_001B43C0(D_00560F68);
    if (FIELD(D_0023BE40, u8, 3) == 0) {
        func_001B4380(0x80000080);
    } else {
        func_001B4380(0x80808080);
    }
    func_001B43C0((u8 *)F2_func_001C1770(1));
    func_001B4380(0x80008080);
    func_001B4300(0x14);
    temp_v0_3 = 0x280 - (F2_func_001B6150((char *)FIELD(temp_s1, s8 *, 0x2C)) * 0xA);
    var_s0 = temp_v0_3 >> 1;
    if (temp_v0_3 < 0) {
        var_s0 = (s32)(temp_v0_3 + 1) >> 1;
    }
    var_s3_2 = 0xB;
    var_s2 = F2_D_0056B01A + 0x50;
    do {
        func_001B4320(var_s0, var_s2);
        func_001B43C0((u8 *) temp_s1[var_s3_2]);
        var_s3_2 += 1;
        var_s2 += 0x14;
    } while (var_s3_2 < 0xF);
}


void F2_func_0055F4C0(s32 arg1, s32 a1) {
    s32 temp_a1;
    s32 temp_v1;
    s32 temp_v1_2;

    switch (FIELD(D_0023BE40, u8, 2)) {
    case 0:
        func_001AD470();
        FIELD(D_0023BE40, s32, 0x164) = 0;
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(0xA);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        FIELD(D_0023BE40, u8, 3) = 0;
        func_001AEC40((s32)F2_func_0055F250);
        break;
    case 1:
        temp_v1 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1;
        if (temp_v1 == 0) {
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        }
        break;
    case 2:
        temp_a1 = a1 & 0xFFFF;
        if ((temp_a1 & 8) || (temp_a1 & 4)) {
            FIELD(D_0023BE40, u8, 3) = (u8)(FIELD(D_0023BE40, u8, 3) ^ 1);
            func_001B6EF0(2);
            return;
        }
        if (temp_a1 & 0x20) {
            func_001B6EF0(4);
            FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        }
        break;
    case 3:
        FIELD(D_0023BE40, s32, 0x168) = 0xA;
        func_001BA7A0(9);
        FIELD(D_0023BE40, u8, 2) = (u8)(FIELD(D_0023BE40, u8, 2) + 1);
        break;
    case 4:
        temp_v1_2 = FIELD(D_0023BE40, s32, 0x168) - 1;
        FIELD(D_0023BE40, s32, 0x168) = temp_v1_2;
        if (temp_v1_2 == 0) {
            func_001AECB0((s32)F2_func_0055F250);
            if (FIELD(D_0023BE40, u8, 3) == 0) {
                func_00549AC0();
                return;
            }
            F2_func_0055F650();
        }
        break;
    }
}


void func_0054BFE0(void) {
    D_0023BE40 = 0;
    func_001AD470();
    func_001B39B0(6);
}


void func_0054BFF0(u8 *arg0, s32 arg1, s32 arg2) {
    u8 frame[0xD0];
    s16 temp_a2;
    s16 temp_v0;
    s16 temp_v0_2;
    s16 var_v0;
    s32 temp_v1;
    s32 var_s0;
    u8 *var_s4;

    u8 *temp_s1;

    var_s4 = arg0;
    func_001AE9C0(0x5F, 5);
    func_001AE9C0(0x60, 0);
    func_001AE9C0(0x6C, 0);
    var_s0 = 0;
    while (var_s0 < arg1) {
        if (FIELD(var_s4, s8, 2) == 0) {
            temp_a2 = FIELD(var_s4, s16, 0);
            temp_s1 = D_00559690 + (temp_a2 * 0xC);
            if (temp_a2 != 0x3B) {
                temp_v1 = FIELD((D_0023BE40 + (FIELD(temp_s1, s32, 0) * 4)), s32, 0x20);
                FIELD(frame, s32, 0xCC) = temp_v1;
                if (temp_v1 != 0) {
                    func_001AE430(4, 5);
                    if (FIELD(var_s4, s16, 8) != FIELD(temp_s1, u16, 8)) {
                        temp_v0 = FIELD(var_s4, s16, 0);
                        if ((temp_v0 < 3) && (temp_v0 >= 6) && (temp_v0 < 0x17) && (temp_v0 >= 0x1E)) {
                            func_001AE9C0(0x63, 0);
                        } else {
                            goto block_11;
                        }
                    } else {
block_11:
                        func_001AE9C0(0x63, 0x10000);
                    }
                    func_001AE9C0(0x6C, 0);
                    func_0019CD60(1, (s32 *)(frame + 0xCC));
                    func_001AE9C0(4, (u32)FIELD(frame, s32, 0xCC));
                    FIELD((frame + 0xA0), s16, 0) = (s16)FIELD(var_s4, s16, 4);
                    FIELD((frame + 0xA0), s16, 2) = (s16)FIELD(var_s4, s16, 6);
                    FIELD((frame + 0xA0), s16, 4) = (s16)FIELD(var_s4, s16, 8);
                    FIELD((frame + 0xA0), s16, 6) = (s16)FIELD(var_s4, s16, 0xA);
                    FIELD((frame + 0xA0), s32, 8) = arg2;
                    if (FIELD(var_s4, s8, 3) != 0) {
                        FIELD((frame + 0xA0), u16, 0xC) = (u16)((FIELD(temp_s1, u16, 4) + FIELD(temp_s1, u16, 8)) - 1);
                        FIELD((frame + 0xA0), u16, 0x10) = (u16)FIELD(temp_s1, u16, 4);
                        FIELD((frame + 0xA0), u16, 0xE) = (u16)FIELD(temp_s1, u16, 6);
                        var_v0 = (FIELD(temp_s1, u16, 6) + FIELD(temp_s1, u16, 0xA)) - 1;
                    } else {
                        FIELD((frame + 0xA0), u16, 0xC) = (u16)FIELD(temp_s1, u16, 4);
                        FIELD((frame + 0xA0), u16, 0x10) = (u16)((FIELD(temp_s1, u16, 4) + FIELD(temp_s1, u16, 8)) - 1);
                        FIELD((frame + 0xA0), u16, 0xE) = (u16)FIELD(temp_s1, u16, 6);
                        var_v0 = (FIELD(temp_s1, u16, 6) + FIELD(temp_s1, u16, 0xA)) - 1;
                    }
                    FIELD((frame + 0xA0), s16, 0x12) = var_v0;
                    func_001AAB10((frame + 0xA0));
                }
            }
        } else {
            temp_v0_2 = FIELD(var_s4, s16, 4);
            FIELD(frame, s16, 0xC0) = temp_v0_2;
            FIELD(frame, s16, 0xC2) = FIELD(var_s4, s16, 6);
            FIELD(frame, s16, 0xC4) = temp_v0_2 + FIELD(var_s4, s16, 8);
            FIELD(frame, s16, 0xC6) = FIELD(frame, s16, 0xC2) + FIELD(var_s4, s16, 0xA);
            FIELD(frame, s32, 0xC8) = arg2;
            func_001AAE10((frame + 0xC0));
        }
        var_s0 += 1;
        var_s4 += 0xC;
    }
}


void func_0054C240(void) {
    u8 frame[0xC0];
    s16 var_s4;
    s16 var_s5;
    s32 var_s1;
    s32 var_s2;

    u8 *var_s3;

    var_s4 = 0x60;
    var_s3 = D_0055B210;
    var_s2 = 0;
    do {
        var_s5 = 0;
        var_s1 = 0;
loop_2:
        FIELD(frame, s16, 0xB0) = var_s5;
        FIELD(frame, s16, 0xB2) = var_s4;
        FIELD(frame, s16, 0xB4) = FIELD(frame, s16, 0xB0) + 0x5C;
        FIELD(frame, s16, 0xB6) = FIELD(frame, s16, 0xB2) + 0x10;
        FIELD(frame, s32, 0xB8) = FIELD(var_s3, s32, 0);
        var_s3 += 4;
        func_001AAE10((frame + 0xB0));
        var_s1 += 1;
        var_s5 = (s16)(s16)(var_s5 + 0x5C);
        if (var_s1 < 7) {
            goto loop_2;
        }
        var_s2 += 1;
        var_s4 = (s16)(s16)(var_s4 + 0x10);
    } while (var_s2 < 8);
    FIELD(frame, s16, 0xA0) = 0;
    FIELD(frame, s32, 0xA8) = 0xFFFF0000;
    FIELD(frame, s16, 0xA2) = 0xC0;
    FIELD(frame, s16, 0xA4) = 0x280;
    FIELD(frame, s16, 0xA6) = 0xC0;
    func_00193920((frame + 0xA0));
    FIELD(frame, s16, 0xA2) = 0xC1;
    FIELD(frame, s16, 0xA6) = 0xC1;
    func_00193920((frame + 0xA0));
}


void func_0054C370(u8 *arg0, s32 arg1) {
    u8 frame[0x140];
    f32 temp_f2;
    s16 temp_v0_3;
    s32 temp_f0;
    s32 temp_s1_2;
    s32 temp_v0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s2;
    s32 var_v1;
    s32 var_v1_2;
    s8 temp_a2;
    u16 temp_v1;
    u16 temp_v1_2;
    u16 temp_v1_3;
    u32 *temp_s1;
    u32 *temp_s2;
    u32 *temp_s2_2;
    u32 *temp_v0_4;
    u32 *var_v0;
    u32 temp_a2_2;
    u32 var_a0;
    u32 var_a0_2;

    u32 var_a0_3;

    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    temp_a2 = FIELD(arg0, s8, 0);
    switch (temp_a2) {
    case 0:
        temp_v0 = func_001BBA60();
        if (temp_v0 != -2) {
            var_v1 = -temp_v0;
            if (temp_v0 != -1) {
                FIELD(arg0, s8, 0) = (s8)(FIELD(arg0, s8, 0) + 1);
                FIELD(arg0, s32, 0x24) = 1;
            case 1:
                temp_v1 = FIELD(arg0, u16, 8);
                if (temp_v1 & 0x10) {
                    func_001B6EF0(3);
                    if (FIELD(arg0, s32, 0x24) == 1) {
                        FIELD(arg0, s8, 0) = 0x64;
                        return;
                    }
                    FIELD(arg0, s32, 0x24) = 1;
                    goto block_32;
                }
                if (temp_v1 & 0x20) {
                    func_001B6EF0(3);
                    if (FIELD(arg0, s32, 0x24) == 0) {
                        switch (func_001BBA60()) {
                        case 0:
                            FIELD(arg0, s8, 1) = 0;
                            FIELD(arg0, s8, 0) = (s8)(FIELD(arg0, s8, 0) + 1);
                            FIELD(arg0, s32, 0x24) = 1;
                            return;
                        case -6:
                            FIELD(arg0, s8, 1) = 1;
                            FIELD(arg0, s8, 0) = (s8)(FIELD(arg0, s8, 0) + 1);
                            FIELD(arg0, s32, 0x24) = 1;
                            return;
                        case -4:
                            FIELD(arg0, s8, 0) = (s8)(FIELD(arg0, s8, 0) + 2);
                            return;
                        }
                    } else {
                        FIELD(arg0, s8, 0) = 0x64;
                        return;
                    }
                } else {
                    if (temp_v1 & 0xC) {
                        FIELD(arg0, s32, 0x24) = (s32)(FIELD(arg0, s32, 0x24) ^ 1);
                        func_001B6EF0(2);
block_32:;
                    }
                    func_001C07C0(func_001C0220(0), 0x48, 0x70);
                    temp_s1 = func_001C0220(3);
                    var_s2 = 0;
                    do {
                        if (FIELD(arg0, s32, 0x24) == var_s2) {
                            var_a0 = 0x80000080;
                        } else {
                            var_a0 = 0x80808080;
                        }
                        func_001B4380(var_a0);
                        func_001B43C0((u8 *) temp_s1[var_s2]);
                        if (var_s2 == 0) {
                            func_001B4380(0x80808080);
                            func_001B43C0(D_00560F68);
                        }
                        var_s2 += 1;
                    } while (var_s2 < 2);
                    return;
                }
            } else {
                FIELD(arg0, s8, 0) = 0x63;
                FIELD(arg0, s32, 0x28) = var_v1;
                return;
            }
        } else {
            var_v1 = -temp_v0;
            FIELD(arg0, s8, 0) = 0x63;
            FIELD(arg0, s32, 0x28) = var_v1;
        }
        break;
    case 2:
        temp_v1_2 = FIELD(arg0, u16, 8);
        if (temp_v1_2 & 0x10) {
            func_001B6EF0(3);
            if (FIELD(arg0, s32, 0x24) == 1) {
                FIELD(arg0, s8, 0) = 0x64;
                return;
            }
            FIELD(arg0, s32, 0x24) = 1;
            goto block_51;
        }
        if (temp_v1_2 & 0x20) {
            func_001B6EF0(3);
            if (FIELD(arg0, s32, 0x24) == 0) {
                FIELD(arg0, s8, 0) = (s8)(FIELD(arg0, s8, 0) + 1);
                func_001AE7F0();
                return;
            }
            FIELD(arg0, s8, 0) = 0x64;
            return;
        }
        if (temp_v1_2 & 0xC) {
            FIELD(arg0, s32, 0x24) = (s32)(FIELD(arg0, s32, 0x24) ^ 1);
            func_001B6EF0(2);
        }
block_51:
        if (FIELD(arg0, s8, 1) == 0) {
            var_v0 = func_001C0220(1);
        } else {
            var_v0 = func_001C0220(8);
        }
        func_001C07C0(var_v0, 0x48, 0x70);
        temp_s2 = func_001C0220(3);
        var_s1 = 0;
        do {
            if (FIELD(arg0, s32, 0x24) == var_s1) {
                var_a0_2 = 0x80000080;
            } else {
                var_a0_2 = 0x80808080;
            }
            func_001B4380(var_a0_2);
            func_001B43C0((u8 *) temp_s2[var_s1]);
            if (var_s1 == 0) {
                func_001B4380(0x80808080);
                func_001B43C0(D_00560F68);
            }
            var_s1 += 1;
        } while (var_s1 < 2);
        break;
    case 3:
        FIELD(arg0, s8, 0) = (s8)(temp_a2 + 1);
        func_001BC600(0);
        func_001BBB60((void *)(D_00306590.unk4C + 0x100));
        FIELD(arg0, f32, 0x2C) = 0.0f;
        FIELD(arg0, s16, 4) = 4;
        FIELD(arg0, s32, 0x14) = (s32)D_0023BA18;
        FIELD(arg0, s32, 0x10) = (s32)D_0023BA18;
        FIELD(arg0, u32, 0x18) = 0;
        temp_f2 = FIELD(arg0, f32, 0x2C);
        if (!(temp_f2 <= 0.0f)) {
            temp_a2_2 = FIELD(arg0, u32, 0x18);
            if (temp_a2_2 >= 0x3D) {
                temp_f0 = (s32)(((f32)(temp_a2_2 * 0x64) / temp_f2) - (f32)temp_a2_2);
                func_001B4320(0x1B0, 0xF8);
                sprintf((char *)(frame + 0x40), (const char *)D_00560F70, temp_f0 / 3600, (s32)(temp_f0 / 60) % 60);
                func_001B43C0((u8 *) (frame + 0x40));
                func_001B4320(0x1B0, 0xE0);
                sprintf((char *)(frame + 0x40), (const char *)D_00560F80, (s32)FIELD(arg0, f32, 0x2C));
                func_001B43C0((u8 *) (frame + 0x40));
            }
        }
        func_001C07C0(func_001C0220(4), 0x48, 0x68);
        break;
    case 4:
        temp_v0_3 = FIELD(arg0, s16, 4);
        if (temp_v0_3 > 0) {
            FIELD(arg0, s16, 4) = (s16)(temp_v0_3 - 1);
            temp_f2 = FIELD(arg0, f32, 0x2C);
            if (!(temp_f2 <= 0.0f)) {
                temp_a2_2 = FIELD(arg0, u32, 0x18);
                if (temp_a2_2 >= 0x3D) {
                    temp_f0 = (s32)(((f32)(temp_a2_2 * 0x64) / temp_f2) - (f32)temp_a2_2);
                    func_001B4320(0x1B0, 0xF8);
                    sprintf((char *)(frame + 0x40), (const char *)D_00560F70, temp_f0 / 3600, (s32)(temp_f0 / 60) % 60);
                    func_001B43C0((u8 *) (frame + 0x40));
                    func_001B4320(0x1B0, 0xE0);
                    sprintf((char *)(frame + 0x40), (const char *)D_00560F80, (s32)FIELD(arg0, f32, 0x2C));
                    func_001B43C0((u8 *) (frame + 0x40));
                }
            }
            func_001C07C0(func_001C0220(4), 0x48, 0x68);
            return;
        }
        func_001AAA60();
        temp_s1_2 = func_001BBCC0((f32 *)((u8 *)(u8 *)arg0 + 0x2C));
        func_001AAAB0();
        if (!(FIELD(arg0, f32, 0x2C) <= 0.0f)) {
            FIELD(arg0, u32, 0x18) += (D_0023BA18 - FIELD(arg0, s32, 0x14));
        }
        FIELD(arg0, s32, 0x14) = (s32)D_0023BA18;
        if (FIELD(arg0, u16, 8) & 0x10) {
            FIELD(arg0, s8, 0) = (s8)(FIELD(arg0, s8, 0) + 1);
            FIELD(arg0, s32, 0x24) = 1;
            return;
        }
        if (temp_s1_2 != -5) {
            var_v1_2 = -temp_s1_2;
            switch (temp_s1_2) {
            case 1:
                func_0054D4A0((u8 *) arg1);
                temp_f2 = FIELD(arg0, f32, 0x2C);
                if (!(temp_f2 <= 0.0f)) {
                    temp_a2_2 = FIELD(arg0, u32, 0x18);
                    if (temp_a2_2 >= 0x3D) {
                        temp_f0 = (s32)(((f32)(temp_a2_2 * 0x64) / temp_f2) - (f32)temp_a2_2);
                        func_001B4320(0x1B0, 0xF8);
                        sprintf((char *)(frame + 0x40), (const char *)D_00560F70, temp_f0 / 3600, (s32)(temp_f0 / 60) % 60);
                        func_001B43C0((u8 *) (frame + 0x40));
                        func_001B4320(0x1B0, 0xE0);
                        sprintf((char *)(frame + 0x40), (const char *)D_00560F80, (s32)FIELD(arg0, f32, 0x2C));
                        func_001B43C0((u8 *) (frame + 0x40));
                    }
                }
                func_001C07C0(func_001C0220(4), 0x48, 0x68);
                return;
            case 0:
                func_001B6EF0(5);
                FIELD(arg0, s8, 0) = 0xA;
                FIELD(arg0, s32, 0x28) = 0;
                func_001BC600(1);
                return;
            case -99:
                FIELD(arg0, s8, 0) = 0xA;
                FIELD(arg0, s32, 0x28) = 1;
                return;
            }
        } else {
            var_v1_2 = -temp_s1_2;
        case -3:
            FIELD(arg0, s8, 0) = 0x63;
            FIELD(arg0, s32, 0x28) = var_v1_2;
        }
        break;
    case 5:
        FIELD(arg0, s32, 0x14) = (s32)D_0023BA18;
        temp_v1_3 = FIELD(arg0, u16, 8);
        if (temp_v1_3 & 0x10) {
            func_001B6EF0(3);
            if (FIELD(arg0, s32, 0x24) == 1) {
                FIELD(arg0, s8, 0) = (s8)(FIELD(arg0, s8, 0) - 1);
                return;
            }
            FIELD(arg0, s32, 0x24) = 1;
            goto block_95;
        }
        if (temp_v1_3 & 0x20) {
            func_001B6EF0(3);
            if (FIELD(arg0, s32, 0x24) == 0) {
                FIELD(arg0, s8, 0) = 0xA;
                FIELD(arg0, s32, 0x28) = 3;
                func_001BC530();
                return;
            }
            FIELD(arg0, s8, 0) = (s8)(FIELD(arg0, s8, 0) - 1);
            return;
        }
        if (temp_v1_3 & 0xC) {
            FIELD(arg0, s32, 0x24) = (s32)(FIELD(arg0, s32, 0x24) ^ 1);
            func_001B6EF0(2);
block_95:;
        }
        func_001B4320(0x48, 0x68);
        func_001B43C0(FIELD(func_001C0220(5), u8 *, 8));
        temp_s2_2 = func_001C0220(3);
        var_s1_2 = 0;
        do {
            if (FIELD(arg0, s32, 0x24) == var_s1_2) {
                var_a0_3 = 0x80000080;
            } else {
                var_a0_3 = 0x80808080;
            }
            func_001B4380(var_a0_3);
            func_001B43C0((u8 *) temp_s2_2[var_s1_2]);
            if (var_s1_2 == 0) {
                func_001B4380(0x80808080);
                func_001B43C0(D_00560F68);
            }
            var_s1_2 += 1;
        } while (var_s1_2 < 2);
        break;
    case 0xA:
        if (FIELD(arg0, u16, 8) & 0xFFF0) {
            func_001B6EF0(3);
            FIELD(arg0, s8, 0) = 0x64;
            return;
        }
        func_001B4320(0x48, 0x68);
        temp_v0_4 = func_001C0220(5);
        func_001B43C0(FIELD(((u8 *)temp_v0_4 + (FIELD(arg0, s32, 0x28) * 4)), u8 *, 0));
        func_001B4320(0x48, 0x90);
        func_001B43C0(FIELD(temp_v0_4, u8 *, 0x10));
        break;
    case 0x63:
        if (FIELD(arg0, u16, 8) & 0xFFF0) {
            func_001B6EF0(3);
            FIELD(arg0, s8, 0) = 0x64;
            return;
        }
        func_001C07C0((u32 *)(F2_func_001C19B0(FIELD(arg0, s32, 0x28))), 0x48, 0x70);
        func_001C07C0(func_001C0220(2), 0x48, ((FIELD(arg0, s32, 0x28) == 3) ? 0xFC : 0xC0));
        break;
    }
}


void F2_func_00560350(void) {
    s8 temp_v1;

    if (FIELD(D_0023BE34, s8, 1) >= 2) {
        temp_v1 = FIELD(D_0023BE44, s8, 0);
        if ((temp_v1 >= 3) && (temp_v1 < 0xB)) {
            func_0054CEC0();
            return;
        }
        func_0054CDD0();
    }
}


void func_0054CBB0(void *w) {
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_v1;

    s32 temp_v1_2;

    temp_f1 = F2_D_0024B098 + F2_D_00249198;
    F2_D_0024B098 = temp_f1;
    if (!(temp_f1 < 512.0f)) {
        F2_D_0024B098 = temp_f1 - 512.0f;
    }
    temp_f1_2 = F2_D_0024B09C + F2_D_002491EC;
    F2_D_0024B09C = temp_f1_2;
    if (!(temp_f1_2 < 512.0f)) {
        F2_D_0024B09C = temp_f1_2 - 512.0f;
    }
    switch (FIELD(w, s8, 1)) {
    case 0:
        func_001B39B0(7);
        D_0023BE40 = (s32)((u8 *)(u8 *)w + 0x228);
        memset((u8 *) D_0023BE40, 0, 0x624);
        FIELD(D_0023BE40, s32, 0x20) = (s32)FIELD(w, s32, 0x18);
        FIELD(D_0023BE40, s32, 0x24) = (s32)FIELD(w, s32, 0x1C);
        FIELD(D_0023BE40, s32, 0x28) = (s32)FIELD(w, s32, 0x20);
        FIELD(D_0023BE40, s32, 0x2C) = (s32)FIELD(w, s32, 0x24);
        FIELD(D_0023BE40, s32, 0x34) = (s32)FIELD(w, s32, 0x30);
        FIELD(D_0023BE40, s32, 0x60) = 0;
        FIELD(D_0023BE40, s32, 0x68) = 0;
        func_001AEC40((s32)F2_func_005442B0);
        func_001AEC40((s32)F2_func_00560350);
        func_001BA7A0(0xA);
        FIELD(D_0023BE40, s32, 0x15C) = 0xA;
        FIELD(w, s8, 1) = (s8)(FIELD(w, s8, 1) + 1);
        break;
    case 1:
        temp_v1 = FIELD(D_0023BE40, s32, 0x15C) - 1;
        FIELD(D_0023BE40, s32, 0x15C) = temp_v1;
        if (temp_v1 == 0) {
            func_001D6CE0();
            func_001B6EF0(0);
            D_0023BE44 = D_00306590.unk4C;
            memset((u8 *) D_0023BE44, 0, 0x30);
            FIELD(w, s8, 1) = (s8)(FIELD(w, s8, 1) + 1);
        }
        break;
    case 2:
        FIELD(D_0023BE44, u16, 8) = (u16)FIELD(w, u16, 0x58);
        func_0054C370((u8 *) D_0023BE44, (s32)w);
        if (FIELD(D_0023BE44, s8, 0) == 0x64) {
            FIELD(w, s8, 1) = (s8)(FIELD(w, s8, 1) + 1);
        }
        break;
    case 3:
        func_001BA7A0(9);
        FIELD(D_0023BE40, s32, 0x15C) = 0xA;
        FIELD(w, s8, 1) = (s8)(FIELD(w, s8, 1) + 1);
        break;
    case 4:
        temp_v1_2 = FIELD(D_0023BE40, s32, 0x15C) - 1;
        FIELD(D_0023BE40, s32, 0x15C) = temp_v1_2;
        if (temp_v1_2 == 0) {
            func_001AECB0((s32)F2_func_005442B0);
            func_001AECB0((s32)F2_func_00560350);
            func_001B39B0(6);
            func_001AC210();
            func_001BA870();
            func_001D6CD0();
            func_001AE7E0();
            func_005403B0(w);
            func_0054BFE0();
        }
        break;
    }
}


void func_0054CDD0(void) {
    s32 temp_v0_2;
    s32 var_s1;
    s32 var_s1_2;
    u32 *temp_v0;

    u8 *var_s0;

    var_s0 = D_0055A250;
    if (FIELD(D_0023BE44, s8, 0) >= 0xB) {
        var_s1 = 0;
        do {
            func_0054BFF0(var_s0, 1, -1);
            var_s1 += 1;
            var_s0 += 0xC;
        } while (var_s1 < 6);
    } else {
        var_s1_2 = 0;
        do {
            func_0054BFF0(var_s0, 1, -1);
            var_s1_2 += 1;
            var_s0 += 0xC;
        } while (var_s1_2 < 0xF);
    }
    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
    temp_v0 = func_001C0220(0x10);
    temp_v0_2 = 0x280 - (F2_func_001B6150((char *)(*temp_v0)) * 0xA);
    func_001B4320(((temp_v0_2 < 0) ? (s32)(temp_v0_2 + 1) >> 1 : temp_v0_2 >> 1), 0x32);
    func_001B43C0((u8 *) *temp_v0);
}


void func_0054CEC0(void) {
    u8 frame[0x50];
    f32 var_f20;
    s16 temp_v0;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_s1;
    u32 *temp_s0;
    u32 *temp_v0_2;
    u8 *var_a1;

    u8 *var_s0;

    func_001B4340(-2);
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
    func_0054BFF0(D_0055A310, 0xF, -1);
    if (FIELD(D_0023BE44, s8, 0) != 0xA) {
        var_f20 = FIELD(D_0023BE44, f32, 0x2C);
        if (var_f20 < 0.0f) {
            var_f20 = 0.0f;
        }
        var_s1 = 0;
        var_s0 = D_0055A3D0;
        do {
            func_0054BFF0(var_s0, 1, -1);
            var_s1 += 1;
            var_s0 += 0xC;
        } while (var_s1 < 3);
        var_a1 = (frame + 0x40);
        var_a0 = 3;
        do {
            var_a0 -= 1;
            temp_v0 = FIELD(var_s0, s16, 2);
            FIELD(var_a1, s16, 0) = (s16)FIELD(var_s0, s16, 0);
            var_s0 += 4;
            FIELD(var_a1, s16, 2) = temp_v0;
            var_a1 += 4;
        } while (var_a0 > 0);
        FIELD(frame, s16, 0x48) = (s16)(s32)(D_00239CC8 * var_f20);
        func_0054BFF0((frame + 0x40), 1, -1);
        func_0054D050();
        func_001B4300(0x12);
        temp_s0 = func_001C0220(9);
        func_001B4320((s32)D_0023A450, (s32)D_0023A452);
        func_001B43C0((u8 *) FIELD(temp_s0, u32, 0));
        func_001B4320((s32)D_0023A454, (s32)D_0023A456);
        func_001B43C0(FIELD(temp_s0, u8 *, 4));
    }
    func_001B4300(0x14);
    temp_v0_2 = func_001C0220(0x10);
    temp_v0_3 = 0x280 - (F2_func_001B6150((char *)(*temp_v0_2)) * 0xA);
    func_001B4320(((temp_v0_3 < 0) ? (s32)(temp_v0_3 + 1) >> 1 : temp_v0_3 >> 1), 0x32);
    func_001B43C0((u8 *) *temp_v0_2);
}


void func_0054D2A0(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a3_4;
    s32 temp_a4;
    s32 temp_a4_2;
    s32 temp_a4_3;
    s32 temp_a4_4;
    s32 temp_a5;
    s32 temp_a5_2;
    s32 temp_a5_3;
    s32 temp_a7;
    s32 var_a2;
    s32 var_a3;
    u8 *temp_a2;
    u8 *temp_a3;
    u8 *temp_a3_2;

    u8 *temp_a3_3;

    var_a2 = arg2;
    var_a3 = 0;
    temp_a7 = FIELD(D_0023BE40, s32, 0x74);
loop_6:
    if (var_a3 < temp_a7) {
        var_a2 = 0;
loop_4:
        if (var_a2 >= FIELD(D_0023BE40, s32, 0x74)) {
            var_a3 += 1;
            goto loop_6;
        }
        if (FIELD((D_0023BE40 + (var_a3 * 0x14) + (var_a2 * 4)), s32, 0xDC) != -1) {
            var_a2 += 1;
            goto loop_4;
        }
    }
    switch (arg0) {
    case 0:
        if ((var_a3 + 1) < temp_a7) {
            temp_a5 = var_a2 * 4;
            temp_a4 = var_a3 * 0x14;
            temp_a3 = (u8 *)(temp_a5 + (temp_a4 + D_0023BE40));
            FIELD(temp_a3, s32, 0xDC) = (s32)FIELD(temp_a3, s32, 0xF0);
            FIELD((temp_a5 + (temp_a4 + D_0023BE40)), s32, 0xF0) = -1;
            if (arg1 != 0) {
                func_001B6EF0(2);
            }
        }
        break;
    case 1:
        if ((var_a3 - 1) >= 0) {
            temp_a5_2 = var_a2 * 4;
            temp_a4_2 = var_a3 * 0x14;
            temp_a3_2 = (u8 *)(temp_a5_2 + (temp_a4_2 + D_0023BE40));
            FIELD(temp_a3_2, s32, 0xDC) = (s32)FIELD(temp_a3_2, s32, 0xC8);
            FIELD((temp_a5_2 + (temp_a4_2 + D_0023BE40)), s32, 0xC8) = -1;
            if (arg1 != 0) {
                func_001B6EF0(2);
            }
        }
        break;
    case 2:
        if ((var_a2 + 1) < temp_a7) {
            temp_a5_3 = var_a2 * 4;
            temp_a4_3 = var_a3 * 0x14;
            temp_a3_3 = (u8 *)(temp_a5_3 + (temp_a4_3 + D_0023BE40));
            FIELD(temp_a3_3, s32, 0xDC) = (s32)FIELD(temp_a3_3, s32, 0xE0);
            FIELD((temp_a5_3 + (temp_a4_3 + D_0023BE40)), s32, 0xE0) = -1;
            if (arg1 != 0) {
                func_001B6EF0(2);
            }
        }
        break;
    case 3:
        temp_a4_4 = var_a2 * 4;
        if ((var_a2 - 1) >= 0) {
            temp_a3_4 = var_a3 * 0x14;
            temp_a2 = (u8 *)(temp_a4_4 + (temp_a3_4 + D_0023BE40));
            FIELD(temp_a2, s32, 0xDC) = (s32)FIELD(temp_a2, s32, 0xD8);
            FIELD((temp_a4_4 + (temp_a3_4 + D_0023BE40)), s32, 0xD8) = -1;
            if (arg1 != 0) {
                func_001B6EF0(2);
            }
        }
        break;
    }
}


void func_0054D4A0(u8 *arg0) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a5;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_a4;
    s32 var_a4_2;
    s32 var_s0;
    u16 temp_a0_2;
    u8 *temp_v0;

    switch (FIELD(D_0023BE40, s32, 0x60)) {
    case 0:
        FIELD(D_0023BE40, s32, 0x6C) = 0;
        FIELD(D_0023BE40, s32, 0x70) = 0;
        FIELD(D_0023BE40, s32, 0x60) += 1;
        break;
    case 1:
        FIELD(D_0023BE40, s16, 0x140) = (s16)(((s32)FIELD(D_0023BE40, s32, 0x6C) % 3) * 0xA0);
        FIELD(D_0023BE40, s16, 0x142) = (s16)(((s32)FIELD(D_0023BE40, s32, 0x6C) / 3) * 0xA0);
        FIELD(D_0023BE40, s32, 0x74) = (FIELD(D_0023BE40, s32, 0x70) == 0) ? 4 : 5;
        var_a3 = 0;
        var_a4 = 0;
loop_13:
        temp_a1 = FIELD(D_0023BE40, s32, 0x74);
        if (var_a4 < temp_a1) {
            var_a1 = 0;
            temp_a0 = var_a4 * 0x14;
            while (var_a1 < FIELD(D_0023BE40, s32, 0x74)) {
                temp_v1 = var_a1 * 4;
                temp_v0 = (u8 *)(temp_a0 + D_0023BE40 + temp_v1);
                var_a1 += 1;
                FIELD(temp_v0, s32, 0x78) = var_a3;
                FIELD((temp_a0 + D_0023BE40 + temp_v1), s32, 0xDC) = var_a3;
                var_a3 += 1;
            }
            var_a4 += 1;
            goto loop_13;
        }
        var_s0 = 0;
        FIELD(((temp_a1 * 4) + ((temp_a1 * 0x14) + D_0023BE40)), s32, 0xC4) = -1;
        do {
            temp_v0_2 = func_001ADEF0(3) & 0xFFFF;
            var_a0 = temp_v0_2 & 3;
            if (temp_v0_2 < 0) {
                if (var_a0 != 0) {
                    var_a0 -= 4;
                }
            }
            func_0054D2A0(var_a0, 0, 0);
            var_s0 += 1;
        } while (var_s0 < 0x64);
        FIELD(D_0023BE40, s32, 0x68) = 1;
        FIELD(D_0023BE40, s32, 0x60) += 1;
        break;
    case 2:
        temp_a0_2 = FIELD(arg0, u16, 0x58);
        if (temp_a0_2 & 1) {
            func_0054D2A0(0, 1, 3);
        } else if (temp_a0_2 & 2) {
            func_0054D2A0(1, 2, 3);
        } else if (temp_a0_2 & 4) {
            func_0054D2A0(2, 3, 3);
        } else if (temp_a0_2 & 8) {
            func_0054D2A0(3, 4, 3);
        }
        var_a4_2 = 0;
        var_a3_2 = 0;
        while (var_a3_2 < FIELD(D_0023BE40, s32, 0x74)) {
            temp_a5 = FIELD(D_0023BE40, s32, 0x74);
            var_a2 = 0;
            while (var_a2 < temp_a5) {
                if (FIELD((D_0023BE40 + (var_a3_2 * 0x14) + (var_a2 * 4)), s32, 0xDC) == (var_a2 + (var_a3_2 * temp_a5))) {
                    var_a4_2 += 1;
                }
                var_a2 += 1;
            }
            var_a3_2 += 1;
        }
        temp_v1_2 = FIELD(D_0023BE40, s32, 0x74);
        if (var_a4_2 == ((temp_v1_2 * temp_v1_2) - 1)) {
            func_001B6EF0(4);
            FIELD(D_0023BE40, s32, 0x60) += 1;
            temp_v1_3 = FIELD(D_0023BE40, s32, 0x74);
            FIELD(((temp_v1_3 * 4) + ((temp_v1_3 * 0x14) + D_0023BE40)), s32, 0xC4) = (s32)((temp_v1_3 * temp_v1_3) - 1);
            FIELD(D_0023BE40, s32, 0x64) = 0xA;
            FIELD(D_0023BE40, s32, 0x68) = 0;
        }
        break;
    case 3:
        temp_v1_4 = FIELD(D_0023BE40, s32, 0x64) - 1;
        FIELD(D_0023BE40, s32, 0x64) = temp_v1_4;
        if (temp_v1_4 <= 0) {
            FIELD(D_0023BE40, s32, 0x6C) += 1;
            if (FIELD(D_0023BE40, s32, 0x6C) >= 9) {
                FIELD(D_0023BE40, s32, 0x6C) = 0;
            }
            FIELD(D_0023BE40, s32, 0x60) = 1;
        }
        break;
    }
}


void func_0054D800(u8 *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;

    u32 temp_s1;

    temp_f1 = F2_D_0024B098 + F2_D_00249198;
    F2_D_0024B098 = temp_f1;
    if (!(temp_f1 < 512.0f)) {
        F2_D_0024B098 = temp_f1 - 512.0f;
    }
    temp_f1_2 = F2_D_0024B09C + F2_D_002491EC;
    F2_D_0024B09C = temp_f1_2;
    if (!(temp_f1_2 < 512.0f)) {
        F2_D_0024B09C = temp_f1_2 - 512.0f;
    }
    switch (FIELD(arg0, s8, 1)) {
    case 0:
        D_0023BE40 = (s32)((u8 *)(u8 *)arg0 + 0x228);
        memset((u8 *) D_0023BE40, 0, 0x624);
        temp_s1 = (s32)((u8 *)(u8 *)arg0 + 0x88B) & ~0x3F;
        func_001D3540((temp_s1 + func_001D3500(temp_s1) + 0x3F) & ~0x3F);
        FIELD(D_0023BE40, s32, 0x20) = (s32)FIELD(arg0, s32, 0x18);
        FIELD(D_0023BE40, s32, 0x24) = (s32)FIELD(arg0, s32, 0x1C);
        FIELD(D_0023BE40, s32, 0x28) = (s32)FIELD(arg0, s32, 0x24);
        FIELD(D_0023BE40, s32, 0x2C) = (s32)FIELD(arg0, s32, 0x28);
        FIELD(D_0023BE40, s32, 0x30) = (s32)FIELD(arg0, s32, 0x2C);
        FIELD(D_0023BE40, s32, 0x34) = (s32)FIELD(arg0, s32, 0x30);
        FIELD(arg0, s8, 1) = (s8)(FIELD(arg0, s8, 1) + 1);
        func_001B39B0(7);
        func_001B4360(1);
        FIELD(D_0023BE40, s32, 0x19C) = (s32)(s8)F2_func_00350660(1);
        FIELD(D_0023BE40, s32, 0x1A4) = (s32)(func_0034D4C0(1) & 0xFF);
        FIELD(D_0023BE40, s32, 0x198) = (s32)(s8)F2_func_00350660(0);
        FIELD(D_0023BE40, s32, 0x1A0) = (s32)(func_0034D4C0(0) & 0xFF);
        break;
    case 1:
        F2_func_005627B0(arg0, (s32)FIELD(arg0, u16, 0x58), (s32)FIELD(arg0, u16, 0x5A));
        break;
    }
}


s32 F2_func_00561850(s32 arg0, s32 arg1, s32 arg2) {
    u8 frame[0xA0];
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_a3_3;
    s32 temp_a3_4;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2_2;
    s32 temp_s3;
    s32 var_a1;
    s32 var_v0;
    s8 **temp_s4;
    u16 var_a2;
    u16 var_a4;
    u16 var_v1;
    u32 var_a2_2;
    u32 var_v0_2;

    u8 *temp_v0;

    temp_s4 = (s8 **)F2_func_001C1E00();
    memset(F2_D_0056CA90, 0, 0x40000);
    strcpy((char *)F2_D_0056CA90, (const char *)FIELD(temp_s4, s8 *, 0));
    sprintf((char *)F2_D_0056CB90, (const char *)F2_D_0056C8D8, F2_func_001C1EC0(arg0), F2_func_001C1EF0(arg0));
    strcpy((char *)F2_D_0056CC90, (const char *)FIELD(temp_s4, s8 *, 4));
    temp_s1 = arg2 * 0x964;
    temp_s2_2 = arg0 * 0x90;
    temp_s0 = arg1 * 2;
    var_a2 = FIELD((temp_s0 + (temp_s2_2 + (F2_D_00311E20 + temp_s1))), u16, 0);
    if ((s32)var_a2 >= 0x2710) {
        var_a2 = 0x270F;
    }
    var_a4 = FIELD((temp_s0 + (temp_s2_2 + (F2_D_00311E18 + temp_s1))), u16, 0);
    if ((s32)var_a4 >= 0x2710) {
        var_a4 = 0x270F;
    }
    temp_a3 = FIELD(temp_s4, s32, 0x1C);
    sprintf((char *)F2_D_0056CD90, (const char *)F2_D_0056C8F0, var_a2, temp_a3, var_a4, temp_a3);
    strcpy((char *)F2_D_0056CF90, (const char *)FIELD(temp_s4, s8 *, 8));
    var_a1 = 0;
    var_v0 = 0 * 8;
    do {
        var_v1 = FIELD((temp_s0 + (temp_s2_2 + (D_00301D60 + temp_s1)) + var_v0), u16, 0x118);
        if ((s32)var_v1 >= 0x2710) {
            var_v1 = 0x270F;
        }
        temp_v0 = (u8 *)((var_a1 * 4) + (s32)frame);
        var_a1 += 1;
        FIELD(temp_v0, s32, 0x70) = (s32)var_v1;
        var_v0 = var_a1 * 8;
    } while (var_a1 < 9);
    temp_a3_2 = FIELD(temp_s4, s32, 0x1C);
    sprintf((char *)F2_D_0056D090, (const char *)F2_D_0056C900, FIELD(frame, s32, 0x70), temp_a3_2, FIELD(frame, s32, 0x74), temp_a3_2, FIELD(frame, s32, 0x78), temp_a3_2);
    temp_a3_3 = FIELD(temp_s4, s32, 0x1C);
    sprintf((char *)F2_D_0056D190, (const char *)F2_D_0056C930, FIELD(frame, s32, 0x7C), temp_a3_3, FIELD(frame, s32, 0x80), temp_a3_3, FIELD(frame, s32, 0x84), temp_a3_3);
    temp_a3_4 = FIELD(temp_s4, s32, 0x1C);
    sprintf((char *)F2_D_0056D290, (const char *)F2_D_0056C960, FIELD(frame, s32, 0x88), temp_a3_4, FIELD(frame, s32, 0x8C), temp_a3_4, FIELD(temp_s4, s32, 0x20), FIELD(frame, s32, 0x90), (s64)temp_a3_4);
    strcpy((char *)F2_D_0056D490, (const char *)FIELD(temp_s4, s8 *, 0xC));
    temp_s3 = arg1 * 4;
    var_v0_2 = FIELD((temp_s3 + (temp_s2_2 + (F2_D_00311E28 + temp_s1))), u32, 0);
    if (var_v0_2 >= 0xA4CB80) {
        var_v0_2 = 0xA4CB7F;
    }
    sprintf((char *)F2_D_0056D590, (const char *)F2_D_0056C990, (s32)var_v0_2 / 108000, FIELD(temp_s4, s32, 0x24), (s32)(var_v0_2 % 108000) / 1800, FIELD(temp_s4, s32, 0x28), (s32)((var_v0_2 % 108000) % 1800) / 30, FIELD(temp_s4, s32, 0x2C));
    strcpy((char *)F2_D_0056D790, (const char *)FIELD(temp_s4, s8 *, 0x10));
    var_a2_2 = FIELD((temp_s3 + (temp_s2_2 + (F2_D_00311E38 + temp_s1))), u32, 0);
    if (var_a2_2 >= 0x3B9ACA00) {
        var_a2_2 = 0x3B9AC9FF;
    }
    sprintf((char *)F2_D_0056D890, (const char *)F2_D_0056C9A8, var_a2_2, FIELD(temp_s4, s32, 0x30));
    strcpy((char *)F2_D_0056DA90, (const char *)FIELD(temp_s4, s8 *, 0x14));
    sprintf((char *)F2_D_0056DB90, (const char *)F2_D_0056C9B8, FIELD((temp_s0 + (temp_s2_2 + (F2_D_00311EA0 + temp_s1))), u16, 0), FIELD(temp_s4, s32, 0x1C));
    strcpy((char *)F2_D_0056DD90, (const char *)FIELD(temp_s4, s8 *, 0x18));
    sprintf((char *)F2_D_0056DE90, (const char *)F2_D_0056C9B8, FIELD((temp_s0 + (temp_s2_2 + (F2_D_00311E98 + temp_s1))), u16, 0), FIELD(temp_s4, s32, 0x1C));
    return 0x16;
}


s32 F2_func_00561C30(s32 arg0, s32 arg1) {
    s32 var_a0;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;
    s8 *temp_s1;
    s8 *temp_s1_2;
    s8 *temp_s4;

    s8 *temp_s4_2;

    memset(F2_D_0056CA90, 0, 0x40000);
    strcpy((char *)F2_D_0056CA90, *F2_func_001C1E40());
    var_s2 = 1;
    if (D_00306590.unk3D == 0) {
        temp_s4 = (s8 *)F2_func_001C1EC0(arg0);
        temp_s1 = (s8 *)F2_func_001C1EF0(arg0);
        sprintf((char *)(F2_D_0056CA90 + (1 << 8)), (const char *)F2_D_0056C9D0, temp_s4, temp_s1, func_0034D610(arg0 & 0xFF) & 0xFF);
    } else {
        temp_s4_2 = (s8 *)F2_func_001C1EC0(arg0);
        temp_s1_2 = (s8 *)F2_func_001C1EF0(arg0);
        sprintf((char *)(F2_D_0056CA90 + (1 << 8)), (const char *)F2_D_0056C9F0, temp_s4_2, temp_s1_2, func_0034D610(arg0 & 0xFF) & 0xFF);
    }
    var_a0 = arg0 & 0x1F;
    if ((arg0 < 0) && (var_a0 != 0)) {
        var_a0 -= 0x20;
    }
    if (FIELD((((arg0 >> 5) * 4) + (F2_D_00312758 + (arg1 * 0x964))), s32, 0) & (1 << var_a0)) {
        var_s2 = 2;
        var_s1 = 0;
        var_v0 = 0 >> 5;
        do {
            if (FIELD((D_00301D60 + (arg0 * 8) + (var_v0 * 4)), s32, 0x50) & (1 << (var_s1 & 0x1F))) {
                sprintf((char *)(F2_D_0056CA90 + (var_s2 << 8)), (const char *)F2_D_0056CA10, func_001C02A0(arg0, var_s1));
                var_s2 += 1;
            }
            var_s1 += 1;
            var_v0 = var_s1 >> 5;
        } while (var_s1 < 0x40);
    }
    return var_s2 + 1;
}


s32 F2_func_00561E20(s32 arg0) {
    s32 temp_a1;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s5;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s2;
    s32 var_s3;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v1;

    s8 **temp_v0;

    memset(F2_D_0056CA90, 0, 0x40000);
    temp_v0 = (s8 **)F2_func_001C1E60();
    var_a3 = 0;
    FIELD(D_0023BE40, s32, 0x1EC) = 0;
    do {
        temp_a1 = var_a3 * 4;
        var_a3 += 1;
        FIELD((D_0023BE40 + temp_a1), s32, 0x1FC) = -1;
    } while (var_a3 < 0x104);
    strcpy((char *)F2_D_0056CA90, (const char *)(*temp_v0));
    sprintf((char *)F2_D_0056CB90, (const char *)F2_D_0056C8D8, F2_func_001C1EC0(arg0), F2_func_001C1EF0(arg0));
    var_v1 = arg0 - 1;
    var_v0 = var_v1 * 4;
    if (var_v1 < 0) {
        var_v1 = 0;
        var_v0 = 0 * 4;
    }
    var_s3 = 2;
    temp_s1 = ((var_v0 + var_v1) * 4) + 0xA0;
    var_s0 = temp_s1;
    if (temp_s1 < (temp_s1 + 0x14)) {
        do {
            var_v0_2 = var_s0 >> 5;
            if (var_s0 < 0) {
                var_v0_2 = (s32)(var_s0 + 0x1F) >> 5;
            }
            var_a0 = var_s0 & 0x1F;
            if ((var_s0 < 0) && (var_a0 != 0)) {
                var_a0 -= 0x20;
            }
            if (FIELD((D_00301D60 + (var_v0_2 * 4)), s32, 0x28) & (1 << var_a0)) {
                sprintf((char *)(F2_D_0056CA90 + (var_s3 << 8)), (const char *)F2_D_0056CA10, func_001C02F0(var_s0));
                var_s3 += 1;
                temp_v0_2 = FIELD(D_0023BE40, s32, 0x1EC);
                FIELD(D_0023BE40, s32, 0x1EC) = (s32)(temp_v0_2 + 1);
                FIELD((D_0023BE40 + (temp_v0_2 * 4)), s32, 0x1FC) = var_s0;
            }
            var_s0 += 1;
        } while (var_s0 < (temp_s1 + 0x14));
    }
    var_s2 = 0;
    var_v0_3 = 0 * 4;
    do {
        temp_s5 = F2_D_0056B870[arg0];
        temp_s1_2 = (var_v0_3 + var_s2) * 4;
        var_s0_2 = temp_s1_2;
        if (temp_s1_2 < (temp_s1_2 + 0x14)) {
            do {
                var_v0_4 = var_s0_2 >> 5;
                if (var_s0_2 < 0) {
                    var_v0_4 = (s32)(var_s0_2 + 0x1F) >> 5;
                }
                var_a0_2 = var_s0_2 & 0x1F;
                if ((var_s0_2 < 0) && (var_a0_2 != 0)) {
                    var_a0_2 -= 0x20;
                }
                if (FIELD((D_00301D60 + (var_v0_4 * 4)), s32, 0x28) & (1 << var_a0_2)) {
                    var_a0_3 = temp_s5;
loop_25:
                    temp_v1 = FIELD(var_a0_3, s32, 0);
                    if (temp_v1 != -1) {
                        if (temp_v1 == var_s0_2) {
                            sprintf((char *)(F2_D_0056CA90 + (var_s3 << 8)), (const char *)F2_D_0056CA10, func_001C02F0(var_s0_2));
                            var_s3 += 1;
                            temp_v0_3 = FIELD(D_0023BE40, s32, 0x1EC);
                            FIELD(D_0023BE40, s32, 0x1EC) = (s32)(temp_v0_3 + 1);
                            FIELD((D_0023BE40 + (temp_v0_3 * 4)), s32, 0x1FC) = var_s0_2;
                        } else {
                            var_a0_3 += 4;
                            goto loop_25;
                        }
                    }
                }
                var_s0_2 += 1;
            } while (var_s0_2 < (temp_s1_2 + 0x14));
        }
        var_s2 += 1;
        var_v0_3 = var_s2 * 4;
    } while (var_s2 < 8);
    return var_s3;
}


s32 F2_func_005620F0(s32 arg0) {
    u8 frame[0x60];
    s32 temp_s0;
    s8 **temp_s1;
    u16 var_a2;
    u16 var_a2_2;
    u16 var_a2_3;
    u16 var_a2_4;
    u16 var_a3;

    u16 var_a3_2;

    temp_s1 = (s8 **)F2_func_001C1E20();
    memset(F2_D_0056CA90, 0, 0x40000);
    strcpy((char *)F2_D_0056CA90, (const char *)FIELD(temp_s1, s8 *, 0));
    strcpy((char *)F2_D_0056CB90, (const char *)FIELD(temp_s1, s8 *, 4));
    temp_s0 = arg0 * 0x964;
    var_a2 = FIELD((F2_D_0031274C + temp_s0), u16, 0);
    if ((s32)var_a2 >= 0x2710) {
        var_a2 = 0x270F;
    }
    sprintf((char *)F2_D_0056CC90, (const char *)F2_D_0056CA18, var_a2, FIELD(temp_s1, s32, 0x1C));
    strcpy((char *)F2_D_0056CE90, (const char *)FIELD(temp_s1, s8 *, 8));
    func_0034D3C0(arg0 & 0xFF, (frame + 0x5C));
    if (D_00306590.unk3D == 0) {
        sprintf((char *)F2_D_0056CF90, (const char *)F2_D_0056C8C8, FIELD(temp_s1, s32, 0x20), FIELD(frame, u8, 0x5C));
        sprintf((char *)F2_D_0056D090, (const char *)F2_D_0056C8C8, FIELD(temp_s1, s32, 0x24), FIELD(frame, u8, 0x5D));
        sprintf((char *)F2_D_0056D190, (const char *)F2_D_0056C8C8, FIELD(temp_s1, s32, 0x28), FIELD(frame, u8, 0x5E));
        sprintf((char *)(F2_D_0056CA90 + (8 << 8)), (const char *)F2_D_0056C8C8, FIELD(temp_s1, s32, 0x2C), FIELD(frame, u8, 0x5F));
    } else {
        sprintf((char *)F2_D_0056CF90, (const char *)F2_D_0056C8D0, FIELD(temp_s1, s32, 0x20), FIELD(frame, u8, 0x5C));
        sprintf((char *)F2_D_0056D090, (const char *)F2_D_0056C8D0, FIELD(temp_s1, s32, 0x24), FIELD(frame, u8, 0x5D));
        sprintf((char *)F2_D_0056D190, (const char *)F2_D_0056C8D0, FIELD(temp_s1, s32, 0x28), FIELD(frame, u8, 0x5E));
        sprintf((char *)(F2_D_0056CA90 + (8 << 8)), (const char *)F2_D_0056C8D0, FIELD(temp_s1, s32, 0x2C), FIELD(frame, u8, 0x5F));
    }
    strcpy((char *)(F2_D_0056CA90 + (0xA << 8)), (const char *)FIELD(temp_s1, s8 *, 0xC));
    var_a2_2 = FIELD((F2_D_0031274E + temp_s0), u16, 0);
    if ((s32)var_a2_2 >= 0x2710) {
        var_a2_2 = 0x270F;
    }
    sprintf((char *)(F2_D_0056CA90 + (0xB << 8)), (const char *)F2_D_0056CA18, var_a2_2, FIELD(temp_s1, s32, 0x1C));
    strcpy((char *)(F2_D_0056CA90 + (0xD << 8)), (const char *)FIELD(temp_s1, s8 *, 0x10));
    var_a2_3 = FIELD((F2_D_00312750 + temp_s0), u16, 0);
    if ((s32)var_a2_3 >= 0x2710) {
        var_a2_3 = 0x270F;
    }
    sprintf((char *)(F2_D_0056CA90 + (0xE << 8)), (const char *)F2_D_0056CA18, var_a2_3, FIELD(temp_s1, s32, 0x1C));
    strcpy((char *)(F2_D_0056CA90 + (0x10 << 8)), (const char *)FIELD(temp_s1, s8 *, 0x14));
    var_a3 = FIELD((F2_D_00312752 + temp_s0), u16, 0);
    if ((s32)var_a3 >= 0x2710) {
        var_a3 = 0x270F;
    }
    sprintf((char *)(F2_D_0056CA90 + (0x11 << 8)), (const char *)F2_D_0056CA20, FIELD(temp_s1, s32, 0x30), var_a3, FIELD(temp_s1, s32, 0x1C));
    var_a3_2 = FIELD((F2_D_00312754 + temp_s0), u16, 0);
    if ((s32)var_a3_2 >= 0x2710) {
        var_a3_2 = 0x270F;
    }
    sprintf((char *)(F2_D_0056CA90 + (0x12 << 8)), (const char *)F2_D_0056CA20, FIELD(temp_s1, s32, 0x34), var_a3_2, FIELD(temp_s1, s32, 0x1C));
    strcpy((char *)(F2_D_0056CA90 + (0x14 << 8)), (const char *)FIELD(temp_s1, s8 *, 0x18));
    var_a2_4 = FIELD((F2_D_00312756 + temp_s0), u16, 0);
    if ((s32)var_a2_4 >= 0x2710) {
        var_a2_4 = 0x270F;
    }
    sprintf((char *)(F2_D_0056CA90 + (0x15 << 8)), (const char *)F2_D_0056CA18, var_a2_4, FIELD(temp_s1, s32, 0x1C));
    return 0x17;
}


s32 F2_func_00562490(s32 arg0) {
    s32 temp_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_v0;
    s32 var_v1;

    s32 var_v1_2;

    var_a3 = 0;
    FIELD(D_0023BE40, s32, 0x1DC) = 0;
    do {
        temp_a1 = var_a3 * 4;
        var_a3 += 1;
        FIELD((D_0023BE40 + temp_a1), s32, 0x1B0) = -1;
    } while (var_a3 < 0xB);
    var_a2 = 1;
    var_v1 = 1 >> 5;
    do {
        var_v0 = var_a2 & 0x1F;
        if (var_a2 < 0) {
            var_v1_2 = 1 << var_v0;
            if (var_v0 != 0) {
                var_v0 -= 0x20;
                goto block_6;
            }
        } else {
block_6:
            var_v1_2 = 1 << var_v0;
        }
        if (FIELD((D_00301D60 + (arg0 * 0x964) + (var_v1 * 4)), s32, 0xA28) & var_v1_2) {
            FIELD((D_0023BE40 + (FIELD(D_0023BE40, s32, 0x1DC) * 4)), s32, 0x1B0) = var_a2;
            FIELD(D_0023BE40, s32, 0x1DC) += 1;
        }
        var_a2 += 1;
        var_v1 = var_a2 >> 5;
    } while (var_a2 < 0xC);
    return FIELD(D_0023BE40, s32, 0x1DC);
}


void F2_func_005627B0(u8 *arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 var_a0;
    s32 var_v1;
    u16 temp_v1;

    u8 temp_a3;

    temp_a3 = FIELD(D_0023BE40, u8, 1);
    switch (temp_a3) {
    default:
        var_a0 = arg1 & 0xFFFF;
        switch (temp_a3) {
        case 0:
            FIELD(D_0023BE40, u8, 1) = (u8)(temp_a3 + 1);
            func_001AEC40((s32)F2_func_005442B0);
            func_001AEC40((s32)func_00552410);
            var_a0 = arg1 & 0xFFFF;
        case 1:
            if (var_a0 & 0x10) {
                func_001B6EF0(1);
                func_001B4360(0);
                func_001B39B0(6);
                func_001AECB0((s32)F2_func_005442B0);
                func_001AECB0((s32)func_00552410);
                func_005403B0(arg0);
                return;
            }
            temp_a0 = arg2 & 0xFFFF;
            if (var_a0 & 0x20) {
                func_001B6EF0(4);
                FIELD(D_0023BE40, u16, 6) = 0;
                FIELD(D_0023BE40, s16, 8) = 0;
                switch (FIELD(D_0023BE40, u16, 4)) {
                case 0:
                    F2_func_00562490(1);
                    FIELD(D_0023BE40, s32, 0x1E0) = 0;
                    FIELD(D_0023BE40, s32, 0x1E4) = 0;
                    FIELD(D_0023BE40, u8, 1) = 2;
                    F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), 1);
                    func_001AECB0((s32)func_00552410);
                    func_001AEC40((s32)F2_func_005638A0);
                    return;
                case 1:
                    F2_func_00562490(0);
                    FIELD(D_0023BE40, s32, 0x1E0) = 0;
                    FIELD(D_0023BE40, s32, 0x1E4) = 0;
                    FIELD(D_0023BE40, u8, 1) = 3;
                    F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), 0);
                    func_001AECB0((s32)func_00552410);
                    func_001AEC40((s32)F2_func_005638A0);
                    return;
                }
            } else {
                var_v1 = temp_a0 & 2;
                if (temp_a0 & 1) {
                    temp_v1 = FIELD(D_0023BE40, u16, 4);
                    if (temp_v1 != 0) {
                        FIELD(D_0023BE40, u16, 4) = (u16)(temp_v1 - 1);
                        func_001B6EF0(2);
                        return;
                    }
                    var_v1 = temp_a0 & 2;
                    goto block_20;
                }
block_20:
                if ((var_v1 != 0) && (FIELD(D_0023BE40, u16, 4) != 1)) {
                    func_001B6EF0(2);
                    FIELD(D_0023BE40, u16, 4) = (u16)(FIELD(D_0023BE40, u16, 4) + 1);
                    return;
                }
            case 2:
            case 4:
                return;
            }
            break;
        }
        break;
    case 2:
        F2_func_00562A20((s32)arg0, arg1, arg2, 1);
        break;
    case 3:
        F2_func_00562A20((s32)arg0, arg1, arg2, 0);
        break;
    }
}


void F2_func_00562A20(s32 arg1, s32 arg2, s32 arg3, s32 a3) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_a3_3;
    s32 temp_a4;
    s32 temp_s0;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s32 var_v1_6;
    u16 temp_v0;
    u16 temp_v1_3;
    u16 temp_v1_4;

    switch (FIELD(D_0023BE40, u16, 6)) {
    case 0:
    case 1:
    case 2:
        temp_s0 = arg2 & 0xFFFF;
        var_v1 = temp_s0 & 0x20;
        if (temp_s0 & 0x10) {
            FIELD(D_0023BE40, s8, 1) = 1;
            func_001B6EF0(1);
            func_001AECB0((s32)F2_func_005638A0);
            func_001AEC40((s32)func_00552410);
            var_v1 = temp_s0 & 0x20;
        }
        var_v1_2 = temp_s0 & 0x400;
        if (var_v1 != 0) {
            if (FIELD(D_0023BE40, u16, 6) == 2) {
                FIELD(D_0023BE40, s32, 0x1A8) = (s32)FIELD((((FIELD(D_0023BE40, s32, 0x1E4) + FIELD(D_0023BE40, s32, 0x1E0)) * 4) + D_0023BE40), s32, 0x1B0);
                if (FIELD(D_0023BE40, s32, 0x1A8) != -1) {
                    func_001B6EF0(4);
                    FIELD(D_0023BE40, u16, 6) = 3;
                    FIELD(D_0023BE40, s32, 0x1AC) = 1;
                    F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), a3);
                    FIELD(D_0023BE40, u16, 8) = 0;
                    return;
                }
            }
            var_v1_2 = temp_s0 & 0x400;
            goto block_9;
        }
block_9:
        if (var_v1_2 != 0) {
            func_001B6EF0(2);
            FIELD(D_0023BE40, u16, 6) = (u16)(FIELD(D_0023BE40, u16, 6) + 1);
            if ((s32)FIELD(D_0023BE40, u16, 6) >= 3) {
                FIELD(D_0023BE40, u16, 6) = 0;
            }
            F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), a3);
            FIELD(D_0023BE40, u16, 8) = 0;
            return;
        }
        if (temp_s0 & 0x800) {
            func_001B6EF0(2);
            temp_v0 = FIELD(D_0023BE40, u16, 6);
            if (temp_v0 == 0) {
                FIELD(D_0023BE40, u16, 6) = 2;
            } else {
                FIELD(D_0023BE40, u16, 6) = (u16)(temp_v0 - 1);
            }
            F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), a3);
            FIELD(D_0023BE40, u16, 8) = 0;
            return;
        }
        if (FIELD(D_0023BE40, u16, 6) == 2) {
            temp_a2 = temp_s0 | (arg3 & 0xFFFF);
            var_v1_3 = temp_a2 & 2;
            if (temp_a2 & 1) {
                temp_a4 = FIELD(D_0023BE40, s32, 0x1E0);
                if (temp_a4 > 0) {
                    FIELD(D_0023BE40, s32, 0x1E0) = (s32)(temp_a4 - 1);
                    func_001B6EF0(2);
                    return;
                }
                temp_v1_2 = FIELD(D_0023BE40, s32, 0x1E4);
                if ((temp_v1_2 != 0) && (temp_a4 == 0)) {
                    FIELD(D_0023BE40, s32, 0x1E4) = (s32)(temp_v1_2 - 1);
                    func_001B6EF0(2);
                    return;
                }
                var_v1_3 = temp_a2 & 2;
                goto block_24;
            }
block_24:
            if (var_v1_3 != 0) {
                temp_a3 = FIELD(D_0023BE40, s32, 0x1E0);
                temp_a1 = FIELD(D_0023BE40, s32, 0x1E4);
                if ((temp_a1 + temp_a3) < (FIELD(D_0023BE40, s32, 0x1DC) - 1)) {
                    if (temp_a3 == 4) {
                        FIELD(D_0023BE40, s32, 0x1E4) = (s32)(temp_a1 + 1);
                    } else {
                        FIELD(D_0023BE40, s32, 0x1E0) = (s32)(temp_a3 + 1);
                    }
                    func_001B6EF0(2);
                    return;
                }
            }
        } else {
            temp_a2_2 = temp_s0 | (arg3 & 0xFFFF);
            if (temp_a2_2 & 1) {
                var_v1_4 = temp_a2_2 & 2;
                if ((s32)FIELD(D_0023BE40, u16, 8) > 0) {
                    func_001B6EF0(2);
                    FIELD(D_0023BE40, u16, 8) = (u16)(FIELD(D_0023BE40, u16, 8) - 1);
                    return;
                }
                goto block_34;
            }
            var_v1_4 = temp_a2_2 & 2;
block_34:
            if ((var_v1_4 != 0) && ((FIELD(D_0023BE40, u16, 8) + 0xD) < FIELD(D_0023BE40, s32, 0x160))) {
                func_001B6EF0(2);
                FIELD(D_0023BE40, u16, 8) = (u16)(FIELD(D_0023BE40, u16, 8) + 1);
                return;
            }
        default:;
        }
        break;
    case 3:
        temp_a0 = arg2 & 0xFFFF;
        if (temp_a0 & 0x400) {
            func_001B6EF0(2);
            FIELD(D_0023BE40, s32, 0x1AC) += 1;
            FIELD(D_0023BE40, s32, 0x1AC) = (s32)(FIELD(D_0023BE40, s32, 0x1AC) & 3);
            F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), a3);
            FIELD(D_0023BE40, u16, 8) = 0;
            return;
        }
        var_a0 = arg2 & 0xFFFF;
        if (temp_a0 & 0x800) {
            func_001B6EF0(2);
            FIELD(D_0023BE40, s32, 0x1AC) -= 1;
            FIELD(D_0023BE40, s32, 0x1AC) = (s32)(FIELD(D_0023BE40, s32, 0x1AC) & 3);
            F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), a3);
            FIELD(D_0023BE40, u16, 8) = 0;
            return;
        }
block_43:
        if (var_a0 & 0x10) {
            func_001B6EF0(1);
            FIELD(D_0023BE40, u16, 6) = 2;
            F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), a3);
            FIELD(D_0023BE40, u16, 8) = 0;
            return;
        }
        if (var_a0 & 0x200) {
            func_001B6EF0(4);
            temp_v1_3 = FIELD(D_0023BE40, u16, 6);
            if (temp_v1_3 == 5) {
                FIELD(D_0023BE40, u16, 6) = 3;
            } else if (FIELD(D_0023BE40, s32, 0x1A8) >= 6) {
                if (temp_v1_3 == 4) {
                    FIELD(D_0023BE40, u16, 6) = 3;
                } else {
                    FIELD(D_0023BE40, u16, 6) = 4;
                }
            } else {
                FIELD(D_0023BE40, u16, 6) = (u16)(temp_v1_3 + 1);
            }
            F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), a3);
            FIELD(D_0023BE40, u16, 8) = 0;
            return;
        }
        temp_a0_2 = var_a0 | (arg3 & 0xFFFF);
        var_v1_5 = temp_a0_2 & 2;
        if (temp_a0_2 & 1) {
            if ((s32)FIELD(D_0023BE40, u16, 8) > 0) {
                func_001B6EF0(2);
                FIELD(D_0023BE40, u16, 8) = (u16)(FIELD(D_0023BE40, u16, 8) - 1);
                return;
            }
            var_v1_5 = temp_a0_2 & 2;
            if ((var_v1_5 != 0) && ((FIELD(D_0023BE40, u16, 8) + 0xD) < FIELD(D_0023BE40, s32, 0x160))) {
                func_001B6EF0(2);
                FIELD(D_0023BE40, u16, 8) = (u16)(FIELD(D_0023BE40, u16, 8) + 1);
                return;
            }
            break;
        }
        if ((var_v1_5 != 0) && ((FIELD(D_0023BE40, u16, 8) + 0xD) < FIELD(D_0023BE40, s32, 0x160))) {
            func_001B6EF0(2);
            FIELD(D_0023BE40, u16, 8) = (u16)(FIELD(D_0023BE40, u16, 8) + 1);
        }
        break;
    case 4:
        var_a0 = arg2 & 0xFFFF;
        goto block_43;
    case 5:
        temp_a0_3 = arg2 & 0xFFFF;
        if (temp_a0_3 & 0x10) {
            func_001B6EF0(1);
            FIELD(D_0023BE40, u16, 6) = 2;
            F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), a3);
            FIELD(D_0023BE40, u16, 8) = 0;
            return;
        }
        if (temp_a0_3 & 0x200) {
            func_001B6EF0(4);
            temp_v1_4 = FIELD(D_0023BE40, u16, 6);
            if (temp_v1_4 == 5) {
                FIELD(D_0023BE40, u16, 6) = 3;
            } else {
                FIELD(D_0023BE40, u16, 6) = (u16)(temp_v1_4 + 1);
            }
            F2_func_00562550((u8 *) D_0023BE40, (s32)FIELD(D_0023BE40, u16, 6), a3);
            FIELD(D_0023BE40, u16, 8) = 0;
            return;
        }
        temp_a1_2 = temp_a0_3 | (arg3 & 0xFFFF);
        var_v1_6 = temp_a1_2 & 2;
        if (temp_a1_2 & 1) {
            temp_a3_2 = FIELD(D_0023BE40, s32, 0x1F0);
            temp_a2_3 = FIELD(D_0023BE40, s32, 0x1F4);
            if (temp_a3_2 != 0) {
                FIELD(D_0023BE40, s32, 0x1F0) = (s32)(temp_a3_2 - 1);
            } else if (temp_a2_3 != 0) {
                FIELD(D_0023BE40, s32, 0x1F4) = (s32)(temp_a2_3 - 1);
            }
            if ((temp_a3_2 != FIELD(D_0023BE40, s32, 0x1F0)) || (temp_a2_3 != FIELD(D_0023BE40, s32, 0x1F4))) {
                func_001B6EF0(2);
                return;
            }
            var_v1_6 = temp_a1_2 & 2;
            if (var_v1_6 != 0) {
                temp_a1_3 = FIELD(D_0023BE40, s32, 0x1F0);
                temp_a3_3 = FIELD(D_0023BE40, s32, 0x1F4);
                if ((temp_a1_3 + temp_a3_3) < (FIELD(D_0023BE40, s32, 0x1EC) - 1)) {
                    if (temp_a1_3 < 5) {
                        FIELD(D_0023BE40, s32, 0x1F0) = (s32)(temp_a1_3 + 1);
                    } else {
                        FIELD(D_0023BE40, s32, 0x1F4) = (s32)(temp_a3_3 + 1);
                    }
                }
                if ((temp_a1_3 != FIELD(D_0023BE40, s32, 0x1F0)) || (temp_a3_3 != FIELD(D_0023BE40, s32, 0x1F4))) {
                    func_001B6EF0(2);
                }
            }
            break;
        }
        if (var_v1_6 != 0) {
            temp_a1_3 = FIELD(D_0023BE40, s32, 0x1F0);
            temp_a3_3 = FIELD(D_0023BE40, s32, 0x1F4);
            if ((temp_a1_3 + temp_a3_3) < (FIELD(D_0023BE40, s32, 0x1EC) - 1)) {
                if (temp_a1_3 < 5) {
                    FIELD(D_0023BE40, s32, 0x1F0) = (s32)(temp_a1_3 + 1);
                } else {
                    FIELD(D_0023BE40, s32, 0x1F4) = (s32)(temp_a3_3 + 1);
                }
            }
            if ((temp_a1_3 != FIELD(D_0023BE40, s32, 0x1F0)) || (temp_a3_3 != FIELD(D_0023BE40, s32, 0x1F4))) {
                func_001B6EF0(2);
            }
        }
        break;
    }
}


void func_00552410(void) {
    u8 frame[0x60];
    s16 temp_s3;
    s16 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_v1;
    s8 **temp_s1;
    s8 **temp_s2;
    u8 *var_a1;

    u8 *var_a2;

    func_0054BFF0(D_0055A5F0, 7, -1);
    var_s0 = 0;
    var_v1 = 0 * 2;
    do {
        var_a1 = (frame + 0x50);
        var_a0 = 3;
        var_a2 = D_0055A5F0 + ((var_v1 + var_s0) * 4) + 0x54;
loop_2:
        var_a0 -= 1;
        temp_v0 = FIELD(var_a2, s16, 2);
        FIELD(var_a1, s16, 0) = (s16)FIELD(var_a2, s16, 0);
        var_a2 = (u8 *)((u8 *)var_a2 + 4);
        FIELD(var_a1, s16, 2) = temp_v0;
        var_a1 += 4;
        if (var_a0 > 0) {
            goto loop_2;
        }
        if (var_s0 == FIELD(D_0023BE40, u16, 4)) {
            func_0054BFF0((frame + 0x50), 1, D_0023A44C);
        } else {
            func_0054BFF0((frame + 0x50), 1, D_0023A448);
        }
        var_s0 += 1;
        var_v1 = var_s0 * 2;
    } while (var_s0 < 2);
    temp_s2 = (s8 **)F2_func_001C1E80();
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    func_001B4380(0x80808080);
    temp_v0_2 = 0x280 - (F2_func_001B6150((char *)FIELD(temp_s2, s8 *, 0)) * 0xC);
    func_001B4320(((temp_v0_2 < 0) ? (s32)(temp_v0_2 + 1) >> 1 : temp_v0_2 >> 1), (s32)F2_D_0056B132);
    func_001B43C0((u8 *) FIELD(temp_s2, s8 *, 0));
    func_001B4300(0x14);
    var_s0_2 = 1;
    do {
        temp_s1 = &temp_s2[var_s0_2];
        temp_s3 = FIELD((F2_D_0056B130 + (var_s0_2 * 4)), s16, 2);
        temp_v0_3 = 0x280 - (F2_func_001B6150((char *)(*temp_s1)) * 0xA);
        func_001B4320(((temp_v0_3 < 0) ? (s32)(temp_v0_3 + 1) >> 1 : temp_v0_3 >> 1), (s32)temp_s3);
        func_001B43C0((u8 *) *temp_s1);
        var_s0_2 += 1;
    } while (var_s0_2 < 3);
    func_001B4300(0x14);
    func_001B4320((s32)D_0055A5B8, (s32)D_0055A5BA);
    func_001B43C0(FIELD(temp_s2, u8 *, 0x18));
}


void func_005525D0(s8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 frame[0x1A0];
    s32 temp_s6;
    s32 var_s1;
    s32 var_s2;
    s32 var_s4;
    s32 var_s7;
    s8 *var_s3;
    s8 *var_s5;
    s8 temp_a0;
    s8 temp_v1;
    u32 temp_fp;

    u32 temp_v0;

    var_s5 = arg0;
    var_s3 = (s8 *)(frame + 0xA0);
    var_s2 = arg1;
    var_s1 = arg2;
    FIELD(frame, s8, 0xA0) = 0;
    temp_s6 = var_s2;
    temp_fp = strlen((const char *)arg0);
    var_s4 = 0;
    var_s7 = arg3 >> 1;
    if (arg3 < 0) {
        var_s7 = (s32)(arg3 + 1) >> 1;
    }
    while (var_s4 < (s32)temp_fp) {
        temp_a0 = FIELD(var_s5, s8, 0);
        switch (temp_a0) {
        case 0xA:
            *var_s3 = 0;
            if (strlen((const char *)(frame + 0xA0)) != 0) {
                func_001B43C0((u8 *) (frame + 0xA0));
            }
            var_s1 += arg3;
            var_s2 = temp_s6;
            func_001B4320(temp_s6, var_s1);
            FIELD(frame, s8, 0xA0) = 0;
            var_s3 = (s8 *)(frame + 0xA0);
            var_s5 += 1;
            break;
        case 0x20:
            *var_s3 = 0;
            temp_v0 = strlen((const char *)(frame + 0xA0));
            if (temp_v0 != 0) {
                func_001B43C0((u8 *) (frame + 0xA0));
            }
            FIELD(frame, s8, 0xA0) = 0;
            var_s3 = (s8 *)(frame + 0xA0);
            var_s5 += 1;
            var_s2 += (temp_v0 + 1) * var_s7;
            func_001B4320(var_s2, var_s1);
            break;
        case 0x3C:
            if ((FIELD(var_s5, s8, 1) == 0x63) && (FIELD(var_s5, s8, 3) == 0x3E)) {
                *var_s3 = 0;
                if (strlen((const char *)(frame + 0xA0)) != 0) {
                    func_001B43C0((u8 *) (frame + 0xA0));
                }
                FIELD(frame, s8, 0xA0) = 0;
                temp_v1 = FIELD(var_s5, s8, 2);
                var_s3 = (s8 *)(frame + 0xA0);
                switch (temp_v1) {
                case 0x30:
                    func_001B4380(0x80808080);
                    break;
                case 0x31:
                    func_001B4380(0x80008080);
                    break;
                case 0x32:
                    func_001B4380(0x80808000);
                    break;
                case 0x33:
                    func_001B4380(0x80604080);
                    break;
                }
                var_s5 += 4;
            } else {
                *var_s3 = temp_a0;
                var_s5 += 1;
block_32:
                var_s3 += 1;
            }
            break;
        default:
            *var_s3 = temp_a0;
            var_s5 += 1;
            goto block_32;
        }
        var_s4 += 1;
    }
    *var_s3 = 0;
    if (strlen((const char *)(frame + 0xA0)) != 0) {
        func_001B43C0((u8 *) (frame + 0xA0));
    }
}


void F2_func_00563450(u8 *arg0) {
    u8 frame[0x80];
    s16 temp_s1;
    s16 temp_s1_2;
    s16 temp_s3;
    s16 temp_s3_2;
    s16 temp_v0_4;
    s16 temp_v0_5;
    s16 temp_v1;
    s32 temp_a0;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s5;
    s32 temp_v0_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1_3;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s3;
    s32 var_v0;
    s8 **temp_s0;
    s8 **temp_v0_2;
    u16 temp_v0;
    u8 *var_a1;
    u8 *var_a1_2;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a2_3;

    u8 *var_a3;


    func_0054BFF0(F2_D_0056B440, 0x18, -1);
    func_0054BFF0(F2_D_0056B56C, 3, -1);
    func_001B4340(-2);
    func_001B4370(0);
    func_001B4380(0x80808080);
    temp_s0 = (s8 **)F2_func_001C1E80();
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    func_001B4380(0x80808080);
    temp_v0 = FIELD(D_0023BE40, u16, 4);
    temp_v0_2 = &temp_s0[temp_v0];
    temp_v0_3 = 0x280 - (F2_func_001B6150((char *)FIELD(temp_v0_2, s8 *, 4)) * 0xC);
    var_a0 = temp_v0_3 >> 1;
    if (temp_v0_3 >= 0) {
        goto block_2;
    }
    var_a0 = (s32)(temp_v0_3 + 1) >> 1;
block_2:
    func_001B4320(var_a0, (s32)FIELD((F2_D_0056B162 + (temp_v0 * 4)), s16, 0));
    func_001B43C0((u8 *) FIELD(temp_v0_2, s8 *, 4));
    func_001B4300(0x12);
    temp_s3 = F2_D_002496C8;
    temp_s1 = F2_D_002496CA;
    var_a2 = F2_D_0056B560;
    var_a1 = (frame + 0x70);
    var_a0_2 = 3;
loop_3:
    var_a0_2 -= 1;
    temp_v0_4 = FIELD(var_a2, s16, 2);
    FIELD(var_a1, s16, 0) = (s16)FIELD(var_a2, s16, 0);
    var_a2 += 4;
    FIELD(var_a1, s16, 2) = temp_v0_4;
    var_a1 += 4;
    if (var_a0_2 > 0) {
        goto loop_3;
    }
    FIELD(frame, s16, 0x74) = temp_s3 - 0x14;
    FIELD(frame, s16, 0x76) = temp_s1 + 1;
    func_0054BFF0((frame + 0x70), 1, -1);
    func_001B4320((s32)temp_s3, (s32)temp_s1);
    func_001B43C0(FIELD(temp_s0, u8 *, 0x28));
    temp_s3_2 = F2_D_002496CC;
    temp_s1_2 = F2_D_002496CE;
    var_a2_2 = F2_D_0056B354;
    var_a1_2 = (frame + 0x70);
    var_a0_3 = 3;
loop_5:
    var_a0_3 -= 1;
    temp_v0_5 = FIELD(var_a2_2, s16, 2);
    FIELD(var_a1_2, s16, 0) = (s16)FIELD(var_a2_2, s16, 0);
    var_a2_2 += 4;
    FIELD(var_a1_2, s16, 2) = temp_v0_5;
    var_a1_2 += 4;
    if (var_a0_3 > 0) {
        goto loop_5;
    }
    FIELD(frame, s16, 0x74) = temp_s3_2 - 0x14;
    FIELD(frame, s16, 0x76) = temp_s1_2 + 1;
    func_0054BFF0((frame + 0x70), 1, -1);
    func_001B4320((s32)temp_s3_2, (s32)temp_s1_2);
    func_001B43C0(FIELD(temp_s0, u8 *, 0x14));
    func_001B4300(0x14);
    func_001B4320(0x28, 0x86);
    func_001B4380(0x80808080);
    func_005525D0((s8 *) F2_D_0056CA90, 0x28, 0x86, 0x14);
    func_001B4320(0x28, 0x9A);
    func_005525D0((s8 *) F2_D_0056CB90, 0x28, 0x9A, 0x14);
    var_s0 = 0xAE;
    var_s3 = 0;
    temp_s5 = FIELD(arg0, s32, 0x1F4) + 2;
    goto loop_13;
block_7:
    temp_s1_3 = temp_s5 + var_s3;
    var_v0 = var_s3 < 6;
    if (temp_s1_3 >= FIELD(arg0, s32, 0x160)) {
        goto block_17;
    }
    func_001B4320(0x28, var_s0);
    if (var_s3 != FIELD(arg0, s32, 0x1F0)) {
        goto block_11;
    }
    func_001B4380(0x80008000);
    func_005525D0((s8 *)(F2_D_0056CA90 + (temp_s1_3 << 8)), 0x28, var_s0, 0x14);
    var_s0 += 0x14;
    var_s3 += 1;
    _13:
    if (var_s3 < 6) {
        goto block_7;
    }
    goto block_16;
block_11:
    func_001B4380(0x80808080);
    func_005525D0((s8 *)(F2_D_0056CA90 + (temp_s1_3 << 8)), 0x28, var_s0, 0x14);
    var_s0 += 0x14;
    var_s3 += 1;
loop_13:
    if (var_s3 < 6) {
        goto block_7;
    }
    goto block_16;
block_15:
    var_s0 += 0x14;
    var_s3 += 1;
block_16:
    var_v0 = var_s3 < 6;
block_17:
    if (var_v0 != 0) {
        goto block_15;
    }
    func_001B4380(0x80808080);
    temp_a0 = FIELD(arg0, s32, 0x1F4) + FIELD(arg0, s32, 0x1F0);
    if (temp_a0 >= FIELD(arg0, s32, 0x1EC)) {
        goto block_21;
    }
    temp_s1_4 = FIELD(((temp_a0 * 4) + D_0023BE40), s32, 0x1FC);
    if (temp_s1_4 == -1) {
        goto block_21;
    }
    func_001B4320(0x28, var_s0 + 0x1E);
    func_001B43C0((u8 *)F2_func_001C1B70(temp_s1_4));
block_21:
    var_a2_3 = (frame + 0x70);
    var_a3 = F2_D_0056B590;
    var_a1_3 = 3;
loop_22:
    var_a1_3 -= 1;
    temp_v1 = FIELD(var_a3, s16, 2);
    FIELD(var_a2_3, s16, 0) = (s16)FIELD(var_a3, s16, 0);
    var_a3 += 4;
    FIELD(var_a2_3, s16, 2) = temp_v1;
    var_a2_3 += 4;
    if (var_a1_3 > 0) {
        goto loop_22;
    }
    var_s0_2 = (s32)FIELD(D_0023BE40, f32, 0x178);
    if (var_s0_2 < 0) {
        return;
    }
    FIELD(frame, s16, 0x76) += (s16)((s64)(s32)((f32)FIELD(D_0023BE40, s32, 0x1F4) * FIELD(D_0023BE40, f32, 0x17C)));
    FIELD(frame, s16, 0x7A) = 0x10;
loop_25:
    func_0054BFF0((frame + 0x70), 1, -1);
    if ((var_s0_2 - 0x10) > 0) {
        goto block_28;
    }
    if (var_s0_2 <= 0) {
        return;
    }
    FIELD(frame, s16, 0x7A) = (s16)var_s0_2;
    var_s0_2 = 0;
    FIELD(frame, s16, 0x76) += 0x10;
    goto loop_25;
block_28:
    var_s0_2 -= 0x10;
    FIELD(frame, s16, 0x76) += 0x10;
    goto loop_25;
    return;
}


void F2_func_005638A0(void) {
    u8 frame[0x80];
    f32 var_f1;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1_4;
    s32 temp_s1_5;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s3_3;
    s32 temp_s3_4;
    s32 temp_s3_5;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_s4_3;
    s32 temp_s4_4;
    s32 temp_s4_5;
    s32 temp_v0;
    s32 temp_v0_10;
    s32 temp_v0_11;
    s32 temp_v0_12;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_9;
    s32 var_v0;
    s32 temp_a3;
    s32 temp_s2;
    s32 temp_s4_6;
    s32 temp_s4_7;
    s32 temp_v0_16;
    s32 temp_v0_18;
    s32 temp_v0_7;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a0_4;
    s32 var_a0_6;
    s32 var_a0_7;
    s32 var_a0_9;
    s32 var_a1_9;
    s32 var_a2_4;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s0_4;
    s32 var_s0_5;
    s32 var_s0_6;
    s32 var_s1;
    s32 var_s3;
    s32 var_s3_2;
    s32 var_s3_3;
    s32 var_s3_4;
    s32 var_s3_5;
    s32 var_v1;
    s32 var_v1_2;
    s8 **temp_s1;
    s8 **temp_s2_2;
    s8 **temp_s2_3;
    s8 **temp_s4_8;
    s8 **temp_s4_9;
    s8 **temp_v0_6;
    s32 temp_a0;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v1_2;
    s32 var_s1_2;
    u8 *var_a0_5;
    u8 *var_a0_8;
    u8 *var_a1;
    u8 *var_a1_2;
    u8 *var_a1_3;
    u8 *var_a1_4;
    u8 *var_a1_5;
    u8 *var_a1_6;
    u8 *var_a1_7;
    u8 *var_a1_8;
    u8 *var_a2_3;
    u8 *var_a2_5;
    u8 *var_a2_6;
    u8 *var_a2_7;
    u8 *var_a2_8;
    s32 temp_a0_2;
    s32 temp_v1;
    u8 *temp_a1;
    u8 *temp_v0_15;
    u8 *temp_v0_17;
    u8 *temp_v0_8;
    u8 *var_a2;
    u8 *var_a2_2;
    u8 *var_a3;

    temp_s2 = D_0023BE40;
    if (FIELD(temp_s2, u16, 6) == 5) {
        F2_func_00563450((u8 *) temp_s2);
        return;
    }
    func_0054BFF0(F2_D_0056B1E0, 0xF, -1);
    temp_v1 = FIELD(temp_s2, u8, 1);
    if (((temp_v1 != 2) && (temp_v1 != 3)) || ((s32) FIELD(temp_s2, u16, 6) < 4)) {
        if (((temp_v1 == 2) || (temp_v1 == 3)) && (FIELD(temp_s2, u16, 6) == 3)) {
            func_0054BFF0(F2_D_0056B3D8, 4, -1);
            var_s0 = FIELD(D_0023BE40, s32, 0x1AC);
            var_s1 = 0;
            if (var_s0 >= 4) {
                var_s0 = 3;
            }
            do {
                if (var_s1 == var_s0) {
                    var_a1 = (frame + 0x70);
                    var_a0 = 3;
                    var_a2 = F2_D_0056B1E0 + (var_s1 * 0xC) + 0x228;
                    do {
                        var_a0 -= 1;
                        temp_v0 = FIELD(var_a2, s16, 2);
                        FIELD(var_a1, s16, 0) = (s16) FIELD(var_a2, s16, 0);
                        var_a2 = (u8 *)((u8 *)var_a2 + 4);
                        FIELD(var_a1, s16, 2) = temp_v0;
                        var_a1 += 4;
                    } while (var_a0 > 0);
                    func_0054BFF0((frame + 0x70), 1, D_0023A44C);
                }
                var_s1 += 1;
            } while (var_s1 < 4);
        } else {
            func_0054BFF0(F2_D_0056B2A0, 3, -1);
            var_s1_2 = FIELD(D_0023BE40, u16, 6);
            var_s0_2 = 0;
            if ((s32) var_s1_2 >= 3) {
                var_s1_2 = 2;
            }
            do {
                if (var_s0_2 == var_s1_2) {
                    var_a1_2 = (frame + 0x70);
                    var_a0_2 = 3;
                    var_a2_2 = F2_D_0056B1E0 + (var_s0_2 * 0xC) + 0xFC;
                    do {
                        var_a0_2 -= 1;
                        temp_v0_2 = FIELD(var_a2_2, s16, 2);
                        FIELD(var_a1_2, s16, 0) = (s16) FIELD(var_a2_2, s16, 0);
                        var_a2_2 = (u8 *)((u8 *)var_a2_2 + 4);
                        FIELD(var_a1_2, s16, 2) = temp_v0_2;
                        var_a1_2 += 4;
                    } while (var_a0_2 > 0);
                    func_0054BFF0((frame + 0x70), 1, D_0023A44C);
                }
                var_s0_2 += 1;
            } while (var_s0_2 < 3);
        }
    }
    if ((s32) FIELD(D_0023BE40, u16, 6) < 3) {
        func_0054BFF0(F2_D_0056B348, 5, -1);
    } else {
        func_0054BFF0(F2_D_0056B360, 3, -1);
    }
    var_a1_3 = (frame + 0x70);
    var_a2_3 = F2_D_0056B384;
    var_a0_3 = 3;
    do {
        var_a0_3 -= 1;
        temp_v0_3 = FIELD(var_a2_3, s16, 2);
        FIELD(var_a1_3, s16, 0) = (s16) FIELD(var_a2_3, s16, 0);
        var_a2_3 += 4;
        FIELD(var_a1_3, s16, 2) = temp_v0_3;
        var_a1_3 += 4;
    } while (var_a0_3 > 0);
    var_s3 = (s32) FIELD(D_0023BE40, f32, 0x178);
    if (var_s3 >= 0) {
        if (FIELD(D_0023BE40, u16, 6) == 2) {
            var_v0 = FIELD(frame, s16, 0x76) + ((s16)((s64) (s32) ((f32) FIELD(D_0023BE40, s32, 0x1E4) * FIELD(D_0023BE40, f32, 0x17C))));
        } else {
            temp_v0_4 = FIELD(D_0023BE40, u16, 8);
            if ((s32) temp_v0_4 >= 0) {
                var_f1 = (f32) temp_v0_4;
            } else {
                var_f1 = 2.0f * (f32) ((temp_v0_4 >> 1) | (temp_v0_4 & 1));
            }
            var_v0 = FIELD(frame, s16, 0x76) + ((s16)((s64) (s32) (var_f1 * FIELD(D_0023BE40, f32, 0x17C))));
        }
        FIELD(frame, s16, 0x76) = var_v0;
        FIELD(frame, s16, 0x7A) = 0x10;
loop_36:
        func_0054BFF0((frame + 0x70), 1, -1);
        if ((var_s3 - 0x10) > 0) {
            var_s3 -= 0x10;
block_40:
            FIELD(frame, s16, 0x76) += 0x10;
            goto loop_36;
        }
        if (var_s3 > 0) {
            FIELD(frame, s16, 0x7A) = (s16) var_s3;
            var_s3 = 0;
            goto block_40;
        }
    }
    temp_s1 = (s8 **)F2_func_001C1E80();
    func_001B4340(-2);
    func_001B4300(0x18);
    func_001B4370(0);
    func_001B4380(0x80808080U);
    temp_v0_5 = FIELD(D_0023BE40, u16, 4);
    temp_v0_6 = &temp_s1[temp_v0_5];
    temp_v0_7 = 0x280 - (F2_func_001B6150((char *)FIELD(temp_v0_6, s8 *, 4)) * 0xC);
    var_a0_4 = temp_v0_7 >> 1;
    if (temp_v0_7 < 0) {
        var_a0_4 = (s32) (temp_v0_7 + 1) >> 1;
    }
    func_001B4320(var_a0_4, (s32) FIELD((F2_D_0056B162 + (temp_v0_5 * 4)), s16, 0));
    func_001B43C0((u8 *) FIELD(temp_v0_6, s8 *, 4));
    func_001B4300(0x12);
    temp_v1_2 = FIELD(D_0023BE40, u16, 6);
    var_a2_4 = 3;
    if ((s32) temp_v1_2 < 3) {
        var_s0_3 = 4;
        do {
            temp_v0_8 = F2_D_0056B130 + (var_s0_3 * 4);
            func_001B4320((s32) FIELD(temp_v0_8, s16, 0), (s32) FIELD(temp_v0_8, s16, 2));
            func_001B43C0((u8 *) temp_s1[var_s0_3]);
            var_s0_3 += 1;
        } while (var_s0_3 < 6);
    } else if (temp_v1_2 == 3) {
        temp_s4 = F2_D_0056B150;
        var_a1_4 = F2_D_0056B560;
        var_a0_5 = (frame + 0x70);
        temp_s3 = F2_D_0056B152;
        do {
            var_a2_4 -= 1;
            temp_v0_9 = FIELD(var_a1_4, s16, 2);
            FIELD(var_a0_5, s16, 0) = (s16) FIELD(var_a1_4, s16, 0);
            var_a1_4 += 4;
            FIELD(var_a0_5, s16, 2) = temp_v0_9;
            var_a0_5 += 4;
        } while (var_a2_4 > 0);
        FIELD(frame, s16, 0x74) = temp_s4 - 0x14;
        FIELD(frame, s16, 0x76) = temp_s3 + 1;
        func_0054BFF0((frame + 0x70), 1, -1);
        func_001B4320((s32) temp_s4, (s32) temp_s3);
        func_001B43C0(FIELD(temp_s1, u8 *, 0x20));
        temp_s4_2 = F2_D_0056B154;
        var_a2_5 = F2_D_0056B348;
        var_a1_5 = (frame + 0x70);
        var_a0_6 = 3;
        temp_s3_2 = F2_D_0056B156;
        do {
            var_a0_6 -= 1;
            temp_v0_10 = FIELD(var_a2_5, s16, 2);
            FIELD(var_a1_5, s16, 0) = (s16) FIELD(var_a2_5, s16, 0);
            var_a2_5 += 4;
            FIELD(var_a1_5, s16, 2) = temp_v0_10;
            var_a1_5 += 4;
        } while (var_a0_6 > 0);
        FIELD(frame, s16, 0x74) = temp_s4_2 - 0x26;
        FIELD(frame, s16, 0x76) = temp_s3_2 + 1;
        func_0054BFF0((frame + 0x70), 1, -1);
        func_001B4320((s32) temp_s4_2, (s32) temp_s3_2);
        func_001B43C0(FIELD(temp_s1, u8 *, 0x1C));
        temp_s4_3 = F2_D_0056B158;
        var_a2_6 = F2_D_0056B354;
        var_a1_6 = (frame + 0x70);
        var_a0_7 = 3;
        temp_s3_3 = F2_D_0056B15A;
        do {
            var_a0_7 -= 1;
            temp_v0_11 = FIELD(var_a2_6, s16, 2);
            FIELD(var_a1_6, s16, 0) = (s16) FIELD(var_a2_6, s16, 0);
            var_a2_6 += 4;
            FIELD(var_a1_6, s16, 2) = temp_v0_11;
            var_a1_6 += 4;
        } while (var_a0_7 > 0);
        FIELD(frame, s16, 0x74) = temp_s4_3 - 0x14;
        FIELD(frame, s16, 0x76) = temp_s3_3 + 1;
        func_0054BFF0((frame + 0x70), 1, -1);
        func_001B4320((s32) temp_s4_3, (s32) temp_s3_3);
        func_001B43C0(FIELD(temp_s1, u8 *, 0x14));
    } else if (temp_v1_2 == 4) {
        temp_s4_4 = F2_D_002496C8;
        temp_s3_4 = F2_D_002496CA;
        var_a1_7 = F2_D_0056B560;
        var_a0_8 = (frame + 0x70);
        do {
            var_a2_4 -= 1;
            temp_v0_12 = FIELD(var_a1_7, s16, 2);
            FIELD(var_a0_8, s16, 0) = (s16) FIELD(var_a1_7, s16, 0);
            var_a1_7 += 4;
            FIELD(var_a0_8, s16, 2) = temp_v0_12;
            var_a0_8 += 4;
        } while (var_a2_4 > 0);
        FIELD(frame, s16, 0x74) = temp_s4_4 - 0x14;
        FIELD(frame, s16, 0x76) = temp_s3_4 + 1;
        func_0054BFF0((frame + 0x70), 1, -1);
        func_001B4320((s32) temp_s4_4, (s32) temp_s3_4);
        if (FIELD(D_0023BE40, s32, 0x1A8) >= 6) {
            func_001B43C0(FIELD(temp_s1, u8 *, 0x28));
        } else {
            func_001B43C0(FIELD(temp_s1, u8 *, 0x24));
        }
        temp_s4_5 = F2_D_002496CC;
        temp_s3_5 = F2_D_002496CE;
        var_a2_7 = F2_D_0056B354;
        var_a1_8 = (frame + 0x70);
        var_a0_9 = 3;
        do {
            var_a0_9 -= 1;
            temp_v0_13 = FIELD(var_a2_7, s16, 2);
            FIELD(var_a1_8, s16, 0) = (s16) FIELD(var_a2_7, s16, 0);
            var_a2_7 += 4;
            FIELD(var_a1_8, s16, 2) = temp_v0_13;
            var_a1_8 += 4;
        } while (var_a0_9 > 0);
        FIELD(frame, s16, 0x74) = temp_s4_5 - 0x14;
        FIELD(frame, s16, 0x76) = temp_s3_5 + 1;
        func_0054BFF0((frame + 0x70), 1, -1);
        func_001B4320((s32) temp_s4_5, (s32) temp_s3_5);
        func_001B43C0(FIELD(temp_s1, u8 *, 0x14));
    }
    func_001B4300(0x18);
    if (FIELD(D_0023BE40, u16, 6) == 2) {
        var_s0_4 = FIELD(D_0023BE40, s32, 0x1E4);
loop_73:
        temp_a3 = FIELD(D_0023BE40, s32, 0x1E4);
        if (var_s0_4 >= (temp_a3 + 5)) {

        } else {
            temp_a1 = (u8 *)(D_0023BE40 + (var_s0_4 * 4));
            if (FIELD(temp_a1, s32, 0x1B0) != -1) {
                var_a2_8 = (frame + 0x70);
                var_a1_9 = 3;
                var_a3 = F2_D_0056B1E0 + ((var_s0_4 - temp_a3) * 0xC) + 0x1B0;
                do {
                    var_a1_9 -= 1;
                    temp_v0_14 = FIELD(var_a3, s16, 2);
                    FIELD(var_a2_8, s16, 0) = (s16) FIELD(var_a3, s16, 0);
                    var_a3 = (u8 *)((u8 *)var_a3 + 4);
                    FIELD(var_a2_8, s16, 2) = temp_v0_14;
                    var_a2_8 += 4;
                } while (var_a1_9 > 0);
                FIELD(frame, s16, 0x70) = FIELD(temp_a1, s32, 0x1B0) + 0x3B;
                if (FIELD(D_0023BE40, s32, 0x1E0) == (var_s0_4 - FIELD(D_0023BE40, s32, 0x1E4))) {
                    func_0054BFF0((frame + 0x70), 1, -1);
                } else {
                    func_0054BFF0((frame + 0x70), 1, -0xBFBFC0);
                }
                var_s0_4 += 1;
                goto loop_73;
            }
        }
    } else {
        func_001B4300(0x14);
        func_001B4320(0x28, 0x86);
        func_001B4380(0x80808080U);
        func_005525D0((s8 *) F2_D_0056CA90, 0x28, 0x86, 0x14);
        temp_a0 = FIELD(temp_s2, u16, 6);
        var_s0_5 = 0x9A;
        if ((temp_a0 == 3) || (temp_a0 == 4)) {
            func_001B4320(0x28, 0x9A);
            func_005525D0((s8 *) F2_D_0056CB90, 0x28, 0x9A, 0x14);
            var_s0_6 = 0xAE;
            temp_s1_2 = FIELD(D_0023BE40, u16, 8);
            var_s3_2 = 2;
loop_80:
            if (var_s3_2 >= 0xD) {

            } else {
                temp_s4_6 = temp_s1_2 + var_s3_2;
                if (temp_s4_6 < FIELD(temp_s2, s32, 0x160)) {
                    func_001B4320(0x28, var_s0_6);
                    func_001B4380(0x80808080U);
                    func_005525D0((s8 *)(F2_D_0056CA90 + (temp_s4_6 << 8)), 0x28, var_s0_6, 0x14);
                    var_s0_6 += 0x14;
                    var_s3_2 += 1;
                    goto loop_80;
                }
            }
        } else {
            temp_s1_3 = FIELD(D_0023BE40, u16, 8);
            var_s3_3 = 1;
loop_85:
            if (var_s3_3 < 0xD) {
                temp_s4_7 = temp_s1_3 + var_s3_3;
                if (temp_s4_7 < FIELD(temp_s2, s32, 0x160)) {
                    func_001B4320(0x28, var_s0_5);
                    func_001B4380(0x80808080U);
                    func_005525D0((s8 *)(F2_D_0056CA90 + (temp_s4_7 << 8)), 0x28, var_s0_5, 0x14);
                    var_s0_5 += 0x14;
                    var_s3_3 += 1;
                    goto loop_85;
                }
            }
        }
    }
    temp_a0_2 = FIELD(temp_s2, u8, 1);
    if (((temp_a0_2 != 2) && (temp_a0_2 != 3)) || ((s32) FIELD(temp_s2, u16, 6) < 4)) {
        if (((temp_a0_2 == 2) || (temp_a0_2 == 3)) && (FIELD(temp_s2, u16, 6) == 3)) {
            temp_s2_2 = (s8 **)F2_func_001C1D00();
            func_001B4300(0x12);
            func_001B4380(0x80808080U);
            var_s3_4 = 0;
            do {
                temp_s4_8 = &temp_s2_2[var_s3_4];
                temp_v0_15 = F2_D_0056B120 + (var_s3_4 * 4);
                temp_s1_4 = FIELD(temp_v0_15, s16, 0);
                temp_s0 = FIELD(temp_v0_15, s16, 2);
                temp_v0_16 = 0x68 - (F2_func_001B6150((char *)(*temp_s4_8)) * 9);
                var_v1 = temp_v0_16 >> 1;
                if (temp_v0_16 < 0) {
                    var_v1 = (s32) (temp_v0_16 + 1) >> 1;
                }
                func_001B4320(temp_s1_4 + var_v1, (s32) temp_s0);
                func_001B43C0((u8 *) *temp_s4_8);
                var_s3_4 += 1;
            } while (var_s3_4 < 4);
            return;
        }
        temp_s2_3 = (s8 **)F2_func_001C1EA0();
        func_001B4300(0x12);
        func_001B4380(0x80808080U);
        var_s3_5 = 0;
        do {
            temp_s4_9 = &temp_s2_3[var_s3_5];
            temp_v0_17 = F2_D_0056B108 + (var_s3_5 * 4);
            temp_s1_5 = FIELD(temp_v0_17, s16, 0);
            temp_s0_2 = FIELD(temp_v0_17, s16, 2);
            temp_v0_18 = 0x68 - (F2_func_001B6150((char *)(*temp_s4_9)) * 9);
            var_v1_2 = temp_v0_18 >> 1;
            if (temp_v0_18 < 0) {
                var_v1_2 = (s32) (temp_v0_18 + 1) >> 1;
            }
            func_001B4320(temp_s1_5 + var_v1_2, (s32) temp_s0_2);
            func_001B43C0((u8 *) *temp_s4_9);
            var_s3_5 += 1;
        } while (var_s3_5 < 3);
    }
}


void F2_func_00564340(void) {
    s32 sp1C;
    s32 temp_a0;

    if (FIELD(D_0023BE40, u8, 1) == 5) {
        temp_a0 = FIELD(D_0023BE40, u16, 4);
        if (temp_a0 != 2) {
            if (temp_a0 == 3) {
                return;
            }
            goto block_5;
        }
    } else {
block_5:
        sp1C = func_001D04D0(9);
        if (sp1C != 0) {
            func_001AE290();
            func_001AE9C0(0xD, 0U);
            func_001AE9C0(0x5F, 5U);
            func_001AE9C0(0x60, 0U);
            func_001AE9C0(0x63, 0U);
            func_001AE9C0(0x6C, 0U);
            func_0019CD60(1, &sp1C);
            func_001AE9C0(4, (u32) sp1C);
            func_001AE430(4, 5);
            F2_func_0054E6B0(F2_D_00568710, F2_D_0024B098);
            F2_func_0054E6B0(F2_D_00568710, F2_D_0024B09C);
        }
    }
}

void F2_func_00552C60(u8 *arg0);
void F2_func_0055B7C0(u8 *arg0, u8 *arg1);

void F2_func_00553C30(u8 *arg0, u8 *arg1) {
    s32 temp_v1;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_4;
    s32 temp_a1_5;
    s32 temp_s0;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_3;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1_2;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_a6;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s32 temp_v1_2;
    s32 temp_a0;
    s32 temp_a0_10;
    s32 temp_a0_3;
    s32 temp_a0_8;
    s32 temp_a0_9;
    u8 *var_a0;
    u8 *var_a1;
    u8 *var_a1_3;
    u8 *var_a7;
    u8 *var_at;
    u8 *var_s3;
    u8 *var_s3_2;
    s32 temp_a0_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1_4;
    s32 var_a2;
    s32 var_v0_2;
    u8 *temp_a1_3;
    u8 *temp_a2;
    u8 *temp_s2;
    u8 *temp_v0_3;

    FIELD(arg1, s16, 0x8734) = (s16) (FIELD(arg1, s16, 0x8734) - 1);
    temp_v1 = FIELD(arg1, s16, 0x8734);
    if (temp_v1 < 0) {
        FIELD(arg1, s16, 0x8734) = (s16) (temp_v1 + 0x20);
    }
    FIELD(arg1, s32, 0x7910) = (s32) (FIELD(arg1, s32, 0x7910) + 1);
    temp_v1_2 = FIELD(arg1, s8, 9);
    switch (temp_v1_2) {
    case 0:
        FIELD(arg1, s32, 0xACF4) = 0;
        F2_func_00552250(arg1);
        F2_func_00556020(arg1, 0);
        if (*D_002F88B6 == 0) {
            FIELD(arg1, s32, 0x790C) = 8;
            var_at = arg1 + 0x10000;
            goto block_11;
        }
        FIELD(arg1, s32, 0x790C) = 8;
        if (F2_func_00552060((s32) arg1) != 0) {
            FIELD(arg1, s32, 0x8B80) = (s32) FIELD(arg1, s32, 0x790C);
            FIELD(arg1, s32, 0x790C) = (s32) (FIELD(arg1, s32, 0x790C) + 1);
        } else {
            var_at = arg1 + 0x10000;
block_11:
            FIELD(var_at, s32, -0x7480) = -1;
        }
        F2_D_00308074 = 1;
        FIELD(arg1, s32, 0x28) = 0;
        FIELD(arg0, u8, 0xC) = 0U;
        FIELD(arg0, u8, 0xD) = 0U;
        var_s3 = arg1 + 0x2D98;
        if (FIELD(arg1, s32, 0x7A78) != 0) {
            if (F2_D_00308080 != 0) {
                F2_D_00308080[0] = 0;
            }
            func_00545A70(arg1);
            var_a0 = arg1 + 0x3020;
            var_a1 = F2_D_00569354;
            var_v0 = 9;
            do {
                F2_func_005518F0(var_a0, var_a1, -1);
                var_v0 += 1;
                FIELD(var_a0, s16, 2) = 0;
                var_a0 += 0x48;
                var_a1 += 0x14;
            } while (var_v0 < 0x13);
            var_s3_2 = arg1 + 0x3020;
            var_s0 = 9;
            do {
                func_00544FA0(var_s3_2, var_s0);
                var_s0 += 1;
                var_s3_2 += 0x48;
            } while (var_s0 < 0x39);
            while (var_s0 < 0x39) {
                FIELD(var_s3_2, s16, 2) = 1;
                var_s0 += 1;
                var_s3_2 += 0x48;
            }
            F2_D_00308080[0] = 0;
            F2_D_00308075 = 0;
            FIELD(arg1, s32, 0x7A78) = 0;
            F2_func_0055B260(arg0, arg1);
            F2_func_0055B7C0(arg0, arg1);
            FIELD(arg1, s32, 0x24) = 4;
            FIELD(arg1, s32, 0x7910) = 0;
            FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) + 1);
        } else {
            var_s0_2 = 0;
            do {
                func_00544FA0(var_s3, var_s0_2);
                var_s0_2 += 1;
                var_s3 += 0x48;
            } while (var_s0_2 < 0x39);
            F2_func_0055B260(arg0, arg1);
            F2_func_0055B7C0(arg0, arg1);
            FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) + 1);
            FIELD(arg1, s32, 0x7910) = 0;
            F2_func_0034C200();
            FIELD(arg1, s32, 0x24) = 0x14;
            func_001BA7A0(8);
        }
        F2_func_00551FC0(arg1, 0);
        func_001AECB0((s32) F2_func_00557110);
        func_001AEC40((s32) F2_func_00554870);
        return;
    case 1:
        temp_v1_3 = FIELD(arg1, s32, 0x24);
        if (temp_v1_3 != 0) {
            FIELD(arg1, s32, 0x24) = (s32) (temp_v1_3 - 1);
            return;
        }
        FIELD(arg1, s32, 0xACF8) = 0;
        if ((FIELD(arg1, u16, 0xE) & 0x200) && (FIELD(arg1, s32, 0x264) != 0)) {
            FIELD(arg1, s8, 9) = 6;
            F2_func_0055ADF0(arg1);
            func_001B6EF0(2);
            return;
        }
        temp_a0 = FIELD(arg1, u16, 0x10);
        var_a2 = FIELD(arg0, u8, 0xC);
        temp_a1 = FIELD(arg1, s32, 0x790C);
        if (temp_a0 & 4) {
            var_a2 += 1;
            if ((temp_a1 - 1) < (s32) var_a2) {
                var_a2 = 0;
            }
            FIELD(arg1, s8, 0xA) = 0;
        } else if (temp_a0 & 8) {
            var_a2 -= 1;
            if ((s32) var_a2 < 0) {
                var_a2 = temp_a1 - 1;
            }
            FIELD(arg1, s8, 0xA) = 1;
        }
        temp_a0_2 = FIELD(arg0, u8, 0xC);
        if (var_a2 != temp_a0_2) {
            func_00545A70(arg1);
            func_001B6EF0(5);
            FIELD(arg1, s8, 0xB) = 0;
            F2_func_0055B3B0(arg0, (s32) arg1);
            FIELD(arg1, s32, 0x14) = 8;
            FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) + 1);
            FIELD(arg1, s32, 0x7910) = 0;
            return;
        }
        if ((*D_002F88B6 != 0) && ((temp_a1_2 = FIELD(arg1, s32, 0x8B80), (temp_a1_2 == -1)) || (temp_a0_2 != temp_a1_2)) && (temp_a0_2 != FIELD(arg1, s32, 0x790C))) {
            temp_s0 = FIELD((((temp_a0_2 & 0xFF) * 4) + arg1), s32, 0x7A14);
            if (temp_s0 != 1) {
                if (FIELD(arg1, u16, 0x10) & 1) {
                    temp_v0 = FIELD(arg0, u8, 0xD);
                    if (temp_v0 != 0) {
                        var_v0_2 = temp_v0 - 1;
                    } else {
                        var_v0_2 = temp_s0 - 1;
                    }
                    FIELD(arg0, u8, 0xD) = var_v0_2;
                    func_001B6EF0(2);
                }
                if (FIELD(arg1, u16, 0x10) & 2) {
                    temp_v1_4 = FIELD(arg0, u8, 0xD);
                    if (temp_v1_4 != (temp_s0 - 1)) {
                        FIELD(arg0, u8, 0xD) = (u8) (temp_v1_4 + 1);
                    } else {
                        FIELD(arg0, u8, 0xD) = 0U;
                    }
                    func_001B6EF0(2);
                }
            }
        }
        temp_a0_3 = FIELD(arg1, u16, 0xE);
        if (temp_a0_3 & 0x10) {
            func_00545A70(arg1);
            func_001B6EF0(1);
            FIELD(arg1, s32, 0x28) = 1;
            FIELD(arg1, s8, 9) = 4;
            FIELD(arg1, s32, 0x24) = 0x14;
            func_001BA7A0(7);
            return;
        }
        if (temp_a0_3 & 0x20) {
            func_00545A70(arg1);
            temp_v1_5 = FIELD(arg1, s32, 0x8B80);
            if ((temp_v1_5 != -1) && (FIELD(arg0, u8, 0xC) == temp_v1_5)) {
                func_001B6EF0(7);
                FIELD(arg1, s8, 9) = 5;
                func_001BA7A0(4);
                FIELD(arg1, s32, 0x24) = 1;
                return;
            }
            temp_v0_2 = FIELD(arg0, u8, 0xC);
            if ((s32) temp_v0_2 < 8) {
                func_001B6EF0(temp_v0_2 + 8);
            }
            FIELD(arg1, s8, 9) = 3;
            func_001BA7A0(4);
            FIELD(arg1, s32, 0x24) = 1;
            return;
        }
        if (FIELD(arg1, s8, 9) == 1) {
            func_00545840(arg1 + 0x3458, 0x18);
            func_00545840(arg1 + 0x34A0, 0x19);
            var_s0_3 = 0;
            FIELD(arg1, s16, 0x345A) = 1;
            FIELD(arg1, s16, 0x34A2) = 1;
            do {
                temp_s2 = arg1 + (var_s0_3 * 0x48);
                func_00545840((u8 *)temp_s2 + 0x2D98, var_s0_3);
                var_s0_3 += 1;
                FIELD(temp_s2, s16, 0x2D9A) = 1;
            } while (var_s0_3 < 8);
            return;
        }
    default:
        return;
    case 2:
        temp_v1_6 = FIELD(arg1, s32, 0x790C);
        temp_a0_4 = FIELD(arg1, s32, 0x14) - 1;
        FIELD(arg1, s32, 0x14) = temp_a0_4;
        if (temp_a0_4 == 0) {
            if (FIELD(arg1, s8, 0xA) == 0) {
                var_a0_2 = FIELD(arg0, u8, 0xC) - 1;
                if (var_a0_2 < 0) {
                    var_a0_2 += temp_v1_6;
                }
                FIELD(arg0, u8, 0xC) = (u8) var_a0_2;
                var_a3 = 0;
                while (var_a3 < temp_v1_6) {
                    temp_a2 = arg1 + (var_a3 * 4);
                    FIELD(temp_a2, s32, 0x77CC) = (s32) (FIELD(temp_a2, s32, 0x77CC) + 1);
                    if ((temp_v1_6 - 1) < FIELD(temp_a2, s32, 0x77CC)) {
                        FIELD(temp_a2, s32, 0x77CC) = 0;
                    }
                    var_a3 += 1;
                }
            } else {
                var_a1_2 = FIELD(arg0, u8, 0xC) + 1;
                if (var_a1_2 >= temp_v1_6) {
                    var_a1_2 = 0;
                }
                FIELD(arg0, u8, 0xC) = (u8) var_a1_2;
                var_a2_2 = 0;
                while (var_a2_2 < temp_v1_6) {
                    temp_a1_3 = arg1 + (var_a2_2 * 4);
                    FIELD(temp_a1_3, s32, 0x77CC) = (s32) (FIELD(temp_a1_3, s32, 0x77CC) - 1);
                    temp_a0_5 = FIELD(temp_a1_3, s32, 0x77CC);
                    if (temp_a0_5 < 0) {
                        FIELD(temp_a1_3, s32, 0x77CC) = (s32) (temp_a0_5 + temp_v1_6);
                    }
                    var_a2_2 += 1;
                }
            }
            FIELD(arg0, u8, 0xD) = 0U;
            FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) - 1);
            return;
        }
        func_00545530(arg0, arg1);
        return;
    case 3:
        temp_v1_7 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_7;
        if (temp_v1_7 == 0) {
            if (FIELD(arg1, s32, 0x28) == 1) {
                FIELD(arg1, s32, 0x24) = 0x14;
                func_001BA7A0(7);
                FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) + 1);
                return;
            }
            FIELD(arg1, s32, 0x24) = 1;
            FIELD(arg1, s8, 9) = 5;
            return;
        }
        if (FIELD(arg1, s32, 0x28) != 1) {
            var_a7 = arg1 + 0x2D98;
            var_a6 = 0;
            do {
                if ((var_a6 != 0x17) && (var_a6 != 0x16) && (var_a6 != 0x15) && (var_a6 != 0x14)) {
                    if (var_a6 != 0x13) {
                        FIELD(var_a7, s16, 2) = 0;
                    }
                } else {
                    FIELD(var_a7, s16, 2) = 1;
                }
                var_a6 += 1;
                var_a7 += 0x48;
            } while (var_a6 < 0x80);
            return;
        }
        break;
    case 4:
        temp_v1_8 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_8;
        if (temp_v1_8 == 0) {
            var_v1 = 1;
            if (FIELD(arg1, s32, 0x28) == 1) {

            } else if (func_001B6980(0xE) != 0) {
                var_v1 = 1;
            } else {
                func_00349E20();
                var_v1 = 0xA;
            }
            FIELD(arg1, s32, 0x24) = var_v1;
            FIELD(arg1, s8, 9) = (s8) (FIELD(arg1, s8, 9) + 1);
            return;
        }
        break;
    case 5:
        temp_v1_9 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_9;
        if (temp_v1_9 == 0) {
            if (FIELD(arg1, s32, 0x28) == 1) {
                func_005442F0(arg1);
                func_001AECB0((s32) F2_func_00554870);
                return;
            }
            temp_a0_6 = FIELD(arg1, s32, 0x8B80);
            if ((temp_a0_6 != -1) && (FIELD(arg0, u8, 0xC) == temp_a0_6)) {
                FIELD(arg1, s32, 0x8B64) = 0;
                F2_func_00552C60(arg1);
                return;
            }
            F2_D_00308078[0] = FIELD(arg0, u8, 0xC);
            var_v0_3 = FIELD(((FIELD(arg0, u8, 0xD) * 4) + ((FIELD(arg0, u8, 0xC) << 5) + arg1)), s32, 0x7914);
            if (var_v0_3 < 0) {
                var_v0_3 = 0;
            }
            F2_D_0030807C[0] = (u8) var_v0_3;
            FIELD(arg1, s32, 0x8B68) = (s32) FIELD(arg0, u8, 0xC);
            FIELD(arg1, s32, 0x8B74) = (s32) FIELD(arg0, u8, 0xD);
            if (F2_D_00308078[0] == 6) {
                FIELD(arg1, s32, 0xACF4) = 1;
            }
            var_a0_3 = 0;
            F2_D_00308075 = 0;
            var_a1_3 = D_002F88B0;
            do {
                var_a1_3[0x18] = 0;
                temp_v0_3 = D_002F88B0 + (var_a0_3 * 2);
                var_a1_3[0x1A] = 0;
                var_a0_3 += 1;
                FIELD(temp_v0_3, s16, 0x1C) = 0;
                var_a1_3 = &D_002F88B0[var_a0_3];
            } while (var_a0_3 < 4);
            if (F2_func_0034E530((s32) F2_D_00308073) == 1) {
                func_00544350(arg1);
            } else {
                func_00544330(arg1);
            }
            return;
        }
        break;
    case 6:
        temp_a0_7 = func_0034B0C0(FIELD(((FIELD(arg1, s32, 0x264) * 4) + arg1), s32, 0xBC));
        if ((FIELD(arg1, u16, 0xE) & 0x200) && (FIELD(arg1, s32, 0x264) != 0) && (F2_func_0034E530(temp_a0_7) == 0)) {
            FIELD(arg1, s8, 9) = 7;
            FIELD(arg1, s32, 0xACE8) = 0;
            F2_func_0055AF40(arg1);
            func_001B6EF0(2);
            return;
        }
        if (FIELD(arg1, u16, 0xE) & 0x10) {
            FIELD(arg1, s8, 9) = 1;
            F2_func_0055ADC0(arg1);
            func_001B6EF0(1);
            return;
        }
        temp_a0_8 = FIELD(arg1, u16, 0x10);
        if (temp_a0_8 & 1) {
            temp_v1_10 = FIELD(arg1, s32, 0x8574);
            if (temp_v1_10 > 0) {
                FIELD(arg1, s32, 0x8574) = (s32) (temp_v1_10 - 1);
                func_001B6EF0(2);
                return;
            }
        } else if (temp_a0_8 & 2) {
            temp_a1_4 = FIELD(arg1, s32, 0x8574);
            if ((temp_a1_4 + 0xC) < FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + arg1), s32, 0xBC) * 4) + arg1), s32, 0x83D0)) {
                FIELD(arg1, s32, 0x8574) = (s32) (temp_a1_4 + 1);
                func_001B6EF0(2);
                return;
            }
        }
        break;
    case 7:
        temp_a0_9 = FIELD(arg1, u16, 0xE);
        var_v1_2 = temp_a0_9 & 0x10;
        if (temp_a0_9 & 0x200) {
            if (FIELD(arg1, s32, 0x264) != 0) {
                FIELD(arg1, s8, 9) = 6;
                F2_func_0055AF50(arg1);
                func_001B6EF0(2);
                return;
            }
            var_v1_2 = temp_a0_9 & 0x10;
            goto block_154;
        }
block_154:
        if (var_v1_2 != 0) {
            FIELD(arg1, s8, 9) = 1;
            F2_func_0055ADC0(arg1);
            func_001B6EF0(1);
            return;
        }
        temp_a0_10 = FIELD(arg1, u16, 0x10);
        if (temp_a0_10 & 1) {
            temp_v1_11 = FIELD(arg1, s32, 0xACE8);
            if (temp_v1_11 > 0) {
                FIELD(arg1, s32, 0xACE8) = (s32) (temp_v1_11 - 1);
                func_001B6EF0(2);
                return;
            }
        } else if (temp_a0_10 & 2) {
            temp_a1_5 = FIELD(arg1, s32, 0xACE8);
            if ((temp_a1_5 + 0xC) < FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + arg1), s32, 0xBC) * 4) + arg1), s32, 0xAC5C)) {
                FIELD(arg1, s32, 0xACE8) = (s32) (temp_a1_5 + 1);
                func_001B6EF0(2);
            }
        }
        break;
    }
}


void F2_func_005562C0(u8 *arg0, u8 *arg1) {
    s16 temp_v1;
    s16 temp_v1_3;
    s32 temp_a0_6;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a1_3;
    s32 temp_a1_5;
    s32 temp_a1_6;
    s32 temp_s0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1_10;
    s32 temp_v1_11;
    s32 temp_v1_12;
    s32 temp_v1_13;
    s32 temp_v1_14;
    s32 temp_v1_4;
    s32 temp_v1_6;
    s32 temp_v1_8;
    s32 temp_v1_9;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a2_2;
    s32 var_a3;
    s32 var_a6;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_v0;
    s32 var_v0_3;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    u16 temp_a0;
    u16 temp_a0_10;
    u16 temp_a0_3;
    u16 temp_a0_8;
    u16 temp_a0_9;
    u8 *var_a0;
    u8 *var_a1;
    u8 *var_a1_2;
    u8 *var_a7;
    u8 *var_s3;
    u8 *var_s3_2;
    u8 temp_a0_2;
    u8 temp_a0_4;
    u8 temp_v0;
    u8 temp_v1_5;
    u8 var_a2;
    u8 var_v0_2;
    u8 *temp_a0_5;
    u8 *temp_a1_4;
    u8 *temp_s2;

    u8 *temp_v1_7;

    FIELD(arg1, s16, 0x8734) -= 1;
    temp_v1 = FIELD(arg1, s16, 0x8734);
    if (temp_v1 < 0) {
        FIELD(arg1, s16, 0x8734) = (s16)(temp_v1 + 0x20);
    }
    FIELD(arg1, s32, 0x7910) += 1;
    switch (FIELD(arg1, s8, 9)) {
    case 0:
        F2_func_00552250(arg1);
        FIELD(arg1, s32, 0x873C) = 0;
        if (*D_002F88B6 != 0) {
            FIELD(arg1, s32, 0x790C) = 8;
            if (F2_func_00552060((s32)arg1) != 0) {
                if (FIELD(arg1, s32, 0x759C) != 0) {
                    FIELD(arg1, s32, 0x8B80) = (s32)FIELD(arg1, s32, 0x790C);
                    FIELD(arg1, s32, 0x790C) += 1;
                } else {
                    goto block_9;
                }
            } else {
block_9:
                FIELD(arg1, s32, 0x8B80) = -1;
            }
            if (FIELD(arg1, s32, 0x759C) != 0) {
                FIELD(arg1, s32, 0x790C) += 1;
            }
        } else {
            FIELD(arg1, s32, 0x790C) = 8;
            FIELD(arg1, s32, 0x8B80) = -1;
        }
        FIELD(arg1, s32, 0x28) = 0;
        FIELD(arg0, u8, 0xC) = 0;
        FIELD(arg0, u8, 0xD) = 0;
        if (FIELD(arg1, s32, 0x7A7C) == 0) {
            if (FIELD(arg1, s32, 0x7A80) == 0) {
                func_00545A70(arg1);
                var_a0 = arg1 + 0x3020;
                var_a1 = F2_D_00569354;
                var_v0 = 9;
                do {
                    F2_func_005518F0(var_a0, var_a1, -1);
                    var_v0 += 1;
                    FIELD(var_a0, s16, 2) = 0;
                    var_a0 += 0x48;
                    var_a1 += 0x14;
                } while (var_v0 < 0x13);
                var_s3 = arg1 + 0x3020;
                var_s0 = 9;
                do {
                    func_00544FA0(var_s3, var_s0);
                    var_s0 += 1;
                    var_s3 += 0x48;
                } while (var_s0 < 0x39);
                var_s3_2 = arg1 + 0x2D98;
                var_s0_2 = 0;
                do {
                    func_00544FA0(var_s3_2, var_s0_2);
                    var_s0_2 += 1;
                    var_s3_2 += 0x48;
                } while (var_s0_2 < 0x39);
                FIELD(arg1, s32, 0x7A7C) = 0;
                FIELD(arg1, s32, 0x7A80) = 0;
                F2_func_0055B260(arg0, arg1);
                F2_func_0055B7C0(arg0, arg1);
                FIELD(arg1, s32, 0x24) = 4;
                FIELD(arg1, s32, 0x7910) = 0;
                F2_func_0034C200();
                F2_func_00556020(arg1, F2_D_00308075 + 1);
            } else {
                goto block_24;
            }
        } else {
block_24:
            func_00545A70(arg1);
            var_a1_2 = arg1 + 0x3020;
            var_a0_2 = 9;
            do {
                var_a0_2 += 1;
                FIELD(var_a1_2, s16, 2) = 1;
                var_a1_2 += 0x48;
            } while (var_a0_2 < 0x39);
            if (FIELD(arg1, s32, 0x7A7C) != 0) {
                FIELD(arg1, s32, 0x7A7C) = 0;
                F2_D_00308075 = 0;
                if (*F2_D_00308088 == 6) {
                    FIELD(arg1, s32, 0xACF4) = 0;
                }
            }
            if (FIELD(arg1, s32, 0x7A80) != 0) {
                FIELD(arg1, s32, 0x7A80) = 0;
                F2_D_00308075 = 1;
                if (F2_D_00308089[0] == 6) {
                    FIELD(arg1, s32, 0xACF4) = 0;
                }
            }
            F2_func_00556020(arg1, F2_D_00308075 + 1);
            temp_v1_3 = F2_D_0030808C[F2_D_00308075];
            if (temp_v1_3 != 0) {
                if (temp_v1_3 == 0x5B) {
                    FIELD(arg1, s32, 0xACF4) = 0;
                }
                F2_D_0030808C[F2_D_00308075] = 0;
            }
            F2_func_0055B260(arg0, arg1);
            F2_func_0055B7C0(arg0, arg1);
            FIELD(arg1, s32, 0x24) = 4;
            FIELD(arg1, s32, 0x7910) = 0;
        }
        FIELD(arg1, s8, 0xA) = 1;
        FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        if (F2_func_00555E70(arg0, arg1) != 0) {
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        F2_func_00551FC0(arg1, F2_D_00308075 + 1);
        func_001AECB0((s32)F2_func_00557110);
        func_001AEC40((s32)F2_func_00554870);
        break;
    case 1:
        temp_v1_4 = FIELD(arg1, s32, 0x24);
        if (temp_v1_4 != 0) {
            FIELD(arg1, s32, 0x24) = (s32)(temp_v1_4 - 1);
            return;
        }
        FIELD(arg1, s32, 0xACF8) = 0;
        if ((FIELD(arg1, u16, 0xE) & 0x200) && (FIELD(arg1, s32, 0x264) != 0)) {
            FIELD(arg1, s8, 9) = 6;
            F2_func_0055ADF0(arg1);
            func_001B6EF0(2);
            return;
        }
        temp_a0 = FIELD(arg1, u16, 0x10);
        var_a2 = FIELD(arg0, u8, 0xC);
        temp_a1 = FIELD(arg1, s32, 0x790C);
        if (temp_a0 & 4) {
            var_a2 += 1;
            if ((temp_a1 - 1) < (s32)var_a2) {
                var_a2 = 0;
            }
            FIELD(arg1, s8, 0xA) = 0;
        } else if (temp_a0 & 8) {
            var_a2 -= 1;
            if ((s32)var_a2 < 0) {
                var_a2 = temp_a1 - 1;
            }
            FIELD(arg1, s8, 0xA) = 1;
        }
        temp_a0_2 = FIELD(arg0, u8, 0xC);
        if (var_a2 != temp_a0_2) {
            func_00545A70(arg1);
            func_001B6EF0(5);
            FIELD(arg1, s8, 0xB) = 0;
            F2_func_0055B3B0(arg0, (s32)arg1);
            FIELD(arg1, s32, 0x14) = 8;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
            FIELD(arg1, s32, 0x7910) = 0;
            return;
        }
        if (*D_002F88B6 != 0) {
            temp_a1_2 = FIELD(arg1, s32, 0x8B80);
            if (temp_a1_2 != -1) {
                if (temp_a0_2 != temp_a1_2) {
                    goto block_60;
                }
            } else {
block_60:
                if (((s32)temp_a0_2 < ((temp_a1_2 != -1) ? temp_a1_2 + 1 : 8)) && (temp_a0_2 != FIELD(arg1, s32, 0x790C))) {
                    temp_s0 = FIELD((((temp_a0_2 & 0xFF) * 4) + arg1), s32, 0x7A14);
                    if (temp_s0 != 1) {
                        if (FIELD(arg1, u16, 0x10) & 1) {
                            temp_v0 = FIELD(arg0, u8, 0xD);
                            if (temp_v0 != 0) {
                                var_v0_2 = temp_v0 - 1;
                            } else {
                                var_v0_2 = temp_s0 - 1;
                            }
                            FIELD(arg0, u8, 0xD) = var_v0_2;
                            func_001B6EF0(2);
                        }
                        if (FIELD(arg1, u16, 0x10) & 2) {
                            temp_v1_5 = FIELD(arg0, u8, 0xD);
                            if (temp_v1_5 != (temp_s0 - 1)) {
                                FIELD(arg0, u8, 0xD) = (u8)(temp_v1_5 + 1);
                            } else {
                                FIELD(arg0, u8, 0xD) = 0;
                            }
                            func_001B6EF0(2);
                        }
                    }
                }
            }
        }
        temp_a0_3 = FIELD(arg1, u16, 0xE);
        if (temp_a0_3 & 0x10) {
            func_00545A70(arg1);
            func_001B6EF0(1);
            FIELD(arg1, s32, 0x28) = 1;
            FIELD(arg1, s8, 9) = 4;
            FIELD(arg1, s32, 0x24) = 8;
            return;
        }
        if (temp_a0_3 & 0x20) {
            func_00545A70(arg1);
            temp_a0_4 = FIELD(arg0, u8, 0xC);
            if (temp_a0_4 != 9) {
                if (temp_a0_4 == 8) {
                    if (FIELD(arg1, s32, 0x8B80) == -1) {
                        func_001B6EF0(0x18);
                        FIELD(arg1, s32, 0x28) = 1;
                        FIELD(arg1, s8, 9) = 4;
                        FIELD(arg1, s32, 0x873C) = 1;
                        FIELD(arg1, s32, 0x24) = 8;
                        return;
                    }
                    temp_v1_6 = FIELD(arg1, s32, 0x8B80);
                    if ((temp_v1_6 != -1) && (temp_a0_4 == temp_v1_6)) {
                        func_001B6EF0(7);
                        func_001BA7A0(4);
                        FIELD(arg1, s8, 9) = 5;
                        FIELD(arg1, s32, 0x24) = 1;
                        return;
                    }
                    func_001B6EF0(temp_a0_4 + 8);
                    FIELD(arg1, s8, 9) = 3;
                    func_001BA7A0(4);
                    FIELD(arg1, s32, 0x24) = 1;
                    return;
                }
                temp_v1_6 = FIELD(arg1, s32, 0x8B80);
                if ((temp_v1_6 != -1) && (temp_a0_4 == temp_v1_6)) {
                    func_001B6EF0(7);
                    func_001BA7A0(4);
                    FIELD(arg1, s8, 9) = 5;
                    FIELD(arg1, s32, 0x24) = 1;
                    return;
                }
                func_001B6EF0(temp_a0_4 + 8);
                FIELD(arg1, s8, 9) = 3;
                func_001BA7A0(4);
                FIELD(arg1, s32, 0x24) = 1;
                return;
            }
            func_001B6EF0(0x18);
            FIELD(arg1, s32, 0x28) = 1;
            FIELD(arg1, s8, 9) = 4;
            FIELD(arg1, s32, 0x873C) = 1;
            FIELD(arg1, s32, 0x24) = 8;
            return;
        }
        if (FIELD(arg1, s8, 9) == 1) {
            func_00545840(arg1 + 0x3458, 0x18);
            func_00545840(arg1 + 0x34A0, 0x19);
            var_s0_3 = 0;
            FIELD(arg1, s16, 0x345A) = 1;
            FIELD(arg1, s16, 0x34A2) = 1;
            do {
                temp_s2 = arg1 + (var_s0_3 * 0x48);
                func_00545840((u8 *)temp_s2 + 0x2D98, var_s0_3);
                var_s0_3 += 1;
                FIELD(temp_s2, s16, 0x2D9A) = 1;
            } while (var_s0_3 < 8);
            return;
        }
        break;
    case 2:
        temp_a1_3 = FIELD(arg1, s32, 0x790C);
        temp_v0_2 = FIELD(arg1, s32, 0x14) - 1;
        FIELD(arg1, s32, 0x14) = temp_v0_2;
        if (temp_v0_2 == 0) {
            if (FIELD(arg1, s8, 0xA) == 0) {
                var_v0_3 = FIELD(arg0, u8, 0xC) - 1;
                if (var_v0_3 < 0) {
                    var_v0_3 += temp_a1_3;
                }
                FIELD(arg0, u8, 0xC) = (u8)var_v0_3;
                var_a2_2 = 0;
                while (var_a2_2 < temp_a1_3) {
                    temp_a0_5 = arg1 + (var_a2_2 * 4);
                    FIELD(temp_a0_5, s32, 0x77CC) += 1;
                    if ((temp_a1_3 - 1) < FIELD(temp_a0_5, s32, 0x77CC)) {
                        FIELD(temp_a0_5, s32, 0x77CC) = 0;
                    }
                    var_a2_2 += 1;
                }
            } else {
                var_v1_2 = FIELD(arg0, u8, 0xC) + 1;
                if (var_v1_2 >= temp_a1_3) {
                    var_v1_2 = 0;
                }
                FIELD(arg0, u8, 0xC) = (u8)var_v1_2;
                var_a0_3 = 0;
                while (var_a0_3 < temp_a1_3) {
                    temp_v1_7 = arg1 + (var_a0_3 * 4);
                    FIELD(temp_v1_7, s32, 0x77CC) -= 1;
                    temp_v0_3 = FIELD(temp_v1_7, s32, 0x77CC);
                    if (temp_v0_3 < 0) {
                        FIELD(temp_v1_7, s32, 0x77CC) = (s32)(temp_v0_3 + temp_a1_3);
                    }
                    var_a0_3 += 1;
                }
            }
            if (F2_func_00555E70(arg0, arg1) == 0) {
                FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) - 1);
                return;
            }
        } else {
            func_00545530(arg0, arg1);
        }
        break;
    case 3:
        temp_v1_8 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_8;
        if (temp_v1_8 == 0) {
            if (FIELD(arg1, s32, 0x28) == 1) {
                FIELD(arg1, s32, 0x24) = 0x14;
                func_001BA7A0(7);
                FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
                return;
            }
            FIELD(arg1, s32, 0x24) = 1;
            FIELD(arg1, s8, 9) = 5;
            return;
        }
        if (FIELD(arg1, s32, 0x28) != 1) {
            var_a7 = arg1 + 0x2D98;
            var_a6 = 0;
            do {
                if ((var_a6 != 0x17) && (var_a6 != 0x16) && (var_a6 != 0x15) && (var_a6 != 0x14) && (var_a6 != 0x13)) {
                    FIELD(var_a7, s16, 2) = 0;
                } else {
                    FIELD(var_a7, s16, 2) = 1;
                }
                var_a6 += 1;
                var_a7 += 0x48;
            } while (var_a6 < 0x80);
        }
        break;
    case 4:
        temp_v1_9 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_9;
        if (temp_v1_9 == 0) {
            var_v1_3 = 1;
            if (FIELD(arg1, s32, 0x28) == 1) {
            } else if (func_001B6980(0xE) != 0) {
                var_v1_3 = 1;
            } else {
                func_00349E20();
                var_v1_3 = 0xA;
            }
            FIELD(arg1, s32, 0x24) = var_v1_3;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 5:
        temp_v1_10 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_10;
        if (temp_v1_10 == 0) {
            if (FIELD(arg1, s32, 0x28) == 1) {
                if (FIELD(arg1, s32, 0x873C) == 1) {
                    func_00544350(arg1);
                    return;
                }
                if (F2_D_00308075 == 0) {
                    FIELD(arg1, s32, 0x7A78) = 1;
                    func_00544310(arg1);
                } else {
                    FIELD(arg1, s32, 0x7A7C) = 1;
                    func_00544330(arg1);
                }
            } else {
                temp_a0_6 = FIELD(arg1, s32, 0x8B80);
                if ((temp_a0_6 != -1) && (FIELD(arg0, u8, 0xC) == temp_a0_6)) {
                    FIELD(arg1, s32, 0x8B64) = (s32)(F2_D_00308075 + 1);
                    F2_func_00552C60(arg1);
                    return;
                }
                F2_D_00308075 += 1;
                FIELD(&F2_D_00308088[F2_D_00308075], u8, -1) = (u8)FIELD(arg0, u8, 0xC);
                var_a3 = FIELD(((FIELD(arg0, u8, 0xD) * 4) + ((FIELD(arg0, u8, 0xC) << 5) + arg1)), s32, 0x7914);
                if (var_a3 < 0) {
                    var_a3 = 0;
                }
                FIELD(&F2_D_0030808A[F2_D_00308075], s8, -1) = (s8)var_a3;
                if (FIELD(&F2_D_00308088[F2_D_00308075], u8, -1) == 6) {
                    FIELD(arg1, s32, 0xACF4) = 1;
                }
                temp_a1_4 = ((F2_D_00308075 - 1) * 4) + arg1;
                FIELD(temp_a1_4, s32, 0x8B6C) = (s32)FIELD(arg0, u8, 0xC);
                FIELD(temp_a1_4, s32, 0x8B78) = (s32)FIELD(arg0, u8, 0xD);
                if (F2_D_00308075 == 2) {
                    if (*D_002F88B6 == 0) {
                        FIELD(arg1, s32, 0x24) = 0x14;
                        func_001BA7A0(7);
                        FIELD(arg1, s8, 9) = 0xA;
                    } else {
                        func_00544350(arg1);
                        return;
                    }
                } else {
                    func_00544330(arg1);
                }
            }
        }
        break;
    case 6:
        if ((FIELD(arg1, u16, 0xE) & 0x200) && (FIELD(arg1, s32, 0x264) != 0) && (F2_func_0034E530(func_0034B0C0(FIELD(((FIELD(arg1, s32, 0x264) * 4) + arg1), s32, 0xBC))) == 0)) {
            FIELD(arg1, s8, 9) = 7;
            FIELD(arg1, s32, 0xACE8) = 0;
            F2_func_0055AF40(arg1);
            func_001B6EF0(2);
            return;
        }
        if (FIELD(arg1, u16, 0xE) & 0x10) {
            FIELD(arg1, s8, 9) = 1;
            F2_func_0055ADC0(arg1);
            func_001B6EF0(1);
            return;
        }
        temp_a0_8 = FIELD(arg1, u16, 0x10);
        if (temp_a0_8 & 1) {
            temp_v1_11 = FIELD(arg1, s32, 0x8574);
            if (temp_v1_11 > 0) {
                FIELD(arg1, s32, 0x8574) = (s32)(temp_v1_11 - 1);
                func_001B6EF0(2);
                return;
            }
        } else if (temp_a0_8 & 2) {
            temp_a1_5 = FIELD(arg1, s32, 0x8574);
            if ((temp_a1_5 + 0xC) < FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + arg1), s32, 0xBC) * 4) + arg1), s32, 0x83D0)) {
                FIELD(arg1, s32, 0x8574) = (s32)(temp_a1_5 + 1);
                func_001B6EF0(2);
            }
        }
        break;
    case 7:
        temp_a0_9 = FIELD(arg1, u16, 0xE);
        var_v1_4 = temp_a0_9 & 0x10;
        if (temp_a0_9 & 0x200) {
            if (FIELD(arg1, s32, 0x264) != 0) {
                FIELD(arg1, s8, 9) = 6;
                F2_func_0055AF50(arg1);
                func_001B6EF0(2);
                return;
            }
            var_v1_4 = temp_a0_9 & 0x10;
            goto block_179;
        }
block_179:
        if (var_v1_4 != 0) {
            FIELD(arg1, s8, 9) = 1;
            F2_func_0055ADC0(arg1);
            func_001B6EF0(1);
            return;
        }
        temp_a0_10 = FIELD(arg1, u16, 0x10);
        if (temp_a0_10 & 1) {
            temp_v1_12 = FIELD(arg1, s32, 0xACE8);
            if (temp_v1_12 > 0) {
                FIELD(arg1, s32, 0xACE8) = (s32)(temp_v1_12 - 1);
                func_001B6EF0(2);
                return;
            }
        } else if (temp_a0_10 & 2) {
            temp_a1_6 = FIELD(arg1, s32, 0xACE8);
            if ((temp_a1_6 + 0xC) < FIELD(((FIELD(((FIELD(arg1, s32, 0x264) * 4) + arg1), s32, 0xBC) * 4) + arg1), s32, 0xAC5C)) {
                FIELD(arg1, s32, 0xACE8) = (s32)(temp_a1_6 + 1);
                func_001B6EF0(2);
            }
        }
        break;
    case 0xA:
        temp_v1_13 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_13;
        if (temp_v1_13 == 0) {
            func_00349E20();
            FIELD(arg1, s32, 0x24) = 5;
            FIELD(arg1, s8, 9) = (s8)(FIELD(arg1, s8, 9) + 1);
        }
        break;
    case 0xB:
        temp_v1_14 = FIELD(arg1, s32, 0x24) - 1;
        FIELD(arg1, s32, 0x24) = temp_v1_14;
        if (temp_v1_14 == 0) {
            F2_func_00552C10(arg0);
        }
        break;
    }
}

void F2_func_00559050(u8 *arg0, u8 *arg1, s32 arg2, u8 *arg3);

void func_0054D050(void) {
    u8 frame[0xD0];
    s16 temp_fp;
    s16 temp_s7;
    s16 var_s5;
    s16 var_s6;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v1;
    s32 var_s2;
    s32 var_s3;
    s64 temp_s0;
    s64 var_s1;

    s64 var_v1;

    func_0054BFF0(D_0055A400, 0xD, -1);
    temp_v1 = FIELD(D_0023BE40, s32, 0x28);
    FIELD(frame, s32, 0xCC) = temp_v1;
    if (temp_v1 != 0) {
        func_001AE430(4, 5);
        func_001AE9C0(0x63, 0x10000);
        func_001AE9C0(0x6C, 0);
        func_0019CD60(1, (s32 *)(frame + 0xCC));
        func_001AE9C0(4, (u32)FIELD(frame, s32, 0xCC));
        temp_a0 = D_0023BE40;
        var_s1 = 0x20;
        if (FIELD(temp_a0, s32, 0x70) == 0) {
            var_s1 = 0x28;
        }
        FIELD(frame, s32, 0xB8) = -1;
        var_s6 = 0xF0;
        FIELD(frame, s16, 0xB4) = (s16)var_s1;
        var_s3 = 0;
        FIELD(frame, s16, 0xB6) = (s16)var_s1;
        temp_s7 = FIELD(D_0023BE40, s16, 0x140);
        temp_fp = FIELD(D_0023BE40, s16, 0x142);
        temp_s0 = (s16)((s64)var_s1);
        while (var_s3 < FIELD(temp_a0, s32, 0x74)) {
            var_s5 = 0xF0;
            var_s2 = 0;
            FIELD(frame, s32, 0xA0) = var_s3 * 0x14;
            while (var_s2 < FIELD(D_0023BE40, s32, 0x74)) {
                temp_a1 = FIELD((FIELD(frame, s32, 0xA0) + D_0023BE40 + (var_s2 * 4)), s32, 0xDC);
                var_v1 = var_s5 + var_s1;
                if (temp_a1 != -1) {
                    FIELD((frame + 0xB0), s16, 0) = var_s5;
                    FIELD((frame + 0xB0), s16, 2) = var_s6;
                    FIELD((frame + 0xB0), s16, 0xC) = (s16)(temp_s7 + (temp_s0 * (temp_a1 % (s32)FIELD(D_0023BE40, s32, 0x74))));
                    FIELD((frame + 0xB0), s16, 0xE) = (s16)(temp_fp + (temp_s0 * (temp_a1 / (s32)FIELD(D_0023BE40, s32, 0x74))));
                    FIELD((frame + 0xB0), s16, 0x10) = (s16)(FIELD((frame + 0xB0), s16, 0xC) + temp_s0);
                    FIELD((frame + 0xB0), s16, 0x12) = (s16)(FIELD((frame + 0xB0), s16, 0xE) + temp_s0);
                    func_001AAB10((frame + 0xB0));
                    var_v1 = var_s5 + var_s1;
                }
                var_s2 += 1;
                var_s5 = (s16)(s16)var_v1;
            }
            var_s3 += 1;
            var_s6 = (s16)(s16)(var_s6 + var_s1);
        }
        if (FIELD(temp_a0, s32, 0x68) != 0) {
            FIELD((frame + 0xB0), s16, 0) = (s16)D_0023A458;
            FIELD((frame + 0xB0), s16, 2) = (s16)D_0023A45A;
            FIELD((frame + 0xB0), s16, 4) = (s16)D_0023A45C;
            FIELD((frame + 0xB0), s16, 6) = (s16)D_0023A45E;
            FIELD((frame + 0xB0), s16, 0xC) = temp_s7;
            FIELD((frame + 0xB0), s16, 0xE) = temp_fp;
            FIELD((frame + 0xB0), s16, 0x10) = (s16)(FIELD((frame + 0xB0), s16, 0xC) + 0xA0);
            FIELD((frame + 0xB0), s16, 0x12) = (s16)(FIELD((frame + 0xB0), s16, 0xE) + 0xA0);
            func_001AAB10((frame + 0xB0));
        }
    }
}

extern u8 F2_D_00311E48[];

u16 F2_func_00551740(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return FIELD(((arg3 * 2) + ((arg2 * 8) + ((arg1 * 0x90) + (F2_D_00311E48 + (arg0 * 0x964))))), u16, 0);
}

#endif

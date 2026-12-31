#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "camera.h"
#include "cri.h"
#include "drawlist.h"
#include "enemy.h"
#include "enemykind.h"
#include "fltex.h"
#include "fs.h"
#include "jobs.h"
#include "kernel.h"
#include "mcjob.h"
#include "model.h"
#include "motion.h"
#include "netsess.h"
#include "npc.h"
#include "ps2mem.h"
#include "sce.h"
#include "system.h"
#include "tim2.h"

char *func_001D0960(s32 id, u32 arg, s32 kind, s32 alt);
char *strcat(char *d, const char *s);
char *strcpy(char *d, const char *s);
char *strstr(const char *s, const char *f);
extern ADXF D_0023BB04;
extern Mat44 D_00277120;
extern Mat44 D_00277160;
extern Mat44 D_002771A0;
extern Mat44 D_002771E0;
extern MotionSet D_004948D0;
extern NetBufX D_003120B0[4];
extern NetBufX D_00316110;
extern NetBufX D_00316930;
extern NetBufX D_00316D50;
extern NetBufX D_00317170;
extern NetBufX D_00317990;
extern NetBufX D_003181B0;
extern RoomObjModel D_0039A3D0;
extern Slot1468 D_0047F4D0[];
extern char D_0022ECE0[];
extern char D_0022ECF0[];
extern char D_0022ED08[];
extern char D_0022ED18[];
extern char D_0022ED28[];
extern char D_0022ED60[];
extern char D_0022ED70[];
extern char D_0022ED80[];
extern char D_0022ED90[];
extern char D_0022EDA0[];
extern char D_0022EDC0[];
extern char D_0022EDD8[];
extern char D_0022EDE0[];
extern char D_0022EDE8[];
extern char D_00231CB8[];
extern char D_00231CC0[];
extern char D_002388D0[];
extern char D_002388E0[];
extern char D_002388F8[];
extern char F2_D_00247B10[];
extern char F2_D_00247B40[];
extern char F2_D_00247B60[];
extern char F2_D_00247B90[];
extern char F2_D_00247BB0[];
extern char F2_D_00247BE0[];
extern char F2_D_00247C00[];
extern char F2_D_00247C30[];
extern f32 D_00239C8C;
extern f32 D_00239C90;
extern f32 D_0023BA84;
extern f32 D_0023BA88;
extern f32 D_00276694[3];
extern f32 D_00276698;
extern f32 D_0027669C;
extern f32 D_002766FC[3];
extern f32 D_00276700;
extern f32 D_00276704;
extern f32 D_00276708[3];
extern f32 D_0027670C;
extern f32 D_00276710;
extern f32 D_00276764[3];
extern f32 D_00276768;
extern f32 D_0027676C;
extern f32 D_00276770[3];
extern f32 D_00276774;
extern f32 D_00276778;
extern f32 D_002772A0[4];
extern f32 D_002772A4;
extern f32 D_002772A8;
extern f32 D_002772AC;
extern f32 D_002772B0[4];
extern f32 D_002772B4;
extern f32 D_002772B8;
extern f32 D_002772BC;
extern f32 D_00281DF4;
extern f32 D_00282154;
extern f32 D_00282158;
extern f32 D_0028215C;
extern f32 D_00282160;
extern f32 D_003181E0;
extern f32 D_003181E4;
extern f32 D_003181E8;
extern f32 D_003181EC;
extern f32 D_003181F0;
extern f32 D_003181F4;
extern f32 D_003181F8;
extern f32 D_00318314;
extern f32 D_00318318;
extern f32 F2_D_00249558;
extern f32 F2_D_00249568;
extern s16 D_0023BB94;
extern s16 D_0023BB98;
extern s16 D_00309040[];
extern s16 D_0031E7FC;
extern s16 D_0031E800;
extern s32 *D_0023BC54;
extern s32 D_00217220[];
extern s32 D_002173E0[];
extern s32 D_00217408[];
extern s32 D_00217420[];
extern s32 D_002186A0[];
extern s32 D_00239F04;
extern s32 D_00239F84;
extern s32 D_00239FD8;
extern s32 D_00239FDC;
extern s32 D_00239FE0;
extern s32 D_00239FE4;
extern s32 D_00239FE8;
extern s32 D_0023BAA4;
extern s32 D_0023BAF4;
extern s32 D_0023BAF8;
extern s32 D_0023BBB4;
extern s32 D_0023BBB8;
extern s32 D_0023BBBC;
extern s32 D_0023BBC4;
extern s32 D_0023BBC8;
extern s32 D_0023BBE4;
extern s32 D_0023BC0C;
extern s32 D_0023BC18;
extern s32 D_0023BC1C;
extern s32 D_0023BC20;
extern s32 D_0023BC64;
extern s32 D_0023BC78;
extern s32 D_0023BCB8;
extern s32 D_00281DB4;
extern s32 D_00281DBC[];
extern s32 D_00281DC0[];
extern s32 D_002821A4[];
extern s32 D_0029CD84;
extern s32 D_0029CD88;
extern s32 D_0029CD8C;
extern s32 D_0029CD90;
extern s32 D_0029CD94;
extern s32 D_0029CD98;
extern s32 D_0029CD9C;
extern s32 D_0029CDA0;
extern s32 D_0029CDA4;
extern s32 D_0029CDA8;
extern s32 D_0029CDE0;
extern s32 D_0029CE1C;
extern s32 D_0030664C[];
extern s32 D_00309030[];
extern s32 D_00309074;
extern s32 D_00316934;
extern s32 D_00316938;
extern s32 D_0031693C;
extern s32 D_00317998;
extern s32 D_00318204;
extern s32 D_00318208;
extern s32 D_00318210;
extern s32 D_00318244[];
extern s32 D_00318248[];
extern s32 D_0031831C;
extern s32 D_00318330;
extern s32 D_00320980;
extern s32 D_00320984;
extern s32 D_00320988;
extern s32 D_0032098C;
extern s32 D_00320990;
extern s32 D_00320994;
extern s32 D_00320998;
extern s32 D_0032099C;
extern s32 D_00320A34;
extern s32 D_00322818;
extern s32 F2_D_0021C0E0[];
extern s32 F2_D_0021C0F0[];
extern s32 F2_D_0021C4FC;
extern s32 F2_D_0024955C;
extern s32 F2_D_00249560;
extern s32 F2_D_0024AD48;
extern s32 F2_D_0024AE18;
extern s32 F2_D_0024AE1C;
extern s32 F2_D_0031386C;
extern s32 F2_D_00325940;
extern s32 F2_D_00325944;
extern s32 F2_D_00325948;
extern s32 F2_D_0032594C;
extern s32 F2_D_00564900[];
extern s8 D_0023BC38;
extern s8 D_0031FB70;
extern s8 F2_D_0024AF3C;
extern u16 D_0023BC60;
extern u16 D_0023BC62;
extern u16 D_0023BC6C;
extern u16 D_00309038;
extern u16 D_0031820E;
extern u16 D_00318216;
extern u16 D_00318338;
extern u16 D_00320970;
extern u16 D_00320972;
extern u16 D_00320974;
extern u16 D_00320976;
extern u16 D_00320978;
extern u16 D_0048B5B0[];
extern u16 D_0048B9B8[];
extern u16 F2_D_0032580C;
extern u16 F2_D_00325814;
extern u16 F2_D_0032593A;
extern u32 D_0023BE14;
extern u32 D_00282150[];
extern u32 F2_D_00313868[];
extern u8 *D_0023BC70;
extern u8 D_001BB6E0[];
extern u8 D_00212500[];
extern u8 D_00212540[];
extern u8 D_00212590[];
extern u8 D_002125E0[];
extern u8 D_00212620[];
extern u8 D_00212670[];
extern u8 D_002164A0[];
extern u8 D_00216A80[];
extern u8 D_00217390[];
extern u8 D_002173B0[];
extern u8 D_002238E8[];
extern u8 D_002238F0[];
extern u8 D_00223AC0[];
extern u8 D_00223AD0[];
extern u8 D_00232188[];
extern u8 D_00232190[];
extern u8 D_002321B0[];
extern u8 D_002321C8[];
extern u8 D_002321D8[];
extern u8 D_002321E8[];
extern u8 D_002321F0[];
extern u8 D_002321F8[];
extern u8 D_00234A88[];
extern u8 D_00234A90[];
extern u8 D_00234A98[];
extern u8 D_00234AA0[];
extern u8 D_00234AA8[];
extern u8 D_00234E08[];
extern u8 D_00234E60[];
extern u8 D_00239F68[];
extern u8 D_00239F69[];
extern u8 D_0023BC08[];
extern u8 D_0023BC10[];
extern u8 D_0023BC24;
extern u8 D_0023BC28;
extern u8 D_0023BC34;
extern u8 D_0023BC68[];
extern u8 D_0023BC6E;
extern u8 D_0023BC6F;
extern u8 D_00241C70[];
extern u8 D_0029B060[];
extern u8 D_0029B063[];
extern u8 D_0029B480[];
extern u8 D_0029BC80[];
extern u8 D_0029C480[];
extern u8 D_002F87D0[];
extern u8 D_00301D60[];
extern u8 D_00306647;
extern u8 D_00306690[];
extern u8 D_003069D0[];
extern u8 D_00308E30[];
extern u8 D_00309050[];
extern u8 D_0030E0B0[4][0x1000];
extern u8 D_00312110[0x4000];
extern u8 D_00316130[0x800];
extern u8 D_00316950[0x400];
extern u8 D_00316D70[0x400];
extern u8 D_00317190[0x800];
extern u8 D_003179B0[0x800];
extern u8 D_003181D0[];
extern u8 D_003181D4;
extern u8 D_003181D5;
extern u8 D_003181D6;
extern u8 D_003181D7;
extern u8 D_003181DE;
extern u8 D_003181DF;
extern u8 D_00318320;
extern u8 D_00318321;
extern u8 D_0031E7F0[];
extern u8 D_0031F86C;
extern u8 D_0031F86D;
extern u8 D_0031F870[];
extern u8 D_0031F970[];
extern u8 D_0031FB80[];
extern u8 D_003209A0[];
extern u8 D_003209B0[];
extern u8 D_00322780[];
extern u8 D_00322788[];
extern u8 D_00322881;
extern u8 D_003228C0[];
extern u8 D_003228C1;
extern u8 D_0048AEA4[];
extern u8 D_007194C0[];
extern u8 F2_D_002474D0[];
extern u8 F2_D_00247500[];
extern u8 F2_D_00247710[];
extern u8 F2_D_00247720[];
extern u8 F2_D_002493F0[];
extern u8 F2_D_002493F8[];
extern u8 F2_D_00311D53;
extern u8 F2_D_00724131[];
extern void *D_0029B0B8[3];
f32 func_00198230(f32 fparg0);
f32 func_00198250(f32 fparg0);
f32 func_00198290(f32 fparg0);
f32 func_001BBB60(u8 *arg0);
f32 func_001CACD0(NetBufX *q);
f32 func_001CC130(void);
s32 F2_func_001A9770(s8 *arg0, s32 arg1);
s32 F2_func_001ADB80(s32 arg0);
s32 F2_func_001B6220(u8 *arg0);
s32 F2_func_001B6350(u8 *arg0);
s32 F2_func_0057E6D0(s32 arg0);
s32 func_001006E8(s32 arg0, s32 arg1);
s32 func_00119688(s32 arg1, void *arg2, u32 arg3, s32 arg4, u32 arg5, s32 a5);
s32 func_00119A30(u8 *arg0, s32 arg1);
s32 func_00119C00(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
s32 func_00129520(void *arg0);
s32 func_00180A10(void);
s32 func_00180B68(s32 a0);
s32 func_0018D2A0(s8 *name, void *buf, s32 size);
s32 func_0018D380(s8 *arg0, s32 arg1, s32 arg2);
s32 func_0018D450(s8 *arg0, s32 arg1, s32 arg2);
s32 func_0018D530(s8 *name);
s32 func_00191E50(u32 *hdr);
s32 func_00191ED0(void *tmp);
s32 func_00191F50(s32 handle);
s32 func_00191F70(s32 handle);
s32 func_00192D20(FlBone *bones, s32 skel);
s32 func_001937B0(u32 *pkt);
s32 func_00193860(f32 x, f32 y, f32 z);
s32 func_001943E0(u8 *arg0);
s32 func_00194610(u8 *arg0);
s32 func_00194960(void *l);
s32 func_00194CC0(u8 *arg0);
s32 func_00194F90(u8 *arg0);
s32 func_001952C0(u8 *arg0);
s32 func_00196C10(void);
s32 func_00199460(void *arg0, s32 arg1);
s32 func_0019C0C0(void *t, s32 n);
s32 func_0019C190(PixFormat *fmt, s32 mips, s32 handle, u32 owner);
s32 func_0019C3A0(s32 handle, u32 owner);
s32 func_0019C780(void);
s32 func_0019D370(void *arg0, void *arg1, s32 arg2);
s32 func_0019E520(s32 *handles, s32 n);
s32 func_001A0080(s8 *fmt, s64 arg1, s64 arg2, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, s16 arg_sp0, ...);
s32 func_001A2050(void *p);
s32 func_001A2090(void *f);
s32 func_001A20C0(void *f, u32 n);
s32 func_001A8AD0(s32 id, s32 slot);
s32 func_001A8D30(const char *path);
s32 func_001A90C0(RoomPart *pt, const char *name);
s32 func_001A96E0(const char *name, void *buf);
s32 func_001A9780(const char *name, void *buf);
s32 func_001AB0A0(u8 *arg0);
s32 func_001ACCC0(s32 n, s32 fid, s32 ptid);
s32 func_001B5160(u32 c, s32 encoding);
s32 func_001B53D0(DrawList *dl, u32 c);
s32 func_001B5440(DrawList *dl, u32 glyph);
s32 func_001B89E0(s32 a0, s32 a1);
s32 func_001BB800(void);
s32 func_001BBCC0(f32 *arg0);
s32 func_001BC5A0(void);
s32 func_001BC6F0(void);
s32 func_001BC720(s32 arg0);
s32 func_001BC770(void);
s32 func_001BC7D0(s8 *arg0, s32 arg1, s32 arg2);
s32 func_001C0340(s32 x, s32 y, char *s, s32 max);
s32 func_001C3BD0(void);
s32 func_001C5580(s32 kind, s32 make);
s32 func_001C57E0(s32 sock, void *s);
s32 func_001C5940(s32 sock, u8 *p, s16 len);
s32 func_001C5CB0(void);
s32 func_001C5CE0(void *p);
s32 func_001C5D90(s32 kind, s32 make, s32 a, s32 b, char **p);
s32 func_001C5EC0(void);
s32 func_001C5F00(void *u);
s32 func_001C61D0(void);
s32 func_001C6220(void *p);
s32 func_001C6490(void);
s32 func_001C64C0(s32 *a);
s32 func_001C6500(s32 a);
s32 func_001C6540(void);
s32 func_001C6570(void);
s32 func_001C65E0(void *p);
s32 func_001C6680(s32 a, s32 b);
s32 func_001C6710(void);
s32 func_001C6740(void);
s32 func_001C6770(s32 a, s32 b);
s32 func_001C67A0(void);
s32 func_001C67D0(s32 *a);
s32 func_001C6830(s32 *a);
s32 func_001C8A60(void);
s32 func_001C9240(u8 *p, s32 len);
s32 func_001C9320(void);
s32 func_001C95C0(void);
s32 func_001C9620(void);
s32 func_001C9680(void);
s32 func_001CA540(NetBufX *q);
s32 func_001CAB70(NetBufX *q);
s32 func_001CAB80(NetBufX *q);
s32 func_001CAB90(NetBufX *q);
s32 func_001CC640(s32 sock);
s32 func_001CC680(u8 *p, s16 max);
s32 func_001CD440(void);
s32 func_001CD4F0(void);
s32 func_001CD540(void);
s32 func_001CD550(void);
s32 func_001CD6B0(s8 *arg0, s8 *arg1, s8 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6, s8 *arg7);
s32 func_001CE100(s8 *arg0, s8 *arg1, s8 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6, s8 *arg7);
s32 func_001CED40(s8 *arg0, s8 *arg1, s8 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6);
s32 func_001CEE40(s8 *arg0, s16 *arg1);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
s32 func_001D0250(u32 tim, s32 id);
s32 func_001D0450(void);
s32 func_001D2720(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex);
s32 func_001D6670(void *hdr, void *out, void *motion, s32 root);
s32 func_001D8B30(void);
s32 func_001D8B88(void);
s32 func_001D9100(void);
s32 func_001D9150(void);
s32 func_001D9170(void);
s32 func_001D9218(s32 arg0);
s32 func_001D9248(s32 arg0, s32 arg1);
s32 func_001D92B8(s32 arg0, u16 *arg1);
s32 func_001D9320(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u16 *arg4, u16 *arg5);
s32 func_00685060(void);
s32 sprintf(char *s, const char *f, ...);
s32 strcmp(const char *a, const char *b);
s8 *func_001C02F0(s32 arg0);
s8 func_001B75E0(DrawObjFull *o);
u16 func_001CACB0(NetBufX *q);
u16 func_005445D0(f32 *p);
u32 *func_001B55A0(u32 *p, s32 size);
u32 *func_001B5860(DrawList *dl, u32 *p);
u32 *func_001B58E0(DrawList *dl, u32 *p, u8 *glyph, s32 half);
u32 F2_func_001D6FE0(s32 arg0);
u32 func_0018D850(u32 size, s32 align);
u32 func_001982C0(u32 c, s32 alphaOnly);
u32 func_001B50D0(u32 c, s32 encoding);
u32 func_001B52A0(u8 **s);

u8 *func_001B4960(DrawList *dl, s32 glyph);
u8 *func_001CABA0(NetBufX *q);
u8 func_001CACC0(NetBufX *q);
void *func_00107C00(void *d, const void *s, u32 n);
void *func_0019A210(u8 *arg0, s32 arg1, s32 arg2);
void *func_0019A690(u8 *arg0, s32 arg1, s32 arg2);
void *func_0019AB70(u8 *arg0, s32 arg1, s32 arg2);
void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
void F2_func_001AA1F0(DrawObjFull *arg1, s32 a1);
void F2_func_001AFED0(u32 *bits, s32 n);
void F2_func_001B0290(void);
void F2_func_001B0300(void);
void F2_func_001B2B50(s32 arg0);
void F2_func_001B4710(void);
void F2_func_001B4750(void);
void F2_func_001B82A0(s32 arg0);
void F2_func_001D8A50(s32 arg0);
void F2_func_001DB2E0(void);
void F2_func_00344C40(void);
void func_0012B540(void);
void func_0012BAB8(void);
void func_0012BAD0(void);
void func_0015E740(void);
void func_00189618(u128 *src, u128 *dst, s32 n);
void func_001899D0(void *g, void *mesh);
void func_0018D1E0(void);
void func_0018D630(s8 *dst, s8 *src, s32 size);
void func_0018D730(void);
void func_0018F7C0(f32 *m);
void func_00190C50(f32 *out, const f32 *a, const f32 *b);
void func_00190E00(f32 *out, const f32 *m);
void func_00191480(f32 *out, const f32 *v, const f32 *m);
void func_00192BE0(FlBone *b, f32 *parent);
void func_00198AE0(f32 *out, const f32 *a, const f32 *b);
void func_00198B60(f32 *out, f32 *ab, const f32 *a, const f32 *b, const f32 *c);
void func_00198C40(f32 *n, f32 *m, const f32 *a, const f32 *b);
void func_00198D20(f32 *out, const f32 *m, const f32 *l);
void func_00198EA0(f32 *out, f32 *f, const f32 *m, const f32 *l);
void func_00198FD0(f32 *out, f32 *f, const f32 *m, const f32 *l);
void func_00199080(f32 *out, f32 s);
void func_001991F0(f32 *out, f32 s);
void func_00199430(f32 *out);
void func_001994B0(u8 *arg0, s32 arg1, s32 arg2);
void func_001998C0(u8 *arg0, s32 arg1, s32 arg2);
void func_0019A090(u8 *arg0, s32 arg1, s32 arg2);
void func_0019A410(u8 *arg0, s32 arg1, s32 arg2);
void func_0019ADA0(u8 *arg0, s32 arg1, s32 arg2);
void func_0019B950(u8 *arg0, s32 arg1, s32 arg2);
void func_0019BB50(u8 *arg0, s32 arg1, s32 arg2);
void func_0019DA80(s16 w, s16 h, u8 *src, u8 *dst, s32 is8bit);
void func_0019DAD0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_0019DE10(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_001A0E90(void);
void func_001A5370(void);
void func_001A7F90(s8 *arg0, s8 *arg1);
void func_001A80C0(void);
void func_001A8100(void);
void func_001A83F0(void);
void func_001A8430(void);
void func_001A8BA0(void);
void func_001A8BD0(void);
void func_001A90B0(const char *name, RoomPart *part, s32 unused);
void func_001A9510(u32 room);
void func_001A96D0(void);
void func_001A9DA0(s8 *name, Slot1468 *m, s32 id, u32 flags);
void func_001AAA60(void);
void func_001AAAB0(void);
void func_001AC210(void);
void func_001AD470(void);
void func_001AD510(void);
void func_001AE4C0(void);
void func_001AE560(void);
void func_001AE6D0(void);
void func_001AE710(void);
void func_001AE810(u16 *src, u16 *dst);
void func_001AE9C0(s32 cmd, u32 arg);
void func_001B01A0(s32 handle);
void func_001B01F0(s32 handle);
void func_001B2400(u32 arg0, f32 fparg0);
void func_001B2590(void *obj);
void func_001B2600(s32 a, s32 line, s32 color, s8 *s, s16 arg_sp0);
void func_001B26D0(s32 x, s32 y, s32 color, s32 a, s8 *fmt, s64 arg5, s64 arg6, s64 arg7, s16 arg_sp0, ...);
void func_001B27B0(s32 x, s32 line, s8 *fmt, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, s16 arg_sp0, ...);
void func_001B2870(s8 *fmt, s64 arg1, s64 arg2, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, ...);
void func_001B28D0(s32 arg0, s32 arg1);
void func_001B2900(u32 arg0);
void func_001B2960(s32 arg0, s64 arg1, s64 arg2, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, s32 arg_sp0);
void func_001B2B50(s32 arg0, s32 arg1);
void func_001B3DB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_001B4300(s32 size);
void func_001B4370(s32 clut);
void func_001B4380(u32 color);
void func_001B4390(s32 alt);
void func_001B47A0(u8 *arg0);
void func_001B5FB0(s8 *s);
void func_001B6310(u8 *arg0, u8 *arg1);
void func_001B6700(void);
void func_001B6850(void);
void func_001B69B0(void);
void func_001B6EF0(s32 id);
void func_001B70B0(f32 *pos, s32 id);
void func_001B71C0(DrawObjFull *o, s32 se);
void func_001B7410(DrawObjFull *o, s8 kind, s32 a2);
void func_001B7A70(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
void func_001B89B0(void);
void func_001B8AC0(s32 player, s32 kind);
void func_001B8E60(s32 arg1, s32 a1);
void func_001B8F00(void);
void func_001B9140(s32 frames);
void func_001BB190(void);
void func_001BB570(void);
void func_001BB610(void);
void func_001BB6F0(void);
void func_001BBAD0(void);
void func_001BBD30(void *arg0, s32 arg1);
void func_001BBD60(s32 *arg0);
void func_001BBDC0(u8 *arg0);
void func_001BBE80(u8 *arg0);
void func_001BBFC0(u8 *arg0);
void func_001BC130(u8 *arg0);
void func_001BC1E0(u8 *arg0);
void func_001BC2F0(u8 *arg0);
void func_001BC510(u8 *arg0);
void func_001BC530(void);
void func_001BC600(s32 install);
void func_001BC780(char *dst, const char *name);
void func_001BC7C0(char *dst, const char *name);
void func_001BF860(void);
void func_001BFFB0(char *src, char *dst);
void func_001C07C0(u32 *msg, s32 x, s32 y);
void func_001C8850(s32 sock, u8 me, u8 count);
void func_001C9B90(void);
void func_001C9D60(void);
void func_001CA4F0(s32 why, s32 a, s32 b);
void func_001CA760(u8 sign);
void func_001CA8D0(u8 *p, s32 n, u8 kind);
void func_001CAA70(u8 who, u8 first);
void func_001CAB50(NetBufX *d, NetBufX *s);
void func_001CABD0(NetBufX *q, void *p, s32 size);
void func_001CAC00(NetBufX *q);
void func_001CAC30(NetBufX *q);
void func_001CAC60(NetBufX *q, const void *p, s32 n);
void func_001CAC70(NetBufX *q, void *p, s32 n);
void func_001CAC80(NetBufX *q, u16 v);
void func_001CAC90(NetBufX *q, u8 v);
void func_001CACE0(NetBufX *q, s32 n);
void func_001CAD50(NetBufX *q, s32 n);
void func_001CC220(NetBuf *q, const void *p, s32 n);
void func_001CD2E0(void);
void func_001CF5A0(u8 *arg0);
void func_001CF620(u16 id);
void func_001D0440(s32 base);
void func_001D35E0(DrawObjFull *obj, u8 kind, u8 costume);
void func_001D4880(u8 *base, MotionSet *set, void *g, s32 size, u8 mode);
void func_001D4B00(u16 *file, MotionSet *set, s32 size, u8 mode);
void func_001D6230(Slot1468 *m, void *motion);
void func_001D6680(void *tmp, u8 *work, s32 *src);
void func_001D6CE0(void);
void func_001D6D00(void);
void func_001D6D10(s32 screen);
void func_001D7720(void);
void func_00684FC0(u8 *data, s32 kind, s32 slot);
void func_00685380(void);

void func_001899D0(void *g, void *mesh) {
    s32 temp_s0;

    s8 *temp_v0;

    temp_v0 = (s8 *)(func_0018D720(FIELD(g, s32, 0x14)));
    temp_s0 = (s32)(temp_v0 + 0x30);
    func_0018D630((s8 *) mesh, temp_v0, 0x24);
    FIELD(mesh, s32, 8) = temp_s0;
    FIELD(mesh, s32, 0x10) = (s32)(temp_s0 + ((FIELD(temp_v0, s32, 0x1C) + 0xF) & ~0xF));
}


s32 func_0018D2A0(s8 *name, void *buf, s32 size) {
    u8 frame[0x840];
    s32 temp_v0;

    u8 *temp_s0;

    strcpy((char *)(frame + 0x40), (const char *)D_002238E8);
    temp_s0 = (u8 *)(strlen((const char *)(frame + 0x40)) + (s32)frame + 0x40);
    strcat((char *)(frame + 0x40), (const char *)name);
    strupr((char *)temp_s0);
    strcat((char *)(frame + 0x40), (const char *)D_002238F0);
    func_0018D1E0();
    func_001AAA60();
    temp_v0 = sceOpen((const char *)(frame + 0x40), 1);
    if (temp_v0 < 0) {
        func_001AAAB0();
        return 0;
    }
    sceRead(temp_v0, buf, size);
    sceClose(temp_v0);
    func_001AAAB0();
    return 1;
}


s32 func_0018D530(s8 *name) {
    u8 frame[0x830];
    s32 temp_s0;
    s32 temp_v0;

    u8 *temp_s0_2;

    strcpy((char *)(frame + 0x30), (const char *)D_002238E8);
    temp_s0_2 = (u8 *)(strlen((const char *)(frame + 0x30)) + (s32)frame + 0x30);
    strcat((char *)(frame + 0x30), (const char *)name);
    strupr((char *)temp_s0_2);
    strcat((char *)(frame + 0x30), (const char *)D_002238F0);
    func_0018D1E0();
    func_0012BAB8();
    temp_v0 = sceOpen((const char *)(frame + 0x30), 1);
    if (temp_v0 < 0) {
        func_0012BAD0();
        return 0;
    }
    temp_s0 = sceLseek(temp_v0, 0, 2);
    sceClose(temp_v0);
    func_0012BAD0();
    return temp_s0;
}


s32 func_001943E0(u8 *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    s32 var_v1;
    s32 var_v1_2;

    u32 temp_v0;

    if (*D_002821A4 == 0) {
        func_00189618((u128 *)D_00212500, (u128 *)PS2_SPR(0x70000000), 3);
        temp_v0 = func_001982C0(FIELD(arg0, u32, 0x20), 1);
        (*(s64 *)PS2_SPR(0x70000028)) = ((s64)FIELD(arg0, u32, 0xC) << 0x20) | ((((temp_v0 >> 0x18) & 0xFF) << 0x18) | (((temp_v0 & 0xFF) << 0x10) | (((temp_v0 >> 0x10) & 0xFF) | (((temp_v0 >> 8) & 0xFF) << 8))));
        temp_f21 = func_00198230(FIELD(arg0, f32, 0));
        temp_f20 = func_00198250(FIELD(arg0, f32, 4));
        temp_f0 = func_00198290(FIELD(arg0, f32, 8));
        if (!(temp_f0 >= 2.1474836e9f)) {
            var_v1 = (s32)temp_f0;
        } else {
            var_v1 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000030)) = (((u64)((s64)(s64)var_v1 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21) * 0x10) | (((s32)((f32)D_00282158 + temp_f20) * 0x10) << 0x10));
        temp_f21_2 = func_00198230(FIELD(arg0, f32, 0x10));
        temp_f20_2 = func_00198250(FIELD(arg0, f32, 0x14));
        temp_f0_2 = func_00198290(FIELD(arg0, f32, 0x18));
        if (!(temp_f0_2 >= 2.1474836e9f)) {
            var_v1_2 = (s32)temp_f0_2;
        } else {
            var_v1_2 = (s32)(temp_f0_2 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000038)) = (((u64)((s64)(s64)var_v1_2 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21_2) * 0x10) | (((s32)((f32)D_00282158 + temp_f20_2) * 0x10) << 0x10));
        func_001937B0((u32 *)PS2_SPR(0x70000000));
    }
    return 1;
}


s32 func_00194610(u8 *arg0) {
    f32 sp2C[0x10];         /* (what is known: its address is handed on) */
    f32 sp28[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f7;
    f32 var_f7_2;
    s32 var_v1;
    s32 var_v1_2;

    u32 temp_v0;

    if (*D_002821A4 == 0) {
        func_00189618((u128 *)D_00212540, (u128 *)PS2_SPR(0x70000000), 3);
        temp_v0 = func_001982C0(FIELD(arg0, u32, 0x20), 0);
        (*(s64 *)PS2_SPR(0x70000028)) = ((s64)FIELD(arg0, u32, 0xC) << 0x20) | ((((temp_v0 >> 0x18) & 0xFF) << 0x18) | (((temp_v0 & 0xFF) << 0x10) | (((temp_v0 >> 0x10) & 0xFF) | (((temp_v0 >> 8) & 0xFF) << 8))));
        sp2C[0] = FIELD(arg0, f32, 0x24) * FIELD(arg0, f32, 0xC);
        sp28[0] = FIELD(arg0, f32, 0x28) * FIELD(arg0, f32, 0xC);
        (*(s64 *)PS2_SPR(0x70000030)) = (*(u32 *)sp2C) | ((s64)(*(u32 *)sp28) << 0x20);
        if (D_00281DB4 == 0) {
            var_f7 = 0.5f * (FIELD(arg0, f32, 4) - (f32)D_00282160);
        } else {
            var_f7 = FIELD(arg0, f32, 4) - (f32)D_00282160;
        }
        temp_f1 = -0.5f * (FIELD(arg0, f32, 8) - 1.0f) * D_00281DF4;
        if (!(temp_f1 >= 2.1474836e9f)) {
            var_v1 = (s32)temp_f1;
        } else {
            var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000038)) = (((u64)((s64)(s64)var_v1 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + (FIELD(arg0, f32, 0) - (f32)D_0028215C)) * 0x10) | (((s32)((f32)D_00282158 + var_f7) * 0x10) << 0x10));
        sp2C[0] = FIELD(arg0, f32, 0x2C) * FIELD(arg0, f32, 0x1C);
        sp28[0] = FIELD(arg0, f32, 0x30) * FIELD(arg0, f32, 0x1C);
        (*(s64 *)PS2_SPR(0x70000040)) = (*(u32 *)sp2C) | ((s64)(*(u32 *)sp28) << 0x20);
        if (D_00281DB4 == 0) {
            var_f7_2 = 0.5f * (FIELD(arg0, f32, 0x14) - (f32)D_00282160);
        } else {
            var_f7_2 = FIELD(arg0, f32, 0x14) - (f32)D_00282160;
        }
        temp_f1_2 = -0.5f * (FIELD(arg0, f32, 0x18) - 1.0f) * D_00281DF4;
        if (!(temp_f1_2 >= 2.1474836e9f)) {
            var_v1_2 = (s32)temp_f1_2;
        } else {
            var_v1_2 = (s32)(temp_f1_2 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000048)) = (((u64)((s64)(s64)var_v1_2 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + (FIELD(arg0, f32, 0x10) - (f32)D_0028215C)) * 0x10) | (((s32)((f32)D_00282158 + var_f7_2) * 0x10) << 0x10));
        func_001937B0((u32 *)PS2_SPR(0x70000000));
    }
    return 1;
}


s32 func_00194960(void *l) {
    Vec3 v;
    f32 spAC[0x10];         /* (what is known: its address is handed on) */
    f32 sp60[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    s32 var_v1;
    s32 var_v1_2;
    u32 temp_v0;

    u32 temp_v0_2;

    if (*D_002821A4 != 0) {
        return 1;
    }
    func_00189618((u128 *)D_00212590, (u128 *)PS2_SPR(0x70000000), 3);
    func_00190C50(sp60, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
    func_00190C50(sp60, sp60, D_002771E0.m[0]);
    func_00191480(&v.x, (f32 *) l, sp60);
    spAC[0] = 1.0f / spAC[0];
    temp_v0 = func_001982C0(FIELD(l, u32, 0x18), 1);
    (*(s64 *)PS2_SPR(0x70000028)) = ((s64)(*(u32 *)spAC) << 0x20) | ((((temp_v0 >> 0x18) & 0xFF) << 0x18) | (((temp_v0 & 0xFF) << 0x10) | (((temp_v0 >> 0x10) & 0xFF) | (((temp_v0 >> 8) & 0xFF) << 8))));
    temp_f21 = func_00198230(v.x);
    temp_f20 = func_00198250(v.y);
    temp_f0 = func_00198290(v.z);
    if (func_00193860(temp_f21, temp_f20, temp_f0) == 0) {
        return 0;
    }
    if (!(temp_f0 >= 2.1474836e9f)) {
        var_v1 = (s32)temp_f0;
    } else {
        var_v1 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
    }
    (*(s64 *)PS2_SPR(0x70000030)) = (((u64)((s64)(s64)var_v1 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21) * 0x10) | (((s32)((f32)D_00282158 + temp_f20) * 0x10) << 0x10));
    func_00191480(&v.x, (const f32 *)((u8 *)(u8 *)l + 0xC), sp60);
    spAC[0] = 1.0f / spAC[0];
    temp_v0_2 = func_001982C0(FIELD(l, u32, 0x1C), 1);
    (*(s64 *)PS2_SPR(0x70000038)) = ((s64)(*(u32 *)spAC) << 0x20) | ((((temp_v0_2 >> 0x18) & 0xFF) << 0x18) | (((temp_v0_2 & 0xFF) << 0x10) | (((temp_v0_2 >> 0x10) & 0xFF) | (((temp_v0_2 >> 8) & 0xFF) << 8))));
    temp_f21_2 = func_00198230(v.x);
    temp_f20_2 = func_00198250(v.y);
    temp_f0_2 = func_00198290(v.z);
    if (func_00193860(temp_f21_2, temp_f20_2, temp_f0_2) == 0) {
        return 0;
    }
    if (!(temp_f0_2 >= 2.1474836e9f)) {
        var_v1_2 = (s32)temp_f0_2;
    } else {
        var_v1_2 = (s32)(temp_f0_2 - 2.1474836e9f) | 0x80000000;
    }
    (*(s64 *)PS2_SPR(0x70000040)) = (((u64)((s64)(s64)var_v1_2 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21_2) * 0x10) | (((s32)((f32)D_00282158 + temp_f20_2) * 0x10) << 0x10));
    func_001937B0((u32 *)PS2_SPR(0x70000000));
    return 1;
}


s32 func_00194CC0(u8 *arg0) {
    Vec3 v;
    f32 spAC[0x10];         /* (what is known: its address is handed on) */
    f32 sp60[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    s32 var_v1;
    s32 var_v1_2;

    u32 temp_v0;

    if (*D_002821A4 == 0) {
        func_00189618((u128 *)D_002125E0, (u128 *)PS2_SPR(0x70000000), 3);
        func_00190C50(sp60, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
        func_00190C50(sp60, sp60, D_002771E0.m[0]);
        func_00191480(&v.x, (f32 *) arg0, sp60);
        spAC[0] = 1.0f / spAC[0];
        temp_v0 = func_001982C0(FIELD(arg0, u32, 0x18), 1);
        (*(s64 *)PS2_SPR(0x70000028)) = ((s64)(*(u32 *)spAC) << 0x20) | ((((temp_v0 >> 0x18) & 0xFF) << 0x18) | (((temp_v0 & 0xFF) << 0x10) | (((temp_v0 >> 0x10) & 0xFF) | (((temp_v0 >> 8) & 0xFF) << 8))));
        temp_f21 = func_00198230(v.x);
        temp_f20 = func_00198250(v.y);
        temp_f0 = func_00198290(v.z);
        if (!(temp_f0 >= 2.1474836e9f)) {
            var_v1 = (s32)temp_f0;
        } else {
            var_v1 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000030)) = (((u64)((s64)(s64)var_v1 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21) * 0x10) | (((s32)((f32)D_00282158 + temp_f20) * 0x10) << 0x10));
        func_00191480(&v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0xC), sp60);
        spAC[0] = 1.0f / spAC[0];
        temp_f21_2 = func_00198230(v.x);
        temp_f20_2 = func_00198250(v.y);
        temp_f0_2 = func_00198290(v.z);
        if (!(temp_f0_2 >= 2.1474836e9f)) {
            var_v1_2 = (s32)temp_f0_2;
        } else {
            var_v1_2 = (s32)(temp_f0_2 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000038)) = (((u64)((s64)(s64)var_v1_2 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21_2) * 0x10) | (((s32)((f32)D_00282158 + temp_f20_2) * 0x10) << 0x10));
        func_001937B0((u32 *)PS2_SPR(0x70000000));
    }
    return 1;
}


s32 func_00194F90(u8 *arg0) {
    Vec3 v;
    f32 spBC[0x10];         /* (what is known: its address is handed on) */
    f32 spB8[0x10];         /* (what is known: its address is handed on) */
    f32 spAC[0x10];         /* (what is known: its address is handed on) */
    f32 sp60[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    f32 temp_f21_2;
    s32 var_v1;
    s32 var_v1_2;

    u32 temp_s0;

    if (*D_002821A4 == 0) {
        func_00189618((u128 *)D_00212620, (u128 *)PS2_SPR(0x70000000), 3);
        func_00190C50(sp60, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
        func_00190C50(sp60, sp60, D_002771E0.m[0]);
        temp_s0 = func_001982C0(FIELD(arg0, u32, 0x18), 0);
        func_00191480(&v.x, (f32 *) arg0, sp60);
        spAC[0] = 1.0f / spAC[0];
        (*(s64 *)PS2_SPR(0x70000028)) = ((s64)(*(u32 *)spAC) << 0x20) | ((((temp_s0 >> 0x18) & 0xFF) << 0x18) | (((temp_s0 & 0xFF) << 0x10) | (((temp_s0 >> 0x10) & 0xFF) | (((temp_s0 >> 8) & 0xFF) << 8))));
        temp_f1 = spAC[0];
        spBC[0] = FIELD(arg0, f32, 0x1C) * temp_f1;
        spB8[0] = FIELD(arg0, f32, 0x20) * temp_f1;
        (*(s64 *)PS2_SPR(0x70000030)) = (*(u32 *)spBC) | ((s64)(*(u32 *)spB8) << 0x20);
        temp_f21 = func_00198230(v.x);
        temp_f20 = func_00198250(v.y);
        temp_f0 = func_00198290(v.z);
        if (!(temp_f0 >= 2.1474836e9f)) {
            var_v1 = (s32)temp_f0;
        } else {
            var_v1 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000038)) = (((u64)((s64)(s64)var_v1 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21) * 0x10) | (((s32)((f32)D_00282158 + temp_f20) * 0x10) << 0x10));
        func_00191480(&v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0xC), sp60);
        temp_f1_2 = 1.0f / spAC[0];
        spAC[0] = temp_f1_2;
        spBC[0] = FIELD(arg0, f32, 0x24) * temp_f1_2;
        spB8[0] = FIELD(arg0, f32, 0x28) * temp_f1_2;
        (*(s64 *)PS2_SPR(0x70000040)) = (*(u32 *)spBC) | ((s64)(*(u32 *)spB8) << 0x20);
        temp_f21_2 = func_00198230(v.x);
        temp_f20_2 = func_00198250(v.y);
        temp_f0_2 = func_00198290(v.z);
        if (!(temp_f0_2 >= 2.1474836e9f)) {
            var_v1_2 = (s32)temp_f0_2;
        } else {
            var_v1_2 = (s32)(temp_f0_2 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000048)) = (((u64)((s64)(s64)var_v1_2 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21_2) * 0x10) | (((s32)((f32)D_00282158 + temp_f20_2) * 0x10) << 0x10));
        func_001937B0((u32 *)PS2_SPR(0x70000000));
    }
    return 1;
}


s32 func_001952C0(u8 *arg0) {
    Vec3 v;
    f32 spCC[0x10];         /* (what is known: its address is handed on) */
    f32 spC8[0x10];         /* (what is known: its address is handed on) */
    f32 spBC[0x10];         /* (what is known: its address is handed on) */
    f32 sp70[0x10];         /* (what is known: its address is handed on) */
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f21;
    f32 temp_f21_2;
    f32 temp_f21_3;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    u32 temp_s1;
    u32 temp_s1_2;

    u32 temp_s1_3;

    if (*D_002821A4 == 0) {
        func_00189618((u128 *)D_00212670, (u128 *)PS2_SPR(0x70000000), 3);
        func_00190C50(sp70, (f32 *)PS2_SPR(0x70003700), (f32 *)PS2_SPR(0x70003F40));
        func_00190C50(sp70, sp70, D_002771E0.m[0]);
        temp_s1 = func_001982C0(FIELD(arg0, u32, 0x24), 0);
        func_00191480(&v.x, (f32 *) arg0, sp70);
        spBC[0] = 1.0f / spBC[0];
        (*(s64 *)PS2_SPR(0x70000028)) = ((s64)(*(u32 *)spBC) << 0x20) | ((((temp_s1 >> 0x18) & 0xFF) << 0x18) | (((temp_s1 & 0xFF) << 0x10) | (((temp_s1 >> 0x10) & 0xFF) | (((temp_s1 >> 8) & 0xFF) << 8))));
        temp_f1 = spBC[0];
        spCC[0] = FIELD(arg0, f32, 0x30) * temp_f1;
        spC8[0] = FIELD(arg0, f32, 0x34) * temp_f1;
        (*(s64 *)PS2_SPR(0x70000030)) = (*(u32 *)spCC) | ((s64)(*(u32 *)spC8) << 0x20);
        temp_f21 = func_00198230(v.x);
        temp_f20 = func_00198250(v.y);
        temp_f0 = func_00198290(v.z);
        if (!(temp_f0 >= 2.1474836e9f)) {
            var_v1 = (s32)temp_f0;
        } else {
            var_v1 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000038)) = (((u64)((s64)(s64)var_v1 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21) * 0x10) | (((s32)((f32)D_00282158 + temp_f20) * 0x10) << 0x10));
        temp_s1_2 = func_001982C0(FIELD(arg0, u32, 0x28), 0);
        func_00191480(&v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0xC), sp70);
        spBC[0] = 1.0f / spBC[0];
        (*(s64 *)PS2_SPR(0x70000040)) = ((s64)(*(u32 *)spBC) << 0x20) | ((((temp_s1_2 >> 0x18) & 0xFF) << 0x18) | (((temp_s1_2 & 0xFF) << 0x10) | (((temp_s1_2 >> 0x10) & 0xFF) | (((temp_s1_2 >> 8) & 0xFF) << 8))));
        temp_f1_2 = spBC[0];
        spCC[0] = FIELD(arg0, f32, 0x38) * temp_f1_2;
        spC8[0] = FIELD(arg0, f32, 0x3C) * temp_f1_2;
        (*(s64 *)PS2_SPR(0x70000048)) = (*(u32 *)spCC) | ((s64)(*(u32 *)spC8) << 0x20);
        temp_f21_2 = func_00198230(v.x);
        temp_f20_2 = func_00198250(v.y);
        temp_f0_2 = func_00198290(v.z);
        if (!(temp_f0_2 >= 2.1474836e9f)) {
            var_v1_2 = (s32)temp_f0_2;
        } else {
            var_v1_2 = (s32)(temp_f0_2 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000050)) = (((u64)((s64)(s64)var_v1_2 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21_2) * 0x10) | (((s32)((f32)D_00282158 + temp_f20_2) * 0x10) << 0x10));
        temp_s1_3 = func_001982C0(FIELD(arg0, u32, 0x2C), 0);
        func_00191480(&v.x, (const f32 *)((u8 *)(u8 *)arg0 + 0x18), sp70);
        spBC[0] = 1.0f / spBC[0];
        (*(s64 *)PS2_SPR(0x70000058)) = ((s64)(*(u32 *)spBC) << 0x20) | ((((temp_s1_3 >> 0x18) & 0xFF) << 0x18) | (((temp_s1_3 & 0xFF) << 0x10) | (((temp_s1_3 >> 0x10) & 0xFF) | (((temp_s1_3 >> 8) & 0xFF) << 8))));
        temp_f1_3 = spBC[0];
        spCC[0] = FIELD(arg0, f32, 0x40) * temp_f1_3;
        spC8[0] = FIELD(arg0, f32, 0x44) * temp_f1_3;
        (*(s64 *)PS2_SPR(0x70000060)) = (*(u32 *)spCC) | ((s64)(*(u32 *)spC8) << 0x20);
        temp_f21_3 = func_00198230(v.x);
        temp_f20_3 = func_00198250(v.y);
        temp_f0_3 = func_00198290(v.z);
        if (!(temp_f0_3 >= 2.1474836e9f)) {
            var_v1_3 = (s32)temp_f0_3;
        } else {
            var_v1_3 = (s32)(temp_f0_3 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000068)) = (((u64)((s64)(s64)var_v1_3 << 0x20) >> 0x20) << 0x20) | (((s32)((f32)D_00282154 + temp_f21_3) * 0x10) | (((s32)((f32)D_00282158 + temp_f20_3) * 0x10) << 0x10));
        func_001937B0((u32 *)PS2_SPR(0x70000000));
    }
    return 1;
}


s32 func_00196C10(void) {
    return (s32) *D_00282150;
}


void func_0019A410(u8 *arg0, s32 arg1, s32 arg2) {
    Vec3 v;
    s32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    s32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    s32 sp4C;
    Mat44 *var_a3;
    Mat44 *var_a3_2;
    f32 temp_v1;
    f32 temp_v1_2;
    s32 temp_a2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a4;
    u8 *temp_v0;
    u8 *var_a2;

    u8 *var_a2_2;

    temp_v0 = (u8 *)func_0018D850(0xF70, 0x10);
    FIELD(temp_v0, s32, 0) = 0x200000F6;
    FIELD(temp_v0, s32, 4) = arg2;
    FIELD(temp_v0, s64, 8) = 0;
    FIELD(temp_v0, s32, 0x10) = 0x13000000;
    FIELD(temp_v0, s32, 0x14) = 0;
    FIELD(temp_v0, s32, 0x18) = 0x01000404;
    FIELD(temp_v0, s32, 0x1C) = 0x6CF40000;
    var_a3 = &D_002771A0;
    var_a2 = (u8 *)temp_v0 + 0x40;
    var_a1 = 8;
    FIELD(temp_v0, f32, 0x20) = (f32)(*D_002772B0 * FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, f32, 0x24) = (f32)(D_002772B4 * FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, f32, 0x28) = (f32)(D_002772B8 * FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, f32, 0x2C) = (f32)D_002772BC;
    FIELD(temp_v0, f32, 0x30) = (f32)D_0023BA84;
    FIELD(temp_v0, f32, 0x34) = (f32)(1.0f / (D_0023BA84 - D_0023BA88));
    FIELD(temp_v0, s32, 0x38) = 0;
    FIELD(temp_v0, s32, 0x3C) = 0;
    do {
        var_a1 -= 1;
        temp_v1 = var_a3->m[0][1];
        FIELD(var_a2, f32, 0) = (f32)var_a3->m[0][0];
        var_a3 = (Mat44 *)((u8 *)var_a3 + 8);
        FIELD(var_a2, f32, 4) = temp_v1;
        var_a2 = (u8 *)((u8 *)var_a2 + 8);
    } while (var_a1 > 0);
    var_a2_2 = (u8 *)temp_v0 + 0x80;
    var_a3_2 = &D_00277160;
    var_a1_2 = 8;
    do {
        var_a1_2 -= 1;
        temp_v1_2 = var_a3_2->m[0][1];
        FIELD(var_a2_2, f32, 0) = (f32)var_a3_2->m[0][0];
        var_a3_2 = (Mat44 *)((u8 *)var_a3_2 + 8);
        FIELD(var_a2_2, f32, 4) = temp_v1_2;
        var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
    } while (var_a1_2 > 0);
    var_a4 = 0;
    do {
        if (FIELD(arg0, s32, 0x54) & (1 << var_a4)) {
            temp_a2 = var_a4 << 6;
            func_00198C40((f32 *)((u8 *)temp_v0 + (var_a4 * 0x30) + 0x960), (f32 *)((u8 *)temp_v0 + temp_a2 + 0x160), (const f32 *)(temp_a2 + 0x70003700), (f32 *)PS2_SPR(0x70003F40));
        }
        var_a4 += 1;
    } while (var_a4 < 0x20);
    sp4C = 0x3F800000;
    sp5C = 0x3F800000;
    sp6C = 0x3F800000;
    v.x = -*D_00276694;
    v.y = -D_00276698;
    v.z = -D_0027669C;
    sp50 = *D_00276708;
    sp54 = D_0027670C;
    sp58 = D_00276710;
    sp60 = *D_00276770;
    sp64 = D_00276774;
    sp68 = D_00276778;
    func_00198FD0((f32 *)((u8 *)temp_v0 + 0xC0), (f32 *)((u8 *)temp_v0 + 0xF0), (f32 *)PS2_SPR(0x70003F40), &v.x);
    func_001991F0((f32 *)((u8 *)temp_v0 + 0x100), FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, s32, 0xF60) = (s32)(arg1 | 0x15000000);
    FIELD(temp_v0, s32, 0xF64) = 0;
    FIELD(temp_v0, s32, 0xF68) = 0;
    FIELD(temp_v0, s32, 0xF6C) = 0;
}


void func_0019ADA0(u8 *arg0, s32 arg1, s32 arg2) {
    Vec3 v;
    s32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    s32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    s32 sp4C;
    Mat44 *var_a3;
    Mat44 *var_a3_2;
    f32 temp_v1;
    f32 temp_v1_2;
    s32 temp_a2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a4;
    u8 *temp_v0;
    u8 *var_a2;

    u8 *var_a2_2;

    temp_v0 = (u8 *)func_0018D850(0xF80, 0x10);
    FIELD(temp_v0, s32, 0) = 0x200000F7;
    FIELD(temp_v0, s32, 4) = arg2;
    FIELD(temp_v0, s64, 8) = 0;
    FIELD(temp_v0, s32, 0x10) = 0x13000000;
    FIELD(temp_v0, s32, 0x14) = 0;
    FIELD(temp_v0, s32, 0x18) = 0x01000404;
    FIELD(temp_v0, s32, 0x1C) = 0x6CF50000;
    var_a3 = &D_002771A0;
    var_a2 = (u8 *)temp_v0 + 0x50;
    var_a1 = 8;
    FIELD(temp_v0, f32, 0x20) = (f32)(*D_002772B0 * FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, f32, 0x24) = (f32)(D_002772B4 * FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, f32, 0x28) = (f32)(D_002772B8 * FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, f32, 0x2C) = (f32)D_002772BC;
    FIELD(temp_v0, f32, 0x30) = (f32) *D_002772A0;
    FIELD(temp_v0, f32, 0x34) = (f32)D_002772A4;
    FIELD(temp_v0, f32, 0x38) = (f32)D_002772A8;
    FIELD(temp_v0, f32, 0x3C) = (f32)D_002772AC;
    FIELD(temp_v0, f32, 0x40) = (f32)D_0023BA84;
    FIELD(temp_v0, f32, 0x44) = (f32)(1.0f / (D_0023BA84 - D_0023BA88));
    FIELD(temp_v0, s32, 0x48) = 0;
    FIELD(temp_v0, s32, 0x4C) = 0;
    do {
        var_a1 -= 1;
        temp_v1 = var_a3->m[0][1];
        FIELD(var_a2, f32, 0) = (f32)var_a3->m[0][0];
        var_a3 = (Mat44 *)((u8 *)var_a3 + 8);
        FIELD(var_a2, f32, 4) = temp_v1;
        var_a2 = (u8 *)((u8 *)var_a2 + 8);
    } while (var_a1 > 0);
    var_a2_2 = (u8 *)temp_v0 + 0x90;
    var_a3_2 = &D_00277160;
    var_a1_2 = 8;
    do {
        var_a1_2 -= 1;
        temp_v1_2 = var_a3_2->m[0][1];
        FIELD(var_a2_2, f32, 0) = (f32)var_a3_2->m[0][0];
        var_a3_2 = (Mat44 *)((u8 *)var_a3_2 + 8);
        FIELD(var_a2_2, f32, 4) = temp_v1_2;
        var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
    } while (var_a1_2 > 0);
    var_a4 = 0;
    do {
        if (FIELD(arg0, s32, 0x54) & (1 << var_a4)) {
            temp_a2 = var_a4 << 6;
            func_00198C40((f32 *)((u8 *)temp_v0 + (var_a4 * 0x30) + 0x970), (f32 *)((u8 *)temp_v0 + temp_a2 + 0x170), (const f32 *)(temp_a2 + 0x70003700), (f32 *)PS2_SPR(0x70003F40));
        }
        var_a4 += 1;
    } while (var_a4 < 0x20);
    sp4C = 0x3F800000;
    sp5C = 0x3F800000;
    sp6C = 0x3F800000;
    v.x = -*D_00276694;
    v.y = -D_00276698;
    v.z = -D_0027669C;
    sp50 = *D_00276708;
    sp54 = D_0027670C;
    sp58 = D_00276710;
    sp60 = *D_00276770;
    sp64 = D_00276774;
    sp68 = D_00276778;
    func_00198FD0((f32 *)((u8 *)temp_v0 + 0xD0), (f32 *)((u8 *)temp_v0 + 0x100), (f32 *)PS2_SPR(0x70003F40), &v.x);
    func_001991F0((f32 *)((u8 *)temp_v0 + 0x110), FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, s32, 0xF70) = (s32)(arg1 | 0x15000000);
    FIELD(temp_v0, s32, 0xF74) = 0;
    FIELD(temp_v0, s32, 0xF78) = 0;
    FIELD(temp_v0, s32, 0xF7C) = 0;
}


void func_0019BB50(u8 *arg0, s32 arg1, s32 arg2) {
    Vec3 v;
    s32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 sp60;
    s32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    s32 sp4C;
    Mat44 *var_a3;
    Mat44 *var_a3_2;
    f32 temp_v1;
    f32 temp_v1_2;
    s32 temp_a2;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a4;
    u8 *temp_v0;
    u8 *var_a2;

    u8 *var_a2_2;

    temp_v0 = (u8 *)func_0018D850(0xFA0, 0x10);
    FIELD(temp_v0, s32, 0) = 0x200000F9;
    FIELD(temp_v0, s32, 4) = arg2;
    FIELD(temp_v0, s64, 8) = 0;
    FIELD(temp_v0, s32, 0x10) = 0x13000000;
    FIELD(temp_v0, s32, 0x14) = 0;
    FIELD(temp_v0, s32, 0x18) = 0x01000404;
    FIELD(temp_v0, s32, 0x1C) = 0x6CF70000;
    var_a3 = &D_002771A0;
    var_a2 = (u8 *)temp_v0 + 0x40;
    var_a1 = 8;
    FIELD(temp_v0, f32, 0x20) = (f32)(*D_002772B0 * FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, f32, 0x24) = (f32)(D_002772B4 * FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, f32, 0x28) = (f32)(D_002772B8 * FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, f32, 0x2C) = (f32)D_002772BC;
    FIELD(temp_v0, f32, 0x30) = (f32)D_0023BA84;
    FIELD(temp_v0, f32, 0x34) = (f32)(1.0f / (D_0023BA84 - D_0023BA88));
    FIELD(temp_v0, s32, 0x38) = 0;
    FIELD(temp_v0, s32, 0x3C) = 0;
    do {
        var_a1 -= 1;
        temp_v1 = var_a3->m[0][1];
        FIELD(var_a2, f32, 0) = (f32)var_a3->m[0][0];
        var_a3 = (Mat44 *)((u8 *)var_a3 + 8);
        FIELD(var_a2, f32, 4) = temp_v1;
        var_a2 = (u8 *)((u8 *)var_a2 + 8);
    } while (var_a1 > 0);
    var_a2_2 = (u8 *)temp_v0 + 0x80;
    var_a3_2 = &D_00277160;
    var_a1_2 = 8;
    do {
        var_a1_2 -= 1;
        temp_v1_2 = var_a3_2->m[0][1];
        FIELD(var_a2_2, f32, 0) = (f32)var_a3_2->m[0][0];
        var_a3_2 = (Mat44 *)((u8 *)var_a3_2 + 8);
        FIELD(var_a2_2, f32, 4) = temp_v1_2;
        var_a2_2 = (u8 *)((u8 *)var_a2_2 + 8);
    } while (var_a1_2 > 0);
    var_a4 = 0;
    do {
        if (FIELD(arg0, s32, 0x54) & (1 << var_a4)) {
            temp_a2 = var_a4 << 6;
            func_00198C40((f32 *)((u8 *)temp_v0 + (var_a4 * 0x30) + 0x990), (f32 *)((u8 *)temp_v0 + temp_a2 + 0x190), (const f32 *)(temp_a2 + 0x70003700), (f32 *)PS2_SPR(0x70003F40));
        }
        var_a4 += 1;
    } while (var_a4 < 0x20);
    func_00199430((f32 *)((u8 *)temp_v0 + 0xC0));
    sp4C = 0x3F800000;
    sp5C = 0x3F800000;
    sp6C = 0x3F800000;
    v.x = -*D_00276694;
    v.y = -D_00276698;
    v.z = -D_0027669C;
    sp50 = *D_00276708;
    sp54 = D_0027670C;
    sp58 = D_00276710;
    sp60 = *D_00276770;
    sp64 = D_00276774;
    sp68 = D_00276778;
    func_00198FD0((f32 *)((u8 *)temp_v0 + 0xF0), (f32 *)((u8 *)temp_v0 + 0x120), (f32 *)PS2_SPR(0x70003F40), &v.x);
    func_001991F0((f32 *)((u8 *)temp_v0 + 0x130), FIELD(FIELD(arg0, u8 *, 0x4C), f32, 0x24));
    FIELD(temp_v0, s32, 0xF90) = (s32)(arg1 | 0x15000000);
    FIELD(temp_v0, s32, 0xF94) = 0;
    FIELD(temp_v0, s32, 0xF98) = 0;
    FIELD(temp_v0, s32, 0xF9C) = 0;
}


void func_0019DA80(s16 w, s16 h, u8 *src, u8 *dst, s32 is8bit) {
    switch (is8bit) {
    case 0:
        func_0019DAD0((s32)w, (s32)h, (s32)src, (s32)dst);
        break;
    case 1:
        func_0019DE10((s32)w, (s32)h, (s32)src, (s32)dst);
        break;
    }
}


void func_001A0E90(void) {
    func_001A5370();
}


void func_001A83F0(void) {
    if (D_0023BAF8 == 0) {
        func_001A80C0();
        return;
    }
    func_001A8100();
}


void func_001A8430(void) {
    func_0015E740();
    if (D_0023BAF4 != 0) {
        func_0012B540();
        D_0023BAF4 = 0;
    }
}


void func_001A8BA0(void) {
    if (D_0023BB04 != NULL) {
        func_00129520(D_0023BB04);
    }
}


void F2_func_001AA1F0(DrawObjFull *arg1, s32 a1) {
    u8 frame[0x210];
    s32 *var_s1;
    s32 temp_a3;
    s32 temp_s3;
    s32 temp_s6;
    s32 var_s0;
    s32 var_s4;
    u16 *temp_s2;

    u16 temp_a0;

    if ((s32)FIELD(a1, u8, 3) >= 0x14) {
        FIELD(FIELD(a1, u8 *, 0x34), s32, 0x1460) = 0;
        FIELD(FIELD(a1, u8 *, 0x34), s32, 0x1464) = 0;
    }
    temp_a0 = FIELD(a1, u16, 0xBC8);
    temp_s3 = D_00306590.unk4C;
    if (temp_a0 != 0) {
        if (FIELD(a1, u8, 0x549) != 1) {
            temp_a3 = temp_a0 - 1;
            if (temp_a3 < 0xA) {
                sprintf((char *)(frame + 0x90), D_0022ED80, D_0022ED70, temp_a3);
            } else {
                sprintf((char *)(frame + 0x90), D_0022ED90, D_0022ED70, temp_a3);
            }
        } else {
            sprintf((char *)(frame + 0x90), D_0022ED60, D_0022ED70, FIELD(a1, u8, 0x30));
        }
    } else {
        switch (FIELD(a1, u8, 0x549)) {
        case 1:
            sprintf((char *)(frame + 0x90), D_0022ED60, D_0022ED70, FIELD(a1, u8, 0x30));
            break;
        case 0:
            sprintf((char *)(frame + 0x90), D_0022EDA0, D_0022ED70, FIELD(a1, u8, 0x30), FIELD(a1, u8, 0xBD0));
            break;
        default:
            sprintf((char *)(frame + 0x90), D_0022EDC0, D_0022ED70, FIELD(a1, u8, 0x30), FIELD(a1, u8, 0xBD0));
            break;
        }
    }
    if (func_001A9780((const char *)(frame + 0x90), (u8 *) temp_s3) > 0) {
        memcpy((frame + 0x190), (u8 *) temp_s3, 0x80);
        var_s0 = func_001D0450();
        if (FIELD(frame, s32, 0x194) != 0) {
            var_s1 = (s32 *)(temp_s3 + FIELD(frame, s32, 0x194));
            var_s4 = 0;
            temp_s2 = (u16 *)(D_00306590.unk4C + 0x180000);
            while (var_s4 < FIELD(frame, s32, 0x19C)) {
                temp_s6 = *var_s1;
                func_001AE810((u16 *)((u8 *)var_s1 + 4), temp_s2);
                func_001D0250((u32)temp_s2, var_s0);
                var_s0 += 1;
                var_s1 = (s32 *)((u8 *)var_s1 + 4 + temp_s6);
                var_s4 += 1;
            }
            func_0018D730();
            if ((FIELD(frame, s32, 0x1A4) != 0) && (FIELD(frame, s32, 0x1B4) != 0)) {
                func_001D35E0((DrawObjFull *) a1, FIELD(a1, u8, 0x30), FIELD(a1, u8, 0xBD0));
                func_001D2720(&D_0047F4D0[FIELD(a1, u8, 3)], 2, (void *)(temp_s3 + FIELD(frame, s32, 0x1A4)), (void *)(temp_s3 + FIELD(frame, s32, 0x1B4)), NULL);
            }
        }
        func_0018D730();
    }
}


s32 func_001AB0A0(u8 *arg0) {
    f32 temp_f2;
    s32 temp_a4;
    s32 temp_a5;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s1;
    s32 var_s4;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s64 temp_s1;
    s64 temp_s2;
    s64 temp_s2_2;
    s64 temp_s2_3;
    s64 temp_s3;
    s64 temp_s5;
    u32 temp_v0;
    u32 temp_v0_2;
    u32 temp_v0_3;

    u32 temp_v0_4;

    if (*D_002821A4 == 0) {
        func_00189618((u128 *)D_002164A0, (u128 *)PS2_SPR(0x70000000), 3);
        temp_v1 = 0x1000 - *D_00281DBC;
        temp_a5 = ((temp_v1 < 0) ? (s32)(temp_v1 + 1) >> 1 : temp_v1 >> 1) * 0x10;
        temp_v1_2 = 0x1000 - *D_00281DC0;
        temp_a4 = ((temp_v1_2 < 0) ? (s32)(temp_v1_2 + 1) >> 1 : temp_v1_2 >> 1) * 0x10;
        var_s1 = FIELD(arg0, s16, 2) * 0x10;
        temp_f2 = (f32) *D_00281DBC / 640.0f;
        var_s4 = FIELD(arg0, s16, 6) * 0x10;
        if (D_00281DB4 == 0) {
            var_s1 = var_s1 >> 1;
            var_s4 = var_s4 >> 1;
        }
        temp_s2 = (s32)(16.0f * ((f32)FIELD(arg0, s16, 0) * temp_f2)) + temp_a5;
        temp_s5 = (s32)(16.0f * ((f32)FIELD(arg0, s16, 4) * temp_f2)) + temp_a5;
        temp_v0 = func_001982C0(FIELD(arg0, u32, 8), 1);
        temp_s2_2 = ((s64)((s64)(var_s1 + temp_a4) << 0x20) >> 0x20) << 0x10;
        (*(s64 *)PS2_SPR(0x70000028)) = (((temp_v0 >> 0x18) & 0xFF) << 0x18) | (((temp_v0 & 0xFF) << 0x10) | (((temp_v0 >> 0x10) & 0xFF) | (((temp_v0 >> 8) & 0xFF) << 8))) | ((s64)1 << 0x20);
        temp_s3 = (s64)((s64)temp_s2 << 0x20) >> 0x20;
        if (!(D_00281DF4 >= 2.1474836e9f)) {
            var_v1 = (s32)D_00281DF4;
        } else {
            var_v1 = (s32)(D_00281DF4 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000030)) = (((u64)((s64)(s64)var_v1 << 0x20) >> 0x20) << 0x20) | (temp_s3 | temp_s2_2);
        temp_v0_2 = func_001982C0(FIELD(arg0, u32, 0xC), 1);
        (*(s64 *)PS2_SPR(0x70000038)) = (((temp_v0_2 >> 0x18) & 0xFF) << 0x18) | (((temp_v0_2 & 0xFF) << 0x10) | (((temp_v0_2 >> 0x10) & 0xFF) | (((temp_v0_2 >> 8) & 0xFF) << 8))) | ((s64)1 << 0x20);
        temp_s1 = (s64)((s64)temp_s5 << 0x20) >> 0x20;
        if (!(D_00281DF4 >= 2.1474836e9f)) {
            var_v1_2 = (s32)D_00281DF4;
        } else {
            var_v1_2 = (s32)(D_00281DF4 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000040)) = (((u64)((s64)(s64)var_v1_2 << 0x20) >> 0x20) << 0x20) | (temp_s1 | temp_s2_2);
        temp_v0_3 = func_001982C0(FIELD(arg0, u32, 0x10), 1);
        temp_s2_3 = ((s64)((s64)(var_s4 + temp_a4) << 0x20) >> 0x20) << 0x10;
        (*(s64 *)PS2_SPR(0x70000048)) = (((temp_v0_3 >> 0x18) & 0xFF) << 0x18) | (((temp_v0_3 & 0xFF) << 0x10) | (((temp_v0_3 >> 0x10) & 0xFF) | (((temp_v0_3 >> 8) & 0xFF) << 8))) | ((s64)1 << 0x20);
        if (!(D_00281DF4 >= 2.1474836e9f)) {
            var_v1_3 = (s32)D_00281DF4;
        } else {
            var_v1_3 = (s32)(D_00281DF4 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000050)) = (((u64)((s64)(s64)var_v1_3 << 0x20) >> 0x20) << 0x20) | (temp_s3 | temp_s2_3);
        temp_v0_4 = func_001982C0(FIELD(arg0, u32, 0x14), 1);
        (*(s64 *)PS2_SPR(0x70000058)) = (((temp_v0_4 >> 0x18) & 0xFF) << 0x18) | (((temp_v0_4 & 0xFF) << 0x10) | (((temp_v0_4 >> 0x10) & 0xFF) | (((temp_v0_4 >> 8) & 0xFF) << 8))) | ((s64)1 << 0x20);
        if (!(D_00281DF4 >= 2.1474836e9f)) {
            var_v1_4 = (s32)D_00281DF4;
        } else {
            var_v1_4 = (s32)(D_00281DF4 - 2.1474836e9f) | 0x80000000;
        }
        (*(s64 *)PS2_SPR(0x70000060)) = (((u64)((s64)(s64)var_v1_4 << 0x20) >> 0x20) << 0x20) | (temp_s1 | temp_s2_3);
        func_001937B0((u32 *)PS2_SPR(0x70000000));
    }
    return 1;
}


s32 F2_func_001ADB80(s32 arg0) {
    s32 temp_a1;

    temp_a1 = arg0 * 0x18;
    FIELD((D_0029B060 + temp_a1), s8, 0) = 0;
    FIELD((D_0029B063 + temp_a1), s8, 0) = 0;
    ADXT_Stop(D_0029B0B8[arg0]);
    return 0;
}


void func_001AD510(void) {
    s32 var_s0;

    u8 *temp_a0;

    var_s0 = 0;
    do {
        temp_a0 = D_0029B0B8[var_s0];
        if (temp_a0 != NULL) {
            ADXT_Pause(temp_a0, 0);
        }
        var_s0 += 1;
    } while (var_s0 < 3);
}


void func_001AE710(void) {
    D_0023BB94 = 0;
    F2_func_00344C40();
    func_001AD470();
    func_001AC210();
    func_001B9140(3);
    func_001B8F00();
    func_001B6700();
    if (func_001A8AD0(2, 0) != 0) {
        if ((D_00306590.unk0 != 0) || (D_0023BB98 == 1)) {
            func_001AE6D0();
            func_001AE4C0();
        }
    }
    if (func_001A8AD0(3, 0) != 0) {
        func_001AE4C0();
    }
    func_001AE560();
    D_0023BB98 = 0;
    func_001A96D0();
    func_001B69B0();
    func_001BB190();
    func_001B6850();
}


void F2_func_001B0290(void) {
    s32 var_a5;
    s32 var_a6;

    s32 var_v1;

    var_a6 = 0;
    var_v1 = 0 * 4;
    do {
        var_a5 = 0;
        while (var_a5 < (s32)F2_D_002493F8[var_a6]) {
            F2_func_001AFED0((u32 *)(D_00301D60 + ((var_v1 + var_a6) * 4) + 0x13A8), var_a5);
            var_a5 += 1;
        }
        var_a6 += 1;
        var_v1 = var_a6 * 4;
    } while (var_a6 < 5);
}


void F2_func_001B0300(void) {
    s32 temp_a2;
    s32 temp_a3;
    s32 var_a3;
    s32 var_a5;
    s32 var_a6;
    s32 var_a6_2;
    s32 var_v1;
    u8 *temp_a0;
    u8 temp_a1;

    u8 *temp_a1_2;

    F2_func_001B0290();
    var_a6 = 0;
    var_v1 = 0 * 4;
    do {
        var_a5 = 0;
        while (var_a5 < (s32)F2_D_002493F8[var_a6]) {
            F2_func_001AFED0((u32 *)(D_00301D60 + ((var_v1 + var_a6) * 4) + 0x140C), var_a5);
            var_a5 += 1;
        }
        var_a6 += 1;
        var_v1 = var_a6 * 4;
    } while (var_a6 < 5);
    var_a3 = 0;
    do {
        temp_a0 = &D_00301D60[var_a3];
        temp_a1 = F2_D_002493F0[var_a3];
        var_a3 += 1;
        FIELD(temp_a0, u8, 8) = temp_a1;
    } while (var_a3 < 8);
    var_a6_2 = 0;
    do {
        temp_a3 = F2_D_0021C0E0[var_a6_2];
        temp_a1_2 = D_00301D60 + (var_a6_2 * 4);
        temp_a2 = F2_D_0021C0F0[var_a6_2];
        var_a6_2 += 1;
        FIELD(temp_a1_2, s32, 0x10) = (s32)(FIELD(temp_a1_2, s32, 0x10) | (temp_a3 | temp_a2));
    } while (var_a6_2 < 4);
    FIELD(D_00301D60, s32, 0x138C) = 0xFFF;
    FIELD(D_00301D60, s32, 0xA28) = 0xFFE;
    FIELD(D_00301D60, s8, 0x25) = 0xF;
    F2_D_00311D53 |= 0xD;
}


void F2_func_001B2B50(s32 arg0) {
    u16 *spA0;
    EnemySet *var_s3;
    s32 *var_v1;
    s32 temp_a0;
    s32 temp_a3;
    s32 temp_a3_2;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a5;
    s32 var_s4;
    s32 var_s5;
    s32 var_s6;
    u16 *temp_fp;
    u16 var_a0;
    u8 *temp_a4;
    u8 *temp_s0;
    u8 *temp_s1;
    u8 *temp_s2;
    u8 *temp_s7;
    u8 *temp_v1_2;

    u8 *var_v1_2;

    temp_a0 = arg0 & 0xFF;
    temp_a3 = (temp_a0 - 1) & 0xFF;
    temp_v1 = temp_a0 << 8;
    temp_fp = &D_0048B9B8[temp_a0];
    temp_s7 = (u8 *)D_0048B5B0 + temp_v1;
    if (FIELD(((u8 *)temp_s7 + (D_00306590.unk1C * 2)), u16, 0) != *temp_fp) {
        (&F2_D_0024AF3C)[temp_a3 & 0xFF] = 1;
    }
    temp_a3_2 = temp_a3 & 0xFF;
    var_a5 = 0;
    temp_s1 = (u8 *)&D_0048A810 + (temp_a3_2 << 7);
    do {
        temp_a4 = (u8 *)temp_s1 + (var_a5 * 4);
        var_a5 += 1;
        FIELD(temp_a4, s32, 0x300) = (s32)FIELD(temp_a4, s32, 0);
        FIELD(temp_a4, s32, 0x480) = (s32)FIELD(temp_a4, s32, 0x180);
        FIELD(temp_a4, s32, 0) = -1;
        FIELD(temp_a4, s32, 0x180) = -1;
    } while (var_a5 < 0x20);
    temp_s2 = (u8 *)(u8 *)&D_0048AC10 + temp_v1;
    var_s5 = 0;
    var_s4 = 0;
    var_s3 = D_0071A030;
    var_s6 = 0;
    temp_s0 = (u8 *)(u8 *)&D_0048AC10 + (temp_a3_2 << 8);
    spA0 = &D_0048AC10.type[temp_a3_2];
    while (var_s6 < (s32)D_0048BF60.unkBE) {
        if (((s8)F2_func_0057E6D0((s32)var_s3->type) != 0) && (var_s3->type == *spA0)) {
            if ((FIELD(((u8 *)temp_s2 + (var_s3->room * 2)), u16, 0x9A0) == FIELD(((u8 *)temp_s2 + (D_00306590.unk1C * 2)), u16, 0x9A0)) && ((var_s3->always != 0) || (var_s3->room == D_00306590.unk1C))) {
                if (D_0048AC10.flags[var_s3->flag >> 5] & (1 << (var_s3->flag & 0x1F))) {
                    var_a1 = 0;
                    if (var_s5 == 0) {
                        var_v1 = (s32 *)((u8 *)temp_s1 + (var_s5 * 4));
                        var_s5 += 1;
                        goto block_20;
                    }
                    var_a2 = 0;
                    while (var_a2 < var_s5) {
                        if (var_s3->variant == FIELD(((u8 *)temp_s1 + (var_a2 * 4)), s32, 0)) {
                            var_a1 = 1;
                        }
                        var_a2 += 1;
                    }
                    if (var_a1 == 0) {
                        var_v1 = (s32 *)((u8 *)temp_s1 + (var_s5 * 4));
                        var_s5 += 1;
block_20:
                        *var_v1 = (s32)var_s3->variant;
                    }
                    if (var_s4 == 0) {
                        var_v1_2 = (u8 *)temp_s1 + (var_s4 * 4);
                        var_s4 += 1;
                        var_a0 = FIELD(((u8 *)temp_s0 + (FIELD(((u8 *)temp_s2 + (D_00306590.unk1C * 2)), u16, 0x9A0) * 2)), u16, 0xDB4);
                        goto block_30;
                    }
                    var_a2_2 = 0;
                    var_a1_2 = 0;
                    temp_v1_2 = (u8 *)temp_s2 + (D_00306590.unk1C * 2);
                    while (var_a1_2 < var_s4) {
                        if (FIELD(((u8 *)temp_s1 + (var_a1_2 * 4)), s32, 0x180) == FIELD(((u8 *)temp_s0 + (FIELD(temp_v1_2, u16, 0x9A0) * 2)), u16, 0xDB4)) {
                            var_a2_2 = 1;
                        }
                        var_a1_2 += 1;
                    }
                    if (var_a2_2 == 0) {
                        var_v1_2 = (u8 *)temp_s1 + (var_s4 * 4);
                        var_s4 += 1;
                        var_a0 = FIELD(((u8 *)temp_s0 + (FIELD(temp_v1_2, u16, 0x9A0) * 2)), u16, 0xDB4);
block_30:
                        FIELD(var_v1_2, s32, 0x180) = (s32)var_a0;
                    }
                }
            }
        }
        var_s6 += 1;
        var_s3 = (EnemySet *)((u8 *)var_s3 + 0x60);
    }
    *temp_fp = FIELD(((u8 *)temp_s7 + (D_00306590.unk1C * 2)), u16, 0);
}


void func_001B2590(void *obj) {
    u16 temp_s2;

    u32 var_s0;

    temp_s2 = FIELD(FIELD(obj, u8 *, 0x34), u16, 0x816);
    var_s0 = 0;
    while (var_s0 < temp_s2) {
        func_001B2400(FIELD((FIELD(obj, u8 *, 0x34) + (var_s0 * 4)), u32, 0x820), 20.0f);
        var_s0 += 1;
    }
}


void func_001B2870(s8 *fmt, s64 arg1, s64 arg2, s64 arg3, s64 arg4, s64 arg5, s64 arg6, s64 arg7, ...) {
    s64 sp48;
    s64 sp40;
    s64 sp38;
    s64 sp30;
    s64 sp28;
    s64 sp20;

    s64 sp18;

    sp18 = arg1;
    sp20 = arg2;
    sp28 = arg3;
    sp30 = arg4;
    sp38 = arg5;
    sp40 = arg6;
    sp48 = arg7;
}


void func_001B3DB0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_s4;
    s32 var_a1;
    s32 var_s0;
    s32 var_s3;
    s32 var_v1;
    u32 *var_a3;
    u32 temp_a0_2;
    u32 var_a0;
    u32 var_s3_2;
    u8 temp_v1;
    u8 *temp_a0;
    u8 *temp_v0;

    u8 *var_a2;

    memset((u8 *)&D_0029CD80, 0, 0xA8);
    D_0029CD84 = arg0;
    var_v1 = 0;
    D_0029CE1C = 0x48170;
    temp_v0 = D_00216A80 + (D_0029CD84 * 0x34);
    D_0029CD88 = FIELD(temp_v0, s32, 0);
    D_0029CD8C = FIELD(temp_v0, s32, 4);
    D_0029CD90 = FIELD(temp_v0, s32, 8);
    D_0029CD94 = FIELD(temp_v0, s32, 0xC);
    D_0029CD98 = FIELD(temp_v0, s32, 0x10);
    D_0029CD9C = FIELD(temp_v0, s32, 0x1C);
    D_0029CDA0 = FIELD(temp_v0, s32, 0x20);
    D_0029CDA4 = FIELD(temp_v0, s32, 0x18);
    D_0029CDE0 = arg2;
    D_0029CDA8 = arg1;
    var_s3 = (arg1 + FIELD(temp_v0, s32, 0x24) + 0x3F) & ~0x3F;
    do {
        temp_a0 = (u8 *)&D_0029CD80 + (var_v1 * 4);
        var_v1 += 1;
        FIELD(temp_a0, s32, 0x2C) = var_s3;
        var_s3 = (var_s3 + (D_0029CD80.uploadBytes * D_0029CD80.maxGlyphs) + 0x3F) & ~0x3F;
    } while (var_v1 < 2);
    D_0029CD80.clut = (u32 *) var_s3;
    var_a2 = FIELD(temp_v0, u8 *, 0x14);
    var_a3 = D_0029CD80.clut;
    var_a0 = 0;
    while (var_a0 < (u32)D_0029CD80.cluts) {
        var_a1 = 0;
        do {
            var_a1 += 1;
            FIELD(var_a3, u8, 3) = (u8)FIELD(var_a2, u8, 0);
            temp_v1 = FIELD(var_a2, u8, 1);
            FIELD(var_a3, u8, 2) = temp_v1;
            var_a2 = (u8 *)((u8 *)var_a2 + 2);
            FIELD(var_a3, u8, 1) = temp_v1;
            FIELD(var_a3, u8, 0) = temp_v1;
            var_a3 = (u32 *)((u8 *)var_a3 + 4);
        } while (var_a1 < 0x10);
        var_a0 += 1;
    }
    var_s3_2 = var_s3 + (D_0029CD80.cluts << 6);
    var_s0 = 0;
    D_0029CD80.tbp = arg3;
    D_0029CD80.cbp = arg3 + 2;
    temp_s4 = ((D_0029CD80.cluts * 0x90) + 0x8F + (D_0029CD80.maxGlyphs * 0x120)) & ~0x3F;
    do {
        temp_a0_2 = var_s3_2;
        D_0029CD80.head[var_s0] = var_s3_2;
        var_s3_2 += temp_s4;
        D_0029CD80.buf[var_s0] = func_001B5860((DrawList *)&D_0029CD80, func_001B55A0((u32 *) temp_a0_2, D_0029CD80.glyphSize));
        var_s0 += 1;
    } while (var_s0 < 2);
    D_0029CD80.cur = 0;
    D_0029CD80.ptr = D_0029CD80.buf[0];
    D_0029CD80.unk5C = var_s3_2 - (s32)D_0029CD80.font;
    D_0029CD80.size = (u32)D_0029CD80.glyphSize;
    D_0029CD80.x = 0;
    D_0029CD80.y = 0;
    D_0029CD80.z = -2;
    D_0029CD80.clutIndex = 0;
    D_0029CD80.color = 0x80808080;
    D_0029CD80.unk88 = 0;
    func_001B4390(0);
}


s32 F2_func_001B6350(u8 *arg0) {
    u8 frame[0x60];
    s32 var_a0;
    s32 var_a2;
    s32 var_s3;
    s32 var_v0_3;
    u32 temp_v0;
    u8 *temp_v1;
    u8 *temp_v0_2;
    u8 *var_v0;

    u8 *var_v0_2;

    if (D_0029CD88 != 2) {
        return F2_func_001B6220(arg0);
    }
    FIELD(frame, u8 *, 0x5C) = arg0;
    var_s3 = 0;
loop_3:
    temp_v0 = func_001B52A0((u8 **)(frame + 0x5C));
    if (temp_v0 != 0) {
        if (temp_v0 != 0xA) {
            if (D_0029CD80.unicode == 0) {
                if ((s32)temp_v0 < 0x10) {
                    var_s3 += 2;
                } else if ((s32)temp_v0 < 0x80) {
                    if (temp_v0 == 0x3C) {
                        var_a2 = 1;
                        FIELD(frame, s8, 0x50) = (s8)temp_v0;
loop_17:
                        if (var_a2 >= 4) {
                            goto block_18;
                        }
                        var_v0 = (u8 *)(var_a2 + (s32)frame);
                        if (FIELD((frame + 0x5C + var_a2), u8, -1) != 0) {
                            if ((((s32)temp_v0 < 0x80) || ((s32)temp_v0 >= 0xA0)) && (((s32)temp_v0 < 0xE0) || ((s32)temp_v0 >= 0x100))) {
                                FIELD((var_a2 + (s32)frame), u8, 0x50) = (u8)FIELD((frame + 0x5C + var_a2), u8, -1);
                                var_a2 += 1;
                                goto loop_17;
                            }
block_18:
                            var_v0 = (u8 *)(var_a2 + (s32)frame);
                        }
                        FIELD(var_v0, s8, 0x50) = 0;
                        if (FIELD(frame, s8, 0x52) != 0) {
                            FIELD(frame, s8, 0x52) = 0x20;
                        }
                        if (strcmp((const char *)(frame + 0x50), D_00231CB8) == 0) {
                            FIELD(frame, u8 *, 0x5C) += 3;
                        } else if (strcmp((const char *)(frame + 0x50), D_00231CC0) == 0) {
                            FIELD(frame, u8 *, 0x5C) += 3;
                        } else {
                            goto block_25;
                        }
                    } else {
block_25:
                        var_s3 += 1;
                    }
                } else {
                    goto block_40;
                }
            } else if (((s32)temp_v0 < 0x80) && (temp_v0 == 0x3C)) {
                var_a0 = 1;
                FIELD(frame, s8, 0x50) = (s8)temp_v0;
loop_31:
                if (var_a0 >= 4) {
                    var_v0_2 = (u8 *)(var_a0 + (s32)frame);
                } else {
                    var_v0_2 = (u8 *)(var_a0 + (s32)frame);
                    if (FIELD((frame + 0x5C + var_a0), u8, -1) != 0) {
                        temp_v0_2 = (u8 *)(var_a0 + (s32)frame);
                        temp_v1 = &FIELD(frame + 0x5C + var_a0, u8, -1);
                        var_a0 += 1;
                        FIELD(temp_v0_2, u8, 0x50) = (u8) *temp_v1;
                        goto loop_31;
                    }
                }
                FIELD(var_v0_2, s8, 0x50) = 0;
                if (FIELD(frame, s8, 0x52) != 0) {
                    FIELD(frame, s8, 0x52) = 0x20;
                }
                if (strcmp((const char *)(frame + 0x50), D_00231CB8) == 0) {
                    FIELD(frame, u8 *, 0x5C) += 3;
                } else if (strcmp((const char *)(frame + 0x50), D_00231CC0) == 0) {
                    FIELD(frame, u8 *, 0x5C) += 3;
                } else {
                    goto block_39;
                }
            } else {
block_39:
block_40:
                if (func_001B5440((DrawList *)&D_0029CD80, func_001B53D0((DrawList *)&D_0029CD80, temp_v0)) == 0) {
                    var_v0_3 = 2;
                } else {
                    var_v0_3 = 1;
                }
                var_s3 += var_v0_3;
            }
        }
        goto loop_3;
    }
    return var_s3;
}


void func_001B5FB0(s8 *s) {
    s32 temp_s3;
    s32 var_s1;
    s32 var_v0;
    s8 *var_s4;
    u32 *var_s2;
    u32 temp_v0;
    u8 temp_a0;

    u8 temp_v1;

    var_s4 = s;
    if ((D_00306590.unk16 != 0) || (D_00306590.unk2A != 0)) {
        if (D_0029CD80.unk0 != 0) {
            func_001AE9C0(0x5F, 5);
            func_001AE9C0(0x60, 0);
            if (D_0029CD80.unkA0 != 0) {
                func_001AE9C0(0x6C, 1);
            } else {
                func_001AE9C0(0x6C, 0);
            }
            func_001B47A0((u8 *) var_s4);
            return;
        }
        temp_s3 = D_0029CD80.x;
        var_s2 = D_0029CD80.ptr;
loop_8:
        temp_a0 = (u8) *var_s4;
        var_s4 += 1;
        if (temp_a0 != 0) {
            if (temp_a0 == 0xA) {
                D_0029CD80.x = temp_s3;
                D_0029CD80.y += D_0029CD80.size;
                goto loop_8;
            }
            if (((temp_a0 >= 0x80) && (temp_a0 < 0xA0)) || ((temp_a0 >= 0xE0) && (temp_a0 < 0x100))) {
                temp_v1 = (u8) *var_s4;
                var_s4 += 1;
                if (temp_v1 != 0) {
                    var_s1 = 0;
                    var_v0 = (temp_a0 << 8) | temp_v1;
                    goto block_18;
                }
            } else {
                var_v0 = func_001B5160(temp_a0 & 0xFF, D_0029CD80.encoding);
                var_s1 = 1;
block_18:
                temp_v0 = func_001B50D0((u32)var_v0, D_0029CD80.encoding);
                if (temp_v0 < (u32)D_0029CD80.glyphs) {
                    if ((u32)D_0029CD80.count < (u32)D_0029CD80.maxGlyphs) {
                        var_s2 = func_001B58E0((DrawList *)&D_0029CD80, var_s2, func_001B4960((DrawList *)&D_0029CD80, (s32)temp_v0), var_s1);
                        D_0029CD80.count += 1;
                        D_0029CD80.x += (u32)D_0029CD80.size >> var_s1;
                        goto loop_8;
                    }
                } else {
                    D_0029CD80.x += (u32)D_0029CD80.size >> var_s1;
                    goto loop_8;
                }
            }
        }
        D_0029CD80.ptr = var_s2;
    }
}


void F2_func_001B82A0(s32 arg0) {
    s32 temp_v0;

    s32 var_a1;

    if ((FIELD((u8 *)&D_0048AC10, s32, 0) & 0x40000) && ((D_00306590.unk1A == 0x1B) || (D_00306590.unk1A == 0x1D) || (D_00306590.unk1A == 0x1E))) {
        var_a1 = 0x51;
        if (arg0 == 0) {
            var_a1 = 0x50;
        }
    } else {
        var_a1 = 1;
        if (arg0 == 0) {
            var_a1 = 0;
        }
        temp_v0 = D_0048BF60.unk1D * 0x1100;
        if ((100.0f * ((f32)FIELD(((u8 *)&D_00476DD0->unk544 + temp_v0), s16, 0) / (f32)FIELD(((u8 *)&D_00476DD0->unk546 + temp_v0), s16, 0))) < 40.0f) {
            var_a1 += 2;
        }
    }
    func_001B70B0(NULL, var_a1);
}


void func_001B89B0(void) {
    D_0048BF60.unkA1[0] = 0;
    D_0048BF60.unkA1[1] = 0;
    D_0048BF60.unkA1[2] = 0;
    D_0048BF60.unkA1[3] = 0;
    D_0048BF60.unkA1[4] = 0;
}


s32 func_001B89E0(s32 a0, s32 a1) {
    s16 temp_a0;

    u8 *temp_s0;

    if (a0 < 0) {
        func_001AC210();
        func_001AD470();
    } else {
        temp_s0 = (u8 *)(F2_D_00564900[a0] + (a1 * 4));
        func_001AC210();
        func_001AD470();
        temp_a0 = FIELD(temp_s0, s16, 0);
        switch (temp_a0) {
        case 1:
            func_001B6EF0((s32)FIELD(temp_s0, s16, 2));
            break;
        case 3:
            func_001ACCC0(0, (s32)FIELD(temp_s0, s16, 2), 0);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 0xA:
        case 0xB:
            if ((D_0048BF60.unkA1[0] == 0) || (D_0048BF60.unkA1[0] != (temp_a0 - 3))) {
                func_001B8AC0(0, temp_a0 - 4);
            }
            func_001ACCC0(1, (s32)FIELD(temp_s0, s16, 2), 5);
            break;
        }
    }
    return 0;
}


void func_001B8E60(s32 arg1, s32 a1) {
    if ((FIELD(D_002F87D0, u8, 0) != 0) && (a1 < 9)) {
        FIELD(D_002F87D0, s32, 0x10) = (s32)D_00217220[a1];
        FIELD(D_002F87D0, s16, 0xE) = 0;
        FIELD(D_002F87D0, s16, 0xC) = 1;
        FIELD(D_002F87D0, s8, 1) = 1;
    }
}


void func_001BB6F0(void) {
    u8 frame[0x130];
    s32 temp_v0;
    s32 temp_v0_2;
    s8 *temp_a1;

    u8 *var_s0;

    var_s0 = D_00217390;
    if (func_001BC720(1) >= 0) {
        D_0023BBB4 = 1;
    }
loop_10:
    temp_a1 = FIELD(var_s0, s8 *, 0);
    if (temp_a1 != NULL) {
        func_001BC780((char *)(frame + 0x30), (const char *)temp_a1);
        do {
            temp_v0 = sceOpen((const char *)(frame + 0x30), 1, 0);
        } while (temp_v0 < 0);
        FIELD(var_s0, s32, 4) = sceLseek(temp_v0, 0, 2);
        sceClose(temp_v0);
        if (D_0023BBB4 == 1) {
            func_001BC7C0((char *)(frame + 0x30), (const char *)FIELD(var_s0, s8 *, 0));
            temp_v0_2 = sceOpen((const char *)(frame + 0x30), 1, 0);
            if (temp_v0_2 >= 0) {
                FIELD(var_s0, s32, 8) = sceLseek(temp_v0_2, 0, 2);
                sceClose(temp_v0_2);
            }
            if (FIELD(var_s0, s32, 8) != FIELD(var_s0, s32, 4)) {
                D_0023BBB4 = 2;
            }
        }
        var_s0 += 0xC;
        goto loop_10;
    }
    if (D_0023BBB4 != 0) {
        func_001BC770();
    }
}


s32 func_001BBCC0(f32 *arg0) {
    s32 temp_s1;

    temp_s1 = D_0023BBBC;
    if (temp_s1 == 0) {
        return -1;
    }
    ((s16 (*)(s32)) D_00217420[FIELD(temp_s1, s32, 0)])(temp_s1);
    *arg0 = FIELD(temp_s1, f32, 0x38);
    return FIELD(temp_s1, s32, 8);
}


void func_001BBD60(s32 *arg0) {
    s32 temp_v0;

    temp_v0 = func_001BC6F0();
    if ((temp_v0 != -2) && (temp_v0 != 0)) {
        func_001BBD30(arg0, temp_v0);
        return;
    }
    *arg0 += 1;
}


void func_001BBDC0(u8 *arg0) {
    s32 temp_v0;
    s32 var_a2;
    s32 var_v1;
    s8 *var_a3;
    s8 temp_a1;

    u8 *var_a4;

    temp_v0 = func_001BB800();
    if (temp_v0 != 0) {
        func_001BBD30(arg0, temp_v0);
        return;
    }
    D_0023BBC8 = 0;
    var_a4 = D_002173B0;
loop_3:
    var_a3 = FIELD(var_a4, s8 *, 0);
    var_a4 += 4;
    if (var_a3 == NULL) {
        FIELD(arg0, s32, 8) = -3;
        return;
    }
    var_a2 = 0;
loop_6:
    temp_a1 = *var_a3;
    var_a3 += 1;
    if (temp_a1 >= 0) {
        var_v1 = var_a2 - 1;
        if ((u32)FIELD((D_00306690 + (var_a2 << 5)), u32, 8) >= (u32)temp_a1) {
            var_a2 += 1;
            goto loop_6;
        }
    } else {
        var_v1 = var_a2 - 1;
    }
    D_0023BBC4 = var_v1;
    if (temp_a1 >= 0) {
        D_0023BBC8 += 1;
        goto loop_3;
    }
    FIELD(arg0, s32, 0) = (s32)(FIELD(arg0, s32, 0) + 1);
}


void func_001BBE80(u8 *arg0) {
    u8 frame[0x140];
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;

    s32 temp_v1;

    func_001BC780((char *)(frame + 0x40), (const char *)D_00239FD8);
    temp_v0 = sceOpen((const char *)(frame + 0x40), 1, 0);
    if (temp_v0 >= 0) {
        temp_s1 = sceLseek(temp_v0, 0, 2);
        sceLseek(temp_v0, 0, 0);
        sceRead(temp_v0, (void *)FIELD(arg0, s32, 0xC), temp_s1);
        sceClose(temp_v0);
        temp_v1 = temp_s1 + 0x3F;
        FIELD(arg0, s32, 0x30) = temp_s1;
        FIELD(arg0, s32, 0x3C) = (s32)(FIELD(arg0, s32, 0xC) + (((temp_v1 < 0) ? (s32)(temp_v1 + 0x3F) >> 6 : temp_v1 >> 6) << 6));
        func_001BC780((char *)(frame + 0x40), (const char *)D_00239FDC);
        temp_v0_2 = sceOpen((const char *)(frame + 0x40), 1, 0);
        if (temp_v0_2 < 0) {
            func_001BBD30(arg0, temp_v0_2);
            return;
        }
        temp_s2 = sceLseek(temp_v0_2, 0, 2);
        sceLseek(temp_v0_2, 0, 0);
        sceRead(temp_v0_2, (void *)FIELD(arg0, s32, 0x3C), temp_s2);
        sceClose(temp_v0_2);
        FIELD(arg0, s32, 0x40) = temp_s2;
        FIELD(arg0, s32, 0) = (s32)(FIELD(arg0, s32, 0) + 1);
    }
}


void func_001BC130(u8 *arg0) {
    u8 frame[0x130];

    s32 temp_v0;

    func_001BC7D0((s8 *)(frame + 0x30), (s32)D_002321B0, 0x1234);
    temp_v0 = func_00119C00(D_00232188, (u8 *) (frame + 0x30), (s32)((u8 *)(u8 *)arg0 + 0x10), 4);
    if (temp_v0 < 0) {
        goto block_2;
    }
    if (func_001BC720(0) >= 0) {
        FIELD(arg0, s32, 0) = (s32)(FIELD(arg0, s32, 0) + 1);
        FIELD(arg0, s32, 4) = 0;
        FIELD(arg0, s32, 0x24) = 0;
        FIELD(arg0, s32, 0x28) = 0;
        FIELD(arg0, s32, 0x2C) = 0;
        FIELD(arg0, s32, 0x34) = 0;
        FIELD(arg0, s32, 0x38) = 0;
        return;
    }
block_2:
    func_001BBD30(arg0, temp_v0);
}


void func_001BC1E0(u8 *arg0) {
    u8 frame[0xF0];
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_v0;
    s32 var_a1;
    s32 var_s4;
    u8 *temp_s0;

    u8 *var_s0;

    strcpy((char *)(frame + 0x70), (const char *)D_002321D8);
    var_a1 = func_00119A30((u8 *) (frame + 0x70), 0x1FF);
    if (var_a1 < 0) {
        goto block_1;
    }
    temp_s0 = FIELD(arg0, u8 *, 0x3C);
    var_s4 = 0;
    temp_s3 = FIELD(temp_s0, s32, 4);
    var_s0 = (u8 *)temp_s0 + 8;
loop_5:
    if (var_s4 >= temp_s3) {
        FIELD(arg0, s32, 0) = (s32)(FIELD(arg0, s32, 0) + 1);
        return;
    }
    temp_s2 = FIELD(var_s0, s32, 0);
    temp_s1 = FIELD(var_s0, s32, 4);
    var_s0 = (u8 *)((u8 *)var_s0 + 8);
    func_001BC7C0((char *)(frame + 0x70), (const char *)((s8 *) D_00217408[var_s4]));
    temp_v0 = sceOpen((const char *)(frame + 0x70), 0x602, 0x1B6);
    var_a1 = temp_v0;
    if (temp_v0 >= 0) {
        FIELD(arg0, s32, 0x2C) = var_a1;
        sceWrite(FIELD(arg0, s32, 0x2C), FIELD(arg0, u8 *, 0x3C) + temp_s2, temp_s1);
        sceClose(FIELD(arg0, s32, 0x2C));
        var_s4 += 1;
        goto loop_5;
    }
block_1:
    func_001BBD30(arg0, var_a1);
}


void func_001BC2F0(u8 *arg0) {
    u8 frame[0x140];
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a3;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_a2;
    s8 **temp_s0;
    u8 *temp_s0_2;

    switch (FIELD(arg0, s32, 4)) {
    case 0:
        temp_s0 = (s8 **)(FIELD(arg0, s32, 0x18) + (FIELD(arg0, s32, 0x24) * 0xC));
        func_001BC780((char *)(frame + 0x40), (const char *)(*temp_s0));
        temp_v0 = sceOpen((const char *)(frame + 0x40), 1, 0);
        var_a2 = temp_v0;
        if (temp_v0 < 0) {
            func_001BBD30(arg0, var_a2);
            return;
        }
        FIELD(arg0, s32, 0x28) = var_a2;
        func_001BC7C0((char *)(frame + 0x40), (const char *)(*temp_s0));
        temp_v0_2 = sceOpen((const char *)(frame + 0x40), 0x602, 0x1B6);
        var_a2 = temp_v0_2;
        if (temp_v0_2 >= 0) {
            FIELD(arg0, s32, 0x2C) = var_a2;
            FIELD(arg0, s32, 4) = (s32)(FIELD(arg0, s32, 4) + 1);
            FIELD(arg0, s32, 0x30) = 0;
            return;
        }
        func_001BBD30(arg0, var_a2);
        break;
    case 1:
        temp_a3 = FIELD(arg0, s32, 0x24);
        temp_s0_2 = (u8 *)(FIELD(arg0, s32, 0x18) + (temp_a3 * 0xC));
        temp_v0_3 = sceRead(FIELD(arg0, s32, 0x28), (void *)FIELD(arg0, s32, 0xC), FIELD(arg0, s32, 0x14));
        var_a2 = temp_v0_3;
        if (temp_v0_3 >= 0) {
            temp_s2 = var_a2;
            temp_v0_4 = sceWrite(FIELD(arg0, s32, 0x2C), FIELD(arg0, u8 *, 0xC), var_a2);
            var_a2 = temp_v0_4;
            if (temp_v0_4 >= 0) {
                FIELD(arg0, s32, 0x30) += temp_s2;
                FIELD(arg0, s32, 0x34) += temp_s2;
                FIELD(arg0, f32, 0x38) = (f32)(100.0f * ((f32)FIELD(arg0, s32, 0x34) / (f32)(FIELD(arg0, s32, 0x20) << 9)));
                temp_a0_2 = FIELD(temp_s0_2, s32, 4);
                if (FIELD(arg0, s32, 0x30) >= temp_a0_2) {
                    FIELD(temp_s0_2, s32, 8) = temp_a0_2;
                    temp_a0_3 = FIELD(arg0, s32, 0x10);
                    FIELD(arg0, s32, 0x34) = (s32)(temp_a0_3 * ((s32)((FIELD(arg0, s32, 0x34) + temp_a0_3) - 1) / temp_a0_3));
                    FIELD(arg0, s32, 4) = (s32)(FIELD(arg0, s32, 4) + 1);
                    return;
                }
                return;
            }
        }
        func_001BBD30(arg0, var_a2);
        break;
    case 2:
        sceClose(FIELD(arg0, s32, 0x28));
        sceClose(FIELD(arg0, s32, 0x2C));
        FIELD(arg0, s32, 0x28) = 0;
        FIELD(arg0, s32, 0x2C) = 0;
        temp_a0_4 = FIELD(arg0, s32, 0x24) + 1;
        FIELD(arg0, s32, 0x24) = temp_a0_4;
        if (temp_a0_4 < FIELD(arg0, s32, 0x1C)) {
            FIELD(arg0, s32, 4) = 0;
            return;
        }
        temp_v0_5 = func_001BC770();
        var_a2 = temp_v0_5;
        if (temp_v0_5 >= 0) {
            FIELD(arg0, s32, 0) = (s32)(FIELD(arg0, s32, 0) + 1);
        } else {
            func_001BBD30(arg0, var_a2);
        }
        break;
    }
}


void func_001BC510(u8 *arg0) {
    D_0023BBB4 = 1;
    FIELD(arg0, s32, 8) = 0;
    FIELD(arg0, s32, 0x38) = 0x42C80000;
}


void func_001BC530(void) {
    s32 temp_a0;
    s32 temp_a0_2;

    s32 temp_s0;

    temp_s0 = D_0023BBBC;
    D_0023BBB4 = 2;
    if (temp_s0 != 0) {
        temp_a0 = FIELD(temp_s0, s32, 0x28);
        if (temp_a0 != 0) {
            sceClose(temp_a0);
        }
        temp_a0_2 = FIELD(temp_s0, s32, 0x2C);
        if (temp_a0_2 != 0) {
            sceClose(temp_a0_2);
        }
        func_001BC770();
        func_001BC5A0();
    }
}


void func_001BC600(s32 install) {
    u8 var_v1;

    if (D_00239FE0 == 0) {
        if (D_0023BBB4 == 1) {
            if (D_0023BBB8 != install) {
                if (install == 0) {
                    if (func_001BC770() >= 0) {
                        func_001A7F90(NULL, (s8 *) D_002321E8);
                        goto block_8;
                    }
                } else if (func_001BC720(1) >= 0) {
                    func_001A7F90((s8 *) D_002321F0, (s8 *) D_002321F8);
block_8:
                    func_001A8BD0();
                    D_0023BBB8 = install;
                    D_00306647 = (u8)install;
                    if (install == 0) {
                        var_v1 = 3;
                    } else {
                        var_v1 = 2;
                    }
                    D_00306590.unk10[1] = var_v1;
                }
            }
        } else {
            D_00306590.unk10[1] = 1;
            goto block_14;
        }
    } else {
        D_00306590.unk10[1] = 0;
block_14:
        D_00306647 = 0;
    }
}


void func_001BF860(void) {
    s32 var_s1;

    var_s1 = 0;
    while (var_s1 < D_00308D80.ports) {
        func_00180B68(D_0023BBD8[var_s1]);
        var_s1 += 1;
    }
    func_00180A10();
}


s8 *func_001C02F0(s32 arg0) {
    if (*D_0030664C == 0) {
        return NULL;
    }
    func_001BFFB0((char *)(*D_0030664C + (arg0 * 0x108) + 4), (char *)D_00308E30);
    return (s8 *) D_00308E30;
}


void func_001B6310(u8 *arg0, u8 *arg1) {
    u8 temp_a2;
    u8 temp_a3;
    u8 *temp_a2_2;
    u8 *var_a0;

    u8 *var_a1;

    var_a0 = arg0;
    var_a1 = arg1;
loop_8:
    temp_a2 = FIELD(var_a0, u8, 0);
    if (temp_a2 != 0) {
        temp_a3 = FIELD(var_a0, u8, 0);
        if ((((s32)temp_a3 >= 0x80) && ((s32)temp_a3 < 0xA0)) || (((s32)temp_a3 >= 0xE0) && ((s32)temp_a3 < 0x100))) {
            FIELD(var_a1, u8, 0) = temp_a2;
            FIELD(var_a1, u8, 1) = (u8)FIELD(var_a0, u8, 1);
            var_a0 = (u8 *)((u8 *)var_a0 + 2);
        } else {
            var_a0 = (u8 *)((u8 *)var_a0 + 1);
            temp_a2_2 = (u8 *)(D_00239F84 + (temp_a2 * 2));
            FIELD(var_a1, u8, 0) = (u8)FIELD(temp_a2_2, u8, 0);
            FIELD(var_a1, u8, 1) = (u8)FIELD(temp_a2_2, u8, 1);
        }
        var_a1 = (u8 *)((u8 *)var_a1 + 2);
        goto loop_8;
    }
    FIELD(var_a1, u8, 0) = 0;
}


void func_001C07C0(u32 *msg, s32 x, s32 y) {
    u8 frame[0x150];
    s32 var_s0;
    s8 *temp_v0;
    s8 *temp_v0_2;
    s8 *var_s4;
    u32 *var_s2;

    u32 temp_a1;

    var_s2 = msg;
    var_s0 = y;
    func_001B4300(0x14);
    func_001B4370(0);
    func_001B4380(0x80808080);
loop_10:
    temp_a1 = *var_s2;
    var_s2 = (u32 *)((u8 *)var_s2 + 4);
    if (temp_a1 != 0) {
        var_s4 = (s8 *)(frame + 0xA0);
        FIELD(frame, s8, 0xF0) = 0;
        strcpy((char *)var_s4, (const char *)temp_a1);
loop_2:
        temp_v0 = (s8 *)(strstr((const char *)var_s4, (const char *)D_00234A88));
        if (temp_v0 != NULL) {
            *temp_v0 = 0;
            strcat((char *)(frame + 0xF0), (const char *)var_s4);
            strcat((char *)(frame + 0xF0), (const char *)D_00234A90);
            var_s4 = temp_v0 + 2;
            if (D_00306590.unk3 == 0) {
                sprintf((char *)(frame + 0x70), (const char *)D_00234A98, 0x480);
                func_001B6310((frame + 0x70), (frame + 0x140));
            } else {
                sprintf((char *)(frame + 0x140), (const char *)D_00234A98, 0x480);
            }
            strcat((char *)(frame + 0xF0), (const char *)(frame + 0x140));
            strcat((char *)(frame + 0xF0), (const char *)D_00234AA0);
            goto loop_2;
        }
        temp_v0_2 = (s8 *)(strstr((const char *)var_s4, (const char *)D_00234AA8));
        if (temp_v0_2 != NULL) {
            *temp_v0_2 = 0;
            goto loop_2;
        }
        strcat((char *)(frame + 0xF0), (const char *)var_s4);
        func_001C0340(x, var_s0, (char *)(frame + 0xF0), 0);
        var_s0 += 0x14;
        goto loop_10;
    }
}


s32 func_001CE100(s8 *arg0, s8 *arg1, s8 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6, s8 *arg7) {
    s16 temp_v0_2;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 temp_v0;
    s8 temp_v1;
    s8 var_v0;
    u8 var_v1;
    u8 var_v1_2;
    u8 var_v1_3;
    u8 var_v1_4;
    u8 var_v1_5;

    u8 var_v1_6;

    if (func_001CD440() < 0) {
        *arg7 = -0x51;
        *arg0 = 2;
        *arg1 = 0;
        *arg2 = 0;
        *arg3 = 0;
        *arg4 = 0;
        *arg5 = 0;
        *arg6 = 0;
        return 0;
    }
    var_v1 = D_0031F86C;
    if ((s32)FIELD(&D_0031F86D, u8, 0) < (s32)var_v1) {
        var_v1 = FIELD(&D_0031F86D, u8, 0) + 1;
    }
    FIELD(&D_0031F86D, u8, 0) = var_v1;
    temp_v1 = *arg1;
    switch (temp_v1) {
    case 0:
        *arg1 = temp_v1 + 1;
        *arg2 = 0;
        *arg3 = 0;
        *arg4 = 0;
        *arg5 = 0;
        *arg6 = 0;
        return 0;
    case 1:
        temp_v1_2 = *arg3;
        *arg3 = temp_v1_2 - 1;
        if (temp_v1_2 > 0) {
        default:
            return 0;
        }
        *arg3 = 0;
        FIELD(&D_0031F86D, u8, 1) = 0xA;
        D_0031F86C = 0;
        *arg1 += 1;
        return 0;
    case 2:
        D_0031F86C = 2;
        if (func_001C5580(FIELD(D_0023BC54, s32, 0), FIELD(D_0023BC54, s32, 4)) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        *arg1 += 1;
        return 0;
    case 3:
        D_0031F86C = 6;
        if (func_001C6490() < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        var_v0 = 0xA;
        if (D_0023BC38 != 0) {
            var_v0 = 0x14;
            if (D_0023BC38 == 1) {
                goto block_35;
            }
        } else {
block_35:
            *arg1 = var_v0;
        }
        return 0;
    case 0xA:
        FIELD(&D_0031F86D, u8, 1) = 0x14;
        if ((s32)D_0031F86C < 0xA) {
            D_0031F86C = 0xA;
        }
        FIELD(D_0023BC08, s32, 0) = D_0023BC20;
        D_0023BC0C = D_0023BC1C;
        if (func_001C64C0((s32 *) D_0023BC08) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        *arg1 += 1;
        return 0;
    case 0xB:
        if (func_001C6500((s32)D_0023BC28) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        *arg1 += 1;
        *arg3 = 0;
        return 0;
    case 0xC:
        if (*arg4 >= 0x1F) {
            *arg7 = -0x56;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        if (((s16) *arg3 % 30) == 0) {
            var_v1_2 = FIELD(&D_0031F86D, u8, 1);
            if ((s32)D_0031F86C < (s32)var_v1_2) {
                var_v1_2 = D_0031F86C + 1;
            }
            D_0031F86C = var_v1_2;
        }
        *arg3 += 1;
        if (func_001C6540() != 0) {
            FIELD(&D_0031F86D, u8, 1) = 0x46;
            if ((s32)D_0031F86C < 0x14) {
                D_0031F86C = 0x14;
            }
            *arg1 += 1;
            *arg3 = 0x96;
            *arg5 = 0;
            return 0;
        }
        if (*arg3 >= 0x1C3) {
            if (*arg5 >= 3) {
                *arg7 = -0x52;
                *arg0 = 2;
                *arg1 = 0;
                *arg2 = 0;
                *arg3 = 0;
                *arg4 = 0;
                *arg5 = 0;
                *arg6 = 0;
            } else {
                *arg1 = 0x63;
                *arg5 += 1;
            }
        }
        return 0;
    case 0xD:
        if (*arg4 >= 0x1F) {
            *arg7 = -0x56;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        if (((s16) *arg3 % 30) == 0) {
            var_v1_3 = FIELD(&D_0031F86D, u8, 1);
            if ((s32)D_0031F86C < (s32)var_v1_3) {
                var_v1_3 = D_0031F86C + 1;
            }
            D_0031F86C = var_v1_3;
        }
        temp_v1_3 = *arg3;
        *arg3 = temp_v1_3 - 1;
        if (temp_v1_3 > 0) {
            return 0;
        }
        *arg3 = 0;
        FIELD(&D_0031F86D, u8, 1) = 0x64;
        if ((s32)D_0031F86C < 0x46) {
            D_0031F86C = 0x46;
        }
        func_001CD2E0();
        if (func_001C6680(0, D_0023BC18) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        *arg1 = 0x1E;
        return 0;
    case 0x14:
        FIELD(&D_0031F86D, u8, 1) = 0x14;
        if ((s32)D_0031F86C < 0xB) {
            D_0031F86C = 0xB;
        }
        if (func_001C6500((s32)D_0023BC28) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        *arg1 += 1;
        *arg3 = 0;
        return 0;
    case 0x15:
        if (*arg4 >= 0x1F) {
            *arg7 = -0x56;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        if (((s16) *arg3 % 30) == 0) {
            var_v1_4 = FIELD(&D_0031F86D, u8, 1);
            if ((s32)D_0031F86C < (s32)var_v1_4) {
                var_v1_4 = D_0031F86C + 1;
            }
            D_0031F86C = var_v1_4;
        }
        *arg3 += 1;
        if (func_001C6540() != 0) {
            FIELD(&D_0031F86D, u8, 1) = 0x3C;
            if ((s32)D_0031F86C < 0x14) {
                D_0031F86C = 0x14;
            }
            *arg1 += 1;
            *arg3 = 0;
            return 0;
        }
        if (*arg3 >= 0x1C3) {
            if (*arg5 >= 3) {
                *arg7 = -0x52;
                *arg0 = 2;
                *arg1 = 0;
                *arg2 = 0;
                *arg3 = 0;
                *arg4 = 0;
                *arg5 = 0;
                *arg6 = 0;
            } else {
                *arg1 = 0x63;
                *arg5 += 1;
            }
        }
        return 0;
    case 0x16:
        if (func_001C6710() < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        if (func_001C6770(0, 5) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        *arg1 += 1;
        *arg3 = 0;
        return 0;
    case 0x17:
        if (*arg4 >= 0x1F) {
            func_001C6740();
            *arg7 = -0x56;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        if (((s16) *arg3 % 30) == 0) {
            var_v1_5 = FIELD(&D_0031F86D, u8, 1);
            if ((s32)D_0031F86C < (s32)var_v1_5) {
                var_v1_5 = D_0031F86C + 1;
            }
            D_0031F86C = var_v1_5;
        }
        *arg3 += 1;
        temp_v0 = func_001C67A0();
        if (temp_v0 < 0) {
            if (*arg5 >= 3) {
                func_001C6740();
                *arg7 = -0x54;
                *arg0 = 2;
                *arg1 = 0;
                *arg2 = 0;
                *arg3 = 0;
                *arg4 = 0;
                *arg5 = 0;
                *arg6 = 0;
            } else {
                func_001C6740();
                *arg1 = 0x63;
                *arg5 += 1;
            }
            return 0;
        }
        if (temp_v0 == 3) {
            FIELD(&D_0031F86D, u8, 1) = 0x46;
            if ((s32)D_0031F86C < 0x3C) {
                D_0031F86C = 0x3C;
            }
            func_001C67D0((s32 *) D_0023BC08);
            D_0023BC20 = FIELD(D_0023BC08, s32, 0);
            D_0023BC1C = D_0023BC0C;
            func_001C64C0((s32 *) D_0023BC08);
            *arg1 += 1;
            *arg3 = 0x5A;
        }
        return 0;
    case 0x18:
        if (((s16) *arg3 % 30) == 0) {
            var_v1_6 = FIELD(&D_0031F86D, u8, 1);
            if ((s32)D_0031F86C < (s32)var_v1_6) {
                var_v1_6 = D_0031F86C + 1;
            }
            D_0031F86C = var_v1_6;
        }
        temp_v0_2 = *arg3 - 1;
        *arg3 = temp_v0_2;
        if (temp_v0_2 > 0) {
            return 0;
        }
        *arg3 = 0;
        FIELD(&D_0031F86D, u8, 1) = 0x64;
        if ((s32)D_0031F86C < 0x46) {
            D_0031F86C = 0x46;
        }
        func_001CD2E0();
        if (func_001C6830((s32 *) D_0023BC08) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        D_0023BC18 = FIELD(D_0023BC08, s32, 0);
        if (func_001C6680(0, D_0023BC18) < 0) {
            *arg7 = -0x52;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        *arg1 = 0x1E;
        return 0;
    case 0x1E:
        func_001C6570();
        FIELD(D_0023BC10, s32, 0) = 0;
        if ((func_001C65E0(D_0023BC10) < 0) || (FIELD(D_0023BC10, s32, 0) == 0)) {
            *arg7 = -0x53;
            *arg0 = 2;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 0;
        }
        FIELD(&D_0031F86D, u8, 1) = 0x64;
        D_0031F86C = 0x64;
        *arg1 += 1;
        *arg2 = 0;
        *arg3 = 0;
        *arg4 = 0;
        *arg5 = 0;
        *arg6 = 0;
        return 0;
    case 0x1F:
        if (FIELD(&D_0031F86D, u8, 0) == 0x64) {
            *arg0 = 0;
            *arg1 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 2;
        }
        return 0;
    case 0x63:
        *arg1 = temp_v1 + 1;
        *arg2 = 0;
        *arg3 = 0;
        return 0;
    case 0x64:
        if (func_001CEE40(arg2, arg3) != 0) {
            D_0031F86C = 0;
            FIELD(&D_0031F86D, u8, 1) = 0xA;
            *arg1 = 1;
            *arg2 = 0;
            *arg3 = 0x5A;
            *arg4 = 0;
            return 5;
        }
        return 0;
    }
}


s32 func_001CED40(s8 *arg0, s8 *arg1, s8 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 *arg6) {
    s8 temp_v1;

    u8 var_v1;

    var_v1 = D_0031F86C;
    if ((s32)D_0031F86D < (s32)var_v1) {
        var_v1 = D_0031F86D + 1;
    }
    D_0031F86D = var_v1;
    temp_v1 = *arg1;
    switch (temp_v1) {
    case 0:
        *arg1 = temp_v1 + 1;
        *arg2 = 0;
        *arg3 = 0;
        return 0;
    case 1:
        if (func_001CEE40(arg2, arg3) != 0) {
            *arg0 = 0;
            *arg1 = 0;
            *arg2 = 0;
            *arg3 = 0;
            *arg4 = 0;
            *arg5 = 0;
            *arg6 = 0;
            return 4;
        }
    default:
        return 0;
    }
}


void func_001CF5A0(u8 *arg0) {
    FIELD(arg0, s16, 2) = (s16)D_00320A34;
    func_001AE9C0(4, (u32)D_00320A34);
}


void func_001CF620(u16 id) {
    u8 frame[0x130];
    s32 temp_a2;
    s32 temp_a4;
    s32 temp_a4_2;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v0;
    s32 temp_v1;

    s32 temp_v1_2;

    D_0023BC70 = D_003209B0;
    FIELD(D_0023BC70, s32, 0x84) = (s32)D_0023BCB8;
    temp_s1 = D_00306590.unk4C;
    D_0023BC78 = temp_s1;
    memset((u8 *) D_0023BC78, 0, 0x64);
    temp_s0 = (temp_s1 + 0xA3) & ~0x3F;
    sprintf((char *)(frame + 0x30), (const char *)D_00234E60, id);
    temp_v0 = func_0018D530((s8 *)(frame + 0x30));
    func_001CFBB0((const char *)(frame + 0x30), (u8 *) temp_s0, 1, temp_v0);
    temp_a4 = (temp_s0 + temp_v0 + 0x3F) & ~0x3F;
    temp_v1 = (temp_a4 + 0x7F) & ~0x3F;
    FIELD(D_0023BC78, s32, 4) = temp_s0;
    FIELD(D_0023BC78, s32, 8) = (s32)(FIELD(temp_s0, s32, 4) - 8);
    FIELD(D_0023BC78, u32, 0xC) = (u32)FIELD(temp_s0, s16, 8);
    FIELD(D_0023BC78, u32, 0x10) = (u32)FIELD(temp_s0, s16, 0xA);
    FIELD(D_0023BC78, s32, 0x14) = (s32)FIELD(temp_s0, s32, 0xC);
    FIELD(D_0023BC78, s32, 0x18) = 0;
    FIELD(D_0023BC78, u32, 0x1C) = (u32)((u32)FIELD(D_0023BC78, u32, 0xC) >> 4);
    FIELD(D_0023BC78, u32, 0x20) = (u32)((u32)FIELD(D_0023BC78, u32, 0x10) >> 4);
    FIELD(D_0023BC78, s32, 0x28) = temp_a4;
    FIELD(D_0023BC78, s32, 0x2C) = temp_v1;
    FIELD(D_0023BC78, s32, 0) = 0;
    temp_a4_2 = FIELD(D_0023BC78, u32, 0xC) * FIELD(D_0023BC78, u32, 0x10) * 4;
    temp_v1_2 = (temp_v1 + temp_a4_2 + 0x3F) & ~0x3F;
    FIELD(D_0023BC78, s32, 0x30) = temp_v1_2;
    temp_a2 = (temp_v1_2 + temp_a4_2 + 0x3F) & ~0x3F;
    FIELD(D_0023BC78, s32, 0x34) = temp_a2;
    FIELD(D_0023BC78, s32, 0x3C) = (s32)((temp_a2 + temp_a4_2 + 0x3F) & ~0x3F);
    FIELD(D_003209B0, s32, 0) = 1;
}


u32 F2_func_001D6FE0(s32 arg0) {
    u8 frame[0x150];
    s32 temp_s2;
    s32 var_a0;
    s32 var_s0;
    s32 var_v1;
    u32 temp_a2;
    u32 temp_s3;
    u32 var_s1;
    u8 *var_a1;

    u8 *var_a1_2;

    var_s1 = 0;
    temp_s2 = D_00306590.unk4C;
    var_s0 = arg0;
    F2_D_0031386C = var_s0;
    if (func_001CFBB0((const char *)F2_D_002474D0, (u8 *) temp_s2, 1, 0) != 0) {
        var_a1 = (u8 *)(temp_s2 + 8);
        var_a0 = 0;
        while (var_a0 < (FIELD(temp_s2, s32, 4) - 1)) {
            var_a1 = (u8 *)((u8 *)var_a1 + 8);
            var_a0 += 1;
        }
        temp_s3 = FIELD(var_a1, u32, 4);
        var_s1 = temp_s3;
        memcpy((u8 *) var_s0, (const void *)(temp_s2 + FIELD(var_a1, s32, 0)), temp_s3);
        var_s0 = (temp_s3 + var_s0 + 0x3F) & ~0x3F;
    }
    F2_D_00313868[0] = (u32)var_s0;
    sprintf((char *)(frame + 0x50), (const char *)F2_D_00247500, D_00306590.unk1A);
    var_a1_2 = (u8 *)(temp_s2 + 8);
    if (func_001CFBB0((const char *)(frame + 0x50), (u8 *) temp_s2, 0x10001, 0) != 0) {
        var_v1 = 0;
        do {
            var_v1 += 1;
            var_a1_2 = (u8 *)((u8 *)var_a1_2 + 8);
        } while (var_v1 < 3);
        temp_a2 = FIELD(var_a1_2, u32, 4);
        var_s1 += temp_a2;
        memcpy((u8 *) var_s0, (const void *)(temp_s2 + FIELD(var_a1_2, s32, 0)), temp_a2);
    }
    return var_s1;
}


void F2_func_001D8A50(s32 arg0) {
    u8 frame[0xA0];
    s32 temp_a2;
    s32 temp_s0;
    s32 var_a3;

    s8 temp_a0;

    temp_a2 = arg0 & 0xFF;
    var_a3 = 0;
loop_3:
    temp_a0 = (s8)F2_D_00247710[var_a3];
    if (temp_a0 != -1) {
        if (temp_a2 != temp_a0) {
            var_a3 += 1;
            goto loop_3;
        }
    }
    if ((s8)F2_D_00247710[var_a3] != -1) {
        temp_s0 = D_00306590.unk4C;
        sprintf((char *)(frame + 0x20), (const char *)F2_D_00247720, temp_a2, var_a3);
        func_001D4B00((u16 *) temp_s0, &D_004948D0, func_001CFBB0((const char *)(frame + 0x20), (u8 *) temp_s0, 0x20001, 0), 0);
    }
}


void func_001D6CE0(void) {
    func_001D6D10(1);
}


void func_001D6D00(void) {
    func_001D6D10(3);
}


void F2_func_001DB2E0(void) {
    u8 frame[0xF0];
    DrawObjFull *temp_a0;
    DrawObjFull *temp_a0_2;
    s32 temp_v0;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 var_s2;
    s32 var_s4;
    s32 temp_v0_2;
    s32 temp_v0_5;
    u8 *temp_s2;
    u8 *temp_s2_2;
    u8 *var_s3;
    u8 *var_s3_2;
    s32 var_a5;
    s32 var_a5_2;

    temp_v0 = func_00685060();
    if (*D_0048AEA4 != temp_v0) {
        func_00685380();
        if (temp_v0 >= 0) {
            var_s4 = 0;
            var_s3 = D_00306590.speech + 0x6000;
            while (var_s4 < (s32) D_0023BE14) {
                temp_a0 = &D_00476DD0[var_s4];
                temp_v0_2 = temp_a0->unkBB4;
                if (temp_v0_2 != 0) {
                    if ((temp_v0_2 & 0xFFFF) == 0x5B) {
                        var_a5 = temp_a0->unkB98;
                    } else {
                        var_a5 = temp_a0->unkB98 + 9;
                    }
                } else {
                    var_a5 = temp_a0->unkB98;
                }
                if (D_00306590.unk17 == 0) {
                    sprintf((char *)(frame + 0x70), F2_D_00247B10, D_00306590.unk1A, D_00306590.unk1A, temp_v0, var_a5);
                } else {
                    sprintf((char *)(frame + 0x70), F2_D_00247B40, D_00306590.unk1A, temp_v0, var_a5, var_a5);
                }
                temp_v0_3 = func_001CFBB0((const char *)(frame + 0x70), var_s3, 0x10001, 0);
                if ((temp_v0_3 <= 0) || (temp_v0_3 >= 0x12801)) {
                    FIELD(&D_007194C0[temp_a0->unkB98], s8, 0xA34) = 0xFF;
                } else {
                    func_00684FC0(var_s3, 0, var_s4);
                }
                var_s4 += 1;
                var_s3 += 0x12800;
            }
            temp_s2 = D_00306590.speech + 0x6000;
            if (D_00306590.unk17 == 0) {
                sprintf((char *)(frame + 0x70), F2_D_00247B60, D_00306590.unk1A, D_00306590.unk1A, temp_v0);
            } else {
                sprintf((char *)(frame + 0x70), F2_D_00247B90, D_00306590.unk1A, temp_v0);
            }
            temp_v0_4 = func_001CFBB0((const char *)(frame + 0x70), temp_s2 + 0x4A000, 0x10001, 0);
            if ((temp_v0_4 > 0) && (temp_v0_4 < 0xC000)) {
                func_00684FC0(temp_s2 + 0x4A000, 0, 4);
            }
            var_s2 = 0;
            var_s3_2 = D_00306590.speech + 0x5C000;
            while (var_s2 < (s32) D_0023BE14) {
                temp_a0_2 = &D_00476DD0[var_s2];
                temp_v0_5 = temp_a0_2->unkBB4;
                if (temp_v0_5 != 0) {
                    if ((temp_v0_5 & 0xFFFF) == 0x5B) {
                        var_a5_2 = temp_a0_2->unkB98;
                    } else {
                        var_a5_2 = temp_a0_2->unkB98 + 9;
                    }
                } else {
                    var_a5_2 = temp_a0_2->unkB98;
                }
                if (D_00306590.unk17 == 0) {
                    sprintf((char *)(frame + 0x70), F2_D_00247BB0, D_00306590.unk1A, D_00306590.unk1A, temp_v0, var_a5_2);
                } else {
                    sprintf((char *)(frame + 0x70), F2_D_00247BE0, D_00306590.unk1A, temp_v0, var_a5_2, var_a5_2);
                }
                temp_v0_6 = func_001CFBB0((const char *)(frame + 0x70), var_s3_2, 0x10001, 0);
                if ((temp_v0_6 <= 0) || (temp_v0_6 >= 0x8001)) {
                    FIELD(&D_007194C0[temp_a0_2->unkB98], s8, 0xA34) = 0xFF;
                } else {
                    func_00684FC0(var_s3_2, 1, var_s2);
                }
                var_s2 += 1;
                var_s3_2 = var_s3_2 + 0x7FFF + 1;
            }
            temp_s2_2 = D_00306590.speech + 0x5C000;
            if (D_00306590.unk17 == 0) {
                sprintf((char *)(frame + 0x70), F2_D_00247C00, D_00306590.unk1A, D_00306590.unk1A, temp_v0);
            } else {
                sprintf((char *)(frame + 0x70), F2_D_00247C30, D_00306590.unk1A, temp_v0);
            }
            temp_v0_7 = func_001CFBB0((const char *)(frame + 0x70), temp_s2_2 + 0x20000, 0x10001, 0);
            if ((temp_v0_7 > 0) && (temp_v0_7 < 0x8000)) {
                func_00684FC0(temp_s2_2 + 0x20000, 1, 4);
            }
            D_0048AEA4[0] = (u8) temp_v0;
        }
    }
}


s32 func_001D8B30(void) {
    s32 var_a1;
    u8 *temp_a0;

    u8 *var_v0;

    var_a1 = 0;
    FIELD(D_00322818, s32, 0) = (s32)FIELD(D_003228C0, u8, 0);
    FIELD(D_00322818, s32, 4) = (s32)FIELD(D_003228C0, u8, 1);
    if (FIELD(D_003228C0, u8, 0) != 0) {
        var_v0 = D_003228C0;
        do {
            temp_a0 = (u8 *)(D_00322818 + 8 + var_a1);
            var_a1 += 1;
            *temp_a0 = FIELD(var_v0, u8, 2);
            var_v0 = &D_003228C0[var_a1];
        } while (var_a1 < FIELD(D_00322818, s32, 0));
    }
    return 0;
}


s32 func_001D9100(void) {
    s32 var_a1;
    s32 var_v1;
    u8 *var_a0;

    u8 temp_v0;

    var_a0 = D_003228C0;
    var_v1 = D_00322818;
    if (FIELD(D_003228C0, u8, 6) != 0) {
        return -1;
    }
    var_a1 = 6;
    do {
        temp_v0 = *var_a0;
        var_a1 -= 1;
        var_a0 += 1;
        FIELD(var_v1, u8, 0) = temp_v0;
        var_v1 += 1;
    } while (var_a1 >= 0);
    return 0;
}


s32 func_001D9150(void) {
    return ((D_003228C1 ^ D_00322881) == 0) ? 0 : -1;
}


s32 func_001D9170(void) {
    return ((D_003228C1 ^ D_00322881) == 0) ? 0 : -1;
}


void func_001C8850(s32 sock, u8 me, u8 count) {
    f32 temp_f0;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;

    s32 var_s0;

    memset(D_003181D0, 0, 0x16C);
    D_003181D4 = me;
    FIELD(D_003181D0, s32, 0) = sock;
    var_a1 = 0;
    D_003181D5 = count;
    D_0023BBE4 = 0;
    D_003181DF = count;
    F2_D_0024AE1C = 0;
    D_00318321 = 1;
    F2_D_0024AE18 = F2_D_00249560;
    D_00318320 = 1;
    F2_D_00325940 = 0;
    F2_D_00325944 = 0;
    F2_D_00325948 = 0;
    F2_D_0032594C = 0;
    while (var_a1 < (s32)D_003181D5) {
        temp_v0 = var_a1 * 0x3C;
        var_a1 += 1;
        FIELD(&D_003181D0[temp_v0], s8, 0x4C) = 1;
    }
    func_001CABD0(&D_003181B0, D_003179B0, 0x800);
    func_001CABD0(&D_00317990, D_00317190, 0x800);
    func_001CABD0(&D_00317170, D_00316D70, 0x400);
    func_001CABD0(&D_00316D50, D_00316950, 0x400);
    func_001CABD0(&D_00316930, D_00316130, 0x800);
    func_001CABD0(&D_00316110, D_00312110, 0x4000);
    var_s0 = 0;
    while (var_s0 < (s32)D_003181D5) {
        func_001CABD0(&D_003120B0[var_s0], D_0030E0B0[var_s0], 0x1000);
        var_s0 += 1;
    }
    func_001CC640(sock);
    temp_f0 = func_001CC130();
    D_003181E8 = temp_f0;
    var_a1_2 = 0;
    D_003181EC = temp_f0;
    while (var_a1_2 < (s32)D_003181D5) {
        temp_v1 = var_a1_2 * 0x3C;
        var_a1_2 += 1;
        FIELD(&D_003181D0[temp_v1], f32, 0x54) = (f32)D_003181EC;
    }
    D_00318318 = D_00239C8C;
}


s32 func_001C8A60(void) {
    u8 frame[0x20];
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    s32 var_v0;

    u16 var_v0_2;

    temp_f0 = func_001CC130();
    D_003181EC = temp_f0;
    temp_f2 = temp_f0 - D_003181E8;
    D_003181E8 = temp_f0;
    D_003181E4 = temp_f2;
    D_003181E0 += temp_f2;
    func_001C9D60();
    ((s16 (*)()) D_002186A0[D_003181D6])();
    func_001C9B90();
    temp_f1 = D_003181F8 + D_003181E4;
    D_003181F8 = temp_f1;
    if (!(temp_f1 <= 1.0f)) {
        D_003181F8 = temp_f1 - 1.0f;
        F2_D_0032580C = D_0031820E;
        F2_D_00325814 = D_00318216;
        D_0031820E = 0;
        D_00318216 = 0;
        if (F2_D_00325944 < (s32)F2_D_0032580C) {
            F2_D_00325944 = (s32)F2_D_0032580C;
            F2_D_00325948 = (FIELD(&D_00306590, u8, 0x1C) | (FIELD(&D_00306590, u8, 0x1D) << 8)) + ((FIELD(&D_00306590, u8, 0x1A) | (FIELD(&D_00306590, u8, 0x1B) << 8)) * 0x3E8);
        }
    }
    temp_f1_2 = D_003181F4 + D_003181E4;
    D_003181F4 = temp_f1_2;
    if (!(temp_f1_2 <= F2_D_00249568)) {
        func_001CA4F0(4, (s32)D_003181D6, (s32)D_003181D7);
        D_00318330 = 0x12;
        if ((s32)D_00318338 >= F2_D_0024955C) {
            var_v0 = 0x10;
            goto block_18;
        }
    } else {
        if (func_001C57E0(FIELD(D_003181D0, s32, 0), (frame + 0x18)) != 0) {
            func_001CA4F0(4, (s32)D_003181D6, (s32)D_003181D7);
            var_v0 = 0x13;
            goto block_18;
        }
        if ((0x2000 - F2_D_0024AE18) < (s32)FIELD(frame, u16, 0x1C)) {
            D_00318338 = 0;
        } else if ((s32)F2_D_0032593A >= (s32)FIELD(frame, u16, 0x1C)) {
            if ((s32)D_00318338 < 0xFFFF) {
                var_v0_2 = D_00318338 + 1;
                goto block_15;
            }
        } else if (D_00318338 != 0) {
            var_v0_2 = D_00318338 - 1;
block_15:
            D_00318338 = var_v0_2;
        }
        F2_D_0032593A = FIELD(frame, u16, 0x1C);
        if ((s32)D_00318338 >= F2_D_0024955C) {
            func_001CA4F0(4, (s32)D_003181D6, (s32)D_003181D7);
            var_v0 = 0x10;
block_18:
            D_00318330 = var_v0;
        }
    }
    return -(D_003181D6 == 7);
}


void func_001D7720(void) {
    u8 frame[0x1B0];
    NpcRecord *temp_s0;
    s32 temp_s4;
    u32 *temp_s6;
    u32 temp_fp;
    u32 var_s1;
    u32 var_s2;
    u32 var_s3;

    u8 *temp_s5;

    temp_s4 = D_00306590.unk4C;
    if (D_00306590.unk17 == 0) {
        sprintf((char *)(frame + 0xB0), D_002388D0, D_002388E0, D_00306590.unk1A);
        if (func_001CFBB0((const char *)(frame + 0xB0), (u8 *) temp_s4, 1, 0) <= 0) {
            return;
        }
        goto block_4;
    }
    sprintf((char *)(frame + 0xB0), D_002388F8, D_00306590.unk1A);
    if (func_001A96E0((const char *)(frame + 0xB0), (u8 *) temp_s4) != 0) {
block_4:
        var_s1 = 0;
        var_s3 = 0;
        temp_fp = (u32)((u32)FIELD(temp_s4, u32, 0) >> 1) >> 2;
        while (var_s3 < temp_fp) {
            var_s2 = 0;
            temp_s6 = (u32 *)(temp_s4 + FIELD((temp_s4 + (var_s3 * 8)), s32, 0));
            FIELD(frame, u32, 0xA0) = *temp_s6;
loop_20:
            if (var_s2 < FIELD(frame, u32, 0xA0)) {
                if (var_s1 < 0x40) {
                    temp_s5 = (u8 *)temp_s6 + FIELD(((u8 *)temp_s6 + (var_s2 * 4)), s32, 4);
                    temp_s0 = &D_003614F0[var_s1];
                    temp_s0->active = (u8)FIELD(temp_s5, s32, 0);
                    temp_s0->scenario = (u8)FIELD(temp_s5, s32, 4);
                    temp_s0->unk2[0] = (u8)FIELD(temp_s5, s32, 8);
                    temp_s0->unk2[1] = (u8)FIELD(temp_s5, s32, 0x20);
                    temp_s0->model = (u16)FIELD(temp_s5, s32, 0xC);
                    temp_s0->mark = (u8)FIELD(temp_s5, s32, 0x24);
                    temp_s0->pos[0] = FIELD(temp_s5, f32, 0x10);
                    temp_s0->pos[1] = FIELD(temp_s5, f32, 0x14);
                    temp_s0->pos[2] = FIELD(temp_s5, f32, 0x18);
                    temp_s0->heading = (u16)FIELD(temp_s5, s32, 0x1C);
                    temp_s0->hp = (s16)FIELD(temp_s5, s32, 0x48);
                    temp_s0->flags2 = (u16)FIELD(temp_s5, s32, 0x4C);
                    temp_s0->state = 0;
                    temp_s0->variant = (s8)FIELD(temp_s5, s32, 0x50);
                    temp_s0->unk28 = -1;
                    temp_s0->unk30 = -1;
                    if ((temp_s0->model != 0x37) && (temp_s0->model != 0x2F)) {
                        FIELD(temp_s5, s32, 0x24) = 0;
                        temp_s0->mark = 0;
                    }
                    if (temp_s0->flags2 & 0x10) {
                        temp_s0->flags |= 0x10;
                    }
                    switch (FIELD(temp_s5, s32, 0x24)) {
                    case 0:
                        FIELD(temp_s0, s16, 0x54) = (s16)FIELD(temp_s5, s32, 0x2C);
                        FIELD(temp_s0, s16, 0x56) = (s16)FIELD(temp_s5, s32, 0x30);
                        temp_s0->unk51[7] = (u8)FIELD(temp_s5, s32, 0x28);
                        temp_s0->only = (s8)FIELD(temp_s5, s32, 0x34);
                        break;
                    case 1:
                        temp_s0->unk51[7] = (u8)FIELD(temp_s5, s32, 0x28);
                        break;
                    case 2:
                        func_0018D630((s8 *) &temp_s0->unk51[0xB], (s8 *)((u8 *)temp_s5 + 0x34), 4);
                        FIELD(temp_s0, s32, 0x6C) = (s32)FIELD(temp_s5, s32, 0x44);
                        temp_s0->unk51[7] = (u8)FIELD(temp_s5, s32, 0x28);
                        FIELD(temp_s0, s16, 0x1A) = (s16)FIELD(temp_s0, s32, 0x5C);
                        break;
                    }
                    var_s2 += 1;
                    var_s1 += 1;
                    goto loop_20;
                }
            }
            var_s3 += 1;
        }
    }
}

#endif

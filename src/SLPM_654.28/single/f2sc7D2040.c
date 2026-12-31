#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemy.h"
#include "enemykind.h"
#include "item.h"
#include "jobs.h"
#include "relation.h"
#include "sgl.h"
extern u8 D_0048AEB0[];

SglLink *func_00829350(s32 room, s32 variant, s32 place);
SglLink *func_008293C0(DrawObjFull *obj, s32 room, s32 variant, s32 place);
extern s16 D_003967F4[][0x1E];
extern s32 D_0084E2A4;
extern s8 D_0023B978[];
extern u16 D_003967D6[][0x1E];
extern u8 D_006E5940[];
extern u8 D_006E594B[];
extern u8 D_0083A290[];
f32 func_001916E0(const f32 *a, const f32 *b);
s16 func_00583880(u8 a, u8 b);
s16 func_00584910(u8 i);
s16 func_008363A0(DrawObjFull *obj, u8 slot);
s32 F2_func_007D70C0(f32 *arg0, s32 arg1, s32 arg2);
s32 F2_func_007E4960(u8 *arg0, u8 arg1, u8 *arg2, u8 *arg3);
s32 F2_func_007E8870(u8 *arg0, u8 *arg1, s32 arg2);
s32 F2_func_007E8930(s32 arg1, s32 a1);
s32 F2_func_007E8BA0(u8 *arg0, s32 arg1, u8 *arg2);
s32 func_00551C20(s32);
s32 func_00583EA0(u8 i, s32 mask);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s32 func_00823780(DrawObjFull *obj);
s32 func_00823980(DrawObjFull *obj, s32 mask);
s32 func_00823B90(DrawObjFull *obj);
s32 func_00824230(DrawObjFull *obj);
s32 func_008267D0(DrawObjFull *obj, s32 room, s32 variant, s32 place);
s32 func_00826850(DrawObjFull *obj, f32 *pos, s32 room);
s32 func_00826BD0(DrawObjFull *obj);
s32 func_00826EB0(DrawObjFull *obj);
s32 func_008270C0(f32 r, f32 *pos, f32 *to);
s32 func_008277E0(DrawObjFull *obj, s32 from, s32 to, u8 *skip);
s32 func_008279A0(DrawObjFull *obj, s32 room, s32 variant, s32 place, u16 *found, s8 *na, s8 *nb, void *pa, void *pb, u8 *skip, s32 back, s32 quick);
s32 func_00829550(DrawObjFull *obj, s32 room, s32 place);
s32 func_00829600(DrawObjFull *obj);
s32 func_00829690(s32 room, s32 place);
s32 func_00829830(DrawObjFull *obj, s32 go);
s32 func_0082A2F0(f32 *from, f32 *to, s32 *hit);
s32 func_00832370(DrawObjFull *obj);
s32 func_00832510(DrawObjFull *obj);
s32 func_00832C20(DrawObjFull *obj, s32 room, s32 variant, s32 place, u8 *found, s8 *na, s8 *nb, Vec3 *pa, Vec3 *pb, u8 *skip, s32 back, s32 quick);
s32 func_00832FE0(DrawObjFull *obj);
s32 func_00834E60(DrawObjFull *obj, u8 a, u8 b);
s32 func_00835300(DrawObjFull *obj, u8 *item);
s32 func_008356E0(DrawObjFull *obj, u8 *item);
s32 func_008359A0(DrawObjFull *obj, u8 *item, u8 *at);
s32 func_00835BD0(DrawObjFull *obj, u8 item);
s32 F2_func_007E74C0(u8 *arg0, u8 arg1, u8 *arg2);
s8 func_00581B30(u8 slot, DrawObjFull *obj);
s8 func_00584800(u8 i);
s8 func_0062E5B0(DrawObjFull *o, s32 n, s8 how);
s8 func_00825B80(DrawObjFull *obj, f32 *pos, s32 mode);
s8 func_00827180(f32 *pos, s32 id, s32 a2);
s8 func_00835DE0(DrawObjFull *obj, s32 n);
s8 func_008366A0(DrawObjFull *obj, u8 *items, s32 n);
u16 func_00340140(const f32 *a, const f32 *b);
u8 *func_00829480(s32 n);
u8 func_00825D10(s32 scenario, u8 room, u8 variant, u8 level);
u8 func_00829320(s32 from, s32 to);
u8 func_00836150(DrawObjFull *obj, u8 slot);
void func_005C15E0(DrawObjFull *p);
void func_006391E0(DrawObjFull *p);
void func_006C6170(DrawObjFull *o, u16 room, u8 id, u8 how);
void func_006CCDA0(DrawObjFull *o);
void func_00820040(void);
void func_00823340(DrawObjFull *obj, u16 v);
void func_00827130(f32 *out, s32 id, s32 place);
void func_008294A0(s32 n);
void func_0082A690(DrawObjFull *obj, u16 v);
void func_0082C4B0(DrawObjFull *obj, u16 room, s32 to);
void func_00834780(DrawObjFull *obj);
void func_008358D0(DrawObjFull *obj, u8 item);

s32 func_00832FE0(DrawObjFull *obj) {
    u8 frame[0x70];
    s64 temp_s1;

    u8 *temp_s1_2;

    temp_s1 = (s8)(func_00827180(obj->unk38, (s32)obj->unk1E2, 0));
    if (func_00832C20(obj, (s32)obj->unk1E2, (s32)D_0048AEB0[obj->unk1E2], (s32)((s8)(temp_s1)), (frame + 0x50), NULL, NULL, NULL, (Vec3 *) 0, 0, (s32)func_00829480((s32)obj->kind), 0) == 0) {
        return 1;
    }
    temp_s1_2 = (u8 *)(D_0084E2A4 + (FIELD(frame, u8, 0x50) * 0xC));
    func_00827130((f32 *)(frame + 0x60), (s32)FIELD(temp_s1_2, s8, 0), (s32)FIELD(temp_s1_2, s8, 2));
    if (func_00826850(obj, (f32 *)(frame + 0x60), (s32)FIELD(temp_s1_2, s8, 0)) == -1) {
        return 1;
    }
    func_0082A690(obj, 2);
    return 0;
}

#endif

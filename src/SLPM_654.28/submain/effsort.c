#include "common.h"
#include "object.h"
#include "effect.h"

void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_001B1460(void *fn, void *a, void *b);
void func_00345D00(Obj250L *o);
extern f32 D_00306338[];            /* where the camera is */
void func_001B16A0(void *fn, void *o, f32 z);
void func_00340FC0(f32 s, const f32 *dir, const f32 *p, f32 *out);
void func_00345E50(void *o);

/* Puts an effect among the see-through things to draw: by its place, or (flag 0x800) one unk234
   nearer to the camera; those of kinds 0 and 2 by z alone. */
#ifdef NON_MATCHING   /* first draft */
void func_00345D00(Obj250L *o) {
    f32 v[4];
    f32 dir[4];

    if (o->flags & 0x8000) {
        return;
    }
    switch (o->flags & 3) {
    case 0:
    case 2:
        o->near[0] = o->pos.x;
        o->near[1] = o->pos.y;
        o->near[2] = o->pos.z;
        func_001B16A0(func_00345E50, o, o->pos.z);
        break;
    case 1:
    case 3:
        if (o->flags & 0x800) {
            func_00340410(dir, D_00306338, &o->pos.x);
            func_00340FC0((f32)(u32)o->unk234, dir, &o->pos.x, o->near);
        } else {
            o->near[0] = o->pos.x;
            o->near[1] = o->pos.y;
            o->near[2] = o->pos.z;
        }
        v[0] = o->near[0];
        v[1] = o->near[1];
        v[2] = o->near[2];
        v[3] = 1.0f;
        func_001B1460(func_00345E50, o, v);
        break;
    }
}
#endif

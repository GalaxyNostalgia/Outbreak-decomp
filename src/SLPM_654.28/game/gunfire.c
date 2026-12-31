#include "common.h"
#ifdef VERSION_F2
#include "enemy.h"
#endif
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "weapon.h"
#include "effect.h"
#include "shot.h"
#include "pcport.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
u16 func_001ADEF0(s32 which);
void func_001B7A70(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);
void func_001B71C0(DrawObjFull *o, s32 se);
s32 func_00620530(Obj250L *p);
#endif

/* Firing the weapon in hand: its rounds, the shot, the muzzle's flash, smoke and light; and the
   items an NPC carries. */

extern DrawObjFull D_00476DD0[8];
extern u8 D_00363950[];
extern u8 D_00343030[];
extern u8 D_00341EB0[];

void *memcpy(void *d, const void *s, u32 n);
void *memset(void *p, s32 c, u32 n);
s32 func_001AF4D0(void);
s32 func_001AF540(DrawObjFull *o);
void func_001B7310(DrawObjFull *o, s32 se);
void func_001D6C30(DrawObjFull *o);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_00191410(f32 *v, const f32 *m);
f32 func_00191B50(f32 y, f32 x);
u32 func_001918C0(f32 rad);
void func_0018F7C0(f32 *m);
void func_0018FA30(f32 x, f32 y, f32 z, f32 *m);
void func_0018FAB0(f32 *out, const f32 *m);
void func_0018FAD0(f32 a, f32 *m);
void func_0018FB70(f32 a, f32 *m);
void func_00190DB0(f32 *a, const f32 *b);
void func_00190ED0(f32 *dst, const f32 *src);
void func_00190F00(f32 *dst, const f32 *src);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
s16 func_003426E0(s16 id);
void func_003404F0(f32 *out, const f32 *a, const f32 *b);
Obj250L *func_00620B70(s32 id);
void func_00621600(Obj250L *p, u16 id, s16 variant);
void func_00560400(s32 unused, void **out, s32 n);
void func_00620C50(Obj250L *p, EffectDef *def, EffectPartDef *parts, s32 mask);
Obj250L *func_00620DB0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags, void *update);
void *func_00543800(void *owner, void *fn);
void *func_00680D00(void *def, u8 group, u8 kind);
void func_005A9960(void *o, s32 id, u8 kind);
void func_005815C0(u8 i);
ItemInfo *func_00583DD0(ItemSlot *e);
ItemInfo *func_00583E30(u8 i);
s32 func_00583EA0(u8 i, s32 mask);
void func_00584740(ItemSlot *e, s16 id);
s8 func_00584800(u8 i);
s16 func_00584910(u8 i);
s32 func_005C13D0(DrawObjFull *o, u8 slot);
s16 func_005C1240(DrawObjFull *o);
void func_005C15E0(DrawObjFull *p);
void func_00634260(DrawObjFull *o, u8 a);
void func_00682090(DrawObjFull *o, s32 a);

void func_006217F0(Obj250L *p);
void func_00542030(Obj250L *p);
void func_0055E580(Obj250L *p);
void func_0055F870(Obj250L *p);
void func_00552940(Shot *t);
void func_005A7B30(void *t);

/* A free part for an effect. */
EffectPart *func_00620610(void) {
    extern s16 D_0023BDBC;          /* free */
    EffectPart *p;
    s32 i;

    if (D_0023BDBC == 0) {
        return NULL;
    }
    p = (EffectPart *)D_00306590.unk84;
    for (i = 0; i < 0x100; i++, p++) {
        if (p->active == 0) {
            p->active = 1;
            D_0023BDBC--;
            return p;
        }
    }
    return NULL;
}

/* func_00620DB0 with the usual update. */
Obj250L *func_00620DA0(f32 *m, f32 *ofs, s32 mask, s16 id, s32 variant, s32 flags) {
    return func_00620DB0(m, ofs, mask, id, variant, flags, func_006217F0);
}

/* The heading (0x10000 a turn) m's y axis leans to. */
s32 func_0055EA60(f32 *m) {
    f32 out[4];
    f32 v[3];

    v[1] = 1.0f;
    v[0] = 0.0f;
    v[2] = 0.0f;
    func_001913A0(out, v, m);
    return (u16)func_001918C0(func_00191B50(out[2], out[0]));
}

/* Effect a of o's weapon's (D_006D4D00; b its step, bit 31 ...), at pos, turned as m. */
void func_00541EC0(DrawObjFull *o, f32 *m, f32 *pos, s32 a, u32 b);
#ifdef NON_MATCHING   /* register allocation (two of the locals swap s0/s1) */
void func_00541EC0(DrawObjFull *o, f32 *m, f32 *pos, s32 a, u32 b) {
    extern u8 D_006D4D00[][2];      /* effect, variant */
    extern u8 D_006DE480[];         /* by effect: the parts that show */
    void *def[2];
    EffectPartDef *parts;
    Obj250L *p;
    s32 id;
    u32 step;
    EffectDef *d;

    step = b & 0x7FFFFFFF;
    id = D_006D4D00[a + step][0];
    if ((p = func_00620B70(id)) != NULL) {
        p->kind = 9;
        p->unk5 = (b & 0x80000000) != 0;
        func_00621600(p, id, D_006D4D00[a + step][1]);
        func_00560400((s32)p, def, (u16)p->unk206);
        d = def[0];
        parts = def[1];
        p->update = func_00542030;
        p->unk4 = a;
        p->draw = D_00343030;
        p->unkC = step;
        p->ofs[0] = pos[0];
        p->ofs[1] = pos[1];
        p->ofs[2] = pos[2];
        p->mtx = NULL;
        if (m != NULL) {
            func_00190ED0((f32 *)&p->unk50, m);
            p->mtx = &p->unk50;
        }
        p->target = o;
        p->flags = 0x1A193;
        func_00620C50(p, d, parts, D_006DE480[id]);
    }
}
#endif

/* Effect id on item thing o (k: where, D_006D7DB0). */
void func_005AE980(ItemObj *o, s32 k, s32 id) {
    extern f32 D_006D7DB0[][3];
    f32 v[3];
    Obj250L *p;

    if ((p = func_00620B70((s16)id)) != NULL) {
        func_00621600(p, id, 0);
        p->unk0 = 1;
        p->unk1 = 0;
        p->update = func_0055F870;
        p->draw = D_00341EB0;
        p->kind = 0x1B;
        p->unk4 = k;
        p->unk30 = 0;
        func_0018F7C0((f32 *)&p->unk50);
        func_00190F00((f32 *)&p->unk50, o->mat);
        func_0018FAB0(p->unkD8, o->mat);
        func_001913A0(v, D_006D7DB0[k], o->mat);
        func_003404F0(p->unkD8, p->unkD8, v);
        p->mtx = &p->unk50;
        p->flags = 0x8193;
        p->unk1F4 = D_00363950;
    }
}

/* What comes off weapon o when it is empty and thrown away. */
void func_005AE8E0(ItemObj *o) {
    switch (o->id) {
    case 0x6E:
        func_005AE980(o, 0, 0xBF);
        break;
    case 0x6F:
    case 0x6A:
        func_005AE980(o, 1, 0xC0);
        break;
    case 0x74:
        func_005AE980(o, 2, 0x5A);
        func_005AE980(o, 3, 0x5B);
        break;
    }
}

/* The empty weapon in slot item turns into what it is without rounds (ItemInfo.unkA), when it
   has that; 1 if so. */
s32 func_00584580(u8 item, DrawObjFull *o);
#ifdef NON_MATCHING   /* matches with func_00583DD0 static (a1 kept across it), once all its callers are in C */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
s32 func_00584580(u8 item, DrawObjFull *o) {
    ItemSlot *e = &D_003967D0[item];
    s32 r = 0;
    u32 fl;
    s16 id;

    if (e->active == 0) {
        return 0;
    }
    if ((u16)e->owner != 0) {
        fl = func_00583DD0(e)->flags;
        if ((fl & 1) && (fl & 0x80000)) {
            id = *(s16 *)func_00583DD0(e)->unkA;
            if (e->unk24 <= 0 && id >= 0) {
                if (e->obj != NULL) {
                    if ((s8)((ItemObj *)e->obj)->unk1 == 1) {
                        func_005AE8E0(e->obj);
                        func_001B7310(o, 5);
                    }
                }
                func_00584740(e, id);
                e->unk24 = func_00584910(item);
                func_001D6C30(o);
                r = 1;
            }
        }
    }
    return r;
}
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00581320(u8 i);

s32 func_00584580(u8 item, DrawObjFull *o) {
    ItemSlot *temp_s1;
    s16 temp_s2;
    s32 var_a1;
    s32 var_v0;
    s64 temp_s0;
    s64 temp_s0_2;

    u32 temp_v1;

    temp_s1 = &D_003967D0[item & 0xFF];
    var_a1 = 0;
    if (temp_s1->active == 0) {
        return 0;
    }
    var_v0 = 0;
    if ((u16)temp_s1->owner != 0) {
        temp_v1 = func_00583DD0(temp_s1)->flags;
        if ((temp_v1 & 1) && (temp_v1 & 0x80000)) {
            temp_s2 = FIELD(func_00583DD0(temp_s1), s16, 0xA);
            temp_s0 = (s64)(s64)temp_s2 << 0x30;
            if (temp_s1->unk24 <= 0) {
                temp_s0_2 = temp_s0 >> 0x30;
                if (temp_s0_2 >= 0) {
                    if (temp_s1->obj != NULL) {
                        if ((FIELD(temp_s1->obj, s8, 1) == 1) && (func_00583DD0(temp_s1)->flags & 0x02000000)) {
                            func_005AE8E0((ItemObj *) temp_s1->obj);
                            func_001B7310(o, 5);
                        }
                    }
                    func_00584740(temp_s1, temp_s2);
                    if (temp_s0_2 == 0x1C2) {
                        if (temp_s1->obj != NULL) {
                            func_00581320(item);
                        }
                    }
                    temp_s1->unk24 = func_00584910(item);
                    func_001D6C30(o);
                    var_a1 = 1;
                }
            }
        }
        var_v0 = var_a1;
    }
    return var_v0;
}
#endif
#endif

/* What a shot (or swing) of weapon e does to it: 1 a round off, 2 nothing, 3 it turned into its
   empty kind. The ones that wear out (0x2000000) lose 4 a time, 6 or 2 with characters 1 and 4. */
s8 func_00582040(ItemSlot *e, DrawObjFull *o);
#ifdef NON_MATCHING   /* the last test's branches (ours uses movz) */
#ifndef VERSION_F2
s8 func_00582040(ItemSlot *e, DrawObjFull *o) {
    u32 fl = func_00583DD0(e)->flags;

    if (func_001AF4D0() == 1) {
        if (D_0048BF60.unkC6 & 1) {
            return 2;
        }
    }
    if (fl & 0x2000000) {
        switch (o->unkB98) {
        case 1:
            e->unk24 -= 6;
            break;
        case 4:
            e->unk24 -= 2;
            break;
        default:
            e->unk24 -= 4;
            break;
        }
        if (e->unk24 <= 0) {
            e->unk24 = 1;
        }
    }
    if (e->unk24 < 2) {
        if (fl & 0x80000) {
            e->unk24 = 0;
            func_00584580(e->index, o);
            return 3;
        }
    }
    if (fl & 0x1000000) {
        return 1;
    } else if (fl & 0x700000) {
        return 1;
    } else {
        return 2;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_005C14C0(DrawObjFull *o, u16 id);

s8 func_00582040(ItemSlot *e, DrawObjFull *o) {
    s16 var_v0;

    u32 temp_s0;

    temp_s0 = func_00583DD0(e)->flags;
    if (D_0048BF60.unkC6 & 1) {
        return 2;
    }
    if (temp_s0 & 0x02000000) {
        if (func_005C14C0(o, 0x1A3) & 0xFF) {
            var_v0 = e->unk24 - 2;
        } else {
            var_v0 = e->unk24 - 4;
        }
        e->unk24 = var_v0;
        if (e->unk24 <= 0) {
            e->unk24 = 1;
        }
    }
    if (e->unk24 < 2) {
        if (temp_s0 & 0x80000) {
            e->unk24 = 0;
            func_00584580(e->index, o);
            return 3;
        }
        if (temp_s0 & 0x01000000) {
            return 1;
        }
        if (temp_s0 & 0x100000) {
            return 1;
        }
        return 2;
    }
    if (temp_s0 & 0x01000000) {
        return 1;
    }
    if (temp_s0 & 0x100000) {
        return 1;
    }
    return 2;
}
#endif
#endif

/* The weapon in slot i is fired by o: 0 it can't be, 1 done, 2 done and used up, 3 (as
   func_00582040). */
#ifndef VERSION_F2
s8 func_00581A00(u8 i, DrawObjFull *o) {
    u32 fl;
    s32 r = 0;
    s8 ret = 0;
    ItemSlot *e = &D_003967D0[i];

    if (e->active == 0 || e->unk24 <= 0) {
        return 0;
    }
    if ((u16)e->owner != 0) {
        fl = func_00583DD0(e)->flags;
        if (fl & 1) {
            r = (s8)func_00582040(e, o);
        }
        if (e->unk24 > 0) {
            if (r != 0) {
                if ((s8)r == 1) {
                    e->unk24--;
                }
                ret = 1;
                if (e->unk24 <= 0 && (fl & 0x40000)) {
                    func_005815C0(i);
                    ret = 2;
                }
            }
        }
        if ((s8)r == 3) {
            ret = 3;
        }
    }
    return ret;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_00581A00(u8 i, DrawObjFull *obj) {
    ItemSlot *temp_s0;
    s64 var_s1;
    s64 var_s2;
    s64 var_v0;
    s64 var_v1;

    u32 temp_s3;

    temp_s0 = &D_003967D0[i & 0xFF];
    var_s2 = 0;
    temp_s0->flags &= ~0x40;
    var_s1 = 0;
    if ((temp_s0->active == 0) || (temp_s0->unk24 <= 0)) {
        temp_s0->flags |= 0x40;
        return 0;
    }
    var_v0 = 0;
    if ((u16)temp_s0->owner != 0) {
        temp_s3 = func_00583DD0(temp_s0)->flags;
        if (temp_s3 & 1) {
            var_s2 = (s8)(func_00582040(temp_s0, obj));
        }
        var_v1 = (s64)var_s2 << 0x38;
        if (temp_s0->unk24 > 0) {
            if (var_s2 != 0) {
                if ((s8)var_s2 == 1) {
                    temp_s0->unk24--;
                }
                var_s1 = 1;
                if ((temp_s0->unk24 <= 0) && (temp_s3 & 0x40000)) {
                    func_005815C0(i);
                    var_s1 = 2;
                }
            }
            var_v1 = (s64)var_s2 << 0x38;
        }
        if ((var_v1 >> 0x38) == 3) {
            var_s1 = (s8)(3);
        }
        var_v0 = var_s1;
    }
    return (s8)var_v0;
}
#endif

/* o fires item, in hand: its rounds, our notes; 0 it clicks. */
#ifndef VERSION_F2
s8 func_0062CDE0(DrawObjFull *o, u8 item) {
    extern u8 D_00389695[];         /* (our notes) we fired */
    extern s32 D_0038965C[];        /* shots with a gun */
    s8 r;
    u8 *slot = &o->unkC7C;

    if (item == 0) {
        return 0;
    }
    r = func_00581A00(item, o);
    if (func_001AF540(o) == 1 && r) {
        D_00389695[0] = 1;
        if (D_006E5940[(u16)o->unkCA8].flags & 0x10) {
            D_0038965C[0]++;
        }
    }
    switch (r) {
    case 0:
        func_001B7310(o, 1);
        break;
    case 1:
        break;
    case 2:
        func_005C13D0(o, *slot);
        *slot = 0;
        o->unkCA8 = func_005C1240(o);
        func_005C15E0(o);
        break;
    case 3:
        break;
    }
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_0038965C[];
extern u8 D_00389695[];
extern u16 D_003967D6[][0x1E];
void func_00581560(u8 i);

s8 func_0062CDE0(DrawObjFull *o, u8 item) {
    s64 temp_s1;

    if (!(item & 0xFF)) {
        return 0;
    }
    temp_s1 = (s8)(func_00581A00(item, o));
    if ((func_001AF540(o) == 1) && (temp_s1 != 0)) {
        *D_00389695 = 1;
        if (D_006E5940[(u16)o->unkCA8].flags & 0x10) {
            *D_0038965C += 1;
        }
    }
    switch (((s8)(temp_s1))) {
    case 1:
        break;
    case 0:
        func_001B7310(o, 1);
        break;
    case 2:
        func_005C13D0(o, o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = func_005C1240(o);
        func_005C15E0(o);
        break;
    case 3:
        if (*D_003967D6[o->unkC7C] == 0x1C2) {
            func_00581560(o->unkC7C);
            o->unkC7C = 0;
            o->unkCA8 = func_005C1240(o);
            func_005C15E0(o);
        }
        break;
    }
    return (s8)temp_s1;
}
#endif

/* A free second light (0x38 bytes: scene.c's RoomLight). */
u8 *func_00680880(void) {
    extern u8 D_007131A0[0x40][0x38];
    extern s8 D_0023BF64;           /* in use */
    u8 *r = NULL;
    s32 i;
    u8 *l;

    if (D_0023BF64 >= 0x40) {
        return NULL;
    }
    for (i = 0; i < 0x40; i++) {
        l = D_007131A0[i];
        if (l[0] == 0) {
            l[0] = 1;
            r = l;
            D_0023BF64++;
            break;
        }
    }
    return r;
}

/* Adds one from def (0x34 bytes). */
u8 *func_00680950(void *def, u8 group) {
    u8 *l;

    if ((l = func_00680880()) != NULL) {
        if (def != NULL) {
            memcpy(l + 4, def, 0x34);
        }
        l[1] = group;
    }
    return l;
}

/* Second light l goes. */
s32 func_006808F0(u8 *l);
#ifdef NON_MATCHING   /* a branch to return 0 filled from its target */
s32 func_006808F0(u8 *l) {
    extern s8 D_0023BF64;

    if (D_0023BF64 <= 0) {
        return 0;
    }
    if (l != NULL) {
        if (l[0] != 0) {
            memset(l, 0, 0x38);
            D_0023BF64--;
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

s32 func_00680CA0(void *l);
s32 func_005436F0(void *t);
void func_00341740(const f32 *a, const f32 *b, const f32 *c, f32 *out, f32 t);

/* The flash's two lights: they fade over 3 frames along a curve, then go, and the task with
   them. */
void func_005A7B30(void *task);
#ifdef NON_MATCHING   /* first draft */
void func_005A7B30(void *task) {
    extern f32 D_0023A8F8[2];       /* the curve's middle */
    extern f32 D_0023A900[2];       /* and end */
    extern f32 D_00239CA8;          /* (the least range) */
    u8 *t = task;
    u8 *l = *(u8 **)(t + 0x28);
    u8 *l2 = *(u8 **)(t + 0x24);
    f32 a[2] = {0.0f, 0.0f};
    f32 b[2];
    f32 c[2];
    f32 at[2];

    b[0] = D_0023A8F8[0];
    b[1] = D_0023A8F8[1];
    c[0] = D_0023A900[0];
    c[1] = D_0023A900[1];
    switch (t[8]) {
    case 0:
        *(s16 *)(t + 0xC) = 3;
        *(s16 *)(t + 0xE) = 3;
        t[8]++;
    case 1:
        if (l != NULL) {
            if (--*(s16 *)(t + 0xC) > 0) {
                func_00341740(a, b, c, at, (f32)(3 - *(s16 *)(t + 0xC)) / 3.0f);
                *(f32 *)(l + 0x30) = D_00239CA8 + at[1];
            } else {
                func_00680CA0(l);
                *(u8 **)(t + 0x28) = NULL;
                l = NULL;
            }
        }
        if (l2 != NULL) {
            if (--*(s16 *)(t + 0xE) > 0) {
                func_00341740(a, b, c, at, (f32)(3 - *(s16 *)(t + 0xE)) / 3.0f);
                *(f32 *)(l2 + 0x30) = D_00239CA8 + at[1];
            } else {
                func_006808F0(l2);
                *(u8 **)(t + 0x24) = NULL;
                l2 = NULL;
            }
        }
        if (l == NULL && l2 == NULL) {
            t[8]++;
        }
        break;
    case 2:
        func_005436F0(t);
        break;
    }
}
#endif

/* The flash's light at pos (its muzzle). */
#ifndef VERSION_F2
void func_006801A0(DrawObjFull *o, f32 *pos) {
    typedef struct {
        u8 unk0[0x20];
        Vec3 pos;           /* 0x20 */
        u8 unk2C[8];
    } LightDef;
    extern LightDef D_006EC0F0;
    LightDef l = D_006EC0F0;
    u8 *t;

    l.pos = *(Vec3 *)pos;
    if ((t = func_00543800(NULL, func_005A7B30)) != NULL) {
        *(void **)(t + 0x28) = func_00680D00(&l, o->unk175, 0);
        *(void **)(t + 0x24) = func_00680950(&l, o->unk175);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_0072D980[];
void F2_func_005A8F20(u8 *arg0);
s32 func_001B6980(s32 a);

void func_006801A0(DrawObjFull *o, f32 *pos) {
    u8 frame[0x70];
    u128 *var_a1;
    s32 var_v1;
    u8 *var_a0;

    u8 *temp_v0;

    var_v1 = 3;
    var_a0 = F2_D_0072D980;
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
        temp_v0 = func_00543800(NULL, F2_func_005A8F20);
        if (temp_v0 != NULL) {
            FIELD(temp_v0, u8 *, 0x28) = func_00680D00((frame + 0x30), o->unk175, 0);
            FIELD(temp_v0, u8 *, 0x24) = func_00680950((frame + 0x30), o->unk175);
        }
    }
}
#endif

f32 func_00340080(s8 a);

/* A blast's light: it flickers for 44 frames, then fades over 20, and goes with its task. */
void func_005A7D80(u8 *t) {
    extern f32 D_00239CF0;          /* 0.3 */
    extern f32 D_00239CF4;          /* 0.85 */
    extern f32 D_00239CF8;          /* 0.425 */
    f32 *l = *(f32 **)(t + 0x28);
    f32 *full = (f32 *)(t + 0x80);

    switch (t[8]) {
    case 0:
        t[8]++;
        *(s16 *)(t + 0xC) = D_00306590.unkC ? 22 : 44;
        *(s16 *)(t + 0xE) = D_00306590.unkC ? 15 : 30;
        *(s16 *)(t + 0x10) = D_00306590.unkC ? 10 : 20;
        *(s16 *)(t + 0x12) = *(s16 *)(t + 0x10);
    case 1:
        if (--*(s16 *)(t + 0xE) < 0) {
            *(s16 *)(t + 0xE) = D_00306590.unkC ? 15 : 30;
        }
        l[1] = D_00239CF4 + D_00239CF0 * func_00340080((*(s16 *)(t + 0xE) & 7));
        l[2] = D_00239CF8 + D_00239CF0 * func_00340080((*(s16 *)(t + 0xE) & 7));
        if (--*(s16 *)(t + 0xC) < 0) {
            full[0] = l[1];
            full[1] = l[2];
            t[8]++;
        }
        break;
    case 2:
        if (--*(s16 *)(t + 0x10) < 0) {
            t[8]++;
        } else {
            l[1] = full[0] * ((f32)*(s16 *)(t + 0x10) / (f32)*(s16 *)(t + 0x12));
            l[2] = full[1] * ((f32)*(s16 *)(t + 0x10) / (f32)*(s16 *)(t + 0x12));
        }
        break;
    case 3:
        func_00680CA0(l);
        func_005436F0(t);
        break;
    }
}

/* One that ends with its owner's action (2, 0xB). */
void func_005A7D30(u8 *t) {
    DrawObjFull *o = *(DrawObjFull **)(t + 0x24);

    if (o != NULL && !(o->act[0] == 2 && o->act[1] == 0xB)) {
        t[8] = 3;
    }
    func_005A7D80(t);
}

void func_005A7D70(u8 *t) {
    func_005A7D80(t);
}

typedef struct {
    s32 unk0[8];
    Vec3 pos;           /* 0x20 */
    s32 unk2C[2];
} BlastLight;

/* What blew up lights the room at pos (shotthings.c). */
#ifndef VERSION_F2
void func_00680260(f32 *pos) {
    typedef struct {
        u8 unk0[0x20];
        Vec3 pos;           /* 0x20 */
        u8 unk2C[8];
    } LightDef;
    extern LightDef D_006EC130;
    extern f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
    LightDef l = D_006EC130;
    u8 group;
    u8 *t;

    l.pos = *(Vec3 *)pos;
    if ((t = func_00543800(NULL, func_005A7B30)) != NULL) {
        func_005E5B80(pos, &group, 0xFF);
        *(void **)(t + 0x28) = func_00680D00(&l, group, 0);
        *(void **)(t + 0x24) = func_00680950(&l, group);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_006EC130[];
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);

void func_00680260(f32 *pos) {
    u8 frame[0x70];
    u128 *var_a1;
    s32 var_v1;
    u8 *var_a0;

    u8 *temp_v0;

    var_v1 = 3;
    var_a1 = (u128 *)(frame + 0x30);
    var_a0 = D_006EC130;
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
        temp_v0 = func_00543800(NULL, F2_func_005A8F20);
        if (temp_v0 != NULL) {
            func_005E5B80(pos, (frame + 0x6F), 0xFF);
            FIELD(temp_v0, u8 *, 0x28) = func_00680D00((frame + 0x30), FIELD(frame, u8, 0x6F), 0);
            FIELD(temp_v0, u8 *, 0x24) = func_00680950((frame + 0x30), FIELD(frame, u8, 0x6F));
        }
    }
}
#endif

/* A light at pos for o's action (2, 0xB). */
#ifndef VERSION_F2
void func_00680330(DrawObjFull *o, f32 *pos) {
    extern BlastLight D_006EC170;
    BlastLight l = D_006EC170;
    u8 *t;

    if (o != NULL) {
        if (o->act[0] != 2) {
            return;
        }
        switch (o->act[1]) {
        case 0xB:
            break;
        default:
            return;
        }
    }
    l.pos = *(Vec3 *)pos;
    if ((t = func_00543800(NULL, func_005A7D30)) != NULL) {
        *(void **)(t + 0x28) = func_00680D00(&l, o->unk175, 0);
        *(void **)(t + 0x24) = o;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_0072DA00[];

void func_00680330(DrawObjFull *o, f32 *pos) {
    u8 frame[0x70];
    u128 *var_a1;
    s32 var_v1;
    u8 *var_a0;

    u8 *temp_v0;

    var_v1 = 3;
    var_a0 = F2_D_0072DA00;
    var_a1 = (u128 *)(frame + 0x30);
    do {
        var_v1 -= 1;
        *var_a1 = FIELD(var_a0, u128, 0);
        var_a0 += 0x10;
        var_a1 = (u128 *)((u8 *)var_a1 + 0x10);
    } while (var_v1 > 0);
    FIELD(var_a1, f32, 0) = (f32)FIELD(var_a0, f32, 0);
    if (func_001B6980(0xAE) == 0) {
        if (o != NULL) {
            if (o->act[0] == 2) {
                if (o->act[1] != 0xB) {
                    return;
                }
                goto block_7;
            }
        } else {
block_7:
            FIELD((frame + 0x50), f32, 0) = (f32)FIELD(pos, f32, 0);
            FIELD((frame + 0x50), f32, 4) = (f32)FIELD(pos, f32, 4);
            FIELD((frame + 0x50), f32, 8) = (f32)FIELD(pos, f32, 8);
            temp_v0 = func_00543800(NULL, func_005A7D30);
            if (temp_v0 != NULL) {
                FIELD(temp_v0, u8 *, 0x28) = func_00680D00((frame + 0x30), o->unk175, 0);
                FIELD(temp_v0, DrawObjFull *, 0x24) = o;
            }
        }
    }
}
#endif

/* A blast's light at pos. */
void func_00680410(DrawObjFull *o, f32 *pos) {
    extern BlastLight D_006EC1B0;
    BlastLight l = D_006EC1B0;
    u8 *t;

    l.pos = *(Vec3 *)pos;
    if ((t = func_00543800(NULL, func_005A7D70)) != NULL) {
        *(void **)(t + 0x28) = func_00680D00(&l, o->unk175, 0);
        *(void **)(t + 0x24) = o;
    }
}

/* The muzzle's flash or smoke, by the weapon's kind (WeaponInfo.unk6[1]). */
void func_005AC8D0(DrawObjFull *o, f32 *m, f32 *pos, u32 kind) {
    extern Vec3 D_006D7B18;
    Vec3 ofs = D_006D7B18;
    void *def[2];
    f32 mt[16];
    Obj250L *p;
    PartList *l;
    EffectDef *d;
    EffectPartDef *parts;
    s32 id;
    EffectPart *e;
    s32 i;

    switch (kind) {
    case 5:
        if (o->unkC != 0) {
            id = 0x13;
            break;
        }
    case 0:
        id = 0xA;
        break;
    case 1:
        id = 0xC;
        break;
    case 2:
        id = 0xB;
        break;
    case 3:
        func_00541EC0(o, m, pos, 0, 0);
        return;
    case 7:
        func_00541EC0(o, m, pos, 4, 0);
        return;
    case 6:
        func_0018F7C0(mt);
        func_00340310(0, 0x8000, 0, mt);
        func_00190DB0(mt, m);
        func_00191410(&ofs.x, m);
        ofs.x += pos[0];
        ofs.y += pos[1];
        ofs.z += pos[2];
        func_00620DA0(mt, &ofs.x, 1, 0xE, -1, 0x1A193);
    case 4:
        id = 0xE;
        break;
    case 8:
        id = 0x11;
        break;
    default:
        return;
    }
    if ((p = func_00620B70(id)) != NULL) {
        func_00621600(p, id, -1);
        func_00560400((s32)p, def, (u16)p->unk206);
        d = def[0];
        parts = def[1];
        p->unk0 = 1;
        p->update = func_006217F0;
        p->unk4 = 0;
        p->draw = D_00343030;
        p->unk1FF = 1;
        *(Vec3 *)p->ofs = *(Vec3 *)pos;
        p->mtx = NULL;
        if (m != NULL) {
            func_00190ED0((f32 *)&p->unk50, m);
            p->mtx = &p->unk50;
        }
        p->unkC = 0;
        p->unkE = d->unk12;
        p->unk10 = 0;
        p->unk12 = 0;
        p->nparts = 0;
        p->unk1F4 = D_00363950;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->flags = 0x1A193;
        l = (PartList *)p->partIds;
        for (i = 0; i < d->nparts; i++, parts++) {
            if ((e = func_00620610()) != NULL) {
                e->owner = p;
                e->unk2 = func_003426E0(parts->unk4);
                e->unk1 = parts->unk5;
                l->ids[i] = parts->unk6;
                l->parts[i] = e;
                p->nparts++;
                if (i == 0) {
                    e->unk4 = 0x1A193;
                } else {
                    e->unk4 = 0x1A993;
                }
            } else {
                l->ids[i] = -1;
                l->parts[i] = NULL;
            }
        }
    }
}

/* The shell thrown out of weapon w (D_006D5B20; m the item's matrix). */
void func_0055E400(DrawObjFull *o, f32 *m, s32 w);
#ifdef NON_MATCHING   /* the shell's index masked again; its two vectors swap on the stack */
#ifndef VERSION_F2
void func_0055E400(DrawObjFull *o, f32 *m, s32 w) {
    extern u8 D_006D5B20[];         /* by weapon: its shell (0xFF: none) */
    extern u8 D_006D5A98[];         /* the shells' effects */
    extern f32 D_006D5AB0[][3];     /* where they come out */
    f32 v[3];
    f32 at[4];
    Obj250L *p;
    u8 k = D_006D5B20[w];

    if (k == 0xFF) {
        return;
    }
    if ((p = func_00620B70(D_006D5A98[k])) != NULL) {
        p->unk0 = 1;
        p->unk2 = 6;
        p->unkC = 0;
        p->unkE = 0;
        p->unk10 = 0;
        p->unk30 = 0;
        p->id = D_006D5A98[k];
        p->unk23A = func_003426E0(p->id);
        p->unk1F4 = D_00363950;
        p->kind = 7;
        p->update = func_0055E580;
        p->unk4 = k;
        p->draw = D_00341EB0;
        p->target = o;
        func_0018F7C0((f32 *)&p->unk50);
        func_0018FAB0(at, m);
        func_001913A0(v, D_006D5AB0[k], m);
        func_003404F0(at, at, v);
        func_00340210(0, 0x10000 - func_0055EA60(m), 0, (f32 *)&p->unk50);
        func_0018FA30(at[0], at[1], at[2], (f32 *)&p->unk50);
        p->mtx = &p->unk50;
        p->flags = 0x8193;
        p->unk5 = 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00717AB8[];
extern f32 F2_D_00717AD0[][3];
extern u8 F2_D_00717B70[];
s32 func_001AF500(void);

void func_0055E400(DrawObjFull *o, f32 *m, s32 w) {
    u8 frame[0x90];
    Vec3 v;
    Obj250L *temp_v0;
    s32 temp_s2;
    u8 *temp_s3;

    u8 temp_s4;

    if (((w != 0xA) && (w != 0xE)) || !(D_0048BF60.unkC6 & 1) || (func_001AF500() != 1)) {
        temp_s4 = F2_D_00717B70[w];
        if (temp_s4 != 0xFF) {
            temp_s2 = temp_s4 & 0xFF;
            temp_s3 = &F2_D_00717AB8[temp_s2];
            temp_v0 = func_00620B70((s16) *temp_s3);
            if (temp_v0 != NULL) {
                temp_v0->unk0 = 1;
                temp_v0->unk2 = 6;
                temp_v0->id = (s16) *temp_s3;
                temp_v0->unk1F4 = D_00363950;
                temp_v0->kind = 7;
                temp_v0->update = func_0055E580;
                temp_v0->unk4 = temp_s4;
                temp_v0->draw = D_00341EB0;
                temp_v0->target = o;
                func_0018F7C0(temp_v0->unk50.m[0]);
                func_0018FAB0(&v.x, (const f32 *)m);
                func_001913A0((f32 *)(frame + 0x70), F2_D_00717AD0[temp_s2], m);
                func_003404F0((f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) &v.x), (const f32 *)((Vec3 *) (frame + 0x70)));
                func_00340210(0, 0x10000 - func_0055EA60(m), 0, (f32 *)&temp_v0->unk50);
                func_0018FA30(v.x, v.y, v.z, temp_v0->unk50.m[0]);
                temp_v0->mtx = &temp_v0->unk50;
                temp_v0->flags = 0x8193;
            }
        }
    }
}
#endif
#endif

extern Shot D_003BD5B0[0x40];

/* A free shot, put first (where 0) or last in the list. */
Shot *func_00551E30(s32 where) {
    extern Shot *D_00386850[0x40];  /* the free ones */
    extern s16 D_0023BDA4;          /* free */
    extern Shot *D_0023BDA8;        /* last */
    extern Shot *D_0023BDAC;        /* first */
    Shot *p;

    if (D_0023BDA4 == 0) {
        return NULL;
    }
    D_0023BDA4--;
    p = D_00386850[D_0023BDA4];
    memset(p, 0, sizeof(Shot));
    p->index = (u32)((u8 *)p - (u8 *)D_003BD5B0) / sizeof(Shot);
    if (D_0023BDAC == NULL) {
        D_0023BDA8 = p;
        D_0023BDAC = p;
        p->prev = NULL;
        p->next = NULL;
    } else if (where == 0) {
        p->next = D_0023BDAC;
        p->prev = NULL;
        D_0023BDAC->prev = p;
        D_0023BDAC = p;
    } else {
        p->next = NULL;
        p->prev = D_0023BDA8;
        D_0023BDA8->next = p;
        D_0023BDA8 = p;
    }
    return p;
}

typedef struct {
    s16 v[4];
} Rot4;

/* The shot itself, of o's item in hand: from pos along m (the ones that stay in the hand, and the
   thrown ones, from the item's own place), with the weapon's attack. */
void func_005521B0(DrawObjFull *o, f32 *m, f32 *pos, u8 item);
#ifdef NON_MATCHING   /* the slot's obj address (+0x1C) folds into the symbol in the original */
void func_005521B0(DrawObjFull *o, f32 *m, f32 *pos, u8 item) {
    extern s16 D_0023BDA4;
    s8 w = func_00584800(item);
    Shot *t;
    ItemObj **obj;
    u32 fl;

    if (o->unk1E2 == D_00306590.unk1C && item != 0 && *(obj = (ItemObj **)&D_003967D0[item].obj) != NULL &&
        (t = func_00551E30(1)) != NULL) {
        t->active = 1;
        t->type = 9;
        t->item = item;
        t->kind = 0;
        t->unk30 = 0xFF;
        t->update = func_00552940;
        t->draw = D_00341EB0;
        t->owner = o;
        t->unk31 = 0x40 - D_0023BDA4;
        t->unk12 = 1;
        t->vel[1] = 0.0f;
        t->vel[0] = 0.0f;
        t->vel[2] = 0.0f;
        o->unkF4[0x115 - 0xF4] &= 0xFE;
        if (func_00583E30(item)->flags & 0x1000000) {
            t->kind = 9;
            t->unk12 = -1;
            *(Vec3 *)t->pos = *(Vec3 *)(*obj)->pos;
            t->mtx = *(Mat44 *)(*obj)->mat;
            *(Rot4 *)t->rot = *(Rot4 *)&o->unk90;
            func_005A9960(t, D_006E5940[w].unk6[0], 0);
            return;
        }
        fl = D_006E5940[w].flags;
        if (fl & 0x10400) {
            t->kind = 2;
            t->unk12 = -1;
            *(Vec3 *)t->pos = *(Vec3 *)(*obj)->pos;
            t->mtx = *(Mat44 *)(*obj)->mat;
            func_005A9960(t, D_006E5940[w].unk6[0], 0);
            return;
        }
        if (fl & 0x10) {
            t->kind = 1;
            t->unk12 = 3;
        }
        *(Vec3 *)t->pos = *(Vec3 *)pos;
        t->mtx = *(Mat44 *)m;
        if (fl & 0x100000) {
            t->kind = 0xF;
            t->weapon = w;
            t->unk12 = -1;
        }
        func_005A9960(t, D_006E5940[w].unk6[0], 0);
    }
}
#endif

static inline void clear(u8 *p, s32 n) {
    if (p != NULL) {
        do {
            *p++ = 0;
        } while (--n != 0);
    }
}

/* A gun fires: the shake, the flash, its light, the shell and the shot. */
void func_0062CF10(DrawObjFull *o, u8 item);
#ifdef NON_MATCHING   /* addresses of the vectors' parts kept in registers in ours */
#ifndef VERSION_F2
void func_0062CF10(DrawObjFull *o, u8 item) {
    extern f32 D_006E6D30[][8];     /* how far the muzzle is, by hold and character */
    extern f32 D_00239E94;
    extern f32 D_00239CDC;          /* pi / 2 */
    Vec3 pos;
    Vec3 at;
    Vec3 dir;
    f32 flat[16];
    f32 m[16];
    ItemObj *it;

    clear((u8 *)&dir, 0xC);
    if (D_006E5940[(u16)o->unkCA8].flags & 0x10) {
        it = D_003967D0[item].obj;
        if (it != NULL) {
            func_00634260(o, 5);
            func_001913A0(&at.x, (f32 *)D_006E5940[(u16)o->unkCA8].unk38, it->mat);
            at.x += it->pos[0];
            at.y += it->pos[1];
            at.z += it->pos[2];
            func_0018F7C0(m);
            func_0018FB70(D_00239E94, m);
            func_0018FAD0(D_00239CDC, m);
            func_00190DB0(m, it->mat);
            func_0018F7C0(flat);
            func_00190ED0(flat, m);
            pos.x = at.x;
            pos.y = at.y;
            pos.z = at.z;
            if (o->act[0] == 5) {
                if ((u16)o->unkCA8 != 0 && (D_006E5940[(u16)o->unkCA8].flags & 0x800)) {
                    func_001B7310(o, 0);
                    if (!(D_006E5940[(u16)o->unkCA8].flags & 0x20000)) {
                        func_006801A0(o, it->pos);
                        func_005AC8D0(o, m, &at.x, D_006E5940[(u16)o->unkCA8].unk6[1]);
                        func_0055E400(o, it->mat, (u16)o->unkCA8 - 1);
                    }
                    func_00682090(o, 0);
                }
            } else {
#ifdef PLATFORM_PC
                if (func_001AF540(o) == 1 && pc_third_person() && o->act[0] == 2) {
                    pc_third_shot(&pos.x, flat);
                }
#endif
                dir.z = D_006E6D30[D_006E5940[(u16)o->unkCA8].hold][o->unkB98];
                func_00191410(&dir.x, flat);
                pos.x += dir.x;
                pos.y += dir.y;
                pos.z += dir.z;
                func_005521B0(o, flat, &pos.x, item);
                func_001B7310(o, 0);
                if (!(D_006E5940[(u16)o->unkCA8].flags & 0x20000)) {
                    func_006801A0(o, it->pos);
                    if ((u16)o->unkCA8 != 0xC) {
                        func_0055E400(o, it->mat, (u16)o->unkCA8 - 1);
                    }
                    if (o->act[0] == 2) {
                        if (o->act[1] == 2 || o->act[1] == 0xC) {
                            if (o->act[3] == 0) {
                                func_005AC8D0(o, m, &at.x, D_006E5940[(u16)o->unkCA8].unk6[1]);
                            }
                        }
                    }
                }
                func_00682090(o, 0);
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239CDC;
extern f32 D_00239DD8;
extern void *D_003967EC[][15];
extern u8 D_006E5945[];
extern u8 D_006E5947[];
extern f32 D_006E6D30[][8];
void F2_func_005AF2E0(u8 *arg0, f32 *arg1, u8 *arg2, u32 arg3);

void func_0062CF10(DrawObjFull *o, u8 item) {
    u8 frame[0xF0];
    Vec3 v3;
    Vec3 v2;
    Vec3 v;
    f32 *var_a0;
    s32 var_v1;
    u32 temp_a0;
    u32 temp_v1;

    u8 *temp_s0;

    var_v1 = 0xC;
    var_a0 = &v.x;
    if (var_a0 != NULL) {
        do {
            FIELD(var_a0, s8, 0) = 0;
            var_v1 -= 1;
            var_a0 = (f32 *)((u8 *)var_a0 + 1);
        } while (var_v1 != 0);
    }
    temp_a0 = D_006E5940[(u16)o->unkCA8].flags;
    if (temp_a0 & 0x10000) {
        func_00634260(o, 5);
        return;
    }
    if ((temp_a0 & 0x10) && (temp_s0 = *D_003967EC[item & 0xFF], (temp_s0 != NULL))) {
        func_00634260(o, 5);
        func_001913A0(&v2.x, (f32 *) D_006E5940[(u16)o->unkCA8].unk38, (const f32 *)((u8 *)temp_s0 + 0x1C0));
        v2.x += FIELD(temp_s0, f32, 0x200);
        v2.y += FIELD(temp_s0, f32, 0x204);
        v2.z += FIELD(temp_s0, f32, 0x208);
        func_0018F7C0((f32 *)(frame + 0x40));
        func_0018FB70(D_00239DD8, (f32 *)(frame + 0x40));
        func_0018FAD0(D_00239CDC, (f32 *)(frame + 0x40));
        func_00190DB0((f32 *)(frame + 0x40), (const f32 *)((u8 *)temp_s0 + 0x1C0));
        func_0018F7C0((f32 *)(frame + 0x80));
        func_00190ED0((f32 *)(frame + 0x80), (const f32 *)(frame + 0x40));
        v3.x = v2.x;
        v3.y = v2.y;
        v3.z = v2.z;
        if (o->act[0] == 5) {
            if (((u16)o->unkCA8 != 0) && (D_006E5940[(u16)o->unkCA8].flags & 0x800)) {
                func_001B7310(o, 0);
                if (!(D_006E5940[(u16)o->unkCA8].flags & 0x20000)) {
                    func_006801A0(o, (f32 *)((u8 *)temp_s0 + 0x200));
                    if (func_001B6980(0xAF) == 0) {
                        F2_func_005AF2E0((u8 *) o, (f32 *)(frame + 0x40), (u8 *) &v2.x, (u32)FIELD((D_006E5947 + ((u16)o->unkCA8 * 0x44)), u8, 0));
                    }
                    func_0055E400(o, (f32 *)((u8 *)temp_s0 + 0x1C0), (u16)o->unkCA8 - 1);
                }
                func_00682090(o, 0);
            }
        } else {
 #ifdef PLATFORM_PC
            if (func_001AF540(o) == 1 && pc_third_person() && o->act[0] == 2) {
                pc_third_shot(&v3.x, (f32 *)(frame + 0x80));
            }
 #endif
            v.z = D_006E6D30[FIELD((D_006E5945 + ((u16)o->unkCA8 * 0x44)), u8, 0)][o->unkB98];
            func_00191410(&v.x, (const f32 *)(frame + 0x80));
            v3.x += v.x;
            v3.y += v.y;
            v3.z += v.z;
            func_005521B0(o, (f32 *)(frame + 0x80), &v3.x, item);
            func_001B7310(o, 0);
            temp_v1 = D_006E5940[(u16)o->unkCA8].flags;
            if (!(temp_v1 & 0x20000)) {
                if (!(temp_v1 & 0x800000)) {
                    func_006801A0(o, (f32 *)((u8 *)temp_s0 + 0x200));
                }
                if (((s32)(u16)o->unkCA8 < 0xC) || ((s32)(u16)o->unkCA8 >= 0xF)) {
                    func_0055E400(o, (f32 *)((u8 *)temp_s0 + 0x1C0), (u16)o->unkCA8 - 1);
                }
                if ((D_006E5940[(u16)o->unkCA8].flags & 0x10) && (o->act[3] == 0) && (func_001B6980(0xAF) == 0)) {
                    F2_func_005AF2E0((u8 *) o, (f32 *)(frame + 0x40), (u8 *) &v2.x, (u32)FIELD((D_006E5947 + ((u16)o->unkCA8 * 0x44)), u8, 0));
                }
            }
            func_00682090(o, 0);
        }
    }
}
#endif
#endif

/* The item in o's hand moves with it: motion a (0 firing (empty: 4), 1, 2, 3) of its own ones
   (by kind of motions, shared or not), for players. */
void func_00682090(DrawObjFull *o, s32 a) {
    extern u8 D_00713FC0[][0x800];  /* the items' motions, per player */
    ItemObj *it;
    s32 *t;

    if (o->unkC7C == 0) {
        return;
    }
    it = D_003967D0[o->unkC7C].obj;
    if (it == NULL) {
        return;
    }
    if (o->type == 0) {
        it->anim = 1;
        t = (s32 *)D_00713FC0[o->kind];
        it->animData = (u8 *)t;
    } else {
        it->anim = 0;
        return;
    }
    if (a == 0) {
        if (D_003967D0[o->unkC7C].unk24 != 0) {
            if (*(u8 *)&o->unkB99 == 0) {
                it->animTbl = (s32 *)t[0];
            } else {
                it->animTbl = (s32 *)t[1];
            }
        } else {
            if (*(u8 *)&o->unkB99 == 0) {
                it->animTbl = (s32 *)t[8];
            } else {
                it->animTbl = (s32 *)t[9];
            }
        }
    } else if (a == 1) {
        if (*(u8 *)&o->unkB99 == 0) {
            it->animTbl = (s32 *)t[2];
        } else {
            it->animTbl = (s32 *)t[3];
        }
    } else if (a == 2) {
        if (*(u8 *)&o->unkB99 == 0) {
            it->animTbl = (s32 *)t[4];
        } else {
            it->animTbl = (s32 *)t[5];
        }
    } else {
        if (*(u8 *)&o->unkB99 == 0) {
            it->animTbl = (s32 *)t[6];
        } else {
            it->animTbl = (s32 *)t[7];
        }
    }
    if (it->animTbl == NULL) {
        it->anim = 0;
        return;
    }
    it->frame = 0;
    it->done[0] = 0;
    it->done[1] = 0;
    it->done[2] = 0;
    it->done[3] = 0;
    it->done[4] = 0;
    it->done[5] = 0;
    it->unk3E[0] = 0;
    it->animTbl = (s32 *)((s32)it->animTbl + (s32)it->animData);
}

typedef struct {
    u8 unk0[0x11D2];
    u8 items[4][8];     /* 0x11D2: (D_0048BDE2) the NPCs' items, by player */
} NpcItems;

/* Gives NPC who's n more items (list; the carried ones that are its own): sorted by kind, up to 8
   of each; how many it took. */
s8 func_005859B0(s8 who, u8 *list, s32 n);
#ifdef NON_MATCHING   /* matches with func_00583DD0 static */
#ifndef VERSION_F2
s8 func_005859B0(s8 who, u8 *list, s32 n) {
    extern NpcItems D_0048AC10;
    u8 kinds[4][8];
    s32 num[4];
    s8 got = 0;
    ItemSlot *e;
    s32 i;
    s32 j;
    s32 k;
    s32 m;
    u8 s;

    clear((u8 *)num, sizeof(num));
    for (i = 0; i < 8; i++) {
        s = D_0048AC10.items[who][i];
        if (s == 0) {
            continue;
        }
        if (D_003967D0[s].active == 0) {
            continue;
        }
        k = func_00583DD0(&D_003967D0[s])->unk15[0];
        kinds[k][num[k]] = s;
        num[k]++;
    }
    for (i = 0; i < n; i++) {
        s = list[i];
        if (s == 0) {
            continue;
        }
        e = &D_003967D0[s];
        if (e->active == 0 || func_00583EA0(s, 0x40) != 0 || (u16)e->owner != who + 1) {
            continue;
        }
        k = func_00583DD0(e)->unk15[0];
        if (num[k] < 8) {
            e->unk2A = 0;
            got++;
            kinds[k][num[k]] = list[i];
            num[k]++;
        }
    }
    if (got <= 0) {
        return 0;
    }
    memset(D_0048AC10.items[who], 0, 8);
    for (k = 3, m = 0; k >= 0; k--) {
        for (j = 0; j < num[k]; j++) {
            if (m >= 8) {
                break;
            }
            D_0048AC10.items[who][m++] = kinds[k][j];
        }
    }
    return got;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s8 func_005859B0(s8 who, u8 *list, s32 n) {
    u8 frame[0xC0];
    ItemSlot *temp_a0;
    ItemSlot *temp_s0;
    s32 var_a0;
    s32 var_a2;
    s32 var_a3;
    s32 var_a4;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_3;
    s64 temp_a1;
    s64 var_s4;
    s8 *var_v1;
    u8 *temp_s2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a3;
    s32 temp_v0;
    s32 temp_v1_2;
    u8 *temp_a0_2;
    u8 *temp_s3;
    u8 *temp_v0_2;
    u8 *temp_v1;
    u8 *var_v0_2;

    var_v0 = 0x10;
    var_v1 = (s8 *)(frame + 0x90);
    var_s4 = 0;
    if (var_v1 != NULL) {
        do {
            *var_v1 = 0;
            var_v0 -= 1;
            var_v1 += 1;
        } while (var_v0 != 0);
    }
    temp_a1 = (s8)(who);
    var_a2 = 0;
    temp_s3 = (u8 *)(u8 *)&D_0048AC10 + (temp_a1 * 8);
    var_v0_2 = temp_s3;
    do {
        temp_a3 = FIELD(var_v0_2, u8, 0x12D6);
        if (temp_a3 != 0) {
            temp_a0 = &D_003967D0[temp_a3];
            if (temp_a0->active != 0) {
                temp_v0 = func_00583DD0(temp_a0)->unk15[0];
                temp_a0_2 = (u8 *)((temp_v0 * 4) + (s32)frame);
                FIELD((FIELD(temp_a0_2, s32, 0x90) + ((temp_v0 * 8) + (s32)frame)), u8, 0xA0) = temp_a3;
                FIELD(temp_a0_2, s32, 0x90) = (s32) (FIELD(temp_a0_2, s32, 0x90) + 1);
            }
        }
        var_a2 += 1;
        var_v0_2 = (u8 *)temp_s3 + var_a2;
    } while (var_a2 < 8);
    var_s1 = 0;
loop_15:
    temp_s2 = &list[var_s1];
    if (var_s1 < n) {
        temp_a0_3 = *temp_s2;
        if (temp_a0_3 != 0) {
            temp_s0 = &D_003967D0[temp_a0_3];
            if ((temp_s0->active != 0) && (func_00583EA0(temp_a0_3, 0x40) == 0) && ((u16) temp_s0->owner == (temp_a1 + 1))) {
                temp_a0_4 = func_00583DD0(temp_s0)->unk15[0];
                temp_v1 = (u8 *)((temp_a0_4 * 4) + (s32)frame);
                if (FIELD(temp_v1, s32, 0x90) < 8) {
                    temp_s0->unk2A = 0;
                    var_s4 = (s8)((var_s4 + 1));
                    FIELD((FIELD(temp_v1, s32, 0x90) + ((temp_a0_4 * 8) + (s32)frame)), u8, 0xA0) = (u8) *temp_s2;
                    FIELD(temp_v1, s32, 0x90) = (s32) (FIELD(temp_v1, s32, 0x90) + 1);
                }
            }
        }
        var_s1 += 1;
        goto loop_15;
    }
    if (((s8)(var_s4)) <= 0) {
        return 0;
    }
    memset((u8 *)temp_s3 + 0x12D6, 0, 8U);
    var_a0 = 3;
    var_a3 = 0;
    var_v0_3 = 3 * 8;
    do {
        var_a4 = 0;
loop_22:
        if (var_a4 < FIELD(((var_a0 * 4) + (s32)frame), s32, 0x90)) {
            if (var_a3 < 8) {
                temp_v0_2 = (u8 *)temp_s3 + var_a3;
                temp_v1_2 = FIELD((var_v0_3 + (s32)frame + 0xA0 + var_a4), u8, 0);
                var_a3 += 1;
                var_a4 += 1;
                FIELD(temp_v0_2, u8, 0x12D6) = temp_v1_2;
                goto loop_22;
            }
        }
        var_a0 -= 1;
        var_v0_3 = var_a0 * 8;
    } while (var_a0 >= 0);
    return (s8) var_s4;
}
#endif
#endif

f32 func_003400C0(s16 a);
s32 func_005494C0(const f32 *from, const f32 *to, f32 *hit, f32 *normal, s32 mask, s32 b, u32 *kind);
s32 func_0054D420(const f32 *from, const f32 *to, f32 *hit, f32 *n, s32 a, s32 b, u8 *what);

/* A shell in the air: 45 frames; it comes off walls and the floor, and sinks into water. */
#ifdef NON_MATCHING   /* registers */
#ifndef VERSION_F2
void func_0055E580(Obj250L *p) {
    extern f32 D_006D5AB0[][3];
    DrawObjFull *o;
    Vec3 to;
    Vec3 from;
    f32 n[4];
    Vec3 hit;
    u32 kind;
    u8 what;
    s32 bounced;

    switch (STATE(p, 0)) {
    case 0:
        STATE(p, 0)++;
        p->unk1 = 1;
        p->unk1F8 = *(s32 *)((u8 *)p->unk1F4 + 0x18);
        p->unkC = 45;
        p->unkE = 0;
        p->unk33[0] = 0;
        p->pos.x = D_006D5AB0[p->unk4][0];
        p->pos.y = D_006D5AB0[p->unk4][1];
        p->pos.z = D_006D5AB0[p->unk4][2];
        p->ofs[0] = p->ofs[1] = p->ofs[2] = 0.0f;
        p->unkD8[0] = p->unkD8[1] = p->unkD8[2] = 0.0f;
        p->unkB4[0] = p->unkB4[1] = p->unkB4[2] = 1.0f;
        p->rot[0] = p->rot[1] = p->rot[2] = 0;
        p->colour[0] = p->colour[1] = p->colour[2] = 1.0f;
        p->colour[3] = 1.0f;
        p->vel[0] = 2.0f;
        p->acc[0] = 0.0f;
        p->vel[1] = 3.0f;
        p->acc[1] = -0.5f;
        p->vel[2] = 0.0f;
        p->acc[2] = 0.0f;
        if ((u16)p->id == 0x14) {
            p->vel[0] *= 3.0f;
        }
        if ((u16)p->id == 0x16) {
            p->vel[0] *= 2.0f;
        }
    case 1:
        if (--p->unkC < 0) {
            STATE(p, 0)++;
            break;
        }
        if (p->unkE != 0) {
            if (--p->unkE < 0) {
                p->unkE = 0;
            }
        }
        p->unkD8[0] += p->vel[0];
        p->vel[0] += p->acc[0];
        p->unkD8[1] += p->vel[1];
        p->vel[1] += p->acc[1];
        *(Vec3 *)p->ofs = p->pos;
        func_001913A0(&p->pos.x, p->unkD8, (f32 *)&p->unk50);
        bounced = 0;
        p->rot[0] += 0x2000;
        func_0018FAB0(&hit.x, (f32 *)&p->unk50);
        to.x = p->pos.x + hit.x;
        to.y = p->pos.y + hit.y;
        to.z = p->pos.z + hit.z;
        from.x = p->ofs[0] + hit.x;
        from.y = p->ofs[1] + hit.y;
        from.z = p->ofs[2] + hit.z;
        if (func_005494C0(&from.x, &to.x, &hit.x, n, 0x2FFFF, 0, &kind) != 0) {
            bounced = 1;
            p->pos.x = hit.x - p->pos.x;
            p->pos.y = hit.y - p->pos.y;
            p->pos.z = hit.z - p->pos.z;
            p->vel[0] = -p->vel[0];
        }
        func_0018FAB0(&hit.x, (f32 *)&p->unk50);
        to.x = p->pos.x + hit.x;
        to.y = p->pos.y + hit.y;
        to.z = p->pos.z + hit.z;
        from.x = p->ofs[0] + hit.x;
        from.y = p->ofs[1] + hit.y;
        from.z = p->ofs[2] + hit.z;
        if (func_0054D420(&from.x, &to.x, &hit.x, n, 0, 0, &what) != 0) {
            if (what != 0x81) {
                p->pos.x += to.x - hit.x;
                p->pos.y += to.y - hit.y;
                p->pos.z += to.z - hit.z;
                p->vel[0] = func_003400C0(func_001ADEF0(1));
                p->acc[0] = 0.0f;
                p->vel[1] = 3.0f;
                p->acc[1] = -0.5f;
                bounced = 1;
            } else {
                p->unk33[0] = 1;
            }
        }
        if (bounced && p->unkE == 0) {
            p->unkE = 4;
            if (p->unk33[0] == 0) {
                o = p->target;
                if (o->type == 0) {
                    func_001B7A70(o->kind + 8, 4, o->kind, &hit.x, 1, 0, 0);
                } else {
                    func_001B71C0(o, 7);
                }
            }
        }
        break;
    case 2:
        func_00620530(p);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 F2_D_00717AD0[][3];
extern f32 F2_D_00717BC0[];

void func_0055E580(Obj250L *p) {
    u8 frame[0xF0];
    f32 *temp_a3;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 var_s4;
    s32 temp_v1;
    s32 temp_a1;
    s32 temp_a2;
    u8 *temp_a0;

    temp_a1 = p->unk8[0];
    if (temp_a1 != 1) {
        if (temp_a1 != 0) {
            func_00620530(p);
        } else {
            p->unk8[0] = temp_a1 + 1;
            p->unk1 = 1;
            p->unk1F8 = FIELD(p->unk1F4, s32, 0x18);
            p->unkC = 0x2D;
            p->unkE = 0;
            p->unk33[0] = 0;
            temp_a3 = F2_D_00717AD0[p->unk4];
            p->pos.x = FIELD(temp_a3, f32, 0);
            p->pos.y = temp_a3[1];
            p->pos.z = temp_a3[2];
            p->vel[0] = 2.0f;
            p->vel[1] = 3.0f;
            p->acc[1] = -0.5f;
            FIELD(p, s16, 0x98) = 0x2000;
            temp_v1 = (u16) p->id;
            if (temp_v1 == 0x14) {
                p->vel[0] *= 3.0f;
            } else if (temp_v1 == 0x16) {
                p->vel[0] *= 2.0f;
            } else if (temp_v1 == 0x1B) {
                p->vel[0] *= 2.0f;
                FIELD(p, s16, 0x98) = 0xC00;
            }
            p->unk206 = func_001ADEF0(1);
            p->vel[0] += F2_D_00717BC0[(u16) p->unk206 & 7];
            p->vel[1] += F2_D_00717BC0[(s32) ((u16) p->unk206 & 0x70) >> 4];
            goto block_11;
        }
    } else {
block_11:
        temp_v1_2 = p->unkC - 1;
        p->unkC = temp_v1_2;
        if (((s16)(temp_v1_2)) < 0) {
            p->unk8[0] += 1;
            return;
        }
        temp_v0 = p->unkE;
        if (temp_v0 != 0) {
            p->unkE = temp_v0 - 1;
            if (p->unkE < 0) {
                p->unkE = 0;
            }
        }
        p->unkD8[0] += p->vel[0];
        p->vel[0] += p->acc[0];
        p->unkD8[1] += p->vel[1];
        p->vel[1] += p->acc[1];
        p->ofs[0] = p->pos.x;
        p->ofs[1] = p->pos.y;
        p->ofs[2] = p->pos.z;
        func_001913A0(&p->pos.x, p->unkD8, p->unk50.m[0]);
        var_s4 = 0;
        p->rot[0] += FIELD(p, s16, 0x98);
        func_0018FAB0((f32 *)(frame + 0xD8), (const f32 *)&p->unk50);
        FIELD(frame, f32, 0xB8) = p->pos.x + FIELD(frame, f32, 0xD8);
        temp_f3 = FIELD(frame, f32, 0xDC);
        FIELD(frame, f32, 0xBC) = p->pos.y + temp_f3;
        temp_f2 = FIELD(frame, f32, 0xE0);
        FIELD(frame, f32, 0xC0) = p->pos.z + temp_f2;
        FIELD(frame, f32, 0xA8) = p->ofs[0] + FIELD(frame, f32, 0xD8);
        FIELD(frame, f32, 0xAC) = p->ofs[1] + temp_f3;
        FIELD(frame, f32, 0xB0) = p->ofs[2] + temp_f2;
        if (func_005494C0((const f32 *)(frame + 0xA8), (const f32 *)(frame + 0xB8), (f32 *)(frame + 0xD8), (f32 *)(frame + 0xC8), 0x2FFFF, 0, (u32 *)((s32 *)(frame + 0xE8))) != 0) {
            var_s4 = 1;
            p->pos.x = FIELD(frame, f32, 0xD8) - p->pos.x;
            p->pos.y = FIELD(frame, f32, 0xDC) - p->pos.y;
            p->pos.z = FIELD(frame, f32, 0xE0) - p->pos.z;
            p->vel[0] = -p->vel[0];
        }
        func_0018FAB0((f32 *)(frame + 0xD8), (const f32 *)&p->unk50);
        FIELD(frame, f32, 0x88) = p->pos.x + FIELD(frame, f32, 0xD8);
        temp_f3_2 = FIELD(frame, f32, 0xDC);
        FIELD(frame, f32, 0x8C) = p->pos.y + temp_f3_2;
        temp_f2_2 = FIELD(frame, f32, 0xE0);
        FIELD(frame, f32, 0x90) = p->pos.z + temp_f2_2;
        FIELD(frame, f32, 0x78) = p->ofs[0] + FIELD(frame, f32, 0xD8);
        FIELD(frame, f32, 0x7C) = p->ofs[1] + temp_f3_2;
        FIELD(frame, f32, 0x80) = p->ofs[2] + temp_f2_2;
        if (func_0054D420((const f32 *)(frame + 0x78), (const f32 *)(frame + 0x88), (f32 *)(frame + 0xD8), (f32 *)(frame + 0x98), 0, 0, (frame + 0xEF)) != 0) {
            if (FIELD(frame, u8, 0xEF) != 0x81) {
                p->pos.x += FIELD(frame, f32, 0x88) - FIELD(frame, f32, 0xD8);
                p->pos.y += FIELD(frame, f32, 0x8C) - FIELD(frame, f32, 0xDC);
                p->pos.z += FIELD(frame, f32, 0x90) - FIELD(frame, f32, 0xE0);
                p->vel[0] = func_003400C0(p->unk206);
                p->acc[0] = 0.0f;
                p->vel[1] = 3.0f;
                var_s4 = 1;
                p->acc[1] = -0.5f;
            } else {
                p->unk33[0] = 1;
            }
        }
        if ((var_s4 != 0) && (p->unkE == 0)) {
            p->unkE = 4;
            temp_a0 = p->target;
            if (p->unk33[0] == 0) {
                if (FIELD(temp_a0, u8, 2) == 0) {
                    temp_a2 = FIELD(temp_a0, u8, 3);
                    func_001B7A70(temp_a2 + 8, 4, (s32) temp_a2, (f32 *)(frame + 0xD8), 1, 0, 0);
                    return;
                }
                func_001B71C0((DrawObjFull *) temp_a0, 7);
            }
        }
    }
}
#endif
#endif

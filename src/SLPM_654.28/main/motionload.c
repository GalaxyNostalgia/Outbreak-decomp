#include "common.h"
#include "options.h"
#include "game.h"
#include "motion.h"
#include "object.h"
#include "model.h"

/* Loading motion files: a list of 20 groups {count, offset of count motion offsets}; each motion
   is decoded (func_001A1540) into a memory handle the first time and its offset slot is replaced
   by {-1, handle}. */

typedef struct {
    u32 count;
    s32 offs;           /* 0x04: offset of count motion offsets (-1: none) */
} MotionGroup;

typedef struct {
    u8 unk0[0x14];
    void *data;         /* 0x14 */
    u8 unk18[0x20 - 0x18];
} MotionTmp;

extern u8 *D_003065DC;
typedef struct {
    u16 index;
    u16 anim;
} MotionBase;
extern MotionBase D_00218E40[];
s32 func_00191ED0(MotionTmp *tmp);
void func_001D6680(MotionTmp *tmp, u8 *work, s32 *src);
s32 func_00191F70(s32 handle);
void func_001A1540(MotionTmp *tmp, u8 *work, s32 *src);

void func_001D4880(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode);
#ifdef NON_MATCHING   /* first draft (callers depend on func_001D4880's registers) */
#ifndef VERSION_F2
void func_001D4880(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode) {
    MotionTmp tmp;
    u16 h;
    u16 *slot;
    u32 count;
    s32 *offs;
    s32 *m;
    u8 *work;
    u8 *end;
    u8 used;
    s32 index;
    s32 row;
    u16 anim;
    u16 grp;
    u16 k;
    u16 j;

    grp = 0;
    set->loaded = 1;
    index = D_00218E40[mode].index;
    anim = D_00218E40[mode].anim;
    end = base + g->offs;
    work = (u8 *)(((u32)D_003065DC + size + 0x3F) & ~0x3F);
    for (; grp < 20; g++, grp++) {
        if ((u8 *)g >= end) {
            return;
        }
        count = g->count;
        if (count == 0) {
            continue;
        }
        row = grp * 100;
        offs = (s32 *)(base + g->offs);
        for (k = 0; k < count; k++) {
            j = k % set->per;
            if (j == 0) {
                used = 0;
            }
            if (offs[k] != -1) {
                m = (s32 *)(base + offs[k]);
                used = 1;
                if (m[0] == -1) {
                    set->anims[anim + j] = m[1];
                } else {
                    func_001D6680(&tmp, work, m);
                    h = func_00191ED0(&tmp);
                    slot = &set->anims[anim + j];
                    if (*slot != 0) {
                        func_00191F70(*slot);
                    }
                    *slot = h;
                    m[0] = -1;
                    m[1] = h;
                }
                set->index[index + row + k / set->per] = anim;
            }
            if (j == set->per - 1) {
                if (used) {
                    anim += set->per;
                }
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_001D4880(u8 *base, MotionSet *set, MotionGroup *g, s32 size, u8 mode) {
    u8 frame[0x150];
    s16 var_a1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_hi;
    s32 temp_v0;
    s32 var_fp;
    s32 var_s3;
    s32 var_s6;
    s32 var_s7;
    s32 var_v1_2;
    u16 temp_s7;
    u32 temp_s0;
    u32 temp_v1;
    u8 *temp_s1;
    u8 temp_a2;
    u8 *var_s4;

    u8 *var_v1;

    var_fp = 0;
    var_s4 = (u8 *)g;
    var_s3 = 5;
    FIELD(frame, s32, 0xC0) = mode & 0xFF;
    FIELD(frame, u8 *, 0x120) = base;
    set->loaded = 1;
    FIELD(frame, u8 *, 0xF0) = &base[FIELD(g, s32, 4)];
    FIELD(frame, s32, 0xD0) = (D_00306590.unk4C + size + 0x3F) & ~0x3F;
loop_29:
    temp_a0 = var_fp & 0xFFFF;
    if (temp_a0 < 0x14) {
        if ((u32)var_s4 < (u32)FIELD(frame, u8 *, 0xF0)) {
            temp_v1 = FIELD(var_s4, u32, 0);
            FIELD(frame, u32, 0x110) = temp_v1;
            if (temp_v1 != 0) {
                var_s6 = 0;
                FIELD(frame, s32, 0xB0) = temp_a0 * 0x64;
                FIELD(frame, u8 *, 0x100) = (u8 *)(FIELD(frame, u8 *, 0x120) + FIELD(var_s4, s32, 4));
loop_27:
                temp_s0 = var_s6 & 0xFFFF;
                if (temp_s0 < FIELD(frame, u32, 0x110)) {
                    temp_a2 = set->per;
                    temp_hi = (s32)temp_s0 % (s32)temp_a2;
                    if (temp_hi == 0) {
                        FIELD(frame, u8, 0xE0) = 0;
                    }
                    temp_a1 = FIELD((FIELD(frame, u8 *, 0x100) + ((var_s6 & 0xFFFF) * 4)), s32, 0);
                    if ((temp_a1 != -1) && ((FIELD(frame, u8, 0xE0) = 1, (temp_hi != 0)) || (set->index[FIELD(frame, s32, 0xB0) + ((s32)temp_s0 / (s32)temp_a2)] == 0))) {
                        temp_s1 = (u8 *)(FIELD(frame, u8 *, 0x120) + temp_a1);
                        if (FIELD(frame, s32, 0xC0) == 0) {
                            var_s7 = var_s3 + temp_hi;
                        } else {
                            var_s7 = (0x7D0 - var_s3) + temp_hi;
                        }
                        if (FIELD(temp_s1, s32, 0) == -1) {
                            set->anims[var_s7] = (u16)FIELD(temp_s1, s32, 4);
                        } else {
                            func_001D6680((MotionTmp *)(frame + 0x130), (u8 *) FIELD(frame, s32, 0xD0), (s32 *) temp_s1);
                            temp_v0 = func_00191ED0((MotionTmp *)(frame + 0x130));
                            FIELD(frame, u16 *, 0xA0) = &set->anims[var_s7];
                            temp_s7 = temp_v0 & 0xFFFF;
                            if (set->anims[var_s7] != 0) {
                                func_00191F70(set->anims[var_s7] & 0xFFFF);
                            }
                            *FIELD(frame, u16 *, 0xA0) = temp_s7;
                            FIELD(temp_s1, s32, 0) = -1;
                            FIELD(temp_s1, s32, 4) = (s32)(temp_s7 & 0xFFFF);
                        }
                        if (FIELD(frame, s32, 0xC0) == 0) {
                            var_a1 = var_s3 | 0x8000;
                            var_v1 = (u8 *)set + ((FIELD(frame, s32, 0xB0) + ((s32)temp_s0 / (s32)set->per)) * 2);
                        } else {
                            var_a1 = 0x7D0 - var_s3;
                            var_v1 = (u8 *)set + ((FIELD(frame, s32, 0xB0) + ((s32)temp_s0 / (s32)set->per)) * 2);
                        }
                        FIELD(var_v1, s16, 0xFA4) = var_a1;
                    }
                    var_v1_2 = var_s6 + 1;
                    if (temp_hi == (set->per - 1)) {
                        if (FIELD(frame, u8, 0xE0) != 0) {
                            var_s3 += set->per;
                        }
                        var_v1_2 = var_s6 + 1;
                    }
                    var_s6 = var_v1_2 & 0xFFFF;
                    goto loop_27;
                }
            }
            var_s4 = (u8 *)((u8 *)var_s4 + 8);
            var_fp = (var_fp + 1) & 0xFFFF;
            goto loop_29;
        }
    }
    if (FIELD(frame, s32, 0xC0) == 0) {
        set->used = var_s3 - 5;
        return;
    }
    set->usedBack = var_s3 - 5;
}
#endif
#endif

/* Motion file: {u16 count, u16 per, ...} then the groups at 8. */
void func_001D4B00(u16 *file, MotionSet *set, s32 size, u8 mode);
#ifdef NON_MATCHING   /* first draft (callers depend on func_001D4880's registers) */
void func_001D4B00(u16 *file, MotionSet *set, s32 size, u8 mode) {
    set->count = file[0];
    set->per = file[2];
    func_001D4880((u8 *)file, set, (MotionGroup *)(file + 4), size, mode);
}
#endif

extern MotionSet D_004B9AF0;
extern MotionSet D_004B7BA0;

/* The player motion file: the player's groups at 8, the shared ones at 0xA8. */
void func_001D4B90(s32 *file, s32 size, u8 mode);
void func_001D4C40(void);
#ifdef NON_MATCHING   /* first draft (callers depend on func_001D4880's registers) */
void func_001D4B90(s32 *file, s32 size, u8 mode) {
    s32 count = file[0];
    s32 per = file[1];

    D_004B9AF0.count = count & 0xFFFF;
    D_004B9AF0.per = per & 0xFFFF;
    func_001D4880((u8 *)file, &D_004B9AF0, (MotionGroup *)(file + 2), size, mode);
    D_004B7BA0.count = count & 0xFFFF;
    D_004B7BA0.per = per & 0xFFFF;
    func_001D4880((u8 *)file, &D_004B7BA0, (MotionGroup *)((u8 *)file + 0xA8), size, mode);
}
#endif

extern char D_00238350[];   /* "data\\rom\\motion\\player\\pc_000.bin" */
void func_001B0E90(void);
void func_001B1D40(void);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 unused);
s32 sprintf(char *dst, const char *fmt, ...);

/* The player motions (once). */
void func_001D4C40(void);
void func_001D4E10(u8 room);
#ifdef NON_MATCHING   /* first draft (callers depend on func_001D4880's registers) */
void func_001D4C40(void) {
    char name[0x80];
    u8 *buf;

    if (D_0048BF60.unk3F == 0) {
        func_001B0E90();
        buf = D_003065DC;
#ifdef VERSION_F2
        sprintf(name, D_00238350, D_00306590.unk1A);
#else
        sprintf(name, D_00238350);
#endif
        func_001D4B90((s32 *)buf, func_001CFBB0(name, buf, 0x20001, 0), 0);
        func_001B1D40();
        D_0048BF60.unk3F = 1;
    }
}
#endif

extern char D_00238380[];   /* "data\\rom\\motion\\player\\pc_%03d.bin" */
extern char D_002383B0[];   /* "data\\rom\\motion\\player\\pl%02d_pc_%03d.bin" */
extern DrawObjFull D_00476DD0[];
extern MotionSet D_004A8180[8];

/* A player motion set: the shared one, then each character's own. */
void func_001D4CD0(u16 id) {
    char name[0x80];
    s32 size;
    u8 *buf = (u8 *)D_00306590.unk4C;
    s32 i;
    char *n;
    u8 *kind;
    DrawObjFull *obj;

#ifdef VERSION_F2
    if (id != 0) {      /* (one file for everybody) */
        sprintf(name, D_00238380, id);
        func_001D4B90((s32 *)buf, func_001CFBB0(name, buf, 0x20001, 0), 1);
    }
    return;
#endif
    sprintf(name, D_00238380, id);
    n = name;
    size = func_001CFBB0(n, buf, 0x20001, 0);
    func_001D4B90((s32 *)buf, size, 1);
    for (i = 0; i < 8; i++) {
        obj = &D_00476DD0[i];
        if (obj->active != 0) {
            kind = &obj->unkB98;
            sprintf(name, D_002383B0, *kind);
            size = func_001CFBB0(n, buf, 0x20001, size);
            func_001D4B00((u16 *)buf, &D_004A8180[*kind], size, 1);
        }
    }
}

extern char D_002383E0[];   /* "data\\rom\\motion\\rn%02d_tbl.bin" */
extern MotionSet D_004948D0;

/* The room's motions. */
void func_001D4E10(u8 room);
#ifdef NON_MATCHING   /* first draft (callers depend on func_001D4880's registers) */
void func_001D4E10(u8 room) {
    char name[0x80];
    u8 *buf = D_003065DC;

    sprintf(name, D_002383E0, room);
    func_001D4B00((u16 *)buf, &D_004948D0, func_001CFBB0(name, buf, 0x20001, 0), 2);
}
#endif

void func_001D6680(MotionTmp *tmp, u8 *work, s32 *src) {
    func_001A1540(tmp, work, src);
}

void func_001AC150(s32 a);
void func_001B6A40(void);
s32 func_001B6A50(u8 *types);
void func_001AC3F0(void *a, void *b, s32 c);

/* Loads the code of the room's enemy types. */
void func_001D6E70(u8 *types);
#ifdef NON_MATCHING   /* first draft */
void func_001D6E70(u8 *types) {
    u8 *buf = (u8 *)D_00306590.unk4C;
    s32 r;

    func_001AC150(0xC);
    func_001B6A40();
    do {
        r = func_001B6A50(types);
    } while (r == 0);
    if (r >= 0) {
        func_001AC3F0(buf, (u8 *)D_00306590.unk4C + 0x4000, 0xC);
    }
}
#endif

extern Mat44 D_00470BB0[];
extern Mat44 D_00474DC0[];
s32 func_001A2350(void *hdr, void *out, void *motion, s32 root);
s32 func_00191E50(u32 *hdr);
void func_001B01A0(s32 handle);
s32 func_001929B0(s32 h);
u8 *func_001B0330(void);
s32 func_00192F20(FlBone **bones, s32 skel);
void func_001D5DE0(Slot1468 *m, void *motion, Mat44 *world, Mat44 *saved);
void func_001D6110(Slot1468 *m, void *motion);
void func_001D6230(Slot1468 *m, void *motion);
void func_001D6480(Slot1468 *m, void *motion, s32 kind);

/* The skeleton of a motion file's root 0. */
s32 func_001D6670(void *hdr, void *out, void *motion, s32 root) {
    return func_001A2350(hdr, out, motion, root);
}

/* The model's skeleton from its motion file (kept in memory of its own), and a 0x190-byte block
   per bone for it. */
void func_001D5D30(Slot1468 *m, void *motion) {
    u32 hdr[4];
    s32 i;
    u32 *blocks = m->unk0;

    func_001D6670(hdr, (void *)(D_00306590.unk4C + 0x200000), motion, 0);
    m->unk80C = func_00191E50(hdr);
    func_001B01A0(m->unk80C);
    m->nblocks = func_001929B0(m->unk80C);
    for (i = 0; i < m->nblocks; i++) {
        *blocks++ = (u32)func_001B0330();
    }
    func_00192F20((FlBone **)m->unk0, m->unk80C);
}

/* Blocks for the model's second set too. */
void func_001D6690(Slot1468 *m) {
    s32 i;
    u32 *blocks = m->unk4;

    if (blocks != NULL) {
        for (i = 0; i < m->nblocks; i++) {
            *blocks++ = (u32)func_001B0330();
        }
        func_00192F20((FlBone **)m->unk4, m->unk80C);
    }
}

/* Set a model's motion up by its texture id range: characters (0x1800-, 0x2000-, 0x2100-,
   0x2400-), things 0x2A00-, others the plain way. */
void func_001D11E0(s32 id, Slot1468 *m, void *motion) {
    if (id >= 0x2000 && id < 0x2100) {
        func_001D6480(m, motion, 0);
        return;
    }
    if (id >= 0x2400 && id < 0x2500) {
        func_001D6480(m, motion, 1);
        return;
    }
    if (id >= 0x2A00 && id < 0x3000) {
        func_001D6230(m, motion);
        return;
    }
    if (id >= 0x1800 && id < 0x2000) {
        func_001D5DE0(m, motion, D_00470BB0, D_00474DC0);
        return;
    }
    if (id >= 0x2100 && id < 0x2400) {
        func_001D6110(m, motion);
        return;
    }
    func_001D5D30(m, motion);
    if (m->unk4 != NULL && m->unk81C != 1) {
        func_001D6690(m);
    }
}

extern RoomObjModel D_0039A3D0;
s32 func_001A2050(void *p);
s32 func_001A2090(void *f);
s32 func_001A20C0(void *f, u32 n);
s32 func_00191F50(s32 handle);
void func_001B01F0(s32 handle);
s32 func_00192D20(FlBone *bones, s32 skel);
void func_0018F7C0(f32 *m);
void func_00192BE0(FlBone *b, f32 *parent);

/* The room objects' bones (a skeleton root each): for each, its root bone's id and the world and
   bind-pose matrices of the bones under it. */
#ifndef VERSION_F2
void func_001D6230(Slot1468 *m, void *motion) {
    u16 first[0x61];
    u32 hdr[4];
    f32 ident[4][4];
    u16 k;
    FlBone *b;
    FlBone *buf;
    u16 r;

    m->nblocks = func_001A2050(motion);
    D_0039A3D0.nroots = func_001A2090(motion);
    for (r = 0; r < D_0039A3D0.nroots; r++) {
        first[r] = func_001A20C0(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(D_00306590.unk4C + 0x200000);
    func_0018F7C0((f32 *)ident);
    for (r = 0; r < D_0039A3D0.nroots; r++) {
        func_001D6670(hdr, buf, motion, r);
        m->unk80C = func_00191E50(hdr);
        func_001B01A0(m->unk80C);
        func_00192D20(buf, m->unk80C);
        func_00192BE0(buf, (f32 *)ident);
        D_0039A3D0.count[r] = 0;
        b = buf;
        for (k = first[r]; k < first[r + 1]; k++, b++) {
            if (k == first[r]) {
                D_0039A3D0.rootId[r] = b->layer;
            } else {
                D_0039A3D0.world[r][D_0039A3D0.count[r]] = *(Mat44 *)b->world;
                D_0039A3D0.pose[r][D_0039A3D0.count[r]] = *(Mat44 *)b->pose;
                D_0039A3D0.count[r]++;
            }
        }
        func_00191F50(m->unk80C);
        func_001B01F0(m->unk80C);
        m->unk80C = 0;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_001D6230(Slot1468 *m, void *motion) {
    u8 frame[0x190];
    FlBone *temp_s1;
    FlBone *var_a3;
    FlBone *var_t5;
    f32 *var_t4_2;
    f32 temp_a5;
    s32 temp_a0;
    s32 temp_a5_2;
    s32 temp_a6;
    s32 temp_s0;
    s32 temp_s5;
    s32 temp_v0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_a7;
    s32 var_a7_2;
    s32 var_s1;
    s32 var_s4;
    u16 *temp_a0_2;
    u16 var_a4;
    u8 *temp_a1;
    u8 *temp_v1_3;
    u8 *var_t4;

    u8 *var_t5_2;

    m->nblocks = func_001A2050(motion);
    temp_s0 = func_001A2090(motion);
    var_s1 = 0;
loop_2:
    temp_v1 = var_s1 & 0xFFFF;
    if (temp_v1 < temp_s0) {
        temp_v0 = func_001A20C0(motion, var_s1 & 0xFFFF);
        temp_a0 = (var_s1 & 0xFFFF) * 2;
        var_s1 = (var_s1 + 1) & 0xFFFF;
        FIELD((temp_a0 + (s32)frame), s16, 0xC0) = (s16)temp_v0;
        goto loop_2;
    }
    FIELD(((temp_v1 * 2) + (s32)frame), u16, 0xC0) = (u16)m->nblocks;
    temp_s1 = (FlBone *)(D_00306590.unk4C + 0x200000);
    func_0018F7C0((f32 *)(frame + 0x70));
    var_s4 = 0;
loop_14:
    temp_s5 = var_s4 & 0xFFFF;
    if (temp_s5 < temp_s0) {
        func_001D6670((frame + 0xB0), temp_s1, motion, var_s4 & 0xFFFF);
        m->unk80C = func_00191E50((u32 *)(frame + 0xB0));
        func_001B01A0(m->unk80C);
        func_00192D20(temp_s1, m->unk80C);
        func_00192BE0(temp_s1, (f32 *)(frame + 0x70));
        temp_v1_2 = var_s4 & 0xFFFF;
        temp_a1 = (u8 *)&D_0039A3D0 + (temp_v1_2 * 0x180);
        temp_a0_2 = (u16 *)&D_0039A3D0.count[temp_v1_2];
        temp_v1_3 = (u8 *)((temp_v1_2 * 2) + (s32)frame);
        *temp_a0_2 = 0;
        var_a4 = FIELD(temp_v1_3, u16, 0xC0);
        var_a3 = temp_s1;
loop_12:
        temp_a6 = var_a4 & 0xFFFF;
        if (temp_a6 < (s32)FIELD(((temp_s5 * 2) + (s32)frame), u16, 0xC2)) {
            if (temp_a6 != FIELD(temp_v1_3, u16, 0xC0)) {
                var_a7 = 8;
                var_t5 = var_a3;
                var_t4 = (u8 *)temp_a1 + ((s16) *temp_a0_2 << 6) + 0x820;
                do {
                    var_a7 -= 1;
                    temp_a5 = var_t5->world[0][1];
                    FIELD(var_t4, f32, 0) = (f32)var_t5->world[0][0];
                    var_t5 = (FlBone *)((u8 *)var_t5 + 8);
                    FIELD(var_t4, f32, 4) = temp_a5;
                    var_t4 = (u8 *)((u8 *)var_t4 + 8);
                } while (var_a7 > 0);
                var_t4_2 = var_a3->pose[0];
                var_a7_2 = 8;
                var_t5_2 = (u8 *)temp_a1 + 0x9820 + ((s16) *temp_a0_2 << 6);
                do {
                    var_a7_2 -= 1;
                    temp_a5_2 = FIELD(var_t4_2, s32, 4);
                    FIELD(var_t5_2, f32, 0) = (f32)FIELD(var_t4_2, f32, 0);
                    var_t4_2 = (f32 *)((u8 *)var_t4_2 + 8);
                    FIELD(var_t5_2, s32, 4) = temp_a5_2;
                    var_t5_2 = (u8 *)((u8 *)var_t5_2 + 8);
                } while (var_a7_2 > 0);
                *temp_a0_2 = (s16) *temp_a0_2 + 1;
            }
            var_a3 = (FlBone *)((u8 *)var_a3 + 0x190);
            var_a4 = (var_a4 + 1) & 0xFFFF;
            goto loop_12;
        }
        func_00191F50(m->unk80C);
        func_001B01F0(m->unk80C);
        m->unk80C = 0;
        var_s4 = (var_s4 + 1) & 0xFFFF;
        goto loop_14;
    }
}
#endif

/* A character's body parts (one skeleton root each): for each, its root bone's id and the ids
   (unk174) of the bones it holds; kind 0 into D_00389750, else work memory. */
typedef struct {
    u8 unk0[0x820];
    s16 nroots;         /* 0x820 */
    u8 unk822[2];
    u16 rootId[0x200];  /* 0x824 */
    s16 count[0x200];   /* 0xC24 */
    s16 bones[1][16];   /* 0x1024 */
} BodyParts;

extern u8 D_00389750[];

#ifdef NON_MATCHING   /* first draft */
void func_001D6480(Slot1468 *m, void *motion, s32 kind) {
    u32 hdr[4];
    u16 first[0x208];
    BodyParts *bp;
    FlBone *b;
    FlBone *buf;
    u16 r;
    u16 k;

    if (kind == 0) {
        bp = (BodyParts *)D_00389750;
    } else {
        bp = (BodyParts *)(D_00306590.unk4C + 0x2FF000);
    }
    m->nblocks = func_001A2050(motion);
    bp->nroots = func_001A2090(motion);
    for (r = 0; r < bp->nroots; r++) {
        first[r] = func_001A20C0(motion, r);
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(D_00306590.unk4C + 0x200000);
    for (r = 0; r < bp->nroots; r++) {
        func_001D6670(hdr, buf, motion, r);
        m->unk80C = func_00191E50(hdr);
        func_001B01A0(m->unk80C);
        func_00192D20(buf, m->unk80C);
        bp->count[r] = 0;
        b = buf;
        for (k = first[r]; k < first[r + 1]; k++, b++) {
            if (k == first[r]) {
                bp->rootId[r] = b->layer;
            } else if (b->unk174 >= 0) {
                bp->bones[r][bp->count[r]++] = b->unk174;
            }
        }
        func_00191F50(m->unk80C);
        func_001B01F0(m->unk80C);
        m->unk80C = 0;
    }
}
#endif

/* The room's object models (textures 0x1800-0x1FFF): for each skeleton root (a group of parts), its first
   bone, a number from the first unnumbered bone's scale, its position, and the world
   matrices of its numbered bones (unk174) into world, with a copy into saved (func_005A74C0 puts
   those back). */
extern u8 D_00470090[];
void func_0018FAB0(f32 *out, FlBone *b);

#ifdef NON_MATCHING   /* first draft */
void func_001D5DE0(Slot1468 *m, void *motion, Mat44 *world, Mat44 *saved) {
    f32 ident[4][4];
    u32 hdr[4];
    u16 first[0x20];
    u16 r;
    u16 k;
    FlBone *buf;
    FlBone *b;

    m->nblocks = func_001A2050(motion);
    D_00470090[3] = func_001A2090(motion);
    for (r = 0; r < D_00470090[3]; r++) {
        first[r] = func_001A20C0(motion, r);
        D_00470090[0x2B20 + r] = first[r] - r * 2;
    }
    first[r] = m->nblocks;
    buf = (FlBone *)(D_00306590.unk4C + 0x200000);
    func_0018F7C0((f32 *)ident);
    for (r = 0; r < D_00470090[3]; r++) {
        func_001D6670(hdr, buf, motion, r);
        m->unk80C = func_00191E50(hdr);
        func_001B01A0(m->unk80C);
        func_00192D20(buf, m->unk80C);
        for (k = first[r] + 1, b = buf + 1; k < first[r + 1]; k++, b++) {
            if (b->unk174 < 0) {
                D_00470090[0x2B38 + r] = (u32)b->bind[0][0];
                break;
            }
        }
        func_00192BE0(buf, (f32 *)ident);
        D_00470090[4 + r] = 0;
        for (k = first[r], b = buf; k < first[r + 1]; k++, b++) {
            if (k == first[r]) {
                func_0018FAB0((f32 *)&D_00470090[0x2B50 + r * 0xC], b);
            }
            if (b->unk174 >= 0) {
                world[b->unk174] = *(Mat44 *)b->world;
                saved[b->unk174] = *(Mat44 *)b->world;
                D_00470090[4 + r]++;
            }
        }
        func_00191F50(m->unk80C);
        func_001B01F0(m->unk80C);
        m->unk80C = 0;
    }
}
#endif

/* Models 0x2100-0x23FF: the world matrices of root 0's numbered bones (unk174) into
   Options.unk68. */
#ifdef NON_MATCHING   /* registers */
void func_001D6110(Slot1468 *m, void *motion) {
    f32 ident[4][4];
    u32 hdr[4];
    Mat44 *out = (Mat44 *)D_00306590.unk68;
    s32 n = func_001A2050(motion);
    FlBone *b = (FlBone *)(D_00306590.unk4C + 0x200000);
    s32 i;

    func_0018F7C0((f32 *)ident);
    func_001D6670(hdr, b, motion, 0);
    m->unk80C = func_00191E50(hdr);
    func_001B01A0(m->unk80C);
    func_00192D20(b, m->unk80C);
    func_00192BE0(b, (f32 *)ident);
    for (i = 0; i < n; i++, b++) {
        if (b->unk174 >= 0) {
            out[b->unk174] = *(Mat44 *)b->world;
        }
    }
    func_00191F50(m->unk80C);
    func_001B01F0(m->unk80C);
    m->unk80C = 0;
}
#endif

/* Another motion file layout: up to 8 groups {count, offset of count motion offsets}; group k's
   motions go to anims[base + k * stride + i]. */
#ifdef NON_MATCHING   /* first draft */
void func_001D46C0(u8 *file, MotionSet *set, s32 stride, MotionGroup *g, s32 size, s32 base) {
    MotionTmp tmp;
    u8 *end = file + g->offs;
    u8 *work = (u8 *)(((u32)D_003065DC + size + 0x3F) & ~0x3F);
    u16 k;
    u16 i;
    u32 count;
    s32 *offs;
    s32 *m;
    u16 *slot;
    u16 h;

    for (k = 0; k < 8 && (u8 *)g < end; k++, g++) {
        count = g->count;
        if (count == 0) {
            continue;
        }
        offs = (s32 *)(file + g->offs);
        for (i = 0; i < count; i++) {
            if (offs[i] == -1) {
                continue;
            }
            m = (s32 *)(file + offs[i]);
            if (m[0] == -1) {
                set->anims[base + i + k * stride] = m[1];
            } else {
                func_001D6680(&tmp, work, m);
                h = func_00191ED0(&tmp);
                slot = &set->anims[base + i + k * stride];
                if (*slot != 0) {
                    func_00191F70(*slot);
                }
                *slot = h;
                m[0] = -1;
                m[1] = h;
            }
        }
    }
}
#endif

/* That file: {u16 count, u16 per, ...}, the groups at 8. */
void func_001D4B20(u16 *file, MotionSet *set, s32 size, s32 stride, s32 base) {
    u8 per = file[2];
    u8 count = file[0];

    set->count = count;
    set->per = per;
    set->loaded = 0;
    func_001D46C0((u8 *)file, set, stride, (MotionGroup *)(file + 4), size, base);
}

void func_001D5100(void) {
}

void func_001D50F0(void) {
}

s32 sprintf(char *s, const char *fmt, ...);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 byNumber);
extern char D_00238400[];           /* "data\\rom\\motion\\demo\\r%03d\\d%02d.bin" */
extern char D_00238430[];           /* "...\\d%02dface.bin" */
extern char D_00238460[];           /* "...\\hd%02d.bin" */
extern char D_00238490[];           /* "...\\b%02d.bin" */
extern MotionSet D_0048D990;
extern MotionSet D_0048CD00;
extern MotionSet D_0048C070;

static inline s32 load(const char *name, void *buf) {
    return func_001CFBB0(name, buf, 1, 0);
}

/* A scene's motions: the characters' bodies, faces and hands. */
void func_001D4E80(s32 room, s32 a);
#ifdef NON_MATCHING   /* ours doesn't keep the name's address in s0 */
void func_001D4E80(s32 room, s32 a) {
    char name[0x80];
    s32 n;
    u8 *buf;

    D_0048BF60.unk3F = 0;
    buf = (u8 *)D_00306590.unk4C;
    sprintf(name, D_00238400, room, a);
    n = load(name, buf);
    if (n > 0) {
        func_001D4B20((u16 *)buf, &D_0048D990, n, 200, 0);
    }
    sprintf(name, D_00238430, room, a);
    n = load(name, buf);
    if (n > 0) {
        func_001D4B20((u16 *)buf, &D_0048CD00, n, 200, 0);
    }
    sprintf(name, D_00238460, room, a);
    n = load(name, buf);
    if (n > 0) {
        func_001D4B20((u16 *)buf, &D_004B9AF0, n, 200, 0);
    }
}
#endif

/* Its things' motions. */
void func_001D4FC0(s32 room, s32 a) {
    char name[0x80];
    s32 n;
    u8 *buf;

    buf = (u8 *)D_00306590.unk4C;
    sprintf(name, D_00238490, room, a);
    n = load(name, buf);
    if (n > 0) {
        func_001D4B20((u16 *)buf, &D_0048C070, n, 200, 0);
    }
}

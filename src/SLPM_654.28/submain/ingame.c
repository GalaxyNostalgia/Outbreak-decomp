#include "common.h"
#ifdef VERSION_F2
#include "game.h"
#include "message.h"
#endif
#ifdef PLATFORM_PC
#include "pcport.h"
#endif
#include "options.h"
#include "camera.h"
#include "room.h"
#include "object.h"
#include "system.h"
#include "ps2mem.h"
#include "drawcb.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
void *memset(void *p, int v, __SIZE_TYPE__ n);
void *memcpy(void *d, const void *s, __SIZE_TYPE__ n);
#endif

/* SUBMAIN.BIN: setting up the in-game screen. */

extern u32 D_0023BCD4;           /* effects queued this frame (D_0035C8D0) */

void func_003478E0(void) {
    D_0023BCD4 = 0;
}

extern f32 D_00239D9C;          /* 0.001 */
extern f32 D_00239D40;          /* 0.001 */
extern f32 D_00239D44;          /* pi / 180 */
extern f32 D_00239DA0;          /* 4 / 3 */
extern f32 D_00239D48;          /* 4 / 3 */

void func_0018F0E0(f32 far, f32 near, f32 fov, f32 aspect, s32 n);
void func_001AE9C0(s32 cmd, void *arg);
void func_0018F7C0(Mat44 *m);
void func_001911F0(Mat44 *m, Vec3 *dir, Vec3 *up);
void func_00190C50(Mat44 *out, Mat44 *a, Mat44 *b);
void func_00190BF0(Mat44 *m);

f32 func_00191950(u32 a);
void func_001903E0(f32 rx, f32 ry, f32 rz, Mat44 *m);

void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m);
#ifdef NON_MATCHING   /* a float move is scheduled one slot earlier */
/* Rotates m by three 16-bit angles (x, then y, then z). */
void func_00340210(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = func_00191950((u16)rx);
    f32 y = func_00191950((u16)ry);

    func_001903E0(x, y, func_00191950((u16)rz), m);
}
#endif

void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);

void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
#ifdef NON_MATCHING   /* a float move is scheduled one slot earlier */
/* A rotation matrix from three 16-bit angles. */
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = func_00191950((u16)rx);
    f32 y = func_00191950((u16)ry);

    func_0018FCA0(x, y, func_00191950((u16)rz), m);
}
#endif

#ifdef NON_MATCHING   /* VU0 in the original */
/* out = a + b */
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b) {
    Vec3 d;

    d.x = a->x + b->x;
    d.y = a->y + b->y;
    d.z = a->z + b->z;
    *out = d;
}
#endif

#ifdef NON_MATCHING   /* VU0 in the original */
/* out = a - b */
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b) {
    Vec3 d;

    d.x = a->x - b->x;
    d.y = a->y - b->y;
    d.z = a->z - b->z;
    *out = d;
}
#endif

void func_00340410(Vec3 *out, const Vec3 *a, const Vec3 *b);
void func_00191820(Vec3 *out, const Vec3 *a, const Vec3 *b);
void func_00191750(Vec3 *v);
f32 func_00191690(const Vec3 *v);

/* The normal of the plane through a, b and c, as seen from c; 0 when the three are on a line. */
s32 func_003406C0(const Vec3 *a, const Vec3 *b, const Vec3 *c, Vec3 *normal) {
    Vec3 ac;
    Vec3 bc;

    func_00340410(&ac, a, c);
    func_00340410(&bc, b, c);
    func_00191820(normal, &bc, &ac);
    func_00191750(normal);
    return func_00191690(normal) == 0.0f ? 0 : 1;
}

extern f32 D_00239E88;          /* (the least that counts) */
f32 func_00191A70(f32 x);

/* out = v with its tiny components set to 0. */
void func_003408A0(Vec3 *out, Vec3 *v) {
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    if (func_00191A70(v->x) < D_00239E88) {
        out->x = 0.0f;
    }
    if (func_00191A70(v->y) < D_00239E88) {
        out->y = 0.0f;
    }
    if (func_00191A70(v->z) < D_00239E88) {
        out->z = 0.0f;
    }
}

/* The view matrix from the camera. */
void func_00345870(void) {
    Vec3 dir;
    Mat44 look;
    Mat44 rot;

    func_0018F7C0(&rot);
    func_00340210(0, 0, D_00306320.roll, &rot);
    dir.x = -(D_00306320.target.x - D_00306320.pos.x);
    dir.y = -(D_00306320.target.y - D_00306320.pos.y);
    dir.z = -(D_00306320.target.z - D_00306320.pos.z);
    func_001911F0(&look, &dir, &D_00306320.up);
    look.m[3][3] = 1.0f;
    look.m[3][0] = D_00306320.pos.x;
    look.m[3][1] = D_00306320.pos.y;
    look.m[3][2] = D_00306320.pos.z;
    func_00190C50(&D_003062E0, &rot, &look);
    func_00190BF0(&D_003062E0);
}

/* Hands the camera to the renderer. */
void func_00345740(void) {
    if (D_00306320.fov == 0.0f) {
        D_00306320.fov = D_00239D40;
    }
    if (D_00306590.unkF != 0) {
        D_00306320.width = 0x200;
    } else {
        D_00306320.width = 0x280;
    }
    func_0018F0E0(D_00306320.far, D_00306320.near, D_00239D44 * D_00306320.fov, D_00239D48, 0x20);
    func_001AE9C0(0x18, &D_00306320);
    func_00345870();
    func_001AE9C0(0x16, &D_003062E0);
}

#ifdef NON_MATCHING   /* the constants are loaded in a different order */
/* The camera's defaults. */
void func_00345480(void) {
    D_00306320.target.z = 0;
    D_00306320.target.y = 0;
    D_00306320.target.x = 0;
    D_00306320.unk54 = 500.0f;
    D_00306320.pos.z = 500.0f;
    D_00306320.fov = 27.0f;
    D_00306320.pos.y = 0;
    D_00306320.height = 0x1C0;
    D_00306320.pos.x = 0;
    D_00306320.unk30.z = 0;
    D_00306320.unk30.y = 0;
    D_00306320.unk30.x = 0;
    D_00306320.roll = 0;
    D_00306320.far = 50000;
    D_00306320.unk68 = 0;
    D_00306320.unk64 = 0;
    D_00306320.unk48.x = 0;
    D_00306320.unk48.y = 1.0f;
    D_00306320.unk48.z = 0;
    D_00306320.up.x = 0;
    D_00306320.up.y = 1.0f;
    D_00306320.up.z = 0;
    D_00306320.near = 1.0f;
    D_00306320.unk14 = 1.0f;
    D_00306320.unk0 = 0;
    D_00306320.unk4 = 0;
    D_00306320.unk10 = 0;
    if (D_00306590.unkF != 0) {
        D_00306320.width = 0x200;
    } else {
        D_00306320.width = 0x280;
    }
    if (D_00306320.fov == 0.0f) {
        D_00306320.fov = D_00239D9C;
    }
    func_0018F0E0(D_00306320.far, D_00306320.near, D_00239D44 * D_00306320.fov, D_00239DA0, 0x20);
    func_001AE9C0(0x18, &D_00306320);
    func_00345740();
}
#endif

void func_001AEC00(void);
void func_001AEC40(void (*fn)(void));
void func_001B3920(void);
void func_00341B80(void);

/* Starts the in-game screen's per-frame work. */
#ifndef VERSION_F2
void func_00341AB0(void) {
    func_001AEC00();
    func_003478E0();
    func_001AEC40(func_00341B80);
    func_001B3920();
    func_00345480();
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_003478F0(void);

void func_00341AB0(void) {
    func_001AEC00();
    func_003478E0();
    func_003478F0();
    func_001AEC40((void *)func_00341B80);
    func_001B3920();
    func_00345480();
}
#endif

/* Once a frame while in game: everything is drawn from here. */

typedef struct DrawObj {
    s8 active;          /* 0x00 */
    s8 visible;         /* 0x01 */
    u8 unk2[0x1C - 2];
    struct DrawObj *next; /* 0x1C */
} DrawObj;

extern u32 D_0023BCC4;          /* this frame's scratch area */
extern s32 D_0023BCC8;
extern u8 D_0023BCC0;            /* the glow pass (0-7) */
extern DrawObj *D_0023BDF4;     /* (GAME.BIN) objects of 0xD90 bytes in use */
extern DrawObj *D_0023BE04;     /* (GAME.BIN) objects of 0x1170 bytes in use */
extern u8 D_00476DD0[8][0x10E0];
extern s8 D_0048BF88[];
extern u8 *D_00360104[];        /* [0]: 16 objects of 0x11A0 bytes */

void func_001AE290(void);
void func_0067F290(s32 a);
void func_001966F0(s32 a);
s32 func_001B6980(s32 slot);
void func_00341EB0(void *obj);
void func_00345020(void *obj);
void func_00345170(void *obj);
void func_003479E0(void);
void func_00344A40(void);
void func_00345390(void);
void func_00345210(void *obj);
void func_00651720(void);
void func_00688010(void);
void func_00560B60(void);
void func_00552030(void);
void func_00543860(void);
void func_00620740(void);
void func_001B17C0(void);
void func_003419D0(void);
void func_001BAB90(void);
void func_001B9CC0(void);
#ifdef PLATFORM_PC
static void pc_draw_late(void);
#endif

#ifdef NON_MATCHING   /* a constant add is folded and registers differ */
#ifndef VERSION_F2
void func_00341B80(void) {
    DrawObj *a;
    DrawObj *b;
    u8 *p;
    s8 i;

    func_001AE290();
    D_0023BCC4 = D_00306590.unk4C + 0x2BF000 + 0x10000;
    D_0023BCC8 = 0;
    memset((void *)D_0023BCC4, 0, 0x6000);
    D_0023BCC0 = 0;
    func_0067F290(0);
    func_00345740();
    func_001966F0(0xE);
    func_0067F290(1);
    func_001AE9C0(0x6C, (void *)1);
    if (D_00470090.active != 0 && D_00470090.visible != 0 && func_001B6980(0x1C) == 0) {
        func_00341EB0(&D_00470090);
    }
    func_001AE9C0(0x5E, (void *)0x32);
    func_001AE9C0(0xD, (void *)0);
    func_0067F290(2);
    func_001AE9C0(0x6C, (void *)1);
    if (D_0048BF88[0] == 0) {
        b = D_0023BDF4;
        a = D_0023BE04;
        p = D_00476DD0[0];
        for (i = 0; i < 8; i++, p += 0x10E0) {
            func_00345020(p);
        }
        while (a != NULL) {
            func_00345020(a);
            a = a->next;
        }
        while (b != NULL) {
            func_00345170(b);
            b = b->next;
        }
    }
    func_003479E0();
    func_00344A40();
    func_00345390();
    for (i = 0; i < 8; i++) {
        func_00345210(D_00476DD0[i]);
    }
    func_001AE9C0(0x6C, (void *)1);
    func_00651720();
    func_001AE9C0(0x6C, (void *)1);
    func_00688010();
    func_001AE9C0(0x5F, (void *)5);
    func_001AE9C0(0x60, (void *)0);
    func_00344A40();
    func_00560B60();
    func_00345740();
    func_00552030();
    func_00543860();
    func_001AE9C0(0x6C, (void *)1);
#ifdef PLATFORM_PC
    pc_draw_late();
#endif
    if (D_0048BF88[0] != 0) {
        p = D_00360104[0];
        if (p != NULL) {
            for (i = 0; i < 0x10; i++, p += 0x11A0) {
                if (((DrawObj *)p)->active & ((DrawObj *)p)->visible) {
                    func_00341EB0(p);
                }
            }
        }
    }
    func_001AE9C0(0x6C, (void *)1);
    func_001AE9C0(0x5E, (void *)0x32);
    func_001AE9C0(0x5F, (void *)5);
    func_001AE9C0(0x60, (void *)0);
    func_0067F290(1);
    func_00620740();
    func_001B17C0();
    func_003419D0();
    if (D_00306590.unk15 == 0) {
        func_001BAB90();
    }
    func_001B9CC0();
    func_001AE9C0(0x5E, (void *)1);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s8 D_00470091;

void func_00341B80(void) {
    DrawObjFull *var_s0;
    DrawObjFull *var_s1;
    DrawObjFull *var_s2;
    s64 var_a0;
    s64 var_s0_2;
    s64 var_s0_3;
    s64 var_s3;
    s64 var_v0;
    s64 var_v0_2;

    u8 *var_s1_2;

    func_001AE290();
    D_0023BCC4 = D_00306590.unk4C + 0x2BF000 + 0x10000;
    D_0023BCC8 = 0;
    memset((u8 *) D_0023BCC4, 0, 0x6000);
    D_0023BCC0 = 0;
    func_0067F290(0);
    func_00345740();
    func_001966F0(0xE);
    func_0067F290(1);
    func_001AE9C0(0x6C, (void *)1);
    if (D_00470090.active != 0) {
        if ((D_00470091 != 0) && (func_001B6980(0x1C) == 0)) {
            func_00341EB0((u8 *)&D_00470090);
        }
    }
    func_001AE9C0(0x5E, (void *)0x32);
    func_001AE9C0(0xD, 0);
    func_0067F290(2);
    func_001AE9C0(0x6C, (void *)1);
    if (D_0048BF60.unk28 == 0) {
        var_s2 = (DrawObjFull *)D_0023BDF4;
        var_s0 = (DrawObjFull *)D_0023BE04;
        var_s1 = (DrawObjFull *)D_00476DD0;
        var_s3 = 0;
        do {
            var_v0 = var_s3 + 1;
            if ((u32)(var_s1->unkCE8 & 0xFF000000) >= 0x30000001) {
                func_00345020(var_s1);
                var_v0 = var_s3 + 1;
            }
            var_s3 = (s8)((s64)var_v0);
            var_s1 = (DrawObjFull *)((u8 *)var_s1 + 0x1100);
        } while (var_s3 < 8);
        while (var_s0 != NULL) {
            if ((u32)(var_s0->unkCE8 & 0xFF000000) >= 0x30000001) {
                func_00345020(var_s0);
            }
            var_s0 = var_s0->next;
        }
        while (var_s2 != NULL) {
            if ((s32)FIELD(var_s2, u8, 0xCE7) >= 0x31) {
                func_00345170(var_s2);
            }
            var_s2 = var_s2->next;
        }
    }
    func_003479E0();
    func_001AE9C0(0x63, 0);
    func_00344A40();
    func_00345390();
    var_s0_2 = 0;
    var_a0 = (s64)0 << 0x38;
    do {
        func_00345210(&D_00476DD0[var_a0 >> 0x38]);
        var_s0_2 = (s8)((var_s0_2 + 1));
        var_a0 = (s64)var_s0_2 << 0x38;
    } while (var_s0_2 < 8);
    func_001AE9C0(0x6C, (void *)1);
    func_00651720();
    func_001AE9C0(0x6C, (void *)1);
    func_00688010();
    func_001AE9C0(0x5F, (void *)5);
    func_001AE9C0(0x60, 0);
    func_00344A40();
    func_00560B60();
    func_00345740();
    func_00552030();
    func_00543860();
    func_001AE9C0(0x6C, (void *)1);
 #ifdef PLATFORM_PC
    pc_draw_late();
 #endif
    if (D_0048BF60.unk28 != 0) {
        var_s1_2 = D_0035FFD0.things;
        var_s0_3 = 0;
        if (var_s1_2 != NULL) {
            do {
                var_v0_2 = var_s0_3 + 1;
                if (FIELD(var_s1_2, s8, 0) & FIELD(var_s1_2, s8, 1)) {
                    func_00341EB0(var_s1_2);
                    var_v0_2 = var_s0_3 + 1;
                }
                var_s0_3 = (s8)((s64)var_v0_2);
                var_s1_2 = (u8 *)((u8 *)var_s1_2 + 0x11A0);
            } while (var_s0_3 < 0x10);
        }
    }
    func_001AE9C0(0x6C, (void *)1);
    func_001AE9C0(0x5E, (void *)0x32);
    func_001AE9C0(0x5F, (void *)5);
    func_001AE9C0(0x60, 0);
    func_0067F290(1);
    func_00620740();
    func_001B17C0();
    func_003419D0();
    if (D_00306590.unk15 == 0) {
        func_001BAB90();
    }
    func_00344A40();
    func_001B9CC0();
    func_001AE9C0(0x5E, (void *)1);
}
#endif
#endif

/* Drawing one object by its type (the player, enemies, the room...). */


#include "model.h"

/* A part's own placement: its bone and the offset from it. */
typedef struct {
    s32 bone;           /* 0x0: index into the model's bones (Slot1468.unk0) */
    f32 v[3];           /* 0x4 */
} PartXf;

/* Which of a model's parts need special drawing (by character / enemy variant). */
typedef struct {
    s16 alpha;          /* 0x00: these are drawn sorted, with their own matrix (alphaXf) */
    s16 nalpha;         /* 0x02 */
    s16 env;            /* 0x04: these are environment mapped */
    s16 nenv;           /* 0x06 */
    s16 glow;           /* 0x08: these are drawn sorted, glowing (glowXf) */
    s16 nglow;          /* 0x0A */
    PartXf *alphaXf;    /* 0x0C: per alpha part */
    PartXf *glowXf;     /* 0x10: per glow part */
} AnimEntry;            /* 0x14 */

/* A part queued for sorted drawing (0x60 bytes, D_0023BCC4, D_0023BCC8 of them). */
typedef struct {
    void *obj;          /* 0x00 */
    Slot1468 *model;    /* 0x04 */
    s32 part;           /* 0x08 */
    u8 env;             /* 0x0C: environment mapped */
    u8 glow;            /* 0x0D: the glow pass (D_0023BCC0) */
    u8 padE[2];
    Mat44 m;            /* 0x10 */
    f32 envU;           /* 0x50 */
    f32 envV;           /* 0x54 */
    s32 unk58;          /* 0x58 */
    u8 pad5C[4];
} SortedPart;

#define SORTED (((SortedPart *)D_0023BCC4)[D_0023BCC8])

extern AnimEntry D_003559A0[];
extern AnimEntry D_00355A40[];
extern AnimEntry *D_00356850[];
extern AnimEntry *D_0034F680[];
extern u8 D_005E4800[];         /* (GAME.BIN) */
extern u8 D_005A04C0[];         /* (GAME.BIN) */

void func_0018FAB0(f32 *v, u32 a);
void func_00680EF0(f32 *p, s32 group);
void func_001B2590(void *obj);
void func_003435F0(void *obj, u8 *shown, AnimEntry *anim, void (*extra)(void *, s32), u32 color);
void func_00663350(void *obj, u16 i, AnimEntry *anim);
void func_00663DC0(void *obj, u16 i, AnimEntry *anim);
void func_003421D0(void *obj);
void func_003445C0(void *obj);
void func_003424B0(void *obj);
#include "item.h"
extern RoomObjModel D_0039A3D0;
extern u8 D_004BEEF0[][0x4C];
void func_00190D50(f32 *out, const f32 *a, const f32 *b);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
s32 func_0018BC50(u32 n, s32 unused);
void func_00344FF0(void);

/* Draws an item thing: its bones (into world matrices from the room's object model's poses),
   then its model part. */
#ifdef NON_MATCHING   /* stack layout */
#ifndef VERSION_F2
void func_003424B0(void *obj) {
    ItemObj *o = obj;
    s16 model = o->model;
    s16 n;
    s16 i;
    s32 k;
    Mat44 m;
    Mat44 b;
    f32 v[4];
    f32 w[4];
    ModelPart *part;

    if (model == -1) {
        return;
    }
    n = D_0039A3D0.count[model];
    func_0018F7C0(&m);
    func_00344FF0();
    for (i = 0; i < n; i++) {
        func_00190D50((f32 *)&m, (f32 *)&o->parts[i], o->mat);
        func_0018FAB0(v, (u32)&o->parts[i]);
        v[0] -= o->unk218;
        func_001913A0(w, v, o->mat);
        m.m[3][0] = o->pos[0] + w[0];
        m.m[3][1] = o->pos[1] + w[1];
        m.m[3][2] = o->pos[2] + w[2];
        func_00190C50(&b, &D_0039A3D0.pose[model][i], &m);
        func_001AE9C0((u8)(i + 0x1A), &b);
    }
    part = &((ModelPart *)((Slot1468 *)&D_0039A3D0)->buf)[model];
    if (part->group == -1 || part->group == 0) {
        return;
    }
    for (k = 0; k < part->nmats; k++) {
        func_001AE9C0((u8)(k + 0x3A), D_004BEEF0[((Slot1468 *)&D_0039A3D0)->ids[part->mats[k]]]);
    }
    func_0018BC50(part->group, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_003ACCB4[];
extern u8 F2_D_003AE027[];
s16 func_00342450(s16 id);

void func_003424B0(void *obj) {
    u8 frame[0x150];
    f32 *temp_s6;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 var_s0;
    s32 var_s3_2;
    s64 temp_s0_2;
    s64 temp_s7;
    s64 temp_v1;
    s64 var_s3;
    u8 *temp_a0_3;

    temp_s1 = FIELD(obj, s16, 0x242);
    if (temp_s1 != -1) {
        temp_s0 = D_003ACCB4[temp_s1];
        temp_s7 = (s16)(func_00342450(FIELD(obj, s16, 0x36)));
        func_0018F7C0((Mat44 *)((f32 *)(frame + 0xF0)));
        func_00344FF0();
        var_s3 = 0;
        FIELD(frame, s32, 0xA0) = (s32) ((s16)((s64) temp_s0));
loop_3:
        temp_s0_2 = (s16)((s64)var_s3);
        temp_s2 = temp_s0_2 << 6;
        if (temp_s0_2 < FIELD(frame, s32, 0xA0)) {
            temp_s6 = (f32 *)((u8 *)(u8 *)obj + temp_s2 + 0x40);
            func_00190D50((f32 *)(frame + 0xF0), temp_s6, (const f32 *)((u8 *)(u8 *)obj + 0x1C0));
            func_0018FAB0((f32 *)(frame + 0x140), (u32)temp_s6);
            FIELD(frame, f32, 0x140) -= FIELD(obj, f32, 0x218);
            func_001913A0((f32 *)(frame + 0x130), (const f32 *)(frame + 0x140), (const f32 *)((u8 *)(u8 *)obj + 0x1C0));
            FIELD(frame, f32, 0x120) = FIELD(obj, f32, 0x200) + FIELD(frame, f32, 0x130);
            FIELD(frame, f32, 0x124) = FIELD(obj, f32, 0x204) + FIELD(frame, f32, 0x134);
            FIELD(frame, f32, 0x128) = FIELD(obj, f32, 0x208) + FIELD(frame, f32, 0x138);
            func_00190C50((Mat44 *)((f32 *)(frame + 0xB0)), (Mat44 *)((const f32 *)((u8 *)&D_0039A3D0 + (temp_s1 * 0x180) + temp_s2 + 0x9820)), (Mat44 *)((const f32 *)(frame + 0xF0)));
            func_001AE9C0((temp_s0_2 + 0x1A) & 0xFF, (void *)((u32) (frame + 0xB0)));
            var_s3 = (s16)((var_s3 + 1));
            goto loop_3;
        }
        temp_s2_2 = temp_s1 * 0x98;
        temp_a0 = FIELD((FIELD(&D_0039A3D0, s32, 0x808) + temp_s2_2), s32, 0);
        if ((temp_a0 != -1) && (temp_a0 != 0)) {
            temp_v1 = (s16)((s64)temp_s7);
            temp_a0_2 = temp_v1 * 4;
            var_s0 = 0;
            if (FIELD((F2_D_003AE027 + temp_a0_2), s8, 0) != 0) {
                var_s3_2 = 0;
                while (var_s3_2 < FIELD(((u8 *)&D_0039A3D0 + temp_a0_2), s8, 0x128E7)) {
                    func_001AE9C0((var_s3_2 + 0x3A) & 0xFF, (void *)((u32) D_004BEEF0[FIELD(((u8 *)&D_0039A3D0 + (temp_v1 << 7) + (var_s3_2 * 4)), s32, 0x12A64)]));
                    var_s3_2 += 1;
                }
            } else {
loop_13:
                temp_a0_3 = (u8 *)(temp_s2_2 + FIELD(&D_0039A3D0, s32, 0x808));
                if (var_s0 < FIELD(temp_a0_3, s32, 4)) {
                    func_001AE9C0((var_s0 + 0x3A) & 0xFF, (void *)((u32) D_004BEEF0[FIELD(((u8 *)&D_0039A3D0 + (FIELD(((u8 *)temp_a0_3 + (var_s0 * 4)), s32, 8) * 2)), u16, 8)]));
                    var_s0 += 1;
                    goto loop_13;
                }
            }
            func_0018BC50(FIELD((FIELD(&D_0039A3D0, s32, 0x808) + temp_s2_2), u32, 0), 0);
        }
    }
}
#endif
#endif

void func_00344960(RoomPart *p, s32 *a);
/* The glow pass n's 8 KiB of the work area (0xFF: the current pass); 0 past 8. */
s32 func_00344AB0(u8 n);
#ifdef NON_MATCHING   /* the original leaves a nop in the first branch's delay slot */
s32 func_00344AB0(u8 n) {
    if (n == 0xFF) {
        n = D_0023BCC0;
    }
    if (n >= 8) {
        return 0;
    }
    return D_00306590.unk4C + 0x2BF000 + (n << 13);
}
#endif

ret_u16 func_00340140(const f32 *a, const f32 *b);
ret_u16 func_00340190(const f32 *a, const f32 *b);
void func_00344A40(void);
void func_00344B00(f32 *pos, s16 *rot, f32 *m, f32 *u, f32 *v);
void func_00344D50(f32 *pos, s16 *rot, f32 *m);
void func_00344FF0(void);
void func_001922B0(s32 h, u32 a);
void func_00192210(u32 a);
void func_00192350(void *p, s32 h);
void func_0018F8E0(f32 x, f32 y, f32 z, f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
s32 func_001B1460(void *fn, void *arg, f32 *pos);
s32 func_0018BC50(u32 n, s32 unused);
extern u8 D_004BEEF0[][0x4C];
void func_00344190(void *cb);
void func_003443A0(void *cb);

/* A sorted part's place on its own: moved by (v[0], v[1], v[2]). */
void func_00344FA0(f32 *v);
#ifdef NON_MATCHING   /* register allocation */
void func_00344FA0(f32 *v) {
    Mat44 m;

    func_0018F8E0(v[0], v[1], v[2], (f32 *)&m);
    func_0018FCA0(0.0f, 0.0f, 0.0f, &m);
    func_001AE9C0(0x19, &m);
}
#endif

#ifdef PLATFORM_PC
/* In third person, who stands between the camera and our player is seen through: drawn after everybody else, so that they are behind him. */
static DrawObjFull *pc_late[16];
static s32 pc_nlate;
static u8 pc_last;              /* it's their turn: 1 only their depth, so that no surface shows through another of the same body, 2 their picture */

#define SEEN(o, color) (pc_last == 1 ? 0x02FFFFFF : pc_seen_color((o)->unk38, (o)->type, o, color, 0))      /* (what has no alpha at all leaves no depth) */
#define SEEN_HAIR(o, color) pc_seen_color((o)->unk38, (o)->type, o, color, 1)
#else
#define SEEN(o, color) (color)
#define SEEN_HAIR(o, color) (color)
#endif

/* The lights where the thing o is, then part p's own ones or none. */
#define SORTED_LIGHTS(q, o, model) \
    switch ((o)->type) { \
    case 0: \
    case 1: \
        func_0018FAB0(v, (u32)((FlBone **)((Slot1468 *)(o)->model)->unk820)[3]); \
        func_00680EF0(v, (o)->unk175); \
        break; \
    case 2: \
        v[0] = (o)->unk38[0]; \
        v[1] = (o)->unk38[1]; \
        v[2] = (o)->unk38[2]; \
        v[1] += 100.0f; \
        func_00680EF0(v, (o)->unk175); \
        break; \
    } \
    if (((ModelPart *)(model)->buf)[(q)->part].lit) { \
        func_00344960((RoomPart *)&((ModelPart *)(model)->buf)[(q)->part], NULL); \
    } else { \
        func_00344A40(); \
    } \
    func_001AE9C0(0x67, (void *)SEEN_HAIR(o, -1)); \
    if ((q)->env != 0) { \
        func_001AE9C0(0x5E, (void *)0x12); \
    } else { \
        func_001AE9C0(0x5E, (void *)0x32); \
    } \
    func_00344FA0(&(q)->envU); \
    for (k = 0; k < ((ModelPart *)(model)->buf)[(q)->part].nmats; k++) { \
        func_001AE9C0((u8)(k + 0x3A), D_004BEEF0[(model)->ids[((ModelPart *)(model)->buf)[(q)->part].mats[k]]]); \
    }

/* Draws a part queued with its own matrix. */
#ifdef NON_MATCHING   /* register allocation */
void func_00344190(void *cb) {
    SortedPart *q;
    DrawObjFull *o;
    Slot1468 *model;
    f32 v[4];
    s32 k;

    func_0067F290(2);
    q = ((DrawCb *)cb)->arg;
    o = q->obj;
    model = q->model;
    SORTED_LIGHTS(q, o, model)
    func_001AE9C0(0x1A, &q->m);
    func_001AE9C0(0x6C, (void *)1);
    func_0018BC50(((ModelPart *)model->buf)[q->part].group, 0);
}
#endif

/* The same for a glowing one, with the bones of its pass. */
#ifdef NON_MATCHING   /* register allocation */
void func_003443A0(void *cb) {
    SortedPart *q;
    DrawObjFull *o;
    Slot1468 *model;
    f32 v[4];
    s32 k;
    s32 h;

    func_0067F290(2);
    q = ((DrawCb *)cb)->arg;
    o = q->obj;
    model = q->model;
    SORTED_LIGHTS(q, o, model)
    h = func_00344AB0(q->glow);
    func_00192350((u8 *)model->unk818 + q->part * 0x42, h);
    func_0018BC50(((ModelPart *)model->buf)[q->part].group, 0);
}
#endif

/* Draws a model: each shown part with its materials and render state, or queued for sorted
   drawing (anim's alpha and glow parts), the env-mapped ones with their matrix; extra(obj, part)
   after each. */
#ifdef NON_MATCHING   /* register allocation; logic follows the asm */
void func_003435F0(void *obj, u8 *shown, AnimEntry *anim, void (*extra)(void *, s32), u32 color) {
    DrawObjFull *o = obj;
    Slot1468 *model = (Slot1468 *)o->model;
    Mat44 m;
    f32 pos[4];
    s32 h;
    u8 glowed;
    s32 i;
    s32 k;
    ModelPart *part;
    FlBone *b;

    func_0018F8E0(0.0f, 0.0f, 0.0f, (f32 *)&m);
    func_0018FCA0(0.0f, 0.0f, 0.0f, &m);
    func_001AE9C0(0x19, &m);
    func_001AE9C0(0x5E, (void *)0x32);
    glowed = 0;
    h = func_00344AB0(0xFF);
    if (model->unk818 != NULL) {
        func_001922B0(h, *model->unk0);
    } else {
        func_00192210(*model->unk0);
    }
    for (i = 0; i < model->nparts; i++) {
        part = &((ModelPart *)model->buf)[i];
        if (part->group == -1 || part->group == 0 || shown[i] == 0) {
            continue;
        }
#ifdef PLATFORM_PC
        if (pc_last == 1 && anim != NULL && ((i >= anim->alpha && i < anim->alpha + anim->nalpha) || (i >= anim->glow && i < anim->glow + anim->nglow))) {
            continue;
        }
#endif
        if (anim != NULL && i >= anim->alpha && i < anim->alpha + anim->nalpha) {
            if (D_0023BCC8 >= 0x100) {
                continue;
            }
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            SORTED.m = *(Mat44 *)((FlBone **)model->unk0)[anim->alphaXf[i - anim->alpha].bone];
            func_001913A0(pos, anim->alphaXf[i - anim->alpha].v, (f32 *)&SORTED.m);
            pos[0] += SORTED.m.m[3][0];
            pos[1] += SORTED.m.m[3][1];
            pos[2] += SORTED.m.m[3][2];
            SORTED.m.m[3][0] = pos[0];
            SORTED.m.m[3][1] = pos[1];
            SORTED.m.m[3][2] = pos[2];
            pos[3] = 1.0f;
            if (i >= anim->env && i < anim->env + anim->nenv) {
                SORTED.env = 1;
                func_00344B00(o->unk38, &o->unk90, ((FlBone **)model->unk0)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            func_001B1460(func_00344190, &SORTED, pos);
            D_0023BCC8++;
            continue;
        }
        if (anim != NULL && i >= anim->glow && i < anim->glow + anim->nglow) {
            if (D_0023BCC8 >= 0x100) {
                continue;
            }
            SORTED.obj = o;
            SORTED.model = model;
            SORTED.part = i;
            b = ((FlBone **)model->unk0)[anim->glowXf[i - anim->glow].bone];
            func_001913A0(pos, anim->glowXf[i - anim->glow].v, b->world[0]);
            glowed = 1;
            pos[0] += b->world[3][0];
            pos[1] += b->world[3][1];
            pos[2] += b->world[3][2];
            pos[3] = 1.0f;
            SORTED.glow = D_0023BCC0;
            if (i >= anim->env && i < anim->env + anim->nenv) {
                SORTED.env = 1;
                func_00344B00(o->unk38, &o->unk90, ((FlBone **)model->unk0)[3]->local[0], &SORTED.envU,
                              &SORTED.envV);
            } else {
                SORTED.env = 0;
                SORTED.unk58 = 0;
                SORTED.envV = 0;
                SORTED.envU = 0;
            }
            func_001B1460(func_003443A0, &SORTED, pos);
            D_0023BCC8++;
            continue;
        }
        for (k = 0; k < part->nmats; k++) {
            func_001AE9C0((u8)(k + 0x3A), D_004BEEF0[model->ids[part->mats[k]]]);
        }
        if (part->lit) {
            func_00344960((RoomPart *)part, (s32 *)&color);
        } else {
            func_00344A40();
        }
        func_001AE9C0(0x67, (void *)color);
        if (anim != NULL && anim->nenv != 0) {
            if (anim->env == i) {
                func_00344D50(o->unk38, &o->unk90, ((FlBone **)model->unk0)[3]->local[0]);
                func_001AE9C0(0x5E, (void *)0x12);
            }
            if (i == anim->env + anim->nenv) {
                func_00344FF0();
                func_001AE9C0(0x5E, (void *)0x32);
            }
        }
        if (extra != NULL) {
            extra(o, i);
        }
        if (model->unk818 != NULL) {
            func_00192350(model->unk818 + i * 0x42, h);
        }
        func_0018BC50(((ModelPart *)model->buf)[i].group, 0);
    }
    if (glowed) {
        D_0023BCC0++;
    }
}
#endif

#define OBJ_COLOR(o) ((o)->color[2] | ((o)->color[1] << 8 | ((o)->color[3] << 24 | (o)->color[0] << 16)))

#ifdef NON_MATCHING   /* delay slots filled differently */
void func_00341EB0(void *obj) {
    DrawObjFull *o = obj;
    f32 m[4];
    AnimEntry *anim = NULL;
    AnimEntry *tbl;

#ifdef PLATFORM_PC
    if (o->type <= 2 && !pc_last && pc_nlate < 16 && SEEN(o, 0xFFFFFFFF) != 0xFFFFFFFF) {
        pc_late[pc_nlate++] = o;
        return;
    }
#endif
    switch (o->type) {
    case 0:
        func_0018FAB0(m, o->model->unk82C);
        func_00680EF0(m, o->unk175);
        if (o->unk54D == 1) {
            anim = &D_003559A0[o->unkB98];
        }
        func_003435F0(o, o->unkF4, anim, NULL, SEEN(o, o->unkCE8));
        break;
    case 1:
        func_0018FAB0(m, o->model->unk82C);
        func_00680EF0(m, o->unk175);
        if (o->unk54D == 1) {
            anim = &D_00355A40[o->unkBB4];
        }
        func_003435F0(o, o->unkF4, anim, NULL, SEEN(o, -1));
        break;
    case 2:
        func_0018FAB0(m, o->model->unk828);
        func_00680EF0(m, o->unk175);
        if (func_001B6980(0x38) != 0) {
            func_001B2590(o);
        }
        if (o->unk54D == 1) {
            tbl = D_00356850[o->kind];
        } else {
            tbl = D_0034F680[o->kind];
        }
        anim = &tbl[o->unkBBA];
        switch (o->kind) {
        case 0x11:
            func_00663350(o, o->unkBBA, anim);
            break;
        case 0x16:
            func_003435F0(o, o->unkF4, anim, (void (*)(void *, s32))D_005E4800, OBJ_COLOR(o));
            break;
        case 0x1B:
            func_003435F0(o, o->unkF4, anim, (void (*)(void *, s32))D_005A04C0, OBJ_COLOR(o));
            break;
        case 0x25:
            func_00663DC0(o, o->unkBBA, anim);
            break;
        default:
            func_003435F0(o, o->unkF4, anim, NULL, SEEN(o, OBJ_COLOR(o)));
            break;
        }
        break;
    case 3:
        break;
    case 4:
        func_003421D0(o);
        break;
    case 5:
        break;
    case 6:
        break;
    case 10:
        func_003445C0(o);
        break;
    case 8:
        func_00680EF0((f32 *)o->unk200, o->unk241);
        func_003424B0(o);
        break;
    case 13:
        break;
    }
}
#endif

#ifdef PLATFORM_PC
static void pc_draw_late(void) {
    s32 i;

    if (pc_nlate == 0) {
        return;
    }
    func_0067F290(2);
    for (i = 0; i < pc_nlate; i++) {
        for (pc_last = 1; pc_last <= 2; pc_last++) {
            func_001AE9C0(0x63, (void *)0);
            func_001AE9C0(0x6C, (void *)1);
            func_001AE9C0(0x6D, (void *)(pc_last == 2 ? 3 : 1));    /* as near as the depth that is there now; else nearer only */
            func_00341EB0(pc_late[i]);
        }
    }
    func_001AE9C0(0x6D, (void *)1);
    pc_last = 0;
    pc_nlate = 0;
    func_001AE9C0(0x67, (void *)-1);
}
#endif

/* Drawing the room: every shown part of every group with its matrix and textures. */

extern Mat44 D_0035C7D0;

/* Resets the world matrix (renderer command 0x19) to the identity. */
void func_00344FF0(void) {
    func_0018F7C0(&D_0035C7D0);
    func_001AE9C0(0x19, &D_0035C7D0);
}
void func_00680AB0(f32 *v, s32 group);
void func_0018FA70(Mat44 *m, f32 *v);
/* The renderer state a room part is drawn with (and the texture word a, -1 without). */
void func_00344960(RoomPart *p, s32 *a) {
    func_001AE9C0(0x5E, (void *)(p->unk89 | (p->unk8A << 4)));
    func_001AE9C0(0xD, (void *)(p->unk8B << 10));
    if (p->unk8D) {
        func_001AE9C0(0x5F, (void *)2);
        func_001AE9C0(0x60, (void *)0xFF);
    } else {
        func_001AE9C0(0x5F, (void *)5);
        func_001AE9C0(0x60, (void *)0);
    }
    if (a != NULL) {
        func_001AE9C0(0x67, (void *)*a);
    } else {
        func_001AE9C0(0x67, (void *)-1);
    }
    func_001AE9C0(0x63, (void *)(p->unk8C << 16));
    func_001AE9C0(0x6C, (void *)p->unk8F);
}


#ifdef NON_MATCHING   /* first draft */
void func_003421D0(void *obj) {
    Room *r = obj;
    s32 g;
    s32 j;
    s32 k;
    s32 part;
    u8 f;
    RoomPart *p;
    Mat44 m;

    if (r->visible == 0) {
        return;
    }
    func_00344FF0();
    for (g = 0; g < r->nGroups; g++) {
        func_00680AB0((f32 *)&D_00470090.groupPos[g], D_00470090.groupArg[g]);
        for (j = 0; j < r->groupCount[g]; j++) {
            part = r->groupFirst[g] + j;
            f = r->partFlags[part];
            if (!(f & 1) || (f & 0x80)) {
                continue;
            }
            p = &r->parts[part];
            if (p->model == -1 || p->model == 0) {
                continue;
            }
            if ((r->mtxOverride[part >> 5] & (1 << (part & 0x1F))) && r->partMtxPtr[part] != NULL) {
                m = *r->partMtxPtr[part];
            } else {
                m = r->partMtx[part];
            }
            func_0018FA70(&m, D_00470090.offset);
            func_001AE9C0(0x1A, &m);
            p = &r->parts[part];
            if (p->unk88 != 0) {
                func_00344960(p, &r->unk920[part]);
            }
            for (k = 0; k < r->parts[part].nTex; k++) {
                func_001AE9C0(0x3A + k, D_004BEEF0[r->texId[r->parts[part].tex[k]]]);
            }
            func_0018BC50(r->parts[part].model, 0);
        }
    }
}
#endif

extern u8 D_003AEF74;           /* (GAME.BIN) */
extern s8 D_0048AEA0;
extern s8 D_0048AEA1;
extern s8 D_0048AEA3;
#ifdef PLATFORM_PC
s8 func_005902F0(f32 *pos, s8 range);
#else
ret_s8 func_005902F0(f32 *pos, s8 range);  /* as the original declared it here (s8 in GAME.BIN) */
#endif
void func_00680590(DrawObjFull *o);

#ifdef NON_MATCHING   /* first draft */
/* An object's shadow, unless a debug switch or the camera says otherwise. */
void func_00345020(void *obj) {
    DrawObjFull *o = obj;

    if (!(o->active & o->visible) || o->unk553 == 0) {
        return;
    }
    if (func_001B6980(0x14) != 0 && o->kind == 0) {
        return;
    }
    if (func_001B6980(0x15) != 0 && o->kind == 1) {
        return;
    }
    if (func_001B6980(0x19) != 0 && o->kind == 2) {
        return;
    }
    if (func_001B6980(0x1A) != 0 && o->kind == 3) {
        return;
    }
    if (o->type == 0) {
        if (o->kind == D_003AEF74) {
            if (D_0048AEA0 != 0) {
                return;
            }
        } else {
            if (D_0048AEA1 != 0) {
                return;
            }
            if (func_005902F0(o->unk38, 1) != 0) {
                return;
            }
        }
    } else if (D_0048AEA3 != 0 || func_005902F0(o->unk38, 1) != 0) {
        return;
    }
    func_00680590(o);
}
#endif

#include "enemy.h"
extern u8 D_0048AEA2[];         /* the enemies' shadows are off */

/* An enemy's shadow, unless switched off or out of its draw distance. */
#ifndef VERSION_F2
void func_00345170(void *obj) {
    DrawObjFull *o = obj;

    if (o != NULL && o->active != 0 && o->visible != 0 && o->unk553 != 0 && D_0048AEA2[0] == 0 &&
        func_005902F0(o->unk38, D_00357500[o->kind].defs[o->unk54D].unkC) == 0) {
        func_00680590(o);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_00596B10(void *arg0, s32 arg1, s32 arg2);

void func_00345170(void *obj) {
    if ((obj != NULL) && (FIELD(obj, s8, 0) != 0) && (FIELD(obj, s8, 1) != 0) && (FIELD(obj, u8, 0x54F) != 0) && (*D_0048AEA2 == 0) && (F2_func_00596B10((u8 *)(u8 *)obj + 0x38, (s64)D_00357500[FIELD(obj, u8, 3)].defs[FIELD(obj, u8, 0x549)].unkC, FIELD(obj, s16, 0x540) > 0) == 0)) {
        func_00680590((DrawObjFull *) obj);
    }
}
#endif

/* The frame's shadows (func_00347830 queues them): a GS packet built in the frame's scratch area and
   sent straight to the GS. */

typedef struct {
    s32 obj;
    f32 x;
    f32 y;
    f32 z;
} EffectReq;

extern s16 D_0023BCE0;
extern s16 D_0023BCE4;
extern s16 D_0023BCE8;
extern s16 D_0023BCEC;
extern u32 D_0023BCF0;
extern u32 D_0023BCF4;          /* the packet's start */
extern u32 D_0023BCF8;          /* where the packet ends so far */
extern EffectReq D_0035C8D0[];
extern f32 D_0035C8C0[4];
extern u32 D_0023BA8C;

s32 func_0018C9A0(u32 entry, DmaQueue *q);
s32 func_00197330(s32 flags, s32 ctx);
extern u16 D_003062CC;          /* (Scene) */

/* The characters' shadows: each of their limbs is a box (13 vectors: its two ends' corners, its four
   sides' normals, its first end's normal), whose outline as the light sees it is thrown to a plane below
   the character. The walls between the two are drawn into the map's texture page (a 16-bit buffer),
   adding when they face us and subtracting when they don't, against the frame's depth buffer; what
   is left there is then taken off the picture. */

typedef struct {
    u16 bone;
    u16 count;          /* boxes */
    u16 first;          /* its first vector */
} ShadowPart;

typedef struct {
    u32 n;              /* corners in the outline (each wall's two) */
    s8 *front;          /* them, the first end lit */
    s8 *back;
    s8 *faces;          /* a count, then the lit sides' triangles (corners of the outline) */
} ShadowOutline;

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct {
    s32 x, y, z, w;
} IVec4;

extern Vec4 D_0035D2D0;
extern Vec4 D_0035D2E0;
extern Vec4 D_0035D2F0;
extern Vec4 D_0035D150[];
extern Mat44 D_0035D310;        /* the limb's matrix */
extern Mat44 D_0035C880;        /* throws a point to the shadow's plane */
extern Vec4 D_0035C840[4];      /* the sides' normals */
extern Vec4 D_0035C9D0[];
extern Vec4 D_0035CB50[];
extern Vec4 D_0035CE50[];
extern IVec4 D_0035CCD0[];
extern IVec4 D_0035CFD0[];
extern f32 D_003062C0[4];         /* the scene's light */
extern ShadowOutline D_00358D80[16];    /* by which sides are lit */
extern u8 D_0023BCD8;           /* the walls being drawn face us */
extern f32 D_0023BCDC;
extern Mat44 *D_0023BD00;       /* view to screen */
extern Mat44 *D_0023BD10;       /* world to view */
extern f32 D_00239E0C;          /* -0.01 */
extern Mat44 D_002771A0;

void func_00190ED0(Mat44 *dst, const Mat44 *src);

/* sceVu0ApplyMatrix, MulMatrix, OuterProduct, InnerProduct, Normalize, RotTransPers, DropShadowMatrix */
void func_0017E7E8(void *out, void *m, void *v);
void func_0017E868(void *out, void *a, void *b);
void func_0017E8F8(void *out, void *a, void *b);
f32 func_0017E968(void *a, void *b);
void func_0017E9D8(void *out, void *v);
void func_0017FAD0(void *out, void *m, void *v, s32 mode);
void func_0017F878(void *m, void *light, f32 a, f32 b, f32 c, s32 mode);

#define GSREG(reg, data) \
    do { \
        ((u64 *)D_0023BCF8)[0] = (data); \
        ((u64 *)D_0023BCF8)[1] = (reg); \
        D_0023BCF8 += 0x10; \
    } while (0)
#define FIX80 ((u64)0x80 << 32)
#define FOG80 ((u64)0x80000000 << 32)

/* The normals of o's boxes' sides. */
void func_003475C0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
void func_003475C0(DrawObjFull *o) {
    ShadowPart *part = FIELD(o->model, ShadowPart *, 0x1460);
    Vec3 *v = FIELD(o->model, Vec3 *, 0x1464);
    s32 i, j, k, next, n;

    for (i = 0; i < 19; i++) {
        if (part[i].count == 0) {
            continue;
        }
        n = part[i].first;
        for (j = 0; j < part[i].count; j++) {
            next = 0;
            for (k = 0; k < 4; k++) {
                Vec3 *a = &v[n + k];
                Vec3 *c;

                if (++next == 4) {
                    next = 0;
                }
                c = &v[n + next];
                D_0035D2D0.x = a->x;
                D_0035D2D0.y = a->y;
                D_0035D2D0.z = a->z;
                D_0035D2E0.x = a[4].x;
                D_0035D2E0.y = a[4].y;
                D_0035D2E0.z = a[4].z;
                D_0035D2F0.x = c->x;
                D_0035D2F0.y = c->y;
                D_0035D2F0.z = c->z;
                D_0035D150[1].x = D_0035D2E0.x - D_0035D2D0.x;
                D_0035D150[1].y = D_0035D2E0.y - D_0035D2D0.y;
                D_0035D150[1].z = D_0035D2E0.z - D_0035D2D0.z;
                D_0035D150[1].w = 1.0f;
                D_0035D150[2].x = D_0035D2F0.x - D_0035D2E0.x;
                D_0035D150[2].y = D_0035D2F0.y - D_0035D2E0.y;
                D_0035D150[2].z = D_0035D2F0.z - D_0035D2E0.z;
                D_0035D150[2].w = 1.0f;
                func_0017E8F8(D_0035D150, &D_0035D150[1], &D_0035D150[2]);
                func_0017E9D8(D_0035D150, D_0035D150);
                a[8].x = D_0035D150[0].x;
                a[8].y = D_0035D150[0].y;
                a[8].z = D_0035D150[0].z;
            }
            n += 13;
        }
    }
}
#endif

/* Queues o's shadow, with the light's direction. */
s32 func_00347830(DrawObjFull *o) {
    u32 n;

    func_003475C0(o);
    n = D_0023BCD4;
    if (n < 16) {
        D_0035C8D0[n].obj = (s32)o;
        D_0035C8D0[n].x = D_003062C0[0];
        D_0035C8D0[n].y = D_003062C0[1];
        D_0035C8D0[n].z = D_003062C0[2];
        D_0023BCD4++;
        return 1;
    }
    return 0;
}

/* Which way a, b, c turn on the screen; the blending for it when it changes. */
#define SHADOW_SIDE(p) \
    do { \
        u8 side = ((p)[0].x - (p)[1].x) * ((p)[0].y - (p)[2].y) - \
                      ((p)[0].y - (p)[1].y) * ((p)[0].x - (p)[2].x) < 0; \
        if (D_0023BCD8 != side) { \
            D_0023BCD8 = side; \
            if (D_0023BCD8 != 0) { \
                GSREG(0x42, FIX80 | 0x68); \
                GSREG(1, 0x383838); \
            } else { \
                GSREG(0x42, FIX80 | 0xA1); \
                GSREG(1, 0x383838); \
            } \
        } \
    } while (0)
#define SHADOW_XYZF(p) \
    GSREG(4, (s64)(p).x | ((s64)(p).y << 16) | ((s64)(p).z << 32) | FOG80)
#define ON_SCREEN(c) ((c) >= 0 && (c) < 0x10000)

/* One box's shadow. */
s32 func_00347D60(Vec3 *v);
#ifdef NON_MATCHING   /* first draft */
s32 func_00347D60(Vec3 *v) {
    s32 near = -2;
    u32 lit;
    s32 i;
    u32 k, n, tris;
    s8 *list, *faces;
    IVec4 p[4];

    for (i = 0; i < 4; i++) {
        D_0035C840[i].x = v[8 + i].x;
        D_0035C840[i].y = v[8 + i].y;
        D_0035C840[i].z = v[8 + i].z;
        D_0035C840[i].w = 0.0f;
    }
    D_0035D2D0.x = v[12].x;
    D_0035D2D0.y = v[12].y;
    D_0035D2D0.z = v[12].z;
    D_0035D2D0.w = 0.0f;
    func_0017E868(D_0035C840, &D_0035D310, D_0035C840);
    func_0017E7E8(&D_0035D2D0, &D_0035D310, &D_0035D2D0);
    lit = 0;
    for (i = 0; i < 4; i++) {
        lit <<= 1;
        if (func_0017E968(&D_0035C840[3 - i], D_0035C8C0) > 0.0f) {
            lit++;
        }
    }
    if (func_0017E968(&D_0035D2D0, D_0035C8C0) > 0.0f) {
        list = D_00358D80[lit].front;
    } else {
        list = D_00358D80[lit].back;
    }
    faces = D_00358D80[lit].faces;
    n = D_00358D80[lit].n;
    for (k = 0; k < n; k++) {
        D_0035D2E0.x = v[*list].x;
        D_0035D2E0.y = v[*list].y;
        D_0035D2E0.z = v[*list++].z;
        D_0035D2E0.w = 1.0f;
        func_0017E7E8(&D_0035CB50[k], &D_0035D310, &D_0035D2E0);
        func_0017E7E8(&D_0035C9D0[k], &D_0035C880, &D_0035CB50[k]);
        func_0017E7E8(&D_0035D150[k], D_0023BD10, &D_0035CB50[k]);
        func_0017E7E8(&D_0035CE50[k], D_0023BD10, &D_0035C9D0[k]);
        if (near < D_0035D150[k].z) {
            near = D_0035D150[k].z;
        }
        if (near < D_0035CE50[k].z) {
            near = D_0035CE50[k].z;
        }
    }
    if (near > -2.0f) {
        return 0;
    }
    for (k = 0; k < n; k++) {
        func_0017FAD0(&D_0035CFD0[k], D_0023BD00, &D_0035D150[k], 1);
        func_0017FAD0(&D_0035CCD0[k], D_0023BD00, &D_0035CE50[k], 1);
        if (!ON_SCREEN(D_0035CFD0[k].x)) {
            return 0;
        }
        if (!ON_SCREEN(D_0035CFD0[k].y)) {
            return 0;
        }
        if (!ON_SCREEN(D_0035CCD0[k].x)) {
            return 0;
        }
        if (!ON_SCREEN(D_0035CCD0[k].y)) {
            return 0;
        }
    }
    for (k = 0; k < n; k += 2) {
        p[0] = D_0035CFD0[k];
        p[1] = D_0035CCD0[k];
        p[2] = D_0035CFD0[k + 1];
        p[3] = D_0035CCD0[k + 1];
        GSREG(0, 0x44);
        SHADOW_SIDE(p);
        SHADOW_XYZF(p[0]);
        SHADOW_XYZF(p[1]);
        SHADOW_XYZF(p[2]);
        SHADOW_XYZF(p[3]);
    }
    GSREG(0, 0x43);
    tris = *faces++;
    for (k = 0; k < tris; k++) {
        for (i = 0; i < 3; i++) {
            p[i].x = D_0035CFD0[*faces].x;
            p[i].y = D_0035CFD0[*faces].y;
            p[i].z = D_0035CFD0[*faces++].z;
        }
        SHADOW_SIDE(p);
        for (i = 0; i < 3; i++) {
            SHADOW_XYZF(p[i]);
        }
    }
#ifdef PLATFORM_PC
    /* its lower end closed: the original's is always under the ground, this one can be seen from below */
    if (pc_improved(PC_SHADOWS) && D_0023BCF8 - D_0023BCF4 < 0x38000) {
        faces = D_00358D80[lit].faces + 1;
        for (k = 0; k < tris; k++, faces += 3) {
            for (i = 0; i < 3; i++) {
                p[i].x = D_0035CCD0[faces[2 - i]].x;
                p[i].y = D_0035CCD0[faces[2 - i]].y;
                p[i].z = D_0035CCD0[faces[2 - i]].z;
            }
            SHADOW_SIDE(p);
            for (i = 0; i < 3; i++) {
                SHADOW_XYZF(p[i]);
            }
        }
    }
#endif
    return 1;
}
#endif

#ifdef PLATFORM_PC
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);

/* Where o's shadow is to end: just below the lowest floor it can fall on, a step or two down from the feet at most.
   Always 200 below the hips, as in the original, it goes through stairs and shows on the wall below them. */
static f32 shadow_end(DrawObjFull *o, f32 h) {
    f32 *root = &(*(f32 **)((u8 *)o->model + 0x820))[12];
    f32 y = o->unk38[1];
    f32 low;
    f32 up;
    f32 p[3];
    f32 f;
    u8 kind;
    s32 i;

    p[0] = o->unk38[0];
    p[1] = 50.0f + y;
    p[2] = o->unk38[2];
    low = func_005E5B40(p, &kind, 0xFF);
    if (low > y + 60.0f || low < y - 60.0f || D_0035C8C0[1] <= 0.05f) {
        return h;               /* in the air, on a ladder; a light from the side */
    }
    for (i = 1; i <= 8; i++) {  /* up the body, a little more than its height */
        up = 25.0f * i;
        p[0] = root[0] - D_0035C8C0[0] / D_0035C8C0[1] * up;
        p[1] = 50.0f + y;
        p[2] = root[2] - D_0035C8C0[2] / D_0035C8C0[1] * up;
        f = func_005E5B40(p, &kind, 0xFF);
        if (f < low && f > low - 60.0f) {
            low = f;
        }
    }
    up = 4.0f;
    for (i = 0; i < 4; i++) {   /* on stairs that floor is a slope, and the steps lie up to one step's height below it */
        p[0] = o->unk38[0] + (i == 0 ? 25.0f : i == 1 ? -25.0f : 0.0f);
        p[1] = 50.0f + y;
        p[2] = o->unk38[2] + (i == 2 ? 25.0f : i == 3 ? -25.0f : 0.0f);
        f = func_005E5B40(p, &kind, 0xFF) - y;
        if ((f > 3.0f || f < -3.0f) && f < 40.0f && f > -40.0f) {
            up = 24.0f;
        }
    }
    low -= up;
    return low > h ? low : h;
}
#endif

/* o's shadow, with the light in D_0035C8C0. */
s32 func_00347BB0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_00347BB0(DrawObjFull *o) {
    ShadowPart *part = FIELD(o->model, ShadowPart *, 0x1460);
    Vec3 *v = FIELD(o->model, Vec3 *, 0x1464);
    f32 h;
    s32 i, j, n;

    D_0023BD10 = PS2_SPR(0x70003F40);
    D_0023BD00 = &D_002771A0;
    D_0023BCD8 = 1;
    GSREG(0x42, FIX80 | 0x68);
    GSREG(1, 0x383838);
    h = (*(f32 **)((u8 *)o->model + 0x820))[13] - 200.0f;
#ifdef PLATFORM_PC
    if (pc_improved(PC_SHADOWS)) {
        h = shadow_end(o, h);
    }
#endif
    if (h == 0.0f) {
        h = D_00239E0C;
    }
    D_0023BCDC = 1.0f / h;
    func_0017F878(&D_0035C880, D_0035C8C0, 0.0f, D_0023BCDC, 0.0f, 0);
    for (i = 0; i < 19; i++) {
        if (part[i].count != 0) {
            n = part[i].first;
            func_00190ED0(&D_0035D310, *(Mat44 **)((u8 *)o->model + 0x820 + part[i].bone * 4));
            for (j = 0; j < part[i].count; j++) {
                func_00347D60(&v[n]);
                n += 13;
            }
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_00347BB0(DrawObjFull *o) {
    ObjModel *temp_v0;
    f32 temp_f0;
    f32 var_f1;
    s32 temp_s2;
    s32 temp_s3;
    s32 var_s5;
    s32 var_s6;
    s32 var_v0;
    u16 var_s4;

    u8 *temp_v1;

    temp_v0 = o->model;
    temp_s3 = FIELD(temp_v0, s32, 0x1460);
    temp_s2 = FIELD(temp_v0, s32, 0x1464);
    if (temp_s3 != 0 && temp_s2 != 0) {
        D_0023BD00 = &D_002771A0;
        D_0023BD10 = (Mat44 *)PS2_SPR(0x70003F40);
        D_0023BCD8 = 1;
        FIELD(D_0023BCF8, s64, 0) = (s64)(0x68 | ((s64)0x80 << 0x20));
        FIELD(D_0023BCF8, s64, 8) = 0x42;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0x383838;
        FIELD(D_0023BCF8, s64, 8) = 1;
        D_0023BCF8 += 0x10;
        var_f1 = FIELD(FIELD(o->model, u8 *, 0x820), f32, 0x34) - 200.0f;
 #ifdef PLATFORM_PC
        if (pc_improved(PC_SHADOWS)) {
            var_f1 = shadow_end(o, var_f1);
        }
 #endif
        if (var_f1 == 0.0f) {
            var_f1 = D_00239E0C;
        }
        temp_f0 = 1.0f / var_f1;
        D_0023BCDC = temp_f0;
        func_0017F878(&D_0035C880, D_0035C8C0, 0.0f, temp_f0, 0.0f, 0);
        var_s6 = 0;
        var_v0 = 0 * 2;
        do {
            temp_v1 = (u8 *)(temp_s3 + ((var_v0 + var_s6) * 2));
            if (FIELD(temp_v1, u16, 2) != 0) {
                var_s4 = FIELD(temp_v1, u16, 4);
                func_00190ED0((Mat44 *)D_0035D310.m[0], (const Mat44 *)(FIELD(((u8 *)o->model + (FIELD(temp_v1, u16, 0) * 4)), f32 *, 0x820)));
                var_s5 = 0;
                while (var_s5 < (s32)FIELD(temp_v1, u16, 2)) {
                    func_00347D60((Vec3 *)(temp_s2 + (var_s4 * 0xC)));
                    var_s4 += 0xD;
                    var_s5 += 1;
                }
            }
            var_s6 += 1;
            var_v0 = var_s6 * 2;
        } while (var_s6 < 0x13);
    }
    return 1;
}
#endif
#endif

/* Starts the shadows' packet: the buffer cleared to 0x80. */
#ifndef VERSION_F2
void func_00348680(void) {
    s32 w = D_00281DB0.width;

    D_0023BCF8 += 0x20;
    GSREG(0x45, 0);
    GSREG(0x46, 1);
    GSREG(0x4C, (u64)(u32)(D_00306590.mapTbp / 32) | ((s64)(w / 64) << 16) | 0x0A000000);
    GSREG(0x4E, (u64)(D_00281DB0.zbp >> 5) | 0x30000000 | ((u64)1 << 32));
    GSREG(0x47, 0x30000);
    GSREG(0, 6);
    GSREG(1, (u64)0x80808080 | FIX80);
    GSREG(4, (s64)((0x800 - w / 2) << 4) | ((u64)0x7200 << 16) | FOG80);
    GSREG(4, (s64)((w / 2 + 0x800) << 4) | ((u64)0x8E00 << 16) | FOG80);
    GSREG(0x47, 0x70000);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00281DBC[];
extern u32 D_00281DF0[];

void func_00348680(void) {
    s32 var_a0;
    s32 var_v1;

    s64 temp_a2;

    if (D_00306590.mapTbp != 0) {
        D_0023BCF8 += 0x20;
        var_v1 = (s32) *D_00281DBC >> 6;
        FIELD(D_0023BCF8, s64, 0) = 0;
        FIELD(D_0023BCF8, s64, 8) = 0x45;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 1;
        FIELD(D_0023BCF8, s64, 8) = 0x46;
        D_0023BCF8 += 0x10;
        if (*D_00281DBC < 0) {
            var_v1 = (s32)(*D_00281DBC + 0x3F) >> 6;
        }
        FIELD(D_0023BCF8, s64, 0) = (s64)(((u64)((s64)((u16)D_00306590.mapTbp >> 5) << 0x20) >> 0x20) | (((s64)((s64)(s64)var_v1 << 0x20) >> 0x20) << 0x10) | 0x0A000000);
        FIELD(D_0023BCF8, s64, 8) = 0x4C;
        var_a0 = (s32) *D_00281DBC >> 1;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = (s64)(((u64)((s64)((u32) *D_00281DF0 >> 5) << 0x20) >> 0x20) | (0x30000000 | ((s64)1 << 0x20)));
        FIELD(D_0023BCF8, s64, 8) = 0x4E;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0x30000;
        FIELD(D_0023BCF8, s64, 8) = 0x47;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 6;
        FIELD(D_0023BCF8, s64, 8) = 0;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = (s64)(((s64)0x8080 << 0x10) | 0x8080 | ((s64)0x80 << 0x20));
        FIELD(D_0023BCF8, s64, 8) = 1;
        D_0023BCF8 += 0x10;
        if (*D_00281DBC < 0) {
            var_a0 = (s32)(*D_00281DBC + 1) >> 1;
        }
        temp_a2 = (s64)0x80000000 << 0x20;
        FIELD(D_0023BCF8, s64, 0) = (s64)(((0x800 - var_a0) * 0x10) | (0x72000000 | temp_a2));
        FIELD(D_0023BCF8, s64, 8) = 4;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = (s64)(((var_a0 + 0x800) * 0x10) | (((s64)0x8E00 << 0x10) | temp_a2));
        FIELD(D_0023BCF8, s64, 8) = 4;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0x70000;
        FIELD(D_0023BCF8, s64, 8) = 0x47;
        D_0023BCF8 += 0x10;
    }
}
#endif

/* Ends it: what is over 0xC0 in the buffer, a / 128 of it, comes off the picture. */
void func_00348880(u16 a);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_00348880(u16 a) {
    s32 w = D_00281DB0.width;
    s32 half = w / 2;
    s32 tw, psm;
    u64 p0, p1;
    u32 fbp;

    if (w == 0x200) {
        tw = 9;
        psm = 0;
    } else {
        tw = 10;
        psm = 10;
    }
    GSREG(0x47, 0x30000);
    GSREG(0, 0x46);
    GSREG(0x46, 1);
    GSREG(0x42, FIX80 | 0x68);
    GSREG(1, 0x404040);
    p0 = (s64)((0x800 - half + D_0023BCEC) << 4) | ((s64)((D_0023BCE8 + 0x720) << 4) << 16) | FOG80;
    p1 = (s64)((0x800 - (half - 1) + D_0023BCE4) << 4) | ((s64)((D_0023BCE0 + 0x721) << 4) << 16) |
         FOG80;
    GSREG(4, p0);
    GSREG(4, p1);
    GSREG(0x42, FIX80 | 0xA1);
    GSREG(1, 0xC0C0C0);
    GSREG(4, p0);
    GSREG(4, p1);
    if (D_00281DB0.dispBuffer == 0) {
        fbp = D_00281DB0.fbp[0];
    } else {
        fbp = D_00281DB0.fbp[1];
    }
    GSREG(0x4C, (u64)(fbp >> 5) | ((s64)(w / 64) << 16) | ((s64)psm << 24));
    GSREG(0, 0x156);
    GSREG(6, (u64)D_00306590.mapTbp | ((s64)(w / 64) << 14) | 0xA00000 | ((s64)tw << 26) | 0x40000000 |
                 ((u64)0xE << 32));
    GSREG(0x14, 0);
    GSREG(0x3F, 0);
    if (psm == 10) {
        GSREG(0x45, 1);
    }
    GSREG(0x42, ((u64)a << 32) | 0x62);
    GSREG(3, (s64)(D_0023BCEC * 16 + 8) | ((s64)(D_0023BCE8 * 16 + 8) << 16));
    GSREG(4, p0);
    GSREG(3, (s64)(D_0023BCE4 * 16 + 8) | ((s64)(D_0023BCE0 * 16 + 8) << 16));
    GSREG(4, (s64)((0x800 - half + D_0023BCE4) * 16 + 8) |
                 ((s64)((D_0023BCE0 + 0x720) * 16 + 8) << 16) | FOG80);
    if (psm == 10) {
        GSREG(0x45, 1);
    }
    GSREG(0x4E, (u64)(D_00281DB0.zbp >> 5) | 0x30000000);
    GSREG(0x47, 0x7000F);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00281DD8;
extern s32 D_00281DDC;
extern s32 D_00281E00;

void func_00348880(u16 a) {
    s32 var_a1;
    s32 var_a3;
    s64 temp_a1;
    s64 temp_a1_2;
    s64 temp_a7;
    s64 temp_t7;
    s64 var_t4;

    s64 var_t5;

    if (D_00306590.mapTbp != 0) {
        var_t4 = 0xA;
        if (*D_00281DBC == 0x200) {
            var_t4 = 9;
            var_t5 = 0;
        } else {
            var_t5 = 0xA;
        }
        var_a3 = (s32) *D_00281DBC >> 1;
        FIELD(D_0023BCF8, s64, 0) = 0x30000;
        FIELD(D_0023BCF8, s64, 8) = 0x47;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0x46;
        FIELD(D_0023BCF8, s64, 8) = 0;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 1;
        FIELD(D_0023BCF8, s64, 8) = 0x46;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = (s64)(0x68 | ((s64)0x80 << 0x20));
        FIELD(D_0023BCF8, s64, 8) = 0x42;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0x404040;
        FIELD(D_0023BCF8, s64, 8) = 1;
        D_0023BCF8 += 0x10;
        if (*D_00281DBC < 0) {
            var_a3 = (s32)(*D_00281DBC + 1) >> 1;
        }
        temp_a1 = (s64)0x80000000 << 0x20;
        temp_a7 = (((D_0023BCE8 + 0x720) * 0x10) << 0x10) | (((0x800 - var_a3) + D_0023BCEC) * 0x10) | temp_a1;
        FIELD(D_0023BCF8, s64, 0) = temp_a7;
        FIELD(D_0023BCF8, s64, 8) = 4;
        D_0023BCF8 += 0x10;
        temp_a1_2 = (((D_0023BCE0 + 0x721) * 0x10) << 0x10) | (((0x800 - (var_a3 - 1)) + D_0023BCE4) * 0x10) | temp_a1;
        FIELD(D_0023BCF8, s64, 0) = temp_a1_2;
        FIELD(D_0023BCF8, s64, 8) = 4;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = (s64)(0xA1 | ((s64)0x80 << 0x20));
        FIELD(D_0023BCF8, s64, 8) = 0x42;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0xC0C0C0;
        FIELD(D_0023BCF8, s64, 8) = 1;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = temp_a7;
        FIELD(D_0023BCF8, s64, 8) = 4;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = temp_a1_2;
        FIELD(D_0023BCF8, s64, 8) = 4;
        D_0023BCF8 += 0x10;
        if (D_00281E00 == 0) {
            var_a1 = D_00281DD8;
        } else {
            var_a1 = D_00281DDC;
        }
        temp_t7 = (s64)((s64)((*D_00281DBC < 0) ? (s32)(*D_00281DBC + 0x3F) >> 6 : (s32) *D_00281DBC >> 6) << 0x20) >> 0x20;
        FIELD(D_0023BCF8, s64, 0) = (s64)((((s64)((s64)var_t5 << 0x20) >> 0x20) << 0x18) | (((u64)((s64)((u32)var_a1 >> 5) << 0x20) >> 0x20) | (temp_t7 << 0x10)));
        FIELD(D_0023BCF8, s64, 8) = 0x4C;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0x156;
        FIELD(D_0023BCF8, s64, 8) = 0;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = (s64)((((s64)((s64)var_t4 << 0x20) >> 0x20) << 0x1A) | (D_00306590.mapTbp | (temp_t7 << 0xE) | 0xA00000) | (0x40000000 | ((s64)0xE << 0x20)));
        FIELD(D_0023BCF8, s64, 8) = 6;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0;
        FIELD(D_0023BCF8, s64, 8) = 0x14;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0;
        FIELD(D_0023BCF8, s64, 8) = 0x3F;
        D_0023BCF8 += 0x10;
        if (var_t5 == 0xA) {
            FIELD(D_0023BCF8, s64, 0) = 1;
            FIELD(D_0023BCF8, s64, 8) = 0x45;
            D_0023BCF8 += 0x10;
        }
        FIELD(D_0023BCF8, s64, 0) = (s64)((((u64)((s64)(s64)a << 0x20) >> 0x20) << 0x20) | 0x62);
        FIELD(D_0023BCF8, s64, 8) = 0x42;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = (s64)(((s64)((s64)((D_0023BCEC * 0x10) + 8) << 0x20) >> 0x20) | (((s64)((s64)((D_0023BCE8 * 0x10) + 8) << 0x20) >> 0x20) << 0x10));
        FIELD(D_0023BCF8, s64, 8) = 3;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = temp_a7;
        FIELD(D_0023BCF8, s64, 8) = 4;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = (s64)(((s64)((s64)((D_0023BCE4 * 0x10) + 8) << 0x20) >> 0x20) | (((s64)((s64)((D_0023BCE0 * 0x10) + 8) << 0x20) >> 0x20) << 0x10));
        FIELD(D_0023BCF8, s64, 8) = 3;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = (s64)((((s64)((s64)(((D_0023BCE0 + 0x720) * 0x10) + 8) << 0x20) >> 0x20) << 0x10) | ((s64)((s64)((((0x800 - var_a3) + D_0023BCE4) * 0x10) + 8) << 0x20) >> 0x20) | ((s64)0x80000000 << 0x20));
        FIELD(D_0023BCF8, s64, 8) = 4;
        D_0023BCF8 += 0x10;
        if (var_t5 == 0xA) {
            FIELD(D_0023BCF8, s64, 0) = 1;
            FIELD(D_0023BCF8, s64, 8) = 0x45;
            D_0023BCF8 += 0x10;
        }
        FIELD(D_0023BCF8, s64, 0) = (s64)(((u64)((s64)((u32) *D_00281DF0 >> 5) << 0x20) >> 0x20) | 0x30000000);
        FIELD(D_0023BCF8, s64, 8) = 0x4E;
        D_0023BCF8 += 0x10;
        FIELD(D_0023BCF8, s64, 0) = 0x7000F;
        FIELD(D_0023BCF8, s64, 8) = 0x47;
        D_0023BCF8 += 0x10;
    }
}
#endif
#endif

#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_003479E0(void) {
    u32 start;
    s16 i;
    EffectReq *e;
    s32 obj;
    s32 n;

    if (D_00306590.unk45 != 1) {
        return;
    }
    func_001AE9C0(0x63, (void *)0x10000);
    D_0023BCE8 = 0x1C0;
    D_0023BCE4 = 0;
    D_0023BCE0 = 0;
    D_0023BCEC = D_00281DB0.width;
    D_0023BCF4 = D_00306590.unk4C + (D_00281DB0.dispBuffer << 18);
    start = D_0023BCF4;
    D_0023BCF0 = D_0023BCF4;
    D_0023BCF8 = D_0023BCF4;
    if (D_0023BCD4 != 0) {
        func_00348680();
        for (i = 0; (u32)i < D_0023BCD4; i++) {
            e = &D_0035C8D0[i];
            obj = e->obj;
            if (obj != 0) {
                e->obj = 0;
                D_0035C8C0[0] = e->x;
                D_0035C8C0[1] = e->y;
                D_0035C8C0[2] = e->z;
                D_0035C8C0[3] = 1.0f;
                func_00347BB0((DrawObjFull *)obj);
            }
        }
        D_0023BCD4 = 0;
        func_00348880(D_003062CC);
    }
    if (D_0023BCF4 < D_0023BCF8) {
        n = (s32)(D_0023BCF8 - D_0023BCF4) / 16 - 1;
        ((u64 *)D_0023BCF4)[0] = (u32)((n + 0x70000000) | 0x80000000);
        ((u32 *)D_0023BCF4)[2] = 0x13000000;
        ((u32 *)D_0023BCF4)[3] = n | 0x50000000;
        ((u64 *)D_0023BCF4)[2] = (u32)(n - 1) | (0x8000 | ((u64)0x10000000 << 32));
        ((u64 *)D_0023BCF4)[3] = 0xE;
        func_0018C9A0(start & 0x0FFFFFFF, &D_00281AF0);
        func_00197330(D_0023BA8C, 2);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_002821A4[];
extern f32 D_0035C8C4;
extern f32 D_0035C8C8;
extern s32 D_0035C8CC;
extern s32 F2_D_0024B004;
void func_003479A0(void);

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
                func_001AE9C0(0x63, (void *)0x10000);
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
                        temp_v1_2 = (u8 *)((u8 *)D_0035C8D0 + (temp_v1 * 0x10));
                        temp_a0_2 = FIELD(temp_v1_2, DrawObjFull *, 0);
                        var_v0 = var_s1 + 1;
                        if (temp_a0_2 != NULL) {
                            FIELD(temp_v1_2, DrawObjFull *, 0) = NULL;
                            *D_0035C8C0 = FIELD(temp_v1_2, f32, 4);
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
#endif
#endif

/* The renderer's defaults for models. */
void func_00344A40(void) {
    func_001AE9C0(0x5E, (void *)0x32);
    func_001AE9C0(0xD, (void *)0);
    func_001AE9C0(0x5F, (void *)5);
    func_001AE9C0(0x60, (void *)0);
    func_001AE9C0(0x67, (void *)-1);
    func_001AE9C0(0x63, (void *)0);
    func_001AE9C0(0x6C, (void *)1);
}

extern u8 D_0023BCBC;
extern u8 *D_00360100[];        /* [0]: 8 objects of 0x10E0 bytes (online: the other players) */

/* Online: the other players' shadows and effects. */
void func_00345390(void) {
    s32 i;
    u8 *p;
    DrawObj *o;

    if (D_0048BF88[0] != 0 && D_0023BCBC == 0) {
    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p += 0x10E0) {
            func_00345020(p);
        }
    }
    for (o = D_0023BE04; o != NULL; o = o->next) {
        func_00345020(o);
    }
    for (o = D_0023BDF4; o != NULL; o = o->next) {
        func_00345170(o);
    }
    func_003479E0();
    p = D_00360100[0];
    if (p != NULL) {
        for (i = 0; i < 8; i++, p += 0x10E0) {
            func_00345210(p);
        }
    }
    }
}

extern s8 D_003BB520[][0x824];  /* (GAME.BIN) per character: what they hold */
void func_00343E10(s8 *held, AnimEntry *anim, void *obj);

/* Queues what a character holds (its own model, after a word), with anim's matrices. */
#ifdef NON_MATCHING   /* register allocation */
#ifndef VERSION_F2
void func_00343E10(s8 *held, AnimEntry *anim, void *obj) {
    DrawObjFull *o = obj;
    Slot1468 *model = (Slot1468 *)(held + 4);
    Slot1468 *body = (Slot1468 *)o->model;
    f32 pos[4];
    s32 i;

    for (i = 0; i < model->nparts; i++) {
        if (((ModelPart *)model->buf)[i].group == -1 || ((ModelPart *)model->buf)[i].group == 0) {
            continue;
        }
        if (D_0023BCC8 >= 0x100) {
            continue;
        }
        SORTED.obj = o;
        SORTED.model = model;
        SORTED.part = i;
        SORTED.m = *(Mat44 *)((FlBone **)body->unk0)[anim->alphaXf[i].bone];
        func_001913A0(pos, anim->alphaXf[i].v, (f32 *)&SORTED.m);
        pos[0] += SORTED.m.m[3][0];
        pos[1] += SORTED.m.m[3][1];
        pos[2] += SORTED.m.m[3][2];
        SORTED.m.m[3][0] = pos[0];
        SORTED.m.m[3][1] = pos[1];
        SORTED.m.m[3][2] = pos[2];
        pos[3] = 1.0f;
        if (i >= anim->env && i < anim->env + anim->nenv) {
            SORTED.env = 1;
            func_00344B00(o->unk38, &o->unk90, ((FlBone **)body->unk0)[3]->local[0], &SORTED.envU, &SORTED.envV);
        } else {
            SORTED.env = 0;
            SORTED.unk58 = 0;
            SORTED.envV = 0;
            SORTED.envU = 0;
        }
        func_001B1460(func_00344190, &SORTED, pos);
        D_0023BCC8++;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00343E10(s8 *held, AnimEntry *anim, void *obj) {
    u8 frame[0xA0];
    f32 temp_f0;
    s32 temp_v1_3;
    s32 *temp_v0;
    s32 temp_a0;
    s32 temp_a4;
    s32 temp_v1;
    s32 temp_v1_4;
    s32 var_a1;
    s32 var_s0;
    s8 *temp_s3;
    u8 **temp_s2;
    u8 *temp_v1_2;
    u8 *var_a2;
    u8 *var_a3;

    temp_s3 = held + 4;
    temp_s2 = (u8 **)FIELD(obj, void **, 0x34);
    var_s0 = 0;
    while (var_s0 < (s32) FIELD(temp_s3, u16, 0x812)) {
        temp_a0 = FIELD((FIELD(temp_s3, s32, 0x808) + (var_s0 * 0x98)), s32, 0);
        if ((temp_a0 != -1) && (temp_a0 != 0) && (D_0023BCC8 < 0x100)) {
            var_a1 = 8;
            FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), u8 *, 0) = obj;
            FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), s8 *, 4) = temp_s3;
            FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), s32, 8) = var_s0;
            temp_v0 = (s32 *)(FIELD(anim, s32, 0xC) + (var_s0 * 0x10));
            temp_a4 = D_0023BCC4 + (D_0023BCC8 * 0x60);
            var_a2 = (u8 *)(temp_a4 + 0x10);
            var_a3 = FIELD((*temp_s2 + (*temp_v0 * 4)), u8 *, 0);
            do {
                var_a1 -= 1;
                temp_v1 = FIELD(var_a3, s32, 4);
                FIELD(var_a2, s32, 0) = (s32) FIELD(var_a3, s32, 0);
                var_a3 = (u8 *)((u8 *)var_a3 + 8);
                FIELD(var_a2, s32, 4) = temp_v1;
                var_a2 = (u8 *)((u8 *)var_a2 + 8);
            } while (var_a1 > 0);
            func_001913A0((f32 *)(frame + 0x90), (const f32 *)((u8 *)temp_v0 + 4), (const f32 *)(temp_a4 + 0x10));
            temp_v1_2 = (u8 *)(D_0023BCC4 + (D_0023BCC8 * 0x60));
            temp_f0 = FIELD(frame, f32, 0x90) + FIELD(temp_v1_2, f32, 0x40);
            FIELD(frame, f32, 0x90) = temp_f0;
            FIELD(frame, f32, 0x94) += FIELD(temp_v1_2, f32, 0x44);
            FIELD(frame, f32, 0x98) += FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), f32, 0x48);
            FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), f32, 0x40) = temp_f0;
            FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), f32, 0x44) = (f32) FIELD(frame, f32, 0x94);
            FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), f32, 0x48) = (f32) FIELD(frame, f32, 0x98);
            FIELD(frame, s32, 0x9C) = 0x3F800000;
            temp_v1_3 = FIELD(anim, s16, 4);
            if ((var_s0 >= temp_v1_3) && (var_s0 < (temp_v1_3 + FIELD(anim, s16, 6)))) {
                FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), s8, 0xC) = 1;
                temp_v1_4 = D_0023BCC4 + (D_0023BCC8 * 0x60);
                func_00344B00((f32 *)((u8 *)(u8 *)obj + 0x38), (s16 *)((u8 *)(u8 *)obj + 0x90), (f32 *)(FIELD(*temp_s2, s32, 0xC) + 0x40), (f32 *)(temp_v1_4 + 0x50), (f32 *)(temp_v1_4 + 0x54));
            } else {
                FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), s8, 0xC) = 0;
                FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), s32, 0x58) = 0;
                FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), s32, 0x54) = 0;
                FIELD((D_0023BCC4 + (D_0023BCC8 * 0x60)), s32, 0x50) = 0;
            }
            func_001B1460(func_00344190, (void *)(D_0023BCC4 + (D_0023BCC8 * 0x60)), (f32 *)(frame + 0x90));
            D_0023BCC8 += 1;
        }
        var_s0 += 1;
    }
}
#endif
#endif

#ifdef NON_MATCHING   /* first draft */
/* Draws a character (its own draw function), then what it holds. */
void func_00345210(void *obj) {
    DrawObjFull *o = obj;
    s8 *held;

    func_001AE9C0(0x63, (void *)0);
    o->drawn = 0;
    if (!(o->active & o->visible)) {
        return;
    }
    if (func_001B6980(0x14) != 0 && o->kind == 0) {
        return;
    }
    if (func_001B6980(0x15) != 0 && o->kind == 1) {
        return;
    }
    if (func_001B6980(0x19) != 0 && o->kind == 2) {
        return;
    }
    if (func_001B6980(0x1A) != 0 && o->kind == 3) {
        return;
    }
    if (o->kind == D_003AEF74) {
        if (D_0048AEA0 != 0) {
            return;
        }
    } else if (D_0048AEA1 != 0 || func_005902F0(o->unk38, 1) != 0) {
        return;
    }
    o->draw(o);
    o->drawn = 1;
    held = D_003BB520[o->kind];
    if (held[0] != 0) {
        func_00343E10(held, &D_003559A0[o->unkB98], o);
    }
}
#endif

void func_001CF590(void);

void func_003419D0(void) {
    func_001CF590();
}

f32 func_00191BF0(f32 x);

/* x without its fraction. */
f32 func_00341850(f32 x) {
    return (s32)x;
}

/* sqrt that's 0 for 0. */
f32 func_00341860(f32 x) {
    if (x == 0.0f) {
        return 0.0f;
    }
    return func_00191BF0(x);
}

f32 func_00191AA0(f32 x);

/* sqrt of |x|, 0 for 0. */
f32 func_00341890(f32 x) {
    if (x == 0.0f) {
        return 0.0f;
    }
    return func_00191AA0(x);
}

#include "drawcb.h"
extern Slot1468 D_00389750;     /* the shadow model */
extern s16 D_0038A774[][16];    /* (0x20 bytes each) [0]: the model part */
extern f32 D_00239D14;          /* the shadow's least size */
void func_006BE3B0(DrawObjFull *o);
f32 func_005E5B40(const f32 *p, u8 *kind, s32 want);
void func_0018F9B0(Mat44 *m, f32 sx, f32 sy, f32 sz);
s16 func_003426E0(s32 n);

void func_00342740(void *e);

/* Draws an effect (a draw callback). */
void func_00343330(DrawCb *cb) {
    func_00342740(cb->arg);
}

/* Draws a character's blob shadow (a draw callback): the shadow model's part scaled to the
   shadow's size and length, turned its way, on the floor under its shadow point. */
void func_00343340(DrawCb *cb);
#ifdef NON_MATCHING   /* scheduling */
void func_00343340(DrawCb *cb) {
    DrawObjFull *o = cb->arg;
    Mat44 m;
    f32 p[3];
    u8 kind;
    s16 size;
    s16 id;
    s32 k;
    ModelPart *part;

    func_006BE3B0(o);
    p[0] = o->unk19C;
    p[2] = o->unk1A0;
    p[1] = 50.0f + o->unk38[1];
    p[1] = 3.0f + func_005E5B40(p, &kind, 0xFF);
    func_0018F7C0(&m);
    size = ((s16 *)o->unk1A8)[1];
    func_0018F9B0(&m, 2.0f * size / 100.0f + D_00239D14, 1.0f,
                  ((f32)(u32)o->unk1A4 + 2.0f * size) / 100.0f + D_00239D14);
    func_00340210(0, o->unk1A6, 0, &m);
    m.m[3][0] = p[0];
    m.m[3][1] = p[1];
    m.m[3][2] = p[2];
    func_00344FF0();
    id = D_0038A774[func_003426E0(5)][0];
    func_001AE9C0(0x1A, &m);
    part = &((ModelPart *)D_00389750.buf)[id];
    if (part->group == -1 || part->group == 0) {
        return;
    }
    for (k = 0; k < part->nmats; k++) {
        func_001AE9C0((u8)(k + 0x3A), D_004BEEF0[D_00389750.ids[part->mats[k]]]);
    }
    if (part->lit) {
        func_00344960((RoomPart *)part, NULL);
    } else {
        func_00344A40();
    }
    func_001AE9C0(0x6C, (void *)0);
    func_0018BC50(part->group, 0);
    func_001AE9C0(0x6C, (void *)1);
}
#endif

/* Draws an effect: its model part (from its def's model, by frame unless flag 0x4000) with
   its colour, texture scroll (0x200) and matrix: its own or the one it follows, facing the
   camera for 0x800 (upright for 0x1000), in the room's space for 0x4000. */
#include "effect.h"
typedef struct {
    u8 unk0[0x808];
    RoomPart *parts;    /* 0x808 */
} EffModel;

typedef struct {
    u8 unk0[0x18];
    u8 *model;          /* 0x18: (an EffModel; its frames' part tables at 0x1024) */
} EffDef;

typedef struct {
    s8 active;          /* 0x000 */
    s8 visible;         /* 0x001 */
    u8 unk2[0x30 - 2];
    u8 part;            /* 0x030 */
    u8 unk31[0x38 - 0x31];
    f32 pos[3];         /* 0x038 */
    u8 unk44[0x90 - 0x44];
    s16 rot[3];         /* 0x090 */
    u8 unk96[0xB4 - 0x96];
    f32 scale[3];       /* 0x0B4 */
    u8 unkC0[0x1F0 - 0xC0];
    Mat44 *mtx;         /* 0x1F0 */
    EffDef *def;        /* 0x1F4 */
    u8 unk1F8[8];
    u32 flags;          /* 0x200 */
    u8 unk204[4];
    f32 col[4];         /* 0x208: r, g, b, a */
    f32 uv[2];          /* 0x218 */
    f32 uvScale[2];     /* 0x220 */
    f32 uvOfs[2];       /* 0x228 */
    f32 uvRot;          /* 0x230 */
    u8 unk234[4];
    u8 unk238;          /* 0x238 */
    u8 unk239;
    s16 frame;          /* 0x23A */
} EffDraw;

typedef struct {
    s32 unk0;
    f32 col[4];         /* 0x04 */
    u8 unk14[0x44 - 0x14];
    s32 tex;            /* 0x44 */
    s32 unk48;
} EffMat;

extern f32 D_00470910[4];       /* the room's offset */
extern f32 D_00306338[3];       /* the camera */
void func_0018FA30(f32 x, f32 y, f32 z, Mat44 *m);
void func_0018FA40(Mat44 *m, f32 x, f32 y, f32 z);
void func_0018FAD0(f32 a, Mat44 *m);
void func_0018FB70(f32 a, Mat44 *m);
void func_00190E00(Mat44 *out, const Mat44 *m);
void func_00190ED0(Mat44 *dst, const Mat44 *src);
void func_00190DB0(Mat44 *a, const Mat44 *b);
void func_0018F9F0(Mat44 *m, const f32 *s);
ret_u16 func_00340140(const f32 *a, const f32 *b);
ret_u16 func_00340190(const f32 *a, const f32 *b);
void *func_00107B50(void *dst, const void *src, u32 n);
void func_001AE430(s32 a, s32 b);
void func_001B23F0(s32 model, s32 i, s32 tex);
void func_00680BC0(u8 a, s32 b);

void func_00342740(void *e0);
#ifdef NON_MATCHING   /* first draft */
void func_00342740(void *e0) {
    EffDraw *e = e0;
    EffDef *def;
    u8 *md;
    RoomPart *pt;
    s16 k;
    s32 i;
    s32 col;
    u16 a;
    u16 b;
    EffMat mat;
    Mat44 m3;
    Mat44 m2;
    Mat44 m;
    f32 v[4];
    f32 d[3];
    f32 w[3];
    f32 cam[3];
    f32 p[3];

    func_0067F290(1);
    func_00344FF0();
    def = e->def;
    md = def->model;
    func_0018F7C0(&m);
    func_001AE9C0(0x5F, (void *)5);
    func_001AE9C0(0x60, NULL);
    if (e->flags & 0x200) {
        func_0018F8E0(e->uv[0] + e->uvOfs[0], e->uv[1] + e->uvOfs[1], 0.0f, (f32 *)&m3);
        func_0018FCA0(0.0f, 0.0f, e->uvRot, &m3);
        func_0018F9B0(&m3, e->uvScale[0], e->uvScale[1], 1.0f);
    } else {
        func_0018F8E0(0.0f, 0.0f, 0.0f, (f32 *)&m3);
        func_0018FCA0(0.0f, 0.0f, 0.0f, &m3);
    }
    func_001AE9C0(0x19, &m3);
    if (e->flags & 0x400) {
        func_001AE430(4, 1);
    } else {
        func_001AE430(4, 5);
    }
    if (e->active == 0 || e->visible == 0 || !(e->flags & 0x8000)) {
        return;
    }
    if (e->flags & 0x4000) {
        k = e->part;
    } else {
        k = *(s16 *)(md + e->frame * 32 + e->part * 2 + 0x1024);
    }
    pt = &((EffModel *)md)->parts[k];
    if (pt->model == -1 || pt->model == 0) {
        return;
    }
    col = -1;
    if ((e->flags & 0x4000) && (e->flags & 0x40)) {
        col = (u32)(255.0f * e->col[3]) << 24;
        col |= (u32)(255.0f * e->col[0]) << 16;
        col |= (u32)(255.0f * e->col[1]) << 8;
        col |= (u32)(255.0f * e->col[2]);
    }
    if (pt->unk88 != 0) {
        func_00344960(pt, &col);
    }
    for (i = 0; i < ((EffModel *)md)->parts[k].nTex; i++) {
        func_00107B50(&mat, D_004BEEF0[*(u16 *)(md + 8 + pt->tex[i] * 2)], 0x4C);
        if (e->flags & 0x80) {
            mat.col[3] = e->col[3];
        }
        if (e->flags & 0x40) {
            mat.col[0] = e->col[0];
            mat.col[1] = e->col[1];
            mat.col[2] = e->col[2];
        }
        func_001AE9C0((u8)(i + 0x3A), &mat);
        if (mat.tex != 0) {
            func_001B23F0(pt->model, i, mat.tex);
        }
    }
    p[0] = 0.0f;
    p[1] = 0.0f;
    p[2] = 0.0f;
    if (e->flags & 0x4000) {
        if (e->flags & 0x800) {
            if (e->flags & 0x1000) {
                func_0018FAB0(p, (u32)e->mtx);
                func_00190ED0(&m2, e->mtx);
                func_0018FA30(0.0f, 0.0f, 0.0f, &m2);
            } else {
                if (e->mtx != NULL) {
                    func_0018FAB0(p, (u32)e->mtx);
                }
                func_0018F7C0(&m2);
                cam[0] = D_00306338[0];
                cam[1] = D_00306338[1];
                cam[2] = D_00306338[2];
                a = 0x10000 - func_00340190(p, cam);
                b = func_00340140(p, cam);
                func_0018FAD0(func_00191950(a), &m2);
                func_0018FB70(func_00191950(b), &m2);
            }
        } else if (e->mtx != NULL) {
            func_00190ED0(&m2, e->mtx);
            func_0018FAB0(p, (u32)&m2);
            func_0018FA30(0.0f, 0.0f, 0.0f, &m2);
        } else {
            func_0018F7C0(&m2);
        }
        func_0018F7C0(&m);
        func_0018F9F0(&m, e->scale);
        func_00340210(e->rot[0], e->rot[1], e->rot[2], &m);
        func_00190DB0(&m, &m2);
        func_0018FA40(&m, e->pos[0], e->pos[1], e->pos[2]);
        func_0018FA40(&m, p[0], p[1], p[2]);
        if ((e->flags & 0x800) && (e->flags & 0x1000)) {
            func_00190E00(&m3, &m);
            func_0018FAB0(v, (u32)&m);
            d[0] = D_00306338[0] - v[0];
            d[1] = D_00306338[1] - v[1];
            d[2] = D_00306338[2] - v[2];
            func_001913A0(w, d, (f32 *)&m3);
            d[2] = 0.0f;
            d[1] = 0.0f;
            d[0] = 0.0f;
            a = func_00340140(d, w);
            func_0018F7C0(&m3);
            func_0018FB70(func_00191950(a), &m3);
            func_0018FAB0(d, (u32)&m);
            func_00190DB0(&m3, &m);
            func_00190ED0(&m, &m3);
            func_0018FA30(d[0], d[1], d[2], &m);
        }
    } else {
        func_0018F7C0(&m);
        if (e->flags & 0x800) {
            func_00190E00(&m2, (Mat44 *)&D_003062E0);
            if (e->mtx != NULL) {
                func_0018FAB0(p, (u32)e->mtx);
            }
        } else if (e->mtx == NULL) {
            func_0018F7C0(&m2);
        } else {
            func_00190ED0(&m2, e->mtx);
            func_0018FAB0(p, (u32)&m2);
        }
        func_0018F9F0(&m, e->scale);
        func_00340210(e->rot[0], e->rot[1], e->rot[2], &m);
        func_00190DB0(&m, &m2);
        func_0018FA40(&m, e->pos[0], e->pos[1], e->pos[2]);
        func_0018FA40(&m, p[0], p[1], p[2]);
    }
    if (e->flags & 0x4000) {
        func_0018FA70(&m, D_00470910);
    }
    func_001AE9C0(0x1A, &m);
    if (pt->unk90[0] == 2) {
        func_00680BC0(e->unk238, 1);
    } else {
        func_00680BC0(e->unk238, 0);
    }
    if (!(e->flags & 0x4000)) {
        if (e->flags & 0x10000) {
            func_001AE9C0(0x6C, NULL);
            func_0018BC50(pt->model, 0);
            func_001AE9C0(0x6C, (void *)1);
            return;
        }
        func_001AE9C0(0x6C, (void *)1);
        func_0018BC50(pt->model, 0);
        return;
    }
    func_0018BC50(pt->model, 0);
}
#endif

void func_001CF7B0(void);

void func_003419C0(void) {
    func_001CF7B0();
}

extern f32 D_00358B90[3];       /* the item menu's camera: at the origin, along -z */
extern f32 D_00358B9C[3];
extern f32 D_00358BA8[3];
extern f32 D_00239CEC;
extern f32 D_00239D38;          /* 4 / 3 */
void func_00190A40(Mat44 *m, f32 *eye, f32 *at, f32 *up);

/* The projection and camera for the item menu's model. */
void func_00345800(void);
#ifdef NON_MATCHING   /* the last call's a0 is set after a1 */
void func_00345800(void) {
    Mat44 m;

    func_0018F0E0(50000, 1.0f, D_00239CEC, D_00239D38, 0x20);
    func_00190A40(&m, D_00358B90, D_00358B9C, D_00358BA8);
    func_001AE9C0(0x16, &m);
}
#endif

void func_003446D0(void *o);
void func_003446E0(void *o);

/* Draws o: with the see-through things, by its distance, when a part of it is one. */
void func_003445C0(void *obj) {
    u8 *o = obj;
    u8 *t;
    u8 *e;
    s32 any;
    s32 i;
    s32 n;
    f32 at[4];

    if (*(s8 *)(o + 1) == 0) {
        return;
    }
    t = o + 0x70;
    any = 0;
    n = *(u16 *)(o + 0x882);
    for (i = 0; i < n; i++) {
        e = *(u8 **)(t + 0x808) + i * 0x98;
        if (*(s32 *)e != -1 && *(s32 *)e != 0 && o[8 + i] != 0 && e[0x88] != 0) {
            any = 1;
        }
    }
    if (any) {
        if (*(s16 *)(*(u8 **)(o + 0x890) + 0xC2) >= 2) {
            func_0018FAB0(at, *(u32 *)(o + 0x898));
        } else {
            *(Vec3 *)at = *(Vec3 *)(o + 0x20);
        }
        func_001B1460(func_003446D0, o, at);
    } else {
        func_003446E0(o);
    }
}

s32 func_0019C0C0(void *t, s32 n);

/* A picture of a by w by h (4 bytes each). */
s32 func_0034A380(s32 a, s32 w, s32 h);
#ifdef NON_MATCHING   /* registers */
s32 func_0034A380(s32 a, s32 w, s32 h) {
    typedef struct {
        s32 unk0;
        s32 w;
        s32 h;
        s32 pitch;
    } PicDef;
    extern PicDef D_00358EA0;
    extern s32 D_0023BD14;
    extern s32 D_0023BCB8;

    D_00358EA0.h = h;
    D_0023BD14 = w;
    D_00358EA0.w = w;
    D_00358EA0.pitch = w * 4;
    D_0023BCB8 = func_0019C0C0(&D_00358EA0, 4);
    return D_0023BCB8;
}
#endif

typedef struct {
    u8 unk0;
    u8 part;            /* 0x01 */
    u16 frame;          /* 0x02 */
    s32 flags;          /* 0x04 */
    EffDraw *owner;     /* 0x08 */
    f32 col[4];         /* 0x0C */
    f32 uv[2];          /* 0x1C */
    u8 unk24[0x50 - 0x24];
    f32 alpha[8];       /* 0x50: by texture */
} EffPart;

typedef struct {
    u8 unk0[0x18];
    EffPart *part;      /* 0x18 */
} EffNode;

void func_00621370(EffDraw *e, EffPart *p, s32 flags, Mat44 *out);

/* Draws a part of an effect (queued by func_00620770). */
void func_00343030(EffNode *node);
#ifdef NON_MATCHING   /* registers */
void func_00343030(EffNode *node) {
    EffPart *p;
    EffDraw *e;
    EffDef *def;
    u8 *md;
    s32 k;
    s32 i;
    RoomPart *pt;
    EffMat mat;
    Mat44 uv;
    Mat44 m;
    Mat44 m0;

    func_0067F290(1);
    p = node->part;
    e = p->owner;
    func_00344FF0();
    def = e->def;
    md = def->model;
    func_0018F7C0(&m0);
    func_001AE9C0(0x5F, (void *)5);
    func_001AE9C0(0x60, NULL);
    func_0018F8E0(p->uv[0], p->uv[1], 0.0f, (f32 *)&uv);
    func_001AE9C0(0x19, &uv);
    if (p->flags & 0x400) {
        func_001AE430(4, 1);
    } else {
        func_001AE430(4, 5);
    }
    if (e->active == 0 || e->visible == 0 || !(p->flags & 0x8000)) {
        return;
    }
    k = *(s16 *)(def->model + p->frame * 32 + p->part * 2 + 0x1024);
    pt = &((EffModel *)md)->parts[k];
    if (pt->model == -1 || pt->model == 0) {
        return;
    }
    if (pt->unk88 != 0) {
        func_00344960(pt, NULL);
    }
    for (i = 0; i < ((EffModel *)md)->parts[k].nTex; i++) {
        pt = &((EffModel *)md)->parts[k];
        memcpy(&mat, D_004BEEF0[*(u16 *)(md + 8 + pt->tex[i] * 2)], 0x4C);
        if (p->flags & 0x80) {
            mat.col[3] = p->alpha[i];
        }
        if (p->flags & 0x40) {
            mat.col[0] = p->col[0];
            mat.col[1] = p->col[1];
            mat.col[2] = p->col[2];
        }
        func_001AE9C0((u8)(i + 0x3A), &mat);
    }
    func_00621370(e, p, p->flags, &m);
    func_001AE9C0(0x1A, &m);
    if (FIELD(&((EffModel *)md)->parts[k], u8, 0x90) == 2) {
        func_00680BC0(e->unk238, 1);
    } else {
        func_00680BC0(e->unk238, 0);
    }
    if (p->flags & 0x10000) {
        func_001AE9C0(0x6C, NULL);
        func_0018BC50(((EffModel *)md)->parts[k].model, 0);
        func_001AE9C0(0x6C, (void *)1);
    } else {
        func_001AE9C0(0x6C, (void *)1);
        func_0018BC50(((EffModel *)md)->parts[k].model, 0);
    }
}
#endif

/* Where a mirroring model (at pos, turned by rot, its bone's m) shows its surroundings' picture from, by how
   the camera looks at it: u, v. */
void func_00344B00(f32 *pos, s16 *rot, f32 *m, f32 *u, f32 *v);
#ifdef NON_MATCHING   /* first draft */
void func_00344B00(f32 *pos, s16 *rot, f32 *m, f32 *u, f32 *v) {
    extern f32 D_00306338[3];       /* the camera's place, */
    extern f32 D_00306344[3];       /* and what it looks at */
    extern ret_u16 func_003413D0(const f32 *m);
    extern f32 func_00191BD0(f32 x);
    u16 turn = func_003413D0(m);
    f32 ry = (f32)((0x10000 - rot[1]) & 0xFFFF) / 65536.0f;
    f32 rx = (f32)((0x10000 - rot[0]) & 0xFFFF) / 65536.0f;
    f32 cy = (f32)(func_00340140(D_00306344, D_00306338) & 0xFFFF) / 65536.0f;
    f32 cx = (f32)(func_00340190(D_00306344, D_00306338) & 0xFFFF) / 65536.0f;

    func_00340140(pos, D_00306338);
    func_00340190(pos, D_00306338);
    *u = func_00191BD0((f32)(((0x10000 - turn) * 4) & 0xFFFF) / 65536.0f + (ry + cy));
    *v = func_00191BD0(0.0f + (rx + cx));
}
#endif

/* ... as the texture matrix (renderer command 0x19). */
#ifdef NON_MATCHING   /* first draft */
void func_00344D50(f32 *pos, s16 *rot, f32 *m) {
    f32 u;
    f32 v;
    Mat44 uv;

    func_00344B00(pos, rot, m, &u, &v);
    func_0018F8E0(u, v, 0.0f, uv.m[0]);
    func_0018FCA0(0.0f, 0.0f, 0.0f, &uv);
    func_001AE9C0(0x19, &uv);
}
#endif

void func_0067F290(s32 mode);
void func_00681F90(f32 *p);
ret_u16 func_003413D0(const f32 *m);
void func_00344DB0(f32 *pos, s16 *rot);

/* The same, put off until the see-through things' turn (func_001B1460). */
void func_003446D0(void *entry) {
    func_003446E0(*(void **)((u8 *)entry + 0x18));
}

/* Draws one of a scene's things (a model slot at 0x70, the parts shown at 8). */
#ifdef NON_MATCHING   /* register allocation */
void func_003446E0(void *obj) {
    u8 *o = obj;
    Slot1468 *model;
    Mat44 m;
    f32 pos[4];
    s16 rot[4];
    ModelPart *part;
    s32 h;
    s32 i;
    s32 k;

    func_0067F290(2);
    model = (Slot1468 *)(o + 0x70);
    if ((*(FlBone **)(o + 0x890))->nbones >= 2) {
        func_0018FAB0(pos, *(u32 *)(o + 0x898));
    } else {
        *(Vec3 *)pos = *(Vec3 *)(o + 0x20);
    }
    func_00681F90(pos);
    func_0018F8E0(0.0f, 0.0f, 0.0f, (f32 *)&m);
    func_0018FCA0(0.0f, 0.0f, 0.0f, &m);
    func_001AE9C0(0x19, &m);
    func_001AE9C0(0x5E, (void *)0x32);
    func_001AE9C0(0x67, (void *)-1);
    h = func_00344AB0(0xFF);
    func_001922B0(h, *model->unk0);
    rot[0] = ((s16 *)(o + 0x18))[0];
    rot[1] = ((s16 *)(o + 0x18))[1];
    rot[2] = ((s16 *)(o + 0x18))[2];
    rot[3] = ((s16 *)(o + 0x18))[3];
    rot[1] = func_003413D0(*(f32 **)(o + 0x898));
    for (i = 0; i < model->nparts; i++) {
        part = &((ModelPart *)model->buf)[i];
        if (part->group == -1 || part->group == 0 || o[8 + i] == 0) {
            continue;
        }
        for (k = 0; k < part->nmats; k++) {
            func_001AE9C0((u8)(k + 0x3A), D_004BEEF0[model->ids[part->mats[k]]]);
        }
        if (part->lit) {
            func_00344960((RoomPart *)part, NULL);
        } else {
            func_00344A40();
        }
        func_00192350(model->unk818 + i * 0x42, h);
        if (((ModelPart *)model->buf)[i].lit) {
            func_0018FAB0(pos, *(u32 *)(o + 0x898));
            func_00344DB0(pos, rot);
        }
        func_0018BC50(((ModelPart *)model->buf)[i].group, 0);
    }
}
#endif

/* The reflections' matrix for something turned by rot. */
#ifdef NON_MATCHING   /* the original adds without madd */
void func_00344DB0(f32 *pos, s16 *rot) {
    extern f32 D_00306338[3];
    extern f32 D_00306344[3];
    extern f32 func_00191BD0(f32 x);
    Mat44 m;
    f32 ry = (f32)(u32)((0x10000 - rot[1]) & 0xFFFF) / 65536.0f;
    f32 rx = (f32)(u32)((0x10000 - rot[0]) & 0xFFFF) / 65536.0f;
    f32 cy = (f32)(u32)(func_00340140(D_00306344, D_00306338) & 0xFFFF) / 65536.0f;
    f32 cx = (f32)(u32)(func_00340190(D_00306344, D_00306338) & 0xFFFF) / 65536.0f;
    f32 u;

    u = func_00191BD0(ry * 5.0f + cy * 5.0f);
    func_0018F8E0(u, func_00191BD0(rx * 5.0f + cx * 5.0f), 0.0f, (f32 *)&m);
    func_0018FCA0(0.0f, 0.0f, 0.0f, &m);
    func_001AE9C0(0x19, &m);
}
#endif

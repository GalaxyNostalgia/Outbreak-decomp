#include "common.h"
#include "game.h"
#include "object.h"
#include "effect.h"

/* Using an item from the menu (D_003AEF50: the mode, its step, a timer, and the effect entries
   of 0x198 bytes). */

typedef struct {
    u8 unk0[2];
    s8 step;            /* 0x02 */
    u8 unk3;            /* 0x03 */
    u8 unk4;
    u8 cur;             /* 0x05: the entry running (0xFF: none) */
    u16 timer;          /* 0x06: 0xFFFF, 0xFFFE: no count-down */
    u8 unk8[0x24 - 8];
    u8 player;          /* 0x24 */
    s8 mode;            /* 0x25 */
    u8 unk26;
    u8 unk27;           /* 0x27 */
    u8 unk28[4];
    s16 unk2C;          /* 0x2C */
    s16 unk2E;          /* 0x2E */
    f32 unk30;          /* 0x30 */
    struct {
        s8 active;      /* 0x00 */
        u8 unk1[0x198 - 1];
    } entries[1];       /* 0x34 */
} ItemUse;

extern ItemUse D_003AEF50;
extern DrawObjFull D_00476DD0[];
void *func_00543800(void *owner, void *fn);
void func_005A9080();
void func_005A8EB0();
s32 func_005436F0(void *t);

/* A shake's keys: how far the camera goes up, by the frame (-1 ends it). */
typedef struct {
    f32 y;
    s32 at;
} ShakeKey;
extern ShakeKey *D_0023A91C[];
extern f32 D_0030633C;          /* the camera's height, */
extern f32 D_00306348;          /* its target's */

/* The task of mode 5: the camera shakes, after a delay, for a while or (unk12 -1) on and on. */
void func_005A94E0(Obj250L *t);
#ifdef NON_MATCHING   /* first draft */
void func_005A94E0(Obj250L *t) {
    ShakeKey *k;
    f32 y;

    if (D_003AEF50.mode != 5) {
        func_005436F0(t);
        return;
    }
    switch (t->unk8[0]) {
    case 0:
        t->unk10--;
        if (t->unk10 >= 0) {
            break;
        }
        t->unkC = 0;
        t->unkE = 0;
        t->unk10 = 0;
        t->unk8[0]++;
        /* fall through */
    case 1:
        k = &D_0023A91C[t->unk4][t->unkE];
        y = ((k[1].y - k[0].y) * (f32)(t->unkC - k[0].at) / (f32)(k[1].at - k[0].at) + k[0].y) * FIELD(t, f32, 0x70);
        D_0030633C += y;
        D_00306348 += y;
        t->unkC++;
        if (t->unk12 != -1) {
            t->unk10++;
            if (t->unk10 >= t->unk12) {
                func_005436F0(t);
                break;
            }
        }
        if (k[1].at < t->unkC) {
            t->unkE++;
            if (k[2].at == -1) {
                t->unkC = 0;
                t->unkE = 0;
            }
        }
        break;
    }
}
#endif
void func_00345740(void);
void func_0058E7B0(void);

/* Once a frame. */
void func_0058E420(void);
#ifdef NON_MATCHING   /* first draft */
void func_0058E420(void) {
    ItemUse *f = &D_003AEF50;
    DrawObjFull *p = &D_00476DD0[D_003AEF50.player];
    u8 *o;

    switch (D_003AEF50.mode) {
    case 1:
        switch (f->step) {
        case 0:
            if (p->unk54F != 0xA && p->unk54F != 0x3A) {
                break;
            }
            f->step++;
        case 1:
            if (p->unk54F != 0xA && p->unk54F != 0x3A) {
                f->mode = 0;
                break;
            }
            o = func_00543800(0, func_005A9080);
            if (o != NULL) {
                o[4] = 1;
                func_00543800(0, func_005A8EB0);
                f->unk3 = 0xFF;
                f->step++;
            } else {
                f->mode = 0;
            }
            func_00345740();
            return;
        case 2:
            if (p->unk54F == 0xA || p->unk54F == 0x3A) {
                func_00345740();
                return;
            }
            f->mode = 0;
            break;
        default:
            func_00345740();
            return;
        }
        break;
    case 2:
        switch (f->step) {
        case 0:
            f->step++;
            func_0058E7B0();
        case 1:
            if (p->unk54F == 0xA) {
                o = func_00543800(0, func_005A9080);
                if (o != NULL) {
                    o[4] = 2;
                    func_00543800(0, func_005A8EB0);
                    f->unk3 = 0xFF;
                    f->step++;
                } else {
                    f->mode = 0;
                }
            }
            func_00345740();
            return;
        case 2:
            if (p->unk54F == 0xA) {
                func_00345740();
                return;
            }
            f->mode = 0;
            break;
        default:
            func_00345740();
            return;
        }
        break;
    case 3:
        if (f->timer != 0) {
            f->entries[f->cur].active = 0;
            f->cur = 0xFF;
            f->timer = 0;
            f->mode = 0;
            break;
        }
        func_00345740();
        f->mode = 0;
        return;
    case 4:
        if (f->timer != 0) {
            FIELD(&D_0048BF60, u8, 0xB9) = 1;
            if (f->timer != 0xFFFF && f->timer != 0xFFFE) {
                D_003AEF50.timer--;
            }
            if (f->timer != 0xFFFE && (p->unkBA0 & GAME(0x20000, 0x4000000))) {
                f->timer = 0;
            }
            if (f->timer == 0) {
                f->entries[f->cur].active = 0;
                f->cur = 0xFF;
                f->mode = 0;
            }
        } else {
            f->mode = 0;
            f->unk3 = 0xFF;
        }
        break;
    case 5:
        switch (f->step) {
        case 1:
            break;
        case 0:
            o = func_00543800(0, func_005A94E0);
            if (o != NULL) {
                o[4] = f->unk27;
                *(s16 *)(o + 0x10) = f->unk2C;
                *(s16 *)(o + 0x12) = f->unk2E;
                *(f32 *)(o + 0x70) = f->unk30;
                f->step++;
            } else {
                f->mode = 0;
            }
            break;
        }
        break;
    }
    func_0058E7B0();
}
#endif

#include "camera.h"
#include "model.h"
#include "vu0.h"

/* The two tasks of a close-up (func_0058E420): the camera and a light. */
typedef struct {
    u8 unk0[4];
    u8 how;             /* 0x04: 1 over the shoulder of whoever uses the item, 2 on the door's lock */
    u8 unk5[3];
    u8 step;            /* 0x08 */
    u8 unk9[0x28 - 9];
    void *light;        /* 0x28 */
    u8 unk2C[4];
    Mat44 inv;          /* 0x30: from the room to how the player stood */
    Vec3 pos;           /* 0x70: its place then; the light's */
} CloseUp;

/* A light as the scene has them (func_00680D00). */
typedef struct {
    u8 unk0[0x20];
    Vec3 pos;           /* 0x20 */
    u8 unk2C[8];
} LightDef;

extern u16 D_0023A918;          /* the camera's opening, in degrees */
extern Vec3 D_006D7AC0;         /* what it looks at, from the player's bone 3 */
extern Vec3 D_006D7ACC;         /* where it is, from there (crouched down: 7AD8) */
extern Vec3 D_006D7AD8;
extern Vec3 D_006D7A60[];       /* the same on a door, by its type: where it is */
extern Vec3 D_006D7A90[];       /* and what it looks at */
extern Vec3 D_006D79F0[];       /* the light, by the door's type */
extern LightDef D_006D7A20;
extern Mat44 D_00470BB0[];      /* the room models' matrices */
extern u8 D_0048AEA0;           /* what isn't drawn meanwhile */
extern u8 D_0048AEA1;
extern u8 D_0048AEA2[];
extern u8 D_0048AEA3[];
s32 func_005436F0(void *p);
void func_0018FAB0(f32 *out, const Mat44 *m);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
void func_00340310(s16 rx, s16 ry, s16 rz, Mat44 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void *func_00551820(u8 id);
void *func_005518B0(u8 id, u8 sub);
s32 func_00551600(u8 model);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);
void *func_00680D00(void *def, u8 group, u8 kind);
s32 func_00680CA0(void *l);

/* The close-up's camera. */
#ifdef NON_MATCHING   /* close */
void func_005A9080(CloseUp *t) {
    DrawObjFull *p = &D_00476DD0[D_003AEF50.player];
    u8 *z;
    Vec3 v;
    Vec3 d;
    Mat44 m;

    if (D_003AEF50.mode == 0 || D_003AEF50.mode == 4) {
        func_005436F0(t);
        return;
    }
    switch (t->how) {
    case 1:
        switch (t->step) {
        case 0:
            t->step++;
            func_0018FAB0(&D_00306320.target.x, (Mat44 *)p->model->unk82C);
            func_003404F0(&D_00306320.target, &D_00306320.target, &D_006D7AC0);
            if (p->unkB9B == 2) {
                d = D_006D7AD8;
            } else {
                d = D_006D7ACC;
            }
            func_00340310(0, p->unk92, 0, &m);
            func_001913A0(&v.x, &d.x, m.m[0]);
            func_003404F0(&D_00306320.pos, &v, &D_00306320.target);
            D_00306320.fov = (f32)(u32)D_0023A918;
            D_00306320.roll = 0;
            func_00190E00(t->inv.m[0], m.m[0]);
            t->pos = D_00306320.target;
            break;
        case 1:
            /* it follows, but not to the sides or up and down */
            func_0018FAB0(&v.x, (Mat44 *)p->model->unk82C);
            func_00340560(&v, &v, &t->pos);
            func_001913A0(&d.x, &v.x, t->inv.m[0]);
            d.y = 0.0f;
            d.x = 0.0f;
            func_00340310(0, p->unk92, 0, &m);
            func_001913A0(&v.x, &d.x, m.m[0]);
            func_003404F0(&D_00306320.target, &t->pos, &v);
            if (p->unkB9B == 2) {
                d = D_006D7AD8;
            } else {
                d = D_006D7ACC;
            }
            func_001913A0(&v.x, &d.x, m.m[0]);
            func_003404F0(&D_00306320.pos, &v, &D_00306320.target);
            break;
        }
        break;
    case 2:
        switch (t->step) {
        case 0:
            t->step++;
            z = func_00551820(func_00551600((u8)p->unkABB));
            func_0018FAB0(&v.x, &D_00470BB0[(u8)p->unkABB]);
            v.y += 95.0f * p->unkB4[1];
            func_001913A0(&d.x, &D_006D7A60[FIELD(z, s32, 0x54)].x, D_00470BB0[(u8)p->unkABB].m[0]);
            func_003404F0(&D_00306320.pos, &v, &d);
            func_001913A0(&d.x, &D_006D7A90[FIELD(z, s32, 0x54)].x, D_00470BB0[(u8)p->unkABB].m[0]);
            func_003404F0(&D_00306320.target, &v, &d);
            D_00306320.fov = (f32)(u32)D_0023A918;
            D_00306320.roll = 0;
            break;
        case 1:
            break;
        }
        break;
    }
    D_0048AEA0 = 0;
    D_0048AEA1 = 1;
    D_0048AEA2[0] = 1;
    D_0048AEA3[0] = 1;
}
#endif

/* The close-up's light, by the door. */
#ifdef NON_MATCHING   /* close */
#ifndef VERSION_F2
void func_005A8EB0(CloseUp *t) {
    LightDef def = D_006D7A20;
    DrawObjFull *p = &D_00476DD0[D_003AEF50.player];
    Mat44 *m;
    Vec3 d;
    u8 *z;
    u8 side;
    u8 id;
    u8 type;
    u8 sub;

    if (D_003AEF50.mode == 0) {
        func_00680CA0(t->light);
        func_005436F0(t);
        return;
    }
    switch (t->step) {
    case 0:
        side = p->unkAD1;
        id = func_00551600((u8)p->unkABB);
        if (side == 0xFF) {
            z = func_00551820(id);
            type = FIELD(z, s32, 0x54);
            m = &D_00470BB0[FIELD(z, s32, 0x4C)];
        } else {
            z = func_005518B0(id, side);
            type = FIELD(z, s32, 0x48);
            m = &D_00470BB0[FIELD(z, s32, 0x44)];
        }
        func_0018FAB0(&t->pos.x, m);
        func_001913A0(&d.x, &D_006D79F0[type].x, m->m[0]);
        func_003404F0(&t->pos, &t->pos, &d);
        def.pos = t->pos;
        func_005E5B80(&t->pos.x, &sub, 0);
        t->light = func_00680D00(&def, sub, 4);
        t->step++;
        break;
    case 1:
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_003060DC[];
extern u8 D_003060EC[];
extern s32 D_003060F0;
extern s32 D_003060F4;
extern u8 D_003060FC[];
extern s32 D_0030624C[];
extern s32 D_00306250[];
extern s8 D_003062BD[];
extern u8 D_003AEF53;
extern u8 D_003AEF74;
extern u8 D_003AEF75[];
extern u16 F2_D_0024B0C4;
extern u8 F2_D_003B3203[];
extern u8 F2_D_00719920[];
extern u8 F2_D_00719930[];
void func_0067FEB0(u8 n);

void func_005A8EB0(CloseUp *a0) {
    DrawObjFull *temp_a2;
    s32 var_a3;
    s32 temp_a0;

    temp_a2 = &D_00476DD0[D_003AEF74];
    if (*D_003AEF75 == 0) {
        *D_003062BD = -1;
        func_0067FEB0(FIELD((F2_D_003B3203 + (D_003AEF53 * 0x198)), u8, 0));
        func_005436F0((u8 *) a0);
        return;
    }
    temp_a0 = FIELD(a0, u8, 8);
    if (temp_a0 != 1) {
        if (temp_a0 != 0) {
            return;
        }
        if (temp_a2 != NULL) {
            var_a3 = temp_a2->unk92;
            if (*D_003AEF75 == 1) {
                var_a3 = var_a3 + 0x7FFF + 1;
            }
            FIELD(D_003060DC, f32, 0) = (f32) FIELD(F2_D_00719920, f32, 0);
            FIELD(D_003060DC, f32, 4) = (f32) FIELD(F2_D_00719920, f32, 4);
            FIELD(D_003060DC, f32, 8) = (f32) FIELD(F2_D_00719920, f32, 8);
            FIELD(D_003060DC, f32, 0xC) = (f32) FIELD(F2_D_00719920, f32, 0xC);
            FIELD(D_003060FC, f32, 0) = (f32) FIELD(F2_D_00719930, f32, 0);
            FIELD(D_003060FC, f32, 4) = (f32) FIELD(F2_D_00719930, f32, 4);
            FIELD(D_003060FC, f32, 8) = (f32) FIELD(F2_D_00719930, f32, 8);
            FIELD(D_003060FC, f32, 0xC) = (f32) FIELD(F2_D_00719930, f32, 0xC);
            *D_00306250 = (s32) var_a3;
            D_003060F4 = 0;
            D_003060F0 = 0;
            FIELD(D_003060EC, s32, 0) = 0;
            *D_0030624C = (s32) F2_D_0024B0C4;
        }
        FIELD(a0, u8, 8) = (u8) (FIELD(a0, u8, 8) + 1);
    }
}
#endif
#endif

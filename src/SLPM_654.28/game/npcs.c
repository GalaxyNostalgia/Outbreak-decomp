#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "enemy.h"
#include "model.h"
#include "npc.h"

/* The room's NPCs (survivors and such): 0x1170-byte objects from the pool D_003E8230, placed
   from the 64 NPC records D_003614F0. */

void *memset(void *p, s32 c, u32 n);


typedef struct { u8 unk0[GAME(0x1170, 0x1180)]; } Obj1170;
extern Obj1170 D_003E8230[10];
extern Npc *D_00386BA0[10];         /* the free ones */
extern s16 D_0023BDFC;              /* free */
extern Npc *D_0023BE00;             /* the list's last */
extern Npc *D_0023BE04;             /* the list */

/* A free NPC (keeping its kind), put first in the list (last with back). */
Npc *func_006510E0(s32 back) {
    Npc *n;
    u8 kind;

    if (D_0023BDFC == 0) {
        return NULL;
    }
    D_0023BDFC--;
    n = D_00386BA0[D_0023BDFC];
    kind = n->kind;
    memset(n, 0, sizeof(Obj1170));
    n->kind = kind;
    n->unk6 = (u32)((u8 *)n - (u8 *)D_003E8230) / sizeof(Obj1170);
    if (D_0023BE04 == NULL) {
        D_0023BE00 = n;
        D_0023BE04 = n;
        n->prev = NULL;
        n->next = NULL;
    } else if (back == 0) {
        n->next = D_0023BE04;
        n->prev = NULL;
        D_0023BE04->prev = n;
        D_0023BE04 = n;
    } else {
        n->next = NULL;
        n->prev = D_0023BE00;
        D_0023BE00->next = n;
        D_0023BE00 = n;
    }
    return n;
}

typedef struct {
    u8 unk0[2];
    u8 shared;          /* 0x02: uses the shared motions */
    u8 unk3;            /* 0x03 */
    u8 unk4;            /* 0x04: D_006E2480 */
    u8 unk5;
    s16 hp;             /* 0x06 */
    f32 scale;          /* 0x08 */
    f32 unkC;           /* 0x0C */
    u8 unk10[4];
} NpcModelInfo;         /* 0x14 */

extern NpcModelInfo D_006E2490[];
extern s32 D_006E2480[];
extern s32 D_006E7C30;
extern f32 **D_006E7C50;
extern s32 D_0023AE88;
extern u8 D_00341EB0[];
extern u8 D_003F3090[][0x1468];     /* the NPC models */
extern u8 D_004BBA40[];
extern u8 D_004B7BA0[];
extern u8 D_004B9AF0[];
extern u8 D_004948D0[];
void func_006399A0(Npc *n);
void func_005BB7C0(u8 slot, u8 model, u8 a, u8 b);
void func_0062E0F0(void *o);
s8 func_006BC9D0(void *o);

/* A new NPC of model. */
Npc *func_00651810(u16 model);
#ifdef NON_MATCHING   /* first draft */
Npc *func_00651810(u16 model) {
    Npc *n = func_006510E0(1);
    NpcModelInfo *info;
    f32 *m;
    u8 i;

    if (n == NULL) {
        return NULL;
    }
    info = &D_006E2490[model];
    n->active = 1;
    n->unkB98 = info->shared != 0 ? 5 : 3;
    n->unkBB4 = model;
    n->unk4[0] = info->shared != 0 ? 5 : 3;
    n->type = 1;
    n->update = func_006399A0;
    n->draw = (void *)D_00341EB0;
    n->model = (ObjModel *)D_003F3090[n->kind];
    n->unk54D = 0;
    n->held = 0xFF;
    func_005BB7C0(n->kind, n->unkBB4, n->unk54D, n->held);
    n->unkB99 = info->shared;
    n->unkB9A = info->unk3;
    n->unk544 = info->hp;
    n->unk546 = n->unk544;
    func_0062E0F0(n);
    n->unkB9C = n->unkB9B;
    n->unkAA8 = info->unkC;
    n->unkBC4 = 1.0f;
    n->unkBC0 = 1.0f;
    n->unk199 = func_006BC9D0(n);
    n->unk38[2] = 0.0f;
    n->unk38[1] = 0.0f;
    n->unk38[0] = 0.0f;
    n->unk94 = 0;
    n->unk92 = 0;
    n->unk90 = 0;
    n->unkB4[2] = n->unkB4[1] = n->unkB4[0] = info->scale;
    n->unkD8[2] = 0;
    n->unkD8[1] = 0;
    n->unkD8[0] = 0;
    n->unkE4[2] = 0;
    n->unkE4[1] = 0;
    n->unkE4[0] = 0;
    n->unkF0 = 1.0f;
    n->unk1A8 = D_006E7C30;
    m = *D_006E7C50;
    n->unk1AC[0] = m[0];
    n->unk1AC[1] = m[1];
    n->unk1B4[0] = m[2];
    n->unk1B4[1] = m[3];
    n->unk1BC[0] = n->unk1AC[0];
    n->unk1BC[1] = n->unk1AC[1];
    n->unk1C4[0] = n->unk1B4[0];
    n->unk1C4[1] = n->unk1B4[1];
    n->unkCB8 = (s32)*D_006E7C50;
    n->unkAB0 = D_0023AE88;
    n->unk1D8 = D_006E2480[info->unk4];
    n->unk1DC = n->unkAEC;
    n->unkBA4 |= 2;
    n->motions[0] = D_004BBA40;
    n->motions[1] = n->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
    n->motions[2] = D_004948D0;
    n->motions2[0] = D_004948D0;
    n->motions2[1] = n->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
    n->motions2[2] = n->motions2[1];
    n->unk524 = 5;
    for (i = 0; i < ((Slot1468 *)n->model)->nparts; i++) {
        n->unkF4[i] = 1;
    }
    if (n->unk54D != 1) {
        n->unkF4[1] = 0;
    }
    n->unk1E2 = D_00306590.unk1C;
    n->unkFD7 = 0;
    n->unkBB0 = 0;
    n->unkBAC = 0;
    n->unkBB6 = 0;
    n->unkBB8 = 0;
    n->unkCE8 = -1;
    return n;
}
#endif

/* Puts item slot in an NPC's hand. */
extern u8 D_003967D2[][0x3C];
extern u8 D_003967F8[][0x3C];
s32 func_00583EA0(s16 id, s32 a);
void *func_005813A0(u8 slot);
s16 func_005C1240(void *o);

void func_00635390(DrawObjFull *o, u8 slot);
#ifdef NON_MATCHING   /* first draft */
void func_00635390(DrawObjFull *o, u8 slot) {
    s32 owner;

    if (slot == 0 || func_00583EA0(*(s16 *)D_003967D2[slot], 1) == 0) {
        return;
    }
    o->unkC7C = slot;
    if (o->type == 0) {
        owner = o->kind + 1;
    } else {
        owner = o->unkBB4 + 5;
    }
    *(s16 *)D_003967F8[o->unkC7C] = owner;
    func_005813A0(o->unkC7C);
    o->unkCA8 = func_005C1240(o);
}
#endif

void func_005E91A0(Npc *n) {
    s16 i;
    s16 j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            n->unkE58[i][j][0] = 0;
            n->unkE58[i][j][1] = 0;
            n->unkE58[i][j][2] = 0;
        }
    }
}

void func_0064FB70(s32 type, u8 id, u8 *b, u8 player);   /* (marks.c: s32s) */

void func_005F4B30(u8 slot) {
    u8 b[4];

    b[0] = 0;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    func_0064FB70(1, slot, b, D_0048BF60.unk1D);
}

/* Whether NPC record i's model is one the scenario loads (1) or not (-1). */
s32 func_00652AC0(s32 i, s32 scenario);
#ifdef NON_MATCHING   /* first draft */
s32 func_00652AC0(s32 i, s32 scenario) {
    NpcRecord *r = &D_003614F0[i];
    NpcModel *m = D_0048A010[scenario];
    s32 k;

    for (k = 0; k < 4; k++) {
        if (r->model == m[k].model) {
            return 1;
        }
    }
    return -1;
}
#endif

void func_0064F690(u8 type, s16 id);
void func_0018D630(void *dst, const void *src, s32 n);
void func_001D6E20(s32 a);
s32 func_00347340(void *o, s32 a, s32 b);
void func_00692080(Npc *n);
void func_00689E50(Npc *n);
void func_0068B630(Npc *n);
void func_006BA8D0(Npc *n);
void func_006A4700(Npc *n);
void func_00692D80(Npc *n);
void func_00690670(Npc *n);
void func_0068FB70(Npc *n);

/* Places the scenario's NPCs from their records. */
s32 func_00651EF0(void);
#ifdef NON_MATCHING   /* first draft */
s32 func_00651EF0(void) {
    NpcRecord *r;
    Npc *n;
    s32 i;
    s32 k;

    for (r = D_003614F0, i = 0, k = 0; i < 0x40; i++, r++) {
        if (r->active == 0 || !(r->flags & 1) || func_00652AC0(i, D_00306590.unk1C) < 0) {
            continue;
        }
        n = func_00651810(r->model);
        if (r->model == 0x64) {
            if (D_00306590.unk1A != 1 && r->mark != 0) {
                func_0064F690(1, i);
            }
        } else if (r->mark != 0) {
            func_0064F690(1, i);
        }
        n->slot = i;
        n->unk38[0] = r->pos[0];
        n->unk38[1] = r->pos[1];
        n->unk38[2] = r->pos[2];
        n->unk92 = r->heading;
        n->unk544 = r->hp;
        *(s8 *)&n->unk31[2] = r->variant;
        func_0062E0F0(n);
        n->unkB9C = n->unkB9B;
        n->unkFB7 = 0x10;
        func_0018D630(n->unkC84, r->unk4C, 4);
        func_00635390((DrawObjFull *)n, r->item);
        n->unk1162 = 0;
        if (r->flags2 & 0x10) {
            r->flags |= 0x10;
        }
        if (r->flags & 8) {
            n->unkBA0 |= GAME(0x1000000, 0x4000);
        }
        if (r->unk30 < 0) {
            n->unkFCF = 0;
        } else {
            n->unkFCF = r->unk30;
        }
        n->unk1150 = r->unk28;
        n->unk1E2 = r->scenario;
        n->unk102C = 0;
        n->unkFD6 = 0xFF;
        n->unk1040[0] = r->unk38[0];
        n->unk1040[1] = r->unk38[1];
        n->unk1040[2] = r->unk38[2];
        n->unk1134[0] = r->unk48[0];
        n->unk1134[1] = r->unk48[1];
        n->unk1134[2] = r->unk48[2];
        n->unk1134[3] = r->unk48[3];
        n->unk1020 = r->unk24;
        n->unk1154 = r->unk21;
        if (n->unk1E2 == D_00306590.unk1C) {
            n->visible = 1;
        } else {
            n->visible = 0;
        }
        switch (n->unkBB4) {
        case 0xC:
            n->update = func_00692080;
            break;
        case 0x1D:
            n->update = func_00689E50;
            break;
        case 0x64:
            n->update = func_0068B630;
            if (r->unk38[0] == 9) {
                n->unk1150 = 0x28;
            } else if (r->unk38[0] == 6) {
                n->unk1150 = 0x14;
            } else {
                n->unk1150 = 0;
            }
            break;
        case 0x6A:
            n->update = func_0068B630;
            break;
        case 0x65:
            n->update = func_006BA8D0;
            break;
        case 0x67:
            n->update = func_006A4700;
            break;
        case 0x26:
        case 0x79:
        case 0x7C:
        case 0x84:
            n->update = func_00692D80;
            break;
        case 0xCB:
            n->update = func_00690670;
            break;
        case 0xCE:
            n->update = func_0068FB70;
            break;
        default:
            n->update = NULL;
            break;
        }
        n->unkFD0[0] = 0;
        n->unkFD0[1] = 0;
        n->unkFD0[2] = 0;
        n->unkFD0[3] = 0;
        if (n->unk544 > 0) {
            if (r->state == 2) {
                n->unk1154 = r->unk21;
                n->visible = 0;
                n->unkFCF = 5;
            } else if (r->state == 1) {
                n->visible = 0;
                n->unkFD0[0] = 0xA;
            }
        } else if (r->flags2 & 0x20) {
            r->unk30 = 4;
            n->unkFCF = 4;
        } else {
            n->unkFCF = 2;
        }
        n->unkFB8[0] = 0;
        n->unkFB8[1] = 0;
        n->unkFB8[2] = 0;
        n->unkFB8[3] = 0;
        func_005E91A0(n);
        func_005F4B30(n->slot);
        func_00347340(n, 0, k);
        k++;
    }
    func_001D6E20(0);
    return 0;
}
#endif

extern DrawObjFull D_00476DD0[];
void func_005516D0(Npc *n);
void func_0062D2C0(Npc *n);
void func_00634670(Npc *n);
void func_005E9390(Npc *n);

/* The NPCs in our scenario when the room starts. */
#ifndef VERSION_F2
void func_00651660(void) {
    Npc *n = D_0023BE04;

    while (n != NULL) {
        if (n->active == 0) {
            continue;
        }
        if (n->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2) {
            n = n->next;
            continue;
        }
        func_005516D0(n);
        n->unkBA4 &= ~0x80;
        if (n->unkBA0 & 0x80000000) {
            func_0062D2C0(n);
        }
        func_00634670(n);
        func_005E9390(n);
        n = n->next;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0062F9B0(DrawObjFull *o, u8 mode);

void func_00651660(void) {
    DrawObjFull *var_s0;

    var_s0 = (DrawObjFull *)D_0023BE04;
    while (var_s0 != NULL) {
        if (var_s0->active != 0) {
            if (var_s0->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2) {
            } else {
                func_005516D0((Npc *)var_s0);
                var_s0->unkBA4 &= ~0x80;
                if (var_s0->unkBA0 & 0x80000000) {
                    func_0062D2C0((Npc *)var_s0);
                }
                func_00634670((Npc *)var_s0);
                func_0062F9B0(var_s0, 6);
                var_s0->unkFAB = 0;
                func_005E9390((Npc *)var_s0);
            }
            var_s0 = var_s0->next;
        }
    }
}
#endif

void func_005E9220(Npc *n);
void func_00346B90(void *o);
void func_00652910(Npc *n);
void func_005ABBE0(f32 r, f32 *pos, void *o, s32 a);
s32 func_001AF510(void);
s32 func_0064FD50(s32 a, s32 slot);
void func_00632180(Npc *n);

/* An NPC being pushed (0xD80 a frame for 0xD90 frames, ending at 0xD74): 2 while it lasts, 1
   on its last frame, 0 when there's none (or it can't be pushed now, which cancels it). */
s32 func_0058DC10(Npc *n) {
    f32 *vy;
    f32 *vz;

    if (!func_001AF510()) {
        return 0;
    }
    if (n->type != 1) {
        return 0;
    }
    if (func_0064FD50(1, n->slot) || (n->unk54A & 0x4000)) {
        n->unkD90 = 0;
        n->unkD80[0] = 0.0f;
        n->unkD80[1] = 0.0f;
        n->unkD80[2] = 0.0f;
        n->unkD8E = 0;
        return 0;
    }
    func_00632180(n);
    vy = &n->unkD80[1];
    vz = &n->unkD80[2];
    n->unkD80[1] = 0.0f;
    n->unk38[0] += n->unkD80[0];
    n->unk38[1] += *vy;
    n->unk38[2] += *vz;
    if (n->unkD90 == 0) {
        return 0;
    }
    if (--n->unkD90 != 0) {
        n->unk54A |= 1;
        return 2;
    }
    *(Vec3 *)n->unk38 = *(Vec3 *)n->unkD74;
    if (n->unkD90 == 0) {
        n->unkD80[0] = 0.0f;
        *vy = 0.0f;
        *vz = 0.0f;
        n->unkD8E = 0;
    }
    return 1;
}
void func_0062CB30(void *o);
void func_0062CA30(void *o);
void func_0062CD00(void *o);
void func_0062CC50(void *o);
s32 func_0067DA50(s8 *area, f32 *pos);
void func_0067D7C0(s8 area, s8 prev F2_ARG(s32 who));
f32 func_0067DAF0(u8 area);

/* Once a frame: the NPCs (only those in our scenario do anything). */
void func_00651340(void);
#ifdef NON_MATCHING   /* first draft */
void func_00651340(void) {
    NpcRecord *r;
    Npc *n = D_0023BE04;
    s8 area;

    while (n != NULL) {
        if (n->active == 0) {
            continue;
        }
        if (n->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2) {
            n->visible = 0;
            n = n->next;
            continue;
        }
        func_005E9220(n);
        FIELD(n, s32, 0x190) = 0x1FFFF;
        FIELD(n, s32, 0x194) = 0;
        FIELD(n, s8, 0xC82) = 0;
        FIELD(n, s16, 0xD92) = 0;
        FIELD(n, s8, 0xB9E) = 0;
        n->unk54A = 0;
        FIELD(n, s16, 0xBDC) = 0;
        FIELD(n, s16, 0xBDE) = 0;
        n->unkBA0 &= GAME(0xDDBDFFFF, 0xEBFF77FF);
        n->unkBA4 &= ~0x40;
        n->unk553 = 1;
        if (n->unk31[1] == 0xFF) {
            n->unk31[1] = 0;
        }
        r = &D_003614F0[n->slot];
        if (!(r->flags2 & 1)) {
            n->unk54A |= 1;
        }
        if (!(r->flags2 & 2)) {
            n->unk54A |= 4;
        }
        if (r->flags2 & 8) {
            n->unkBA0 |= GAME(0x400000, 0x10000000);
        }
        if (r->flags2 & 0x10) {
            n->unk31[1] = 0xFF;
        }
        FIELD(n, f32, 0x44) = n->unk38[0];
        FIELD(n, f32, 0x48) = n->unk38[1];
        FIELD(n, f32, 0x4C) = n->unk38[2];
        FIELD(n, s16, 0xA0) = n->unk90;
        FIELD(n, s16, 0xA2) = n->unk92;
        FIELD(n, s16, 0xA4) = n->unk94;
        FIELD(n, s16, 0xA6) = FIELD(n, s16, 0x96);
        func_00346B90(n);
        if (n->update != NULL) {
            ((void (*)(Npc *))n->update)(n);
        } else {
            func_00652910(n);
        }
        func_005ABBE0(50.0f, n->unk38, n, 1);
        if (func_0058DC10(n) != 0) {
            func_0062CB30(n);
            n->unk54A |= 4;
        } else {
            func_0062CA30(n);
            func_0062CB30(n);
        }
        func_0062CD00(n);
        func_0062CC50(n);
        if (n->unkBA4 & 0x08000000) {
            n->unkBA4 &= ~0x08000000;
            func_00346B90(n);
        }
        if (func_0067DA50(&area, n->unk38) != 0) {
            n->unkBA0 |= GAME(0x4000, 0x1000000);
            if (FIELD(n, u8, 0xCB0) != area) {
                func_0067D7C0(area, FIELD(n, s8, 0xCB0) F2_ARG(FIELD(n, u8, 3)));
                FIELD(n, u8, 0xCB0) = area;
            }
            FIELD(n, f32, 0x170) += func_0067DAF0(FIELD(n, u8, 0xCB0));
            n->unk54A |= 1;
        } else {
            if ((n->unkBA0 & GAME(0x4000, 0x1000000)) && !(n->unk54A & 2)) {
                func_0067D7C0(-1, FIELD(n, s8, 0xCB0) F2_ARG(FIELD(n, u8, 3)));
                FIELD(n, u8, 0xCB0) = 0;
            }
            n->unkBA0 &= ~GAME(0x4000, 0x1000000);
        }
        FIELD(n, s8, 0x102A) = 0;
        FIELD(n, s8, 0x1112) = 0;
        FIELD(n, s8, 0x1113) = 0;
        FIELD(n, s8, 0xC53) = 0;
        n = n->next;
    }
}
#endif

#include "item.h"

/* Script op: the NPCs of model args[0] hold item args[1] (if they carry it). */
s32 func_0065C020(u32 *args);
#ifdef NON_MATCHING   /* registers */
s32 func_0065C020(u32 *args) {
    s8 model = *(s8 *)&args[0];
    s16 id = *(s16 *)&args[1];
    NpcRecord *r;
    s32 i;
    s32 k;
    u8 s;

    if (model < 0 || id < 0) {
        return 0;
    }
    for (r = D_003614F0, i = 0; i < 0x40; i++, r++) {
        if (r->active != 0 && r->model == model) {
            for (k = 0; k < 4; k++) {
                s = r->unk4C[k];
                if (s != 0 && id == D_003967D0[s].unk6) {
                    r->item = s;
                    return 0;
                }
            }
        }
    }
    return 0;
}
#endif

/* The (first unplaced) NPC record of a model: its hp (if >= 0) and its flags (top bits: 0x80000000
   clear, 0x40000000 set, 0x20000000 assign the low byte); flags2 follows flags 0x10 and 0x40. */
s32 func_00652610(u16 model, s16 hp, u32 flags);
#ifdef NON_MATCHING   /* first draft */
s32 func_00652610(u16 model, s16 hp, u32 flags) {
    u8 i;
    NpcRecord *r;

    for (i = 0; i < 0x40; i++) {
        r = &D_003614F0[i];
        if (model == r->model && !(r->flags & 1)) {
            if (hp >= 0) {
                D_003614F0[i].hp = hp;
            }
            if (flags & 0x80000000) {
                D_003614F0[i].flags &= ~(flags & 0xFFFFFFF);
            } else if (flags & 0x40000000) {
                D_003614F0[i].flags |= flags;
            } else if (flags & 0x20000000) {
                D_003614F0[i].flags = flags;
            }
            if (D_003614F0[i].flags & 0x10) {
                D_003614F0[i].flags2 |= 0x10;
            } else {
                D_003614F0[i].flags2 &= ~0x10;
            }
            D_003614F0[i].state = 0;
            D_003614F0[i].unk28 = 0;
            if (D_003614F0[i].flags & 0x40) {
                D_003614F0[i].flags2 |= 0x20;
            } else {
                D_003614F0[i].flags2 &= ~0x20;
            }
            return 0;
        }
    }
    return 0;
}
#endif

u16 func_001ADEF0(s32 n);

void func_00652360(void) {
}

/* The NPC of a model (in this variant) is placed at (x, y, z); its map mark shown. */
s32 func_00652370(u16 model, s32 x, s32 y, s32 z);
#ifdef NON_MATCHING   /* first draft */
s32 func_00652370(u16 model, s32 x, s32 y, s32 z) {
    u8 i;
    NpcRecord *r;
    s32 ok;

    for (i = 0; i < 0x40; i++) {
        r = &D_003614F0[i];
        ok = 1;
        if (r->only != 0 && r->only - 1 != (func_001ADEF0(2) & 3)) {
            ok = 0;
        }
        if (model == r->model && ok) {
            D_003614F0[i].flags |= 1;
            D_003614F0[i].unk38[0] = x;
            D_003614F0[i].unk38[1] = y;
            D_003614F0[i].unk38[2] = z;
            D_003614F0[i].state = 0;
            D_003614F0[i].unk28 = 0;
            if (D_003614F0[i].model == 100) {
                if (D_00306590.unk1A != 1 && D_003614F0[i].mark != 0) {
                    func_0064F690(1, i);
                }
            } else if (D_003614F0[i].mark != 0) {
                func_0064F690(1, i);
            }
            return 0;
        }
    }
    return 0;
}
#endif

/* Where an unplaced NPC of a model will be: its scenario, position and heading. */
s32 func_00652540(u16 model, s8 scenario, f32 *pos, u16 heading);
#ifdef NON_MATCHING   /* first draft */
s32 func_00652540(u16 model, s8 scenario, f32 *pos, u16 heading) {
    u8 i;

    for (i = 0; i < 0x40; i++) {
        if (model == D_003614F0[i].model && !(D_003614F0[i].flags & 1)) {
            D_003614F0[i].scenario = scenario;
            D_003614F0[i].pos[0] = pos[0];
            D_003614F0[i].pos[1] = pos[1];
            D_003614F0[i].pos[2] = pos[2];
            D_003614F0[i].heading = heading;
            D_003614F0[i].state = 0;
            D_003614F0[i].unk28 = 0;
            return 0;
        }
    }
    return 0;
}
#endif

/* The NPC of a model is no longer placed. */
s32 func_006527B0(u16 model);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_006527B0(u16 model) {
    u8 i;

    for (i = 0; i < 0x40; i++) {
        if (model == D_003614F0[i].model) {
            D_003614F0[i].flags &= ~1;
            return 0;
        }
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_003614F7[];

s32 func_006527B0(u16 model) {
    NpcRecord *temp_a1_2;
    s32 temp_a1;
    s32 var_a3;

    s32 var_v0;

    var_a3 = 0;
loop_6:
    temp_a1 = var_a3 & 0xFF;
    if ((var_a3 & 0xFF) < 0x40) {
        temp_a1_2 = &D_003614F0[temp_a1];
        var_v0 = var_a3 + 1;
        if (model == temp_a1_2->model) {
            if (temp_a1_2->unk2[1] == 0) {
                *(D_003614F7 + (temp_a1 * 0x78)) &= 0xFE;
            } else {
                var_v0 = var_a3 + 1;
                var_a3 = var_v0 & 0xFF;
                goto loop_6;
            }
        } else {
            var_a3 = var_v0 & 0xFF;
            goto loop_6;
        }
    }
    return 0;
}
#endif
#endif

void func_0018D730(void);
void func_001D50F0(u8 slot, u8 model, u8 a);
void func_001D39C0(u8 slot, u8 model, u8 a, u8 b);

/* NPC slot's model (and its held item's). */
void func_005BB7C0(u8 slot, u8 model, u8 a, u8 b) {
    func_0018D730();
    func_001D50F0(slot, model, a);
    func_001D39C0(slot, model, a, b);
    func_0018D730();
}

/* The NPCs' update: by state, then the common parts. */
s32 func_001AF510(void);
s32 func_0064FD50(s32 a, s32 slot);
void func_00652B50(Npc *n, s32 a);

void *func_00686150(s32 a, u16 model, s32 b);
s32 func_006861F0(s32 a, u16 model);

/* Steps NPC n's conversation turn b: waits for a speaker as its model (func_00686150) and the
   length of its line (0xDBC), asks to talk (0xDA8), holds while func_006861F0 says so, then
   waits again. */
void func_005F41F0(Npc *n, NpcCycle *b) {
    void *m;

    switch (b->state) {
    case 0:
        b->timer = 0;
        m = func_00686150(1, n->unkBB4, 3);
        if (m != NULL) {
            b->timer = FIELD(m, s16, GAME(0xDBC, 0xDCC)) / 2 + GAME(0x10, 0x1E);
            b->state = 1;
        } else if (b->wait == 0) {
            if (n->visible != 0) {
                FIELD(n, u8, 0xDA8) = 1;
            }
            b->wait = 8;
        } else {
            b->wait--;
        }
        break;
    case 1:
        if (b->timer == 0) {
            b->timer = 0;
            b->state = 0;
            m = func_00686150(1, n->unkBB4, 3);
            if (m != NULL) {
                b->timer = FIELD(m, s16, GAME(0xDBC, 0xDCC)) + GAME(0x10, 0x1E);
                b->state = 2;
            }
        } else {
            b->timer--;
        }
        break;
    case 2:
        b->state = 3;
        FIELD(n, u8, 0xDA8) = 1;
        break;
    case 3:
        b->timer--;
        if (func_006861F0(1, n->unkBB4) == 0) {
            b->state = 4;
        }
        break;
    case 4:
        if (--b->timer < 0) {
            b->state = 0;
            b->timer = 0;
            b->wait = 8;
        }
        break;
    }
}
/* An NPC's life: 2 dead (0xBA0 & 0x20), 1 dying once its action is 3 or later, else 0. */
#ifndef VERSION_F2
s32 func_005F4080(Npc *n) {
    s32 f = n->unkBA0;

    if (f & 0x20) {
        return 2;
    }
    if (f & 0x200) {
        return n->act[0] >= 3;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_005F4080(Npc *n) {
    if (n->unkBA0 & 0x40) {
        return 2;
    }
    if (n->unkBA0 & 0x400) {
        if (n->act[0] < 3) {
            return 0;
        }
        n->unkFCC = 0;
        return 1;
    }
    return 0;
}
#endif
extern u16 D_0048AFB0[][6];
extern u32 D_0048AD90[];
void func_0068A6E0(Npc *n);
typedef struct {
    Vec3 p[3];
} NpcSpots;
extern NpcSpots D_006FB650;     /* the spots func_0068A700 checks */
f32 func_00634380(Npc *n, f32 *pos);

/* Whether the NPC is within 170 of spot i. */
s32 func_0068A700(Npc *n, s32 i) {
    NpcSpots t = D_006FB650;

    return 170.0f > func_00634380(n, &t.p[i].x);
}
s32 func_0068A950(Npc *n);
void func_0068AAB0(Npc *n, s32 a);
void func_0068AB80(Npc *n, s32 a);
s32 func_0068AA00(Npc *n);
s32 func_0068AA70(Npc *n, s32 a);
s32 func_0068A9B0(Npc *n);
s32 func_0068A9C0(Npc *n);
void func_0068AD30(Npc *n);
s32 func_0068ACA0(Npc *n);
s32 func_0068A660(Npc *n);
void func_005403E0(s32 a, s32 b);
/* The NPC's state becomes s (0xFCF), its steps from the start. */
void func_005F4BB0(Npc *n, s8 s) {
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->unkFCF = s;
}


extern DrawObjFull *D_0023BDF4;     /* the things */
/* Whether player p will do: 2 not (gone, hidden or down: 0xBA0 & 0x1E0), 1 the NPC is held
   (0xBA0 & 0x80000), 0 yes. */
s32 func_005F3C30(Npc *n, DrawObjFull *p);
#ifdef NON_MATCHING   /* nop left in the visible test's delay slot and a second 'return 2' */
s32 func_005F3C30(Npc *n, DrawObjFull *p) {
    if (p->active) {
        if (p->visible) {
            if (n->unkBA0 & GAME(0x80000, 0x8000000)) {
                return 1;
            }
            return (p->unkBA0 & 0x1E0) ? 2 : 0;
        }
        return 2;
    }
    return 2;
}
#endif
f32 func_00634380(Npc *n, f32 *pos);

/* Finds what the NPC looks for (0xFCD's way, 0xFF6) into 0x1024: 0 the player numbered, 1 the
   character, 2 the NPC of that model, 3 the thing of that kind, 4/5 the nearest/farthest player
   in its room (within 0xFD8), 6/7 NPCs and 8/9 things the same way, 10 its target. */
void func_005F3C90(Npc *n);
#ifdef NON_MATCHING   /* matches once func_005F3C30 is matching (static) C */
void func_005F3C90(Npc *n) {
    DrawObjFull *best = NULL;
    s32 i;
    DrawObjFull *p;
    f32 d;
    f32 bd;
    s32 r;

    switch (n->unkFCD) {
    case 0:
        for (i = 0, p = D_00476DD0; i < 8; i++, p++) {
            if (p->active && p->unk1E2 == n->unk1E2 && p->kind == n->unkFF6) {
                best = p;
                break;
            }
        }
        break;
    case 1: {
        DrawObjFull *q;
        s32 j;

        for (j = 0, q = D_00476DD0; j < 8; j++, q++) {
            if (q->active && q->unk1E2 == n->unk1E2 && q->unkB98 == n->unkFF6) {
                best = q;
                break;
            }
        }
        break;
    }
    case 2:
        for (p = (DrawObjFull *)D_0023BE04; p != NULL; p = p->next) {
            if (p->active && p->unkBB4 == n->unkFF6) {
                best = p;
                break;
            }
        }
        break;
    case 3:
        for (p = D_0023BDF4; p != NULL; p = p->next) {
            if (p->active && p->kind == n->unkFF6) {
                best = p;
                break;
            }
        }
        break;
    case 4: {
        DrawObjFull *q;
        s32 j;

        bd = n->unkFD8;
        for (q = D_00476DD0, j = 0; j < 8; j++, q++) {
            if (q->active && q->unk1E2 == n->unk1E2) {
                r = func_005F3C30(n, q);
                if (r == 0) {
                    d = func_00634380(n, q->unk38);
                    if (!(bd <= d)) {
                        bd = d;
                        best = q;
                    }
                } else if (r == 1) {
                    best = &D_00476DD0[(u16)n->unkC66];
                }
            }
        }
        break;
    }
    case 5: {
        DrawObjFull *q;
        s32 j;

        bd = n->unkFD8;
        for (q = D_00476DD0, j = 0; j < 8; j++, q++) {
            if (q->active && q->unk1E2 == n->unk1E2) {
                d = func_00634380(n, q->unk38);
                if (bd < d) {
                    bd = d;
                    best = q;
                }
            }
        }
        break;
    }
    case 8:
        bd = 10000;
        for (p = D_0023BDF4; p != NULL; p = p->next) {
            if (p->active) {
                d = func_00634380(n, p->unk38);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 9:
        bd = 0.0f;
        for (p = D_0023BDF4; p != NULL; p = p->next) {
            if (p->active) {
                d = func_00634380(n, p->unk38);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 6:
        bd = 10000;
        for (p = (DrawObjFull *)D_0023BE04; p != NULL; p = p->next) {
            if (p->active) {
                d = func_00634380(n, p->unk38);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 7:
        bd = 0.0f;
        for (p = (DrawObjFull *)D_0023BE04; p != NULL; p = p->next) {
            if (p->active) {
                d = func_00634380(n, p->unk38);
                if (!(bd <= d)) {
                    bd = d;
                    best = p;
                }
            }
        }
        break;
    case 10:
        best = (DrawObjFull *)n->unk24;
        break;
    }
    n->unk1024 = best;
}
#endif
/* Queues a func_00652B50 request (0x1138, 0x1139). */
void func_005F4BD0(Npc *n, u8 kind) {
    n->unk1138 = 1;
    n->unk1139 = kind;
}

/* Whether it has a player to follow: online only for its owner (func_0064FD50), it looks
   (func_005F3C90) every 8 frames and takes the one found. */
s32 func_0068B4E0(Npc *n);
s32 func_0068B4E0(Npc *n) {
    s32 p;

    if (func_0064FD50(1, n->slot)) {
        if (n->unkFCA == 0) {
            n->unkFCD = 4;
            func_005F3C90(n);
            if (n->unk1024 == NULL) {
                p = 0;
                NPC_WAKE(n);
            } else {
                p = n->unk1024->kind + 1;
            }
            if (p != n->unk1020) {
                n->unk1020 = p;
                func_005F4BD0(n, 3);
                n->unkFCA = 8;
            }
            if (p == 0) {
                return 0;
            }
        } else {
            n->unkFCA--;
            return 0;
        }
    } else if (n->unk1020 == 0) {
        NPC_WAKE(n);
        return 0;
    }
    return 1;

}

/* The player it follows (0x1020, 1-based; 0 none): while held (0xBA0 & 0x80000) the one holding
   it (0xC66), else it lets go of one that's down (0xBA0 & 0x1E0) unless func_0068B4E0 says. */
u8 func_0068AF60(Npc *n) {
    u8 i;

    if (n->unkBA0 & GAME(0x80000, 0x8000000)) {
        s32 v = (u16)n->unkC66 + 1;

        if (n->unk1020 == v) {
            return n->unk1020;
        }
        n->unk1020 = v;
    } else {
        i = n->unk1020 & 0xFF;
        if (n->unk1020 == 0) {
            if (!func_0068B4E0(n)) {
                NPC_WAKE(n);
                n->unk1020 = 0;
            }
        } else if ((D_00476DD0[i - 1].unkBA0 & 0x1E0) && !func_0068B4E0(n)) {
            NPC_WAKE(n);
            n->unk1020 = 0;
        }
    }
    return n->unk1020;
}
/* Lets go of its player once they're in different rooms; always 1. */
s32 func_0068B0A0(Npc *n) {
    DrawObjFull *p = &D_00476DD0[n->unk1020 - 1];

    if (n->unk1E2 != p->unk1E2) {

        NPC_WAKE(n);
        n->unk1020 = 0;
    }
    return 1;
}
/* Always 1 (a byte tested against 0x20000000). */
#ifndef VERSION_F2
s32 func_0068B130(Npc *n, DrawObjFull *p) {
    return !(p->unk54F & 0x20000000);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_0068B130(Npc *n, DrawObjFull *p) {
    return (p->unk54F & 0x800) == 0;
}
#endif
f32 func_00634380(Npc *n, f32 *pos);
/* Stops following (telling the others if it's ours) and isn't held any more. */
void func_0068B150(Npc *n) {
    if (func_0064FD50(1, n->slot)) {
        func_00652B50(n, 3);
    }
    n->unk1020 = 0;
    n->unkBA0 &= ~GAME(0x80000, 0x8000000);
}
s32 func_0068B1B0(Npc *n);
ret_s8 func_00549860(const f32 *from, const f32 *to, s32 mask, s32 a, s32 *hit);
typedef struct {
    s32 unk0;
    f32 pos[3];         /* 0x04 */
    u8 unk10[0x30];
} WayNode;              /* 0x40 */

WayNode *func_00602220(void);    /* (navnodes.c, as NavNode *) */
s8 func_00602290(const f32 *pos);
u8 func_00602230(s32 from, s32 to);

/* The next point on the way from b to a (through the room's way nodes): the next node's spot,
   or a itself; the next node (-1 none). */
s32 func_00602A20(f32 *out, f32 *a, f32 *b);
#ifdef NON_MATCHING   /* registers (b isn't kept in the original) and the vector copies' order */
s32 func_00602A20(f32 *out, f32 *a, f32 *b) {
    WayNode *nodes = func_00602220();
    s8 from = func_00602290(b);
    s8 to = func_00602290(a);
    u8 next;

    if (from < 0 || to < 0) {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        return -1;
    }
    if (from == to) {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        return to;
    }
    next = func_00602230(from, to);
    if (next == 0xFF) {
        out[0] = a[0];
        out[1] = a[1];
        out[2] = a[2];
        return -1;
    }
    out[0] = nodes[next].pos[0];
    out[1] = nodes[next].pos[1];
    out[2] = nodes[next].pos[2];
    return (s8)next;
}
#endif

/* Walking up to player p: aims at where they stand (or, past a wall or with the 0x78th part
   flag, func_00602A20's way round), and stops within 100 or blocked. */
void func_0068AD40(Npc *n, DrawObjFull *p) {
    s32 hit;

    switch ((u8)n->unkFD0[3]) {
    case 0:
        *(Vec3 *)n->unkFDC = *(Vec3 *)p->unk38;
        if (func_00549860(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) != 1 && !(n->unkF4[0x16C - 0xF4] & 1)) {
            break;
        }
        n->unkFD0[3] = 1;
        func_00602A20(n->unkFDC, n->unkFDC, n->unk38);
    case 1:
        if (func_00549860(n->unk38, n->unkFDC, 0x4FFFF, 0, &hit) == 1 || (n->unkF4[0x16C - 0xF4] & 1)) {
            n->unkFD0[3] = 0;
        }
        if (func_00634380(n, n->unkFDC) < 100.0f) {
            n->unkFD0[3] = 0;
        }
        break;
    }
}

/* Following its player (0x1020): stays put near (100), walks up (func_0068AD40) further away,
   and gives up past 300. */
#ifndef VERSION_F2
void func_0068A780(Npc *n) {
    DrawObjFull *p;
    f32 d;

    n->unkFD8 = 300.0f;
    if (func_0068AF60(n)) {
        p = &D_00476DD0[n->unk1020 - 1];
        if (func_0068B0A0(n) && func_0068B130(n, p)) {
            d = func_00634380(n, p->unk38);
            if (d > 300.0f) {
                func_0068B150(n);
                NPC_WAKE(n);
            } else if (!(p->unkBA0 & GAME(0x10000, 0x2000000)) || !func_0068B1B0(n)) {
                if (d > 100.0f) {
                    NPC_MODE(n, 1);
                    func_0068AD40(n, p);
                    return;
                }
                NPC_WAKE(n);
            }
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_006F9420(DrawObjFull *arg0, u8 *arg1);

void func_0068A780(Npc *n) {
    DrawObjFull *temp_s0;
    f32 temp_f0;
    s16 temp_v0;

    (&D_003614F0[n->slot])->flags2 |= 1;
    n->unk54A &= 0xFFFE;
    temp_v0 = FIELD(n, s16, 0xFD8);
    if (temp_v0 != 0) {
        FIELD(n, s16, 0xFD8) = (s16)(temp_v0 - 1);
    }
    n->unkFD8 = 300.0f;
    if ((func_0068AF60(n) != 0) && (temp_s0 = &D_00476DD0[n->unk1020 - 1], (func_0068B0A0(n) != 0)) && (func_0068B130(n, temp_s0) != 0)) {
        temp_f0 = func_00634380((Npc *)n, temp_s0->unk38);
        if (!(temp_f0 <= 300.0f)) {
            func_0068B150(n);
            if (!(n->unkBA0 & 0x08000000)) {
                if (n->unkFB7 != 0) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->unkFB8[0] = 0;
                }
                n->unkFB7 = 0;
                n->visible = 1;
            }
            n->unkFD0[3] = 0;
            goto block_26;
        }
        if (temp_s0->unkBA0 & 0x02000000) {
            if (func_0068B1B0(n) == 0) {
                goto block_14;
            }
        } else {
block_14:
            if (!(temp_f0 <= 100.0f)) {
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
                if (FIELD(n, s16, 0xFD8) == 0) {
                    F2_func_006F9420((DrawObjFull *) n, (u8 *)temp_s0);
                }
            } else {
                if (!(n->unkBA0 & 0x08000000)) {
                    if (n->unkFB7 != 0) {
                        n->act[0] = 0;
                        n->act[1] = 0;
                        n->act[2] = 0;
                        n->act[3] = 0;
                        n->unkFB8[0] = 0;
                    }
                    n->unkFB7 = 0;
                    n->visible = 1;
                }
                n->unkFD0[3] = 0;
block_26:
                FIELD(n, s16, 0xFD8) = 0;
            }
        }
    }
}
#endif

/* An NPC's scripted job (0x1150): each step calls func_0068A6E0 once it's done. */
void func_0068A170(Npc *n) {
    switch (n->unk1150) {
    case 0:
        func_0068A780(n);
        if (func_0068A700(n, 0)) {
            func_0068A6E0(n);
            return;
        }
        break;
    case 1:
        func_0068A780(n);
        if (func_0068A950(n)) {
            func_0068A6E0(n);
        }
        break;
    case 2:
        func_0068AAB0(n, 0);
        if (func_0068AA00(n)) {
            func_0068A6E0(n);
        } else if (func_0068AA70(n, 0)) {
            func_0068A6E0(n);
        }
        break;
    case 3:
        func_0068AB80(n, 0);
        if (func_0068AA00(n)) {
            func_0068A6E0(n);
        } else if (func_0068A9B0(n)) {
            func_0068A6E0(n);
        }
        break;
    case 4:
        NPC_WAKE(n);
        if (func_0068A9C0(n)) {
            func_0068A6E0(n);
        }
        break;
    case 5:
        func_0068AD30(n);
        if (func_0068ACA0(n)) {
            func_0068A6E0(n);
        }
        break;
    case 6:
        func_0068AAB0(n, 1);
        if (!(D_0048AFB0[5][0] & 8)) {
            func_00652B50(n, 1);
            func_0068A6E0(n);
        } else if (func_0068AA70(n, 1)) {
            func_0068A6E0(n);
        }
        break;
    case 7:
        func_0068AB80(n, 1);
        if (!(D_0048AFB0[5][0] & 8)) {
            func_00652B50(n, 1);
            func_0068A6E0(n);
        } else if (func_0068A9B0(n)) {
            func_005403E0(0x3E, 1);
            func_0068A6E0(n);
        }
        break;
    case 8:
        NPC_WAKE(n);
        if (!(D_0048AFB0[5][0] & 8)) {
            func_0068A6E0(n);
        }
        break;
    case 9:
        func_0068A780(n);
        if (func_0068A700(n, 1)) {
            func_0068A6E0(n);
        }
        break;
    case 10:
        func_0068AAB0(n, 2);
        if (D_0048AD90[0] & 0x2000) {
            func_0068A6E0(n);
        } else if (func_0068AA70(n, 2)) {
            func_0068A6E0(n);
        }
        break;
    case 11:
        func_0068AB80(n, 2);
        if (D_0048AD90[0] & 0x2000) {
            func_0068A6E0(n);
        } else if (func_0068A9B0(n)) {
            func_0068A6E0(n);
        }
        break;
    case 12:
        NPC_WAKE(n);
        if (D_0048AD90[0] & 0x2000) {
            func_0068A6E0(n);
        }
        break;
    case 13:
        func_0068A780(n);
        if (func_0068A700(n, 2)) {
            func_0068A6E0(n);
        }
        break;
    case 14:
        NPC_WAKE(n);
        if (func_0068A660(n)) {
            func_005403E0(0x35, 1);
            n->unk544 = 0;
            func_005F4BB0(n, 4);
            func_0068A6E0(n);
        }
        break;
    case 15:
        NPC_WAKE(n);
        break;
    }
}
void func_00639CE0(Npc *n);

/* Empty (a debug hook). */
void func_005F4C10(Npc *n) {
}

extern u8 D_0048BF93[];         /* counts frames */

/* Every 30 (2-frame) ticks, in its kind's slot: the NPC's idle func_00652B50 requests (3 in the
   slot 15 later; 5 when 0xBA0 has 0x80000, else 7 in action 1 and 0 in most of action 2). */
void func_0058DD50(Npc *n) {
    s32 f = D_0048BF93[0] >> 1;
    u8 k = n->kind;
    s32 t = f % 30;

    if (t == k + GAME(15, 12)) {
        func_00652B50(n, 3);
        return;
    }
    if (t == k) {
        if (n->unkBA0 & GAME(0x80000, 0x8000000)) {
            func_00652B50(n, 5);
        } else {
            switch (n->act[0]) {
            case 1:
                switch (n->act[1]) {
                case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                case 8: case 9: case 10: case 11: case 12: case 13: case 14:
                    func_00652B50(n, 7);
                    break;
                }
                break;
            case 2:
                switch (n->act[1]) {
                case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                case 10:
                    func_00652B50(n, 0);
                    break;
                }
                break;
            }
        }
    }
}

/* Plays the NPC's queued func_00652B50 request (0x1139), once. */
void func_005F4BE0(Npc *n) {
    if (n->unk1138) {
        n->unk1138 = 0;
        func_00652B50(n, n->unk1139);
    }
}

void func_00689F40(Npc *n);
void func_00689FE0(Npc *n);
void func_0068A0A0(Npc *n);
GAME_T(void, s32) func_0068A0B0(Npc *n);
void func_0068A0C0(Npc *n);
void func_0068A0D0(Npc *n);
void func_0068A0E0(Npc *n);
void func_0068A0F0(Npc *n);

#ifndef VERSION_F2
void func_00689E50(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        func_00689F40(n);
        break;
    case 1:
        func_00689FE0(n);
        break;
    case 2:
        func_0068A0F0(n);
        break;
    case 3:
        func_0068A0C0(n);
        break;
    case 5:
        func_0068A0A0(n);
        break;
    case 6:
        func_0068A0B0(n);
        break;
    case 7:
        func_0068A0D0(n);
        break;
    case 4:
        func_0068A0E0(n);
        break;
    }
    func_00639CE0(n);
    func_005F4BE0(n);
    func_0058DD50(n);
    func_005F4C10(n);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_00712E00(u8 *arg0);
void F2_func_00712EB0(Npc *arg0);
void F2_func_00712FA0(Npc *arg0);
void F2_func_00712FB0(Npc *arg0);
void F2_func_00712FC0(Npc *arg0);
void F2_func_00712FD0(Npc *arg0);
void F2_func_00712FE0(void);
void F2_func_00712FF0(Npc *arg0);

void func_00689E50(Npc *n) {
    switch (n->unkFCF) {
    case 0:
        F2_func_00712E00((u8 *)n);
        break;
    case 1:
        F2_func_00712EB0(n);
        break;
    case 2:
        F2_func_00712FF0(n);
        break;
    case 3:
        F2_func_00712FC0(n);
        break;
    case 5:
        F2_func_00712FA0(n);
        break;
    case 6:
        F2_func_00712FB0(n);
        break;
    case 7:
        F2_func_00712FD0(n);
        break;
    case 4:
        F2_func_00712FE0();
        break;
    }
    func_00639CE0((Npc *)n);
    func_005F4BE0(n);
    func_0058DD50(n);
    func_005F4C10(n);
}
#endif

/* State 0: its record marked, everything reset, then state 1 (shown unless it is gone). */
void func_00689F40(Npc *n) {
    NpcRecord *r = &D_003614F0[n->slot];

    r->flags2 |= 1;
    n->unkFD0[3] = 0;
    n->unkFD0[2] = 0;
    n->unkFD0[1] = 0;
    n->unkFD0[0] = 0;
    n->act[0] = 0;
    n->act[1] = 0;
    n->act[2] = 0;
    n->act[3] = 0;
    n->unkFB8[0] = 0;
    n->unkFB7 = 0;
    n->unkFCF = 1;
    if (!(n->unkBA0 & GAME(0x80000, 0x8000000))) {
        if (n->unkFB7 != 0) {
            n->act[0] = 0;
            n->act[1] = 0;
            n->act[2] = 0;
            n->act[3] = 0;
            n->unkFB8[0] = 0;
        }
        n->unkFB7 = 0;
        n->visible = 1;
    }
    n->unk1150 = 0;
}

/* State 1: on to state 2 (in the network modes once func_0064FD50 allows it). */
#ifndef VERSION_F2
void func_00689FE0(Npc *n) {
    if (func_001AF510() == 1) {
        if (func_0064FD50(1, n->slot)) {
            n->unkFD0[3] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[0] = 0;
            n->act[3] = 0;
            n->act[2] = 0;
            n->act[1] = 0;
            n->act[0] = 0;
            n->unkFCF = 2;
            n->visible = 1;
            func_00652B50(n, 0);
        }
    } else {
        n->unkFD0[3] = 0;
        n->unkFD0[2] = 0;
        n->unkFD0[1] = 0;
        n->unkFD0[0] = 0;
        n->act[3] = 0;
        n->act[2] = 0;
        n->act[1] = 0;
        n->act[0] = 0;
        n->unkFCF = 2;
        n->visible = 1;
    }
    func_005F41F0(n, (NpcCycle *)((u8 *)n + 0x10A4));
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_00689FE0(Npc *n) {
    if ((func_001AF510() == 1) && ((&D_003614F0[n->slot])->unk2[1] == 0)) {
        if (func_0064FD50(1, (s32)n->slot) != 0) {
            n->unkFD0[3] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[0] = 0;
            n->act[3] = 0;
            n->act[2] = 0;
            n->act[1] = 0;
            n->act[0] = 0;
            n->unkFCF = 2;
            n->visible = 1;
            func_00652B50(n, 0);
        }
    } else {
        n->unkFD0[3] = 0;
        n->unkFD0[2] = 0;
        n->unkFD0[1] = 0;
        n->unkFD0[0] = 0;
        n->act[3] = 0;
        n->act[2] = 0;
        n->act[1] = 0;
        n->act[0] = 0;
        n->unkFCF = 2;
        n->visible = 1;
    }
    func_005F41F0(n, (NpcCycle *) n->unk10A4);
}
#endif

void func_005F4380(Npc *n);
void func_005F46A0(Npc *n);
void func_005F40C0(Npc *n);

void func_0068A0A0(Npc *n) {
    FIELD(n, u8, 0x32) = 0xFF;
    func_005F4380(n);
}

GAME_T(void, s32) func_0068A0B0(Npc *n) {
    func_005F46A0(n);
}

void func_0068A0C0(Npc *n) {
    func_005F40C0(n);
}

void func_0068A0D0(Npc *n) {
    func_005F41F0(n, (NpcCycle *)((u8 *)n + GAME(0x10A4, 0x10C0)));
}

void func_0068A0E0(Npc *n) {
}

/* State 2: alive (func_005F4080 0), or on to state 3 (1) or 4 (dead). */
#ifndef VERSION_F2
void func_0068A0F0(Npc *n) {
    s32 r = func_005F4080(n);

    if (r == 0) {
        func_0068A170(n);
        func_005F41F0(n, (NpcCycle *)((u8 *)n + 0x10A4));
        return;
    }
    if (r == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        func_005F4B30(n->slot);
    }
    func_00652B50(n, 0);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_006F8410(Npc *arg0);

void func_0068A0F0(Npc *n) {
    s32 temp_v0;

    temp_v0 = func_005F4080(n);
    if (temp_v0 == 0) {
        F2_func_006F8410(n);
        func_005F41F0(n, (NpcCycle *) n->unk10A4);
        return;
    }
    if (temp_v0 == 1) {
        n->unkFCF = 3;
    } else {
        func_005403E0(0x50, 1);
        n->unkFCF = 4;
        n->unk544 = 0;
        func_005F4B30(n->slot);
    }
    func_00652B50(n, 0);
}
#endif

/* The NPC with model id (0xBB4), or NULL. */
Npc *func_00651300(s32 id) {
    Npc *n;

    for (n = D_0023BE04; n != NULL; n = n->next) {
        if (n->active && n->unkBB4 == id) {
            return n;
        }
    }
    return NULL;
}

/* Has it no 0xFCC? */
s32 func_0068A9B0(Npc *n) {
    return !((s8 *)n)[0xFCC];
}

void func_0068AD30(Npc *n) {
    func_0068A780(n);
}

/* On to its next one (0x1150), from the start. */
#ifndef VERSION_F2
void func_0068A6E0(Npc *n) {
    ((u8 *)n)[0xFD0] = 0;
    n->unk1150++;
    ((u8 *)n)[0xFD2] = 0;
    ((u8 *)n)[0xFD3] = 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_0068A6E0(Npc *n) {
    n->unkFD0[0] = 0;
    n->unk1150 += 1;
    n->unkFD0[2] = 0;
    n->unkFD0[3] = 0;
}
#endif

extern u32 D_0048AD90[];        /* scene flags */

/* Can it (func_0068AA00), or is scene bit 17 set? */
s32 func_0068A9C0(Npc *n) {
    if (func_0068AA00(n)) {
        return 1;
    }
    return (D_0048AD90[0] & 0x20000) != 0;
}

/* Is it within 20 of where it goes? */
s32 func_0068AA70(Npc *n, s32 a) {
    return func_00634380(n, (f32 *)((u8 *)n + 0x1124)) < 20.0f ? 1 : 0;
}

#ifdef NON_MATCHING   /* ours folds the last test */
s32 func_0068A950(Npc *n) {
    if (func_0068AA00(n)) {
        return 1;
    }
    if (D_0048AD90[0] & 8) {
        if (!(D_0048AD90[0] & 0x20000)) {
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

/* Is it within 100 of the place, or scene bit 3 (0x3DC) not set? */
s32 func_0068AA00(Npc *n) {
    extern Vec3 D_006FB678;
    extern u16 D_0048AFEC[];
    Vec3 to = D_006FB678;

    if (!(100.0f <= func_00634380(n, &to.x)) || !(D_0048AFEC[0] & 8)) {
        return 1;
    }
    return 0;
}

s32 func_001AF510(void);
s32 func_0064FD50(s32 a, s32 slot);
void func_00652B50(Npc *n, s32 a);

/* State 0x...: waits to be told where it is, then as it lives: back to its ways (0) or dead (2). */
#ifdef NON_MATCHING   /* delay slots */
void func_005F40C0(Npc *n) {
    switch (FIELD(n, s8, 0x1140)) {
    case 0:
        if (func_001AF510() == 1 && func_0064FD50(1, n->slot)) {
            func_00652B50(n, 1);
        }
        FIELD(n, s8, 0x1140)++;
        break;
    case 1:
        switch (func_005F4080(n)) {
        case 0:
            FIELD(n, s8, 0x1140) = 0;
            n->unkFCF = 2;
            if (!(n->unkBA0 & GAME(0x80000, 0x8000000))) {
                if (n->unkFB7 != 0) {
                    n->act[0] = 0;
                    n->act[1] = 0;
                    n->act[2] = 0;
                    n->act[3] = 0;
                    n->unkFB8[0] = 0;
                }
                n->unkFB7 = 0;
                n->visible = 1;
            }
            if (func_001AF510() == 1 && func_0064FD50(1, n->slot)) {
                func_00652B50(n, 1);
            }
            break;
        case 2:
            FIELD(n, s8, 0x1140) = 0;
            n->unkFCF = 4;
            func_005F4B30(n->slot);
            func_00652B50(n, 6);
            break;
        }
        break;
    }
}
#endif

void func_00638790(DrawObjFull *o);
extern u8 D_0048D990[];
extern u8 D_004A8180[][0x1F44];
extern u8 D_0023BDF8[4];            /* what NPCs hold: 4 slots in use or not */

/* A free one of the 4 (0xFF: none). */
u8 func_00651E70(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (D_0023BDF8[i] == 0) {
            D_0023BDF8[i] = 1;
            return i;
        }
    }
    return 0xFF;
}

typedef struct { f32 x, y, z, w; } NpcVec4;

/* A new NPC of model for a scene (high: the detailed model). */
Npc *func_00651B20(u16 model, u8 high);
#ifdef NON_MATCHING   /* scheduling of the global loads */
Npc *func_00651B20(u16 model, u8 high) {
    Npc *n;
    NpcModelInfo *info;
    f32 *m;
    u8 i;

    if ((n = func_006510E0(1)) == NULL) {
        return NULL;
    }
    n->active = 1;
    info = &D_006E2490[model];
    n->unkB98 = info->shared == 0 ? 3 : 5;
    n->unkBB4 = model;
    n->unk4[0] = info->shared == 0 ? 3 : 5;
    n->type = 1;
    n->update = func_00638790;
    n->draw = (void *)D_00341EB0;
    n->model = (ObjModel *)D_003F3090[n->kind];
    n->unk54D = high;
    n->held = high == 1 ? func_00651E70() : 0xFF;
    func_005BB7C0(n->kind, n->unkBB4, n->unk54D, n->held);
    n->unkB99 = info->shared;
    n->unkB9A = info->unk3;
    n->unk544 = (u16)info->hp;
    n->unk546 = n->unk544;
    n->unkAA8 = info->unkC;
    for (i = 0; i < ((Slot1468 *)n->model)->nparts; i++) {
        n->unkF4[i] = 1;
    }
    if (n->unk54D != 1) {
        n->unkF4[1] = 0;
    }
    n->unk38[2] = 0.0f;
    n->unk38[1] = 0.0f;
    n->unk38[0] = 0.0f;
    n->unk94 = 0;
    n->unk92 = 0;
    n->unk90 = 0;
    n->unkB4[2] = n->unkB4[1] = n->unkB4[0] = info->scale;
    n->unkD8[2] = 0;
    n->unkD8[1] = 0;
    n->unkD8[0] = 0;
    n->unkE4[2] = 0;
    n->unkE4[1] = 0;
    n->unkE4[0] = 0;
    n->unkF0 = 1.0f;
    n->unk1A8 = D_006E7C30;
    m = *D_006E7C50;
    *(NpcVec4 *)n->unk1AC = *(NpcVec4 *)m;
    *(NpcVec4 *)n->unk1BC = *(NpcVec4 *)n->unk1AC;
    n->unkCB8 = (s32)*D_006E7C50;
    n->unkAB0 = D_0023AE88;
    n->unk1D8 = D_006E2480[info->unk4];
    n->unk1DC = n->unkAEC;
    n->unkBA4 |= 2;
    n->motions[0] = D_0048D990;
    n->motions[1] = n->unkB99 != 0 ? D_004B7BA0 : D_004B9AF0;
    n->unk524 = 1;
    n->motions[2] = D_004A8180[n->unk4[0]];
    n->unk1E2 = D_00306590.unk1C;
    n->unkFD7 = 1;
    return n;
}
#endif

void func_00347240(f32 *pos, u16 heading, f32 dist);
void func_00551AB0(u8 n, Npc *o);
s32 func_00551550(u8 n, Npc *o, f32 *pos, s32 *rot, s32 x);
s32 func_005519C0(u8 id, u8 *on, u8 *room, u8 *door);
f32 func_006343D0(Npc *n, f32 *to);
f32 func_00634380(Npc *n, f32 *pos);

#define TALKS(n) func_005F41F0(n, (NpcCycle *)((u8 *)(n) + 0x10A4))

/* NPC `slot` is in a room now, by a door: the others are told. */
void func_005F4B70(u8 slot, u8 room, u8 door) {
    u8 b[4];

    b[2] = room;
    b[3] = door;
    b[0] = 1;
    b[1] = 1;
    func_0064FB70(1, slot, b, D_0048BF60.unk1D);
}

/* It comes in by door unk1154: from the door a few steps into the room, then it is itself again. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_005F4380(Npc *n) {
    f32 d;

    switch (n->unkFD0[0]) {
    case 0:
        n->visible = 0;
        n->unkFD0[0]++;
        FIELD(n, s8, 0x102C) = 0;
        n->unkBA0 |= GAME(0x1000000, 0x4000);
        n->unkBA0 &= ~GAME(0x80000, 0x8000000);
        NPC_WAKE(n)
        func_00551AB0(n->unk1154, n);
        *(Vec3 *)n->unk38 = *(Vec3 *)n->unkABC;
        n->unk92 = n->unkAC8;
        n->unkFF4 = n->unk92;
        *(Vec3 *)n->unkFDC = *(Vec3 *)n->unk38;
        n->unkFC4[0] = 5;
        func_00347240(n->unkFDC, n->unkFF4, 160.0f);
        func_00652B50(n, 1);
        break;
    case 1:
        n->unkFD0[0]++;
        /* fallthrough */
    case 2:
        n->unkBA0 &= ~GAME(0x80000, 0x8000000);
        if (n->unkFC4[0] != 0) {
            n->unkFC4[0]--;
            break;
        }
        n->unkFD0[0]++;
        NPC_MODE(n, 1)
        n->visible = 1;
        /* fallthrough */
    case 3:
        d = func_006343D0(n, n->unkFDC);
        if (!(n->unkBA0 & GAME(0x80000, 0x8000000))) {
            if (d < 20.0f) {
                n->unkBA0 &= ~GAME(0x1000000, 0x4000);
                n->unkFD0[0]++;
                func_00652B50(n, 1);
                break;
            }
            NPC_MODE(n, 1)
            break;
        }
        n->unkFD0[0]++;
        func_00652B50(n, 1);
        /* fallthrough */
    case 4:
        n->unkBA0 &= ~GAME(0x1000000, 0x4000);
        n->unkFCF = 2;
        NPC_STEPS0(n)
        memset(&FIELD(n, u8, 0xFF8), 0, 0x10);
        break;
    case 10:
        n->unkFCF = 2;
        n->visible = 1;
        func_00652B50(n, 1);
        NPC_STEPS0(n)
        memset(&FIELD(n, u8, 0xFF8), 0, 0x10);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005F4380(Npc *n) {
    f32 temp_f0;
    s32 temp_a0;

    u8 temp_a1;

    temp_a1 = n->unkFD0[0];
    switch (temp_a1) {
    case 0:
        n->visible = 0;
        n->unkFD0[0] += 1;
        n->unk102C = 0;
        n->unkBA0 |= 0x4000;
        n->unkBA0 &= 0xF7FFFFFF;
        if (!(n->unkBA0 & 0x08000000)) {
            if (n->unkFB7 != 0) {
                n->act[0] = 0;
                n->act[1] = 0;
                n->act[2] = 0;
                n->act[3] = 0;
                n->unkFB8[0] = 0;
            }
            n->unkFB7 = 0;
            n->visible = 1;
        }
        func_00551AB0(n->unk1156[2], (Npc *)n);
        n->unk38[0] = n->unkABC[0];
        n->unk38[1] = n->unkABC[1];
        n->unk38[2] = n->unkABC[2];
        n->unk92 = (s16)n->unkAC8;
        n->unkFF4 = (u16)n->unk92;
        n->unkFDC[0] = n->unk38[0];
        n->unkFDC[1] = n->unk38[1];
        n->unkFDC[2] = n->unk38[2];
        n->unkFC4[0] = 5;
        func_00347240(n->unkFDC, n->unkFF4, 160.0f);
        func_00652B50(n, 1);
        break;
    case 1:
        n->unkFD0[0] = temp_a1 + 1;
    case 2:
        n->unkBA0 &= 0xF7FFFFFF;
        if (n->unkFC4[0] != 0) {
            n->unkFC4[0]--;
            return;
        }
        n->unkFD0[0] += 1;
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
        n->visible = 1;
    case 3:
        temp_f0 = func_006343D0((Npc *)n, n->unkFDC);
        temp_a0 = n->unkBA0 & 0x08000000;
        if (temp_a0 != 0) {
            n->unkFD0[0] += 1;
            func_00652B50(n, 1);
        case 4:
            n->unkBA0 &= ~0x4000;
            n->unkFCF = 2;
            n->unkFD0[3] = 0;
            n->unkFD0[2] = 0;
            n->unkFD0[1] = 0;
            n->unkFD0[0] = 0;
            memset(&n->unkFF7[1], 0, 0x10);
            return;
        }
        if (temp_f0 < 20.0f) {
            n->unkBA0 &= ~0x4000;
            n->unkFD0[0] += 1;
            func_00652B50(n, 1);
            return;
        }
        if (temp_a0 == 0) {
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
        break;
    case 0xA:
        n->unkFCF = 2;
        n->visible = 1;
        func_00652B50(n, 1);
        n->unkFD0[3] = 0;
        n->unkFD0[2] = 0;
        n->unkFD0[1] = 0;
        n->unkFD0[0] = 0;
        memset(&n->unkFF7[1], 0, 0x10);
        break;
    }
}
#endif
#endif

#define FOLLOWED(n) (&D_00476DD0[(n)->unk1020 - 1])

/* It goes after someone (unk1020) through door unk1154 (from 0x10 on: just to them). */
#ifdef NON_MATCHING   /* first draft */
void func_005F46A0(Npc *n) {
    s32 rot;
    u8 on;
    u8 room;
    u8 door;

    n->unkBA0 |= GAME(0x1000000, 0x4000);
    n->unk54A |= 5;
    FIELD(n, u8, 0x32) = 0xFF;
    switch (n->unkFD0[0]) {
    case 0:
        *(Vec3 *)n->unkFDC = *(Vec3 *)n->unk38;
        func_00551550(n->unk1154, n, n->unkFDC, &rot, 0);
        n->unkFF4 = rot;
        n->unkFD0[0]++;
        if (n->unk1154 >= 0x10) {
            *(Vec3 *)n->unkFDC = *(Vec3 *)FOLLOWED(n)->unk38;
        }
        /* fallthrough */
    case 1:
        if (n->unkBA0 & GAME(0x80000, 0x8000000)) {
            n->unk1020 = 0;
            func_005F4BD0(n, 1);
            func_005F4BB0(n, 2);
            break;
        }
        n->unkBA0 &= ~GAME(0x80000, 0x8000000);
        if (n->unk1154 < 0x10) {
            if (!(func_00634380(n, n->unkFDC) >= 20.0f) || n->unk1E2 != FOLLOWED(n)->unk1E2) {
                if (n->unkFB7 != 1) {
                    NPC_MODE(n, 1)
                    func_005F4BD0(n, 1);
                }
                func_00347240(n->unkFDC, n->unkFF4, 160.0f);
                n->unkFD0[0]++;
            } else {
                NPC_MODE(n, 1)
            }
        } else {
            if (!(func_00634380(n, n->unkFDC) >= 20.0f) || n->unk1E2 != FOLLOWED(n)->unk1E2) {
                n->unkFD0[0]++;
                if (n->unkFB7 != 0) {
                    NPC_WAKE(n)
                    func_005F4BD0(n, 1);
                }
            } else {
                NPC_MODE(n, 1)
            }
        }
        break;
    case 2:
        if (!(func_00634380(n, n->unkFDC) >= 30.0f) || n->unk1E2 != FOLLOWED(n)->unk1E2) {
            on = 0;
            if (func_005519C0(n->unk1154, &on, &room, &door) == 1) {
                if (on != 0) {
                    n->unkFD0[0] = 2;
                    n->unk1154 = door;
                    n->unk1E2 = room;
                    func_005F4B70(n->slot, n->unk1E2, 4);
                    func_005F4BD0(n, 2);
                } else {
                    func_005F4BD0(n, 1);
                    func_005F4BB0(n, 2);
                }
                n->unkBA0 &= ~GAME(0x1000000, 0x4000);
                n->unkBA0 &= ~GAME(0x80000, 0x8000000);
            }
        }
        break;
    case 3:
        if (n->unk1E2 != D_00306590.unk1C) {
            n->visible = 0;
        } else {
            n->visible = 1;
        }
        break;
    }
}
#endif

/* It is alive (func_005F4080 0): awake; else on to state 3 (1) or 4 (dead). */
void func_005F3B60(Npc *n) {
    s32 r = func_005F4080(n);

    if (r == 0) {
        NPC_WAKE(n)
        TALKS(n);
        return;
    }
    if (r == 1) {
        n->unkFCF = 3;
    } else {
        n->unkFCF = 4;
        n->unk544 = 0;
        func_005F4B30(n->slot);
    }
    func_00652B50(n, 0);
}

/* An NPC without a kind of its own: it just stands there. */
void func_00652910(Npc *n) {
    s32 r;

    switch ((s8)n->unkFCF) {
    case 0:
        NPC_STEPS0(n)
        NPC_ACT0(n)
        n->unkFB8[0] = 0;
        n->unkFB7 = 0;
        n->unkFCF = 1;
        NPC_WAKE(n)
        /* fallthrough */
    case 1:
        NPC_STEPS0(n)
        n->act[3] = 0;
        n->act[2] = 0;
        n->act[1] = 0;
        n->act[0] = 0;
        n->unkFCF = 2;
        n->visible = 1;
        TALKS(n);
        break;
    case 2:
        r = func_005F4080(n);
        if (r == 0) {
            func_005F3B60(n);
            TALKS(n);
            break;
        }
        if (r == 1) {
            n->unkFCF = 3;
        } else {
            n->unkFCF = 4;
            n->unk544 = 0;
            func_005F4B30(n->slot);
        }
        func_00652B50(n, 0);
        /* fallthrough */
    case 3:
        func_005F40C0(n);
        break;
    case 5:
        func_005F4380(n);
        break;
    case 7:
        TALKS(n);
        break;
    }
    if (n->unkFF7[0] == 0) {
        func_00639CE0(n);
    }
    func_0058DD50(n);
    func_005F4C10(n);
}

/* Takes n out of the list and puts it with the free ones; 0 when all ten are free. */
s32 func_006511E0(Npc *n);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_006511E0(Npc *n) {
    u8 kind;

    if (D_0023BDFC == 10) {
        return 0;
    }
    kind = n->kind;
    D_00386BA0[D_0023BDFC] = n;
    D_0023BDFC++;
    if (D_0023BE04 == n) {
        if (n->next == NULL) {
            D_0023BE00 = NULL;
            D_0023BE04 = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BE04 = n->next;
        }
    } else if (D_0023BE00 == n) {
        if (n->prev == NULL) {
            D_0023BE00 = NULL;
            D_0023BE04 = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BE00 = n->prev;
        }
    } else {
        n->prev->next = n->next;
        n->next->prev = n->prev;
    }
    memset(n, 0, sizeof(Obj1170));
    n->kind = kind;
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006511E0(Npc *n) {
    u8 temp_s0;

    if (D_0023BDFC == 0xA) {
        return 0;
    }
    temp_s0 = n->kind;
    D_00386BA0[D_0023BDFC] = n;
    D_0023BDFC += 1;
    if (D_0023BE04 == (void *)n) {
        if (n->next == NULL) {
            D_0023BE00 = NULL;
            D_0023BE04 = NULL;
        } else {
            n->next->prev = NULL;
            D_0023BE04 = (Npc *)((DrawObjFull *) n->next);
        }
        memset(n, 0, 0x1180);
        n->kind = temp_s0;
    } else if (D_0023BE00 == n) {
        if (n->prev == NULL) {
            D_0023BE00 = NULL;
            D_0023BE04 = NULL;
        } else {
            n->prev->next = NULL;
            D_0023BE00 = n->prev;
        }
        memset(n, 0, 0x1180);
        n->kind = temp_s0;
    } else {
        n->prev->next = n->next;
        n->next->prev = n->prev;
        memset(n, 0, 0x1180);
        n->kind = temp_s0;
    }
    return 1;
}
#endif
#endif

extern u8 D_0071A030[];
void func_00635920(DrawObjFull *o);

/* The enemy t gets up where the character o was. */
void func_0060DBC0(DrawObjFull *o, DrawObjFull *t);
#ifdef NON_MATCHING   /* first draft */
void func_0060DBC0(DrawObjFull *o, DrawObjFull *t) {
    s32 *at = (s32 *)(D_0071A030 + t->unkB98 * 0x60);

    t->act[1]++;
    *(Vec3 *)t->unk38 = *(Vec3 *)o->unk38;
    t->unk90 = o->unk90;
    t->unk92 = o->unk92;
    t->unk94 = o->unk94;
    FIELD(t, s16, 0x96) = FIELD(o, s16, 0x96);
    at[4] = (s32)t->unk38[0];
    at[5] = (s32)t->unk38[0];       /* (x three times, as in the original) */
    at[6] = (s32)t->unk38[0];
}
#endif

extern DrawObjFull *D_0023BDF4;     /* the enemies in use */

/* The character of model id becomes the room's enemy that waits for it. */
void func_00652820(u32 id);
#ifdef NON_MATCHING   /* first draft */
void func_00652820(u32 id) {
    DrawObjFull *o;
    DrawObjFull *t;

    for (o = (DrawObjFull *)D_0023BE04; o != NULL; o = o->next) {
        if ((o->active & o->visible) && o->unkB98 == id) {
            break;
        }
    }
    if (o == NULL || o->unk1E2 != D_00306590.unk1C) {
        return;
    }
    for (t = D_0023BDF4; t != NULL; t = t->next) {
        if ((t->active & t->visible) && t->unk1E2 == o->unk1E2) {
            break;
        }
    }
    if (t == NULL) {
        return;
    }
    func_0060DBC0(o, t);
    func_006511E0((Npc *)o);
    o->visible = 0;
    o->act[0] = 7;
    o->act[1] = 0;
    o->act[2] = 0;
    o->act[3] = 0;
    func_00635920(o);
}
#endif

extern u32 D_0023BE14;          /* players */
s32 func_0068AE50(Npc *n, f32 *to);
s32 func_005CD0B0(s8 room, s8 door);

/* Whether the player that is character 1 is in the NPC's room and up. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0068A660(Npc *n) {
    DrawObjFull *p;
    u32 i;

    for (i = 0, p = D_00476DD0; i < D_0023BE14; i++, p++) {
        if (p->active && p->unkB98 == 1 && p->unk1E2 == n->unk1E2 && !(p->unkBA0 & GAME(0x1F0, 0x1E8))) {
            return 1;
        }
    }
    return 0;
}
#endif

extern NpcSpots D_006FB690;
extern Vec3 D_006FB6B8;

/* It walks to spot a. */
#ifdef NON_MATCHING   /* first draft */
void func_0068AAB0(Npc *n, s32 a) {
    NpcSpots t = D_006FB690;

    n->goal[0] = t.p[a].x;
    n->goal[1] = t.p[a].y;
    n->goal[2] = t.p[a].z;
    func_0068AE50(n, &t.p[a].x);
    NPC_MODE(n, 1);
}
#endif

/* It turns to heading a (0, 0x4000 or 0x9000), then stands. */
#ifdef NON_MATCHING   /* first draft */
void func_0068AB80(Npc *n, s32 a) {
    switch (n->unkFD0[2]) {
    case 0:
        if (a == 0) {
            n->unkFF4 = 0;
        } else if (a == 1) {
            n->unkFF4 = 0x4000;
        } else if (a == 2) {
            n->unkFF4 = 0x9000;
        }
        n->unkFCC = 1;
        NPC_MODE(n, 0xD);
        func_005F4BD0(n, 1);
        n->unkFD0[2] = 1;
    case 1:
        if ((s8)n->unkFCC == 0) {
            NPC_WAKE(n);
        }
        break;
    }
}
#endif

/* Whether it has got there (within 250), or its door's bit 8 is gone. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0068ACA0(Npc *n) {
    Vec3 to = D_006FB6B8;

    if (func_00634380(n, &to.x) < 250.0f) {
        func_005F4BD0(n, 1);
        return 1;
    }
    if (!(D_0048AFB0[5][0] & 8)) {
        func_00652B50(n, 1);
        return 1;
    }
    return 0;
}
#endif

/* It follows its player (unk1020) through the door, or up what he climbs: whether it goes there. */
#ifdef NON_MATCHING   /* first draft */
s32 func_0068B1B0(Npc *n) {
    DrawObjFull *p = &D_00476DD0[n->unk1020 - 1];
    u8 other = 0;       /* it leads to another room */
    u8 room;
    u8 door;
    s32 rot;
    Vec3 to;
    Vec3 back;

    n->unk1154 = FIELD(p, u8, 0xAD0);
    if (func_005519C0(n->unk1154, &other, &room, &door) != 1) {
        return 0;
    }
    if (other != 0) {
        if (func_00652AC0(n->slot, room) < 0) {
            return 0;
        }
        if (func_005CD0B0((s8)n->unk1E2, (s8)n->unk1154) != 1) {
            return 0;
        }
        n->unkFCF = 6;
        FIELD(n, u8, 0x32) = 0xFF;
        *(Vec3 *)n->unkFDC = *(Vec3 *)p->unk38;
        func_00551550(n->unk1154, n, n->unkFDC, &rot, 0);
        n->unkFF4 = rot;
        if (other != 0) {
            func_005F4B70(n->slot, room, 0);
        }
    } else {
        *(Vec3 *)n->unkFDC = *(Vec3 *)p->unk38;
        func_00551550(n->unk1154, n, n->unkFDC, &rot, FIELD(p, u8, 0xAD1));
        n->unkFF4 = rot;
        to = *(Vec3 *)p->unk38;
        func_00551550(n->unk1154, n, &to.x, &rot, FIELD(p, u8, 0xAD1));
        back = to;
        func_00347240(&back.x, n->unkFF4, 160.0f);
        if (!(func_00634380(n, &to.x) < func_00634380(n, &back.x))) {
            func_005F4BD0(n, 1);
            n->unkFCF = 6;
            n->unkFCA = 0;
            n->unkBA0 &= ~GAME(0x1000000, 0x4000);
            FIELD(n, u8, 0x32) = 0xFF;
            return 1;
        }
        *(Vec3 *)n->unkFDC = to;
        n->unkFF4 = rot;
    }
    if (n->unkFB7 != 1) {
        NPC_MODE(n, 1);
        func_005F4BD0(n, 1);
    }
    n->unkBA0 &= ~GAME(0x80000, 0x8000000);
    return 1;
}
#endif

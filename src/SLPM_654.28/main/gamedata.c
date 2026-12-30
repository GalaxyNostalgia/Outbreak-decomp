#include "common.h"
#include "game.h"
#include "options.h"

/* The game's object pools: cleared for each game. Names are what they hold so far. */

void *memset(void *dst, s32 c, u32 n);

extern s32 D_0053AA10[0x2BC];
extern s32 D_0053A910[0x40];

void func_001B0090(void) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 0x2BC; i++) {
        *p++ = -1;
    }
}

void func_001B0160(void) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        *p++ = -1;
    }
}

void func_001B11C0(void *p) {
    memset(p, 0, 0xC84);
}

void func_001B11D0(void *p) {
    memset(p, 0, GAME(0x1F44, 0x1F48));
}

void func_001B11E0(void *p) {
    memset(p, 0, 0x3EC);
}

extern u8 D_004BBA40[GAME(0x1F44, 0x1F48)];
extern u8 D_004B9AF0[GAME(0x1F44, 0x1F48)];
extern u8 D_004B7BA0[GAME(0x1F44, 0x1F48)];
extern u8 D_004A8180[8][GAME(0x1F44, 0x1F48)];
extern u8 D_004948D0[10][GAME(0x1F44, 0x1F48)];
extern u8 D_0048FDB0[6][0xC84];
extern u8 D_0048E620[6][0x3EC];
extern u8 D_0048C030[0x3E];

void func_001B11F0(void) {
    s32 i;

    func_001B11D0(D_004BBA40);
    func_001B11D0(D_004B9AF0);
    func_001B11D0(D_004B7BA0);
    for (i = 0; i < 8; i++) {
        func_001B11D0(D_004A8180[i]);
    }
    for (i = 0; i < 10; i++) {
        func_001B11D0(D_004948D0[i]);
    }
    for (i = 0; i < 6; i++) {
        func_001B11C0(D_0048FDB0[i]);
    }
    for (i = 0; i < 6; i++) {
        func_001B11E0(D_0048E620[i]);
    }
    for (i = GAME(0x3D, 0x41); i >= 0; i--) {
        D_0048C030[i] = 0xFF;
    }
}

/* 0x480 blocks of 0x190 bytes, handed out from a stack of pointers. */
extern u8 D_004CA110[0x480][0x190];
extern u8 *D_004BEEF0[];        /* the stack's end (it grows down) */
extern u8 **D_0023BE20;         /* top */
extern s16 D_0023BE24;          /* free */

void func_001B0230(void) {
    u8 *p;
    s16 i;

    memset(D_004CA110, 0, sizeof(D_004CA110));
    p = D_004CA110[0x47F];
    D_0023BE20 = D_004BEEF0;
    for (i = 0; i < 0x480; i++) {
        *--D_0023BE20 = p;
        p -= 0x190;
    }
    D_0023BE24 = 0x480;
}

/* A free 0x190-byte block from the stack (NULL: none left). */
u8 *func_001B0330(void) {
    u8 *p;

    if (D_0023BE24 == 0) {
        return NULL;
    }
    p = *D_0023BE20;
    *D_0023BE20 = NULL;
    D_0023BE20++;
    D_0023BE24--;
    return p;
}

extern u8 D_004BDA90[0x258];

void func_001B02B0(void) {
    s16 i;

    for (i = 0; i < 0x258; i++) {
        memset((u8 *)D_004BEEF0 + i * 0x4C, 0, 0x4C);
        D_004BDA90[i] = 0;
    }
}

/* A free material id (0 if none). */
u16 func_001B0400(void) {
    u16 i;

    for (i = 0; i < 0x258; i++) {
        if (D_004BDA90[i] == 0) {
            D_004BDA90[i] = 1;
            return i;
        }
    }
    return 0;
}

extern u8 D_0048AC10[GAME(0x1254, 0x1324)];

void func_001AE6D0(void) {
    memset(&D_0048BF60, 0, sizeof(D_0048BF60));
    memset(D_0048AC10, 0, sizeof(D_0048AC10));
}

/* Left empty in the release (it took arguments). */
void func_001B69A0(void) {
}

void func_001AE7F0(void) {
    D_00306590.unkD = 1;
}

/* Left empty in the release. */
void func_001CF590(void) {
}

extern s16 D_0048B9BC[];
extern s16 D_0048B9BE[];
extern u8 D_0048B9C0[];
extern u8 D_0048A810[GAME(0x400, 0x600)];
F2_ONLY(extern s16 F2_D_00490C1E[];)     /* (one more, and all of them closer) */
F2_ONLY(extern s16 F2_D_00490C20[];)
F2_ONLY(extern s16 F2_D_00490C22[];)

void func_001B1DE0(void) {
#ifdef VERSION_F2
    F2_D_00490C1E[0] = 0;
    F2_D_00490C20[0] = 0;
    F2_D_00490C22[0] = 0;
#else
    D_0048B9BC[0] = 0;
    D_0048B9BE[0] = 0;
#endif
    memset(D_0048B9C0, 0, 4);
    memset(D_0048A810, 0xFF, sizeof(D_0048A810));
}

extern s16 D_0048B9B8[];
extern s16 D_0048B9BA[];

void func_001B1E30(void) {
#ifdef VERSION_F2
    F2_D_00490C1E[0] = 0;
    F2_D_00490C20[0] = 0;
    F2_D_00490C22[0] = 0;
    D_0048B9B8[0] = 0;
#else
    D_0048B9BC[0] = 0;
    D_0048B9BE[0] = 0;
    D_0048B9B8[0] = 0;
    D_0048B9BA[0] = 0;
#endif
    memset(D_0048A810, 0xFF, sizeof(D_0048A810));
}

/* Freeing a model. */
#include "model.h"

extern s32 D_0053AA10[0x2BC];   /* packet groups in use (-1: free) */
extern s32 D_0053A910[0x40];    /* memory handles in use (-1: free) */
extern s32 D_004BDCF0[0x480];   /* blocks that aren't the pool's */

/* Note a packet group as in use (in the first free entry). */
void func_001B00D0(s32 group) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 0x2BC; i++, p++) {
        if (*p == -1) {
            *p = group;
            return;
        }
    }
}

void func_001B0120(s32 group) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 0x2BC; i++, p++) {
        if (*p == group) {
            *p = -1;
        }
    }
}

/* Note a memory handle as in use (in the first free entry). */
void func_001B01A0(s32 handle) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 0x40; i++, p++) {
        if (*p == -1) {
            *p = handle;
            return;
        }
    }
}

void func_001B01F0(s32 handle) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 0x40; i++, p++) {
        if (*p == handle) {
            *p = -1;
        }
    }
}

static s32 func_001B0370(u8 *block) {
    s32 *p = D_004BDCF0;
    s32 i;

    for (i = 0; i < 0x480; i++, p++) {
        if (*p == (s32)block) {
            return 1;
        }
    }
    return 0;
}

/* Gives a block back to the pool. */
void func_001B03B0(u8 *block) {
    if (func_001B0370(block) != 1) {
        D_0023BE24++;
        *--D_0023BE20 = block;
        memset(block, 0, 0x190);
    }
}

void func_001B0A70(Slot1468 *m) {
    u32 *p;
    s32 i;
    u32 *q;
    s32 k;

    for (i = 0, p = m->unk0; i < m->nblocks; i++, p++) {
        func_001B03B0((u8 *)*p);
        *p = 0;
    }
    m->unk0 = NULL;
    q = m->unk4;
    if (q != NULL && m->unk81C != 1) {
        for (k = 0; k < m->nblocks; k++, q++) {
            if (*q != 0) {
                func_001B03B0((u8 *)*q);
            }
            *q = 0;
        }
    }
    m->unk4 = NULL;
    m->nblocks = 0;
}

void func_001B0B30(Slot1468 *m) {
    s32 i;

    for (i = 0; i < m->nids; i++) {
        D_004BDA90[m->ids[i]] = 0;
        memset((u8 *)D_004BEEF0 + m->ids[i] * 0x4C, 0, 0x4C);
        m->ids[i] = 0;
    }
    m->nids = 0;
}


void func_001B1BF0(u8 *buf) {
    GameWork *w = &D_0029B140;
    s32 i;

    for (i = 0; i < 100; i++) {
        if (w->bufs[i] == buf) {
            break;
        }
    }
    if (i != 100) {
        if (w->counts[i] != 0) {
            memset(w->bufs[i], 0, w->counts[i] * 0x98);
            w->owner[i] = 0;
        }
    }
}

/* The part buffers after the last one in use handed back. */
void func_001B1C90(void) {
    GameWork *w = &D_0029B140;
    s32 i;
    s32 n;

    for (i = 99; i >= 0; i--) {
        if (w->owner[i] != 0) {
            break;
        }
    }
    if (i >= 0) {
        for (i++; i < 100; i++) {
            if ((n = w->counts[i]) != 0) {
                w->bufs[i] = NULL;
                w->counts[i] = 0;
                w->used -= (s16)n;
                w->nbufs--;
            }
        }
    }
}

s32 func_0018BF70(u32 n);
s32 func_00191F50(s32 handle);

void func_001B0450(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * 0x98;
        g = *(s32 *)(m->buf + off);
        if (g != -1 && g != 0) {
            func_0018BF70(g);
            func_001B0120(*(s32 *)(m->buf + off));
            *(s32 *)(m->buf + off) = 0;
        }
    }
    func_001B0B30(m);
    func_001B0A70(m);
    if (m->unk80C != 0) {
        func_00191F50(m->unk80C);
        func_001B01F0(m->unk80C);
        m->unk80C = 0;
    }
    func_001B1BF0(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

/* A model's parts let go, keeping its buffer and blocks. */
void func_001B0540(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * 0x98;
        g = *(s32 *)(m->buf + off);
        if (g != -1 && g != 0) {
            func_0018BF70(g);
            func_001B0120(*(s32 *)(m->buf + off));
            *(s32 *)(m->buf + off) = 0;
        }
    }
    func_001B0B30(m);
    if (m->unk80C != 0) {
        func_00191F50(m->unk80C);
        func_001B01F0(m->unk80C);
        m->unk80C = 0;
    }
    m->nparts = 0;
}

void func_001B08C0(Slot1468 *m) {
    s32 i;
    s32 g;
    s32 off;

    if (m->buf == NULL) {
        return;
    }
    for (i = 0; i < m->nparts; i++) {
        off = i * 0x98;
        g = *(s32 *)(m->buf + off);
        if (g != -1 && g != 0) {
            func_0018BF70(g);
            func_001B0120(*(s32 *)(m->buf + off));
            *(s32 *)(m->buf + off) = 0;
        }
    }
    func_001B0B30(m);
    func_001B1BF0(m->buf);
    m->buf = NULL;
    m->nparts = 0;
}

s32 func_001D2870(Slot1468 *m);

/* A model's parts let go, their packet groups too unless func_001D2870 says they're kept
   (then 1 is returned, also when there were no parts). */
s32 func_001B0620(Slot1468 *m) {
    s32 i;
    s32 kept;
    s32 off;
    s32 g;

    if (m->buf == NULL) {
        return 1;
    }
    kept = func_001D2870(m) == 1;
    for (i = 0; i < m->nparts; i++) {
        off = i * 0x98;
        g = *(s32 *)(m->buf + off);
        if (g != -1 && g != 0) {
            if (!kept) {
                func_0018BF70(g);
                func_001B0120(*(s32 *)(m->buf + off));
            }
            *(s32 *)(m->buf + off) = 0;
        }
    }
    if (m->unk80C != 0) {
        func_00191F50(m->unk80C);
        func_001B01F0(m->unk80C);
        m->unk80C = 0;
    }
    func_001B1BF0(m->buf);
    m->buf = NULL;
    m->nparts = 0;
    return kept;
}

s32 func_001D3470(Slot1468 *m);

/* An NPC's model let go: as func_001B0620 and func_001B0730, with func_001D3470 telling
   whether its packet groups are kept. */
void func_001B0780(Slot1468 *m) {
    s32 i;
    s32 kept;
    s32 off;
    s32 g;

    if (m->buf == NULL) {
        kept = 1;
    } else {
        if (func_001D3470(m) == 1) {
            kept = 1;
        } else {
            kept = 0;
        }
        for (i = 0; i < m->nparts; i++) {
            off = i * 0x98;
            g = *(s32 *)(m->buf + off);
            if (g != -1 && g != 0) {
                if (kept == 0) {
                    func_0018BF70(g);
                    func_001B0120(*(s32 *)(m->buf + off));
                }
                *(s32 *)(m->buf + off) = 0;
            }
        }
        if (m->unk80C != 0) {
            func_00191F50(m->unk80C);
            func_001B01F0(m->unk80C);
            m->unk80C = 0;
        }
        func_001B1BF0(m->buf);
        m->buf = NULL;
        m->nparts = 0;
    }
    if (kept != 1) {
        func_001B0B30(m);
    }
    func_001B0A70(m);
}

/* A thing's model let go (its ids kept when the parts were). */
void func_001B0730(Slot1468 *m) {
    if (func_001B0620(m) != 1) {
        func_001B0B30(m);
    }
    func_001B0A70(m);
}

/* What a character holds: frees its model when there's one. */
void func_001B1320(s8 *held) {
    if (*held != 0) {
        func_001B08C0((Slot1468 *)(held + 4));
    }
    *held = 0;
}

/* Motion sets: per character D_004A8180[8], the player's D_004B9AF0 and the shared D_004B7BA0. */
#include "motion.h"

s32 func_00191F70(s32 handle);

/* Frees anims first..first+n-1. */
void func_001B0BE0(u16 *anims, s32 first, s32 n) {
    s32 end = first + n;

    for (; first < end; first++) {
        if (anims[first] != 0) {
            func_00191F70(anims[first]);
            anims[first] = 0;
        }
    }
}

/* A motion set (0x1F44 bytes), let go: its 2000 anims freed and its table cleared. */
void func_001B0C60(u8 *set) {
    func_001B0BE0((u16 *)(set + 4), 0, 2000);
    memset(set + 0xFA4, 0, 0xFA0);
#ifdef VERSION_F2
    set[0] = set[1] = *(u16 *)(set + 0x1F44) = *(u16 *)(set + 0x1F46) = 0;
#else
    set[1] = 0;
    set[0] = 0;
#endif
}

void func_001B0C50(u16 *anims) {
    func_001B0BE0(anims, 0, 0x640);
}

void func_001B0CB0(u16 *anims) {
    func_001B0BE0(anims, 0, 500);
}

extern MotionRange D_00216910[];

void func_001B0CC0(MotionSet *set, u8 mode) {
    memset(&set->index[D_00216910[mode].index], 0, D_00216910[mode].nindex * 2);
    func_001B0BE0(set->anims, D_00216910[mode].anim, D_00216910[mode].nanim);
}

F2_ONLY(void F2_func_001B1960(u8 *set, s32 mode);)

void func_001B0D50(u8 mode) {
#ifdef VERSION_F2
    F2_func_001B1960(D_004B9AF0, mode);
    F2_func_001B1960(D_004B7BA0, mode);
#else
    MotionSet *set;
    s32 i;

    func_001B0CC0((MotionSet *)D_004B9AF0, mode);
    func_001B0CC0((MotionSet *)D_004B7BA0, mode);
    for (i = 0; i < 8; i++) {
        set = (MotionSet *)D_004A8180[i];
        func_001B0CC0(set, mode);
        if (mode == 1) {
            func_001B0CC0(set, 0);
        }
    }
#endif
}

void func_001B0E90(void) {
    func_001B0D50(0);
    D_0048BF60.unk3F = 0;
}

void func_001B0EC0(void) {
    func_001B0D50(1);
    F1_ONLY(func_001B0D50(2);)
}

/* Every motion set let go and emptied. */
void func_001B0EF0(void) {
    u32 i;
    MotionSet *set;

    func_001B0E90();
    func_001B0EC0();
    ((MotionSet *)D_004B7BA0)->per = 0;
    ((MotionSet *)D_004B7BA0)->count = 0;
    ((MotionSet *)D_004B9AF0)->per = 0;
    ((MotionSet *)D_004B9AF0)->count = 0;
    for (i = 0; i < 8; i++) {
        set = (MotionSet *)D_004A8180[i];
        set->count = 0;
        set->per = 0;
    }
}

s32 func_001A2800(void *p);
void *func_001A2900(void *p, u32 n);
void *func_001A29D0(void *p, u32 n);
s32 func_001D0460(s32 n);
s32 func_001D04D0(s32 id);
s32 func_001D0540(s16 *tex, s32 n);

/* The model's materials, each given a material id; their textures by the model's own texture list
   (tex) or by number from the texture base (D_0023A0C4), else texture 0xFF0. */
void func_001D5700(Slot1468 *m, void *model, s16 *tex) {
    FileMaterial *fm;
    Material *mt;
    u16 *id;
    s32 i;

    m->nids = func_001A2800(model);
    for (i = 0; i < m->nids; i++) {
        fm = func_001A2900(model, i);
        id = &m->ids[i];
        *id = func_001B0400();
        mt = (Material *)((u8 *)D_004BEEF0 + *id * 0x4C);
        if (fm->textured != 0) {
            s32 n = *(s32 *)func_001A29D0(model, fm->tex);

            if (tex == NULL) {
                mt->tex = func_001D0460(n);
                if (mt->tex == 0) {
                    mt->tex = func_001D04D0(0xFF0);
                }
            } else {
                mt->tex = func_001D0540(tex, n);
            }
            mt->col2[0] = fm->col2[0];
            mt->col2[1] = fm->col2[1];
            mt->col2[2] = fm->col2[2];
            mt->col2[3] = fm->col2[3];
            mt->col1[0] = fm->col1[0];
            mt->col1[1] = fm->col1[1];
            mt->col1[2] = fm->col1[2];
            mt->col1[3] = fm->col1[3];
            mt->col3[0] = fm->col3[0];
            mt->col3[1] = fm->col3[1];
            mt->col3[2] = fm->col3[2];
            mt->col3[3] = fm->col3[3];
            mt->unk34[3] = 0;
            mt->unk34[2] = 0;
            mt->unk34[1] = 0;
            mt->unk34[0] = 0;
            mt->power = fm->power;
        } else {
            mt->col2[0] = fm->col2[0];
            mt->col2[1] = fm->col2[1];
            mt->col2[2] = fm->col2[2];
            mt->col2[3] = fm->col2[3];
            mt->col1[0] = fm->col1[0];
            mt->col1[1] = fm->col1[1];
            mt->col1[2] = fm->col1[2];
            mt->col1[3] = fm->col1[3];
            mt->col3[0] = fm->col3[0];
            mt->col3[1] = fm->col3[1];
            mt->col3[2] = fm->col3[2];
            mt->col3[3] = fm->col3[3];
            mt->unk34[3] = 0;
            mt->unk34[2] = 0;
            mt->unk34[1] = 0;
            mt->unk34[0] = 0;
            mt->power = fm->power;
            mt->tex = 0;
        }
    }
}

extern u32 D_00218E30[];        /* packet layouts, by mode */
s32 func_001A2700(void *p);
s32 func_001A2A00(void *p, u32 n);
s32 func_001A2A50(void *p, u32 n, s32 *out);
s32 func_001A25E0(u32 *out, void *p, u32 n);
s32 func_001A32E0(void *out, void *p, u32 n);
s32 func_001A2540(s16 *out, void *p, u32 n);
s32 func_00189790(void *mesh, u32 layout);
void func_001B00D0(s32 group);
void func_001D5B40(u32 *b, ModelPart *part);
s32 func_0018D680(u32 *mark);
void func_0018D6A0(u32 *mark);
void func_001AE9C0(s32 cmd, u32 arg);

/* The model's parts: their materials (state commands 0x3A on), lighting blocks and packets. */
void func_001D5920(Slot1468 *m, void *model, u8 mode);
#ifdef NON_MATCHING   /* one addu's operand order (the part's address in the material loop) */
void func_001D5920(Slot1468 *m, void *model, u8 mode) {
    u32 mark[2];
    u8 mesh[0x28];
    u32 light[0x14];
    s32 i;
    s32 j;
    u32 *layout;
    s32 off;

    m->nparts = func_001A2700(model);
    layout = &D_00218E30[mode];
    for (i = 0; i < m->nparts; i++) {
        off = i * sizeof(ModelPart);
        ((ModelPart *)(m->buf + off))->nmats = func_001A2A00(model, i);
        func_001A2A50(model, i, ((ModelPart *)(m->buf + off))->mats);
        for (j = 0; j < ((ModelPart *)(m->buf + off))->nmats; j++) {
            func_001AE9C0((j + 0x3A) & 0xFF,
                          (u32)((u8 *)D_004BEEF0 + m->ids[((ModelPart *)(m->buf + off))->mats[j]] * 0x4C));
        }
        if (func_001A25E0(light, model, i) >= 0) {
            func_001D5B40(light, (ModelPart *)(m->buf + off));
            ((ModelPart *)(m->buf + off))->lit = 1;
        } else {
            ((ModelPart *)(m->buf + off))->lit = 0;
        }
        func_0018D680(mark);
        if (func_001A32E0(mesh, model, i) != 0) {
            ((ModelPart *)(m->buf + off))->group = func_00189790(mesh, *layout);
            if (((ModelPart *)(m->buf + off))->group != 0) {
                func_001B00D0(((ModelPart *)(m->buf + off))->group);
            }
        } else {
            ((ModelPart *)(m->buf + off))->group = -1;
        }
        if (m->unk818 != NULL) {
            func_001A2540((s16 *)(m->unk818 + i * 0x42), model, i);
        }
        func_0018D6A0(mark);
    }
}
#endif

extern s32 D_0023A0D0[2];
extern s32 D_0023A0D8[2];
extern s32 D_0023A0E0[2];
extern s32 D_0023A0E8[2];
extern s32 D_0023A0F0[2];
extern u32 D_00218EC0[];
extern u32 D_00218EF0[];
extern u32 D_00218F10[];

/* A part's render block (a mesh's 0x48 bytes, func_001A25E0) as drawing state commands. */
void func_001D5B40(u32 *b, ModelPart *part) {
    func_001AE9C0(0x15, D_0023A0D0[b[1]]);
    if (D_0023A0D0[b[1]] == 2) {
        func_001AE9C0(2, D_00218EF0[b[2]]);
        part->unk8D = 0;
        part->unk90 = b[5];
    } else {
        func_001AE9C0(2, 0);
        part->unk90 = 0;
        if (b[2] & 1) {
            part->unk8D = 1;
        } else {
            part->unk8D = 0;
        }
    }
    func_001AE9C0(0x12, D_0023A0D8[b[8]]);
    func_001AE9C0(1, D_00218EC0[b[5]]);
    func_001AE9C0(0x66, D_0023A0E0[b[9]]);
    func_001AE9C0(0x62, D_0023A0E8[b[7]]);
    func_001AE9C0(0xC, D_0023A0F0[b[4]]);
    func_001AE9C0(0, D_00218F10[b[3]]);
    switch (b[10]) {
    case 6:
        func_001AE9C0(0x5D, 0x06000000);
        break;
    case 5:
        func_001AE9C0(0x5D, 0x05000000);
        break;
    default:
    case 0:
        func_001AE9C0(0x5D, 0);
        break;
    }
    part->unk89 = b[11];
    part->unk8A = b[12];
    part->unk8B = b[13];
    part->unk8C = (s32)b[16] >> 16;
    part->unk8F = b[15];
}

s32 func_001D2C60(u16 anim);

/* The six enemy motion buffers let go (their anims freed unless one is still in use), and
   every type's buffer forgotten. */
void func_001B0FB0(void) {
    s32 i;
    s32 j;
    u8 *a;
    u8 *b;

    for (i = 0; i < 6; i++) {
        j = 0;
        a = D_0048FDB0[i];
        for (; j < 0x640; j++) {
            if (func_001D2C60(((u16 *)a)[j + 2]) == 1) {
                break;
            }
        }
        if (j == 0x640) {
            func_001B0C50((u16 *)(a + 4));
        } else {
            memset(a + 4, 0, 0xC80);
        }
        a[0] = 0;
        a[1] = 0;
        b = D_0048E620[i];
        func_001B0CB0((u16 *)(b + 4));
        b[0] = 0;
        b[1] = 0;
    }
    for (i = GAME(0x3D, 0x41); i >= 0; i--) {
        D_0048C030[i] = 0xFF;
    }
}

void func_001B0C60(u8 *set);
void func_001B19F0(void);
s32 func_0018BF70(u32 n);
s32 func_00191F50(s32 handle);
s32 func_00191F70(s32 handle);

/* The end of a game: every packet group, drawing buffer and material is let go. */
void func_001B0990(void) {
    s32 *p = D_0053AA10;
    s32 i;

    for (i = 0; i < 0x2BC; i++) {
        if (*p != -1 && *p != 0) {
            func_0018BF70(*p);
            *p = -1;
        }
        p++;
    }
    func_001B02B0();
    func_001B0230();
    func_001B19F0();
}

/* And every motion handle. */
void func_001B0A10(void) {
    s32 *p = D_0053A910;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        if (*p != -1) {
            func_00191F50(*p);
            *p = -1;
        }
        p++;
    }
}

extern u8 D_004BBA40[];
extern u8 D_004948D0[0xA][GAME(0x1F44, 0x1F48)];

/* The players' common motions let go, */
void func_001B0E00(void) {
    func_001B0C60(D_004BBA40);
    func_001B0C60(D_004B9AF0);
    func_001B0C60(D_004B7BA0);
    D_0048BF60.unk3F = 0;
}

/* each character's, */
void func_001B0E40(void) {
    s32 i;

#ifdef VERSION_F2
    func_001B0C60(D_004BBA40);
    func_001B0C60(D_004B9AF0);
    func_001B0C60(D_004B7BA0);
#endif
    for (i = 0; i < 8; i++) {
        func_001B0C60(D_004A8180[i]);
    }
    F2_ONLY(D_0048BF60.unk3F = 0;)
}

/* the partners', */
void func_001B0F60(void) {
    s32 i;

    for (i = 0; i < 0xA; i++) {
        func_001B0C60(D_004948D0[i]);
    }
}

extern u8 *D_00360104[];        /* [0]: 16 objects of 0x11A0 bytes */
extern u8 D_0048D990[];         /* three motion buffers: two flags, then the motions */
extern u8 D_0048CD00[];
extern u8 D_0048C070[];

/* and the room's. */
void func_001B10C0(void) {
    s32 i;
    u8 *o;
    u16 h;

    if (D_0048BF60.unk28 != 0) {
        o = D_00360104[0];
        if (o != NULL) {
            for (i = 0; i < 0x10; i++) {
                if ((h = *(u16 *)(o + 0x1170)) != 0) {
                    func_00191F70(h);
                }
                o += 0x11A0;
            }
        }
        func_001B0C50((u16 *)(D_0048D990 + 4));
        D_0048D990[0] = 0;
        D_0048D990[1] = 0;
        func_001B0C50((u16 *)(D_0048CD00 + 4));
        D_0048CD00[0] = 0;
        D_0048CD00[1] = 0;
        func_001B0C50((u16 *)(D_0048C070 + 4));
        D_0048C070[0] = 0;
        D_0048C070[1] = 0;
    }
}

void func_001B1180(void) {
    F1_ONLY(func_001B0E00();)
    func_001B0E40();
    func_001B0F60();
    func_001B0FB0();
    func_001B10C0();
}

extern u8 D_003065A3[];         /* (Options) the block D_0029B140 is in use */

void func_001AEA90(u32 *mark);

void func_001B19F0(void) {
    if (D_003065A3[0] != 0) {
        func_001AEA90((u32 *)&D_0029B140);
        memset(&D_0029B140, 0, 0x33C);
        D_003065A3[0] = 0;
    }
}

s32 func_001A8AD0(s32 id, s32 slot);
void func_001AC210(void);
void func_001AD470(void);
void func_001B2CC0(void);
void func_001B9240(void);
void func_001B9E90(void);
void func_001BA870(void);
void func_001CFC50(void);
void func_001D29A0(void);
void func_003419C0(void);
void func_00347950(void);
void func_00548CD0(void);
void func_005BA2B0(void);
void func_005BB110(s32 kind, s32 group);

/* Everything a game loaded is let go (and what the overlays 2, the game, and 3, the network, hold). */
#define LET_GO() \
    if (func_001A8AD0(2, 0) != 0) { \
        func_005BB110(2, -1); \
        func_001D29A0(); \
    } \
    func_001CFC50(); \
    func_001B0990(); \
    func_001B1180(); \
    func_001B0A10(); \
    if (func_001A8AD0(2, 0) != 0) { \
        func_005BA2B0(); \
    } \
    F1_ONLY(if (func_001A8AD0(3, 0) != 0) { func_00548CD0(); })

/* The sound, the textures and the fades. */
void func_001AE560(void) {
    func_001AC210();
    func_001AD470();
    func_003419C0();
    func_001CFC50();
    func_001B9240();
    func_001B9E90();
    func_00347950();
    func_001B2CC0();
    func_001BA870();
}

/* Back to the title, offline. */
void func_001AE4C0(void) {
    LET_GO();
    func_001AE560();
}

/* The same online (the options that func_001B9240 resets are kept). */
void func_001AE600(void) {
    LET_GO();
    func_001AC210();
    func_001AD470();
    func_003419C0();
    func_001CFC50();
    func_001B9E90();
    func_00347950();
    func_001B2CC0();
    func_001BA870();
}

void func_001AE7E0(void) {
    D_00306590.unkD = 0;
}

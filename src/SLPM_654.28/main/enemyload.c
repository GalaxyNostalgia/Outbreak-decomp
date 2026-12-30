#include "common.h"
#include "options.h"
#include "game.h"
#include "model.h"
#include "enemy.h"

/* The enemy (and NPC) models, textures and motions: slots shared by every object of a kind and
   counted, loaded by the type's needs (func_001D2DC0) and released when nothing holds them. */

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *dst, const void *src, u32 n);
char *strrchr(const char *s, s32 c);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
u32 strlen(const char *s);
s32 sprintf(char *dst, const char *fmt, ...);
extern s32 D_0023A0C4;      /* texture id base for the next loads */
extern u8 *D_0023BC7C;      /* the load buffer */
extern u8 *D_0023BC80;
extern Slot1468 *D_0023BC84;

void func_001D1750(GameWork *w);
#ifdef NON_MATCHING   /* the second loop's registers differ */
void func_001D1750(GameWork *w) {
    s32 i;
    EnemyModel *ref;
    EnemyTex *info;
    Slot1468 *slot;
    u8 *buf;
    s32 j;
    EnemyMotionSlot *b;

    memset(D_00321450, 0, sizeof(D_00321450));
    memset(D_00321390, 0, sizeof(D_00321390));
    ref = D_00321390;
    info = D_00321450;
    i = 0;
    D_0023BC84 = (Slot1468 *)w->unk14;
    slot = D_0023BC84;
    buf = (u8 *)(w->unk14 + 0x14680);
    do {
        memset(ref, 0, sizeof(EnemyModel));
        memset(slot, 0, sizeof(Slot1468));
        slot->unk0 = (u32 *)slot->unk820;
        slot->unk4 = (u32 *)slot->unkA20;
        slot->unk818 = slot->unkC20;
        slot->buf = buf;
        ref->index = i;
        buf += 0x1300;
        ref->model = slot;
        info->index = i;
        for (j = 0; j < 6; j++) {
            info->tex[j] = -1;
        }
        i++;
        ref++;
        slot++;
        info++;
    } while (i < 0x10);
    memset(D_00321350, 0, sizeof(D_00321350));
    b = D_00321350;
    i = 0;
    buf = (u8 *)(w->unk14 + 0x27680);
    do {
        b->buf = (EnemyMotions *)buf;
        memset(b->buf, 0, 0x1000);
        b->index = i;
        buf += 0x1000;
        i++;
        b++;
    } while (i < 4);
}
#endif

/* Texture slots. */

static EnemyTex *func_001D18E0(s32 mode) {
    EnemyTex *t;
    s32 i;

    for (t = D_00321450, i = 0; i < 0x10; i++, t++) {
        if (t->refs == 0) {
            return t;
        }
    }
    return NULL;
}

void func_001D1C30(s16 *tex);

void func_001D1930(EnemyTex *t) {
    if (--t->refs == 0) {
        t->group = 0;
        t->flags = 0;
        func_001D1C30(t->tex);
    }
}

static EnemyTex *func_001D1970(u8 group, u16 id) {
    EnemyTex *t;
    s32 i;

    for (t = D_00321450, i = 0; i < 0x10; i++, t++) {
        if (t->group == group && t->refs != 0 && t->id == id) {
            return t;
        }
    }
    return NULL;
}

void func_001D1C90(u8 group, u16 id, s16 *tex);

/* The texture slot of id (loaded when new): its index, -1 when all are taken. */
s32 func_001D19E0(u8 group, u16 id, s32 mode) {
    EnemyTex *t;

    if ((t = func_001D1970(group, id)) != NULL) {
        t->flags = mode | (t->flags & ~mode);
        t->refs++;
        return t->index;
    }
    t = func_001D18E0(mode);
    if (t == NULL) {
        return -1;
    }
    t->id = id;
    t->refs = 1;
    t->flags = mode;
    t->group = group;
    func_001D1C90(group, id & 0x7FFF, t->tex);
    return t->index;
}

/* Lets go of a texture slot for mode. */
void func_001D1A90(s32 mode, u8 group, u16 id) {
    EnemyTex *t = func_001D1970(group, id);

    if (t == NULL) {
        return;
    }
    if (mode == 1 && ((t->flags & 2) || (t->flags & 4))) {
        t->refs--;
        t->flags &= ~mode;
        return;
    }
    if (mode == 4 && (t->flags & 2)) {
        t->refs--;
        t->flags &= ~mode;
        return;
    }
    if (t->flags & 4) {
        t->refs = 1;
    }
    func_001D1930(t);
}

/* Lets go of every texture slot of group (-1: all) for mode. */
void func_001D1B60(s32 mode, s32 group) {
    EnemyTex *t;
    s32 i;

    for (t = D_00321450, i = 0; i < 0x10; i++, t++) {
        if (t->refs != 0 && (group == -1 || t->group == group)) {
            t->flags &= ~mode;
            if (t->flags == 0) {
                t->refs = 1;
                func_001D1930(t);
            } else {
                t->refs--;
                if (t->refs == 0) {
                    t->refs = 1;
                }
            }
        }
    }
}

void func_001D0300(s32 first, s32 n);

extern s32 D_00218DA0[][2];         /* texture ranges: first, count */

/* func_001D0300 on texture range i. */
void func_001D03A0(s32 i) {
    func_001D0300(D_00218DA0[i][0], D_00218DA0[i][1]);
}

void func_001D1C30(s16 *tex) {
    s32 i;

    for (i = 0; i < 6; tex++, i++) {
        if (*tex == -1) {
            return;
        }
        func_001D0300(*tex, 1);
    }
}

char *func_001D0960(s32 id, u32 arg, s32 kind, s32 alt);
void func_001A9FF0(const char *name, s16 *tex, s32 base, s32 a);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 unused);
s32 func_001D0020(const char *name, s32 id, s32 mode);
extern char D_00238090[];   /* ".tm2" */
extern char D_00238138[];   /* "EM\\%s" */
extern char D_00238140[];   /* "NPC\\%s" */

/* Loads a model's textures (up to 7 from its list file; from the archive in the release). */
#ifdef NON_MATCHING   /* first draft (registers) */
void func_001D1C90(u8 group, u16 id, s16 *tex) {
    char line[0x100];
    char path[0x100];
    char dir[0x100];
    char *list;
    char *p;
    char *q;
    char *s;
    s32 base;
    s32 size;
    s32 pos;
    s32 n;

    *tex = -1;
    base = D_0023A0C4;
    list = func_001D0960(base, id, 0, 0);
    if (list == NULL) {
        return;
    }
    if (D_00306590.unk17 != 0) {
        p = strrchr(list, '\\');
        if (p != NULL) {
            p++;
        }
        q = p;
        if (*p == 'H') {
            q = p + 1;
        }
        if (*q == 'E') {
            sprintf(path, D_00238138, p);
        } else {
            sprintf(path, D_00238140, p);
        }
        q = strrchr(path, '.');
        if (q != NULL) {
            *q = 0;
        }
        func_001A9FF0(path, tex, base, 0);
        return;
    }
    strcpy(dir, list);
    strrchr(dir, '\\')[1] = 0;
    s = (char *)D_0023BC80;
    size = func_001CFBB0(list, s, 1, 0);
    if (size <= 0) {
        return;
    }
    pos = 0;
    n = 0;
    do {
        strcpy(path, dir);
        p = line;
        while (*s != '\n' && *s != 0) {
            pos++;
            *p = *s;
            s++;
            p++;
            if (pos >= size) {
                goto end;
            }
        }
        *p = 0;
        s++;
        pos++;
        q = strrchr(line, '.');
        if (q != NULL || (q = strrchr(line, ',')) != NULL) {
            *q = 0;
        }
        if (strlen(line) == 0) {
            break;
        }
        q = strrchr(line, '/');
        if (q != NULL) {
            strcat(path, q + 1);
        } else {
            strcat(path, line);
        }
        strcat(path, D_00238090);
        n++;
        *tex = func_001D0020(path, base, 4);
        tex++;
    } while (n < 7);
end:
    if (n < 7) {
        *tex = -1;
    }
}
#endif

/* Model slots. */

static EnemyModel *func_001D2060(u8 group, u16 id);
void func_001D2010(EnemyModel *m);

/* Lets go of a model slot for mode. */
void func_001D1EF0(s32 mode, s32 group, s32 id) {
    EnemyModel *m = func_001D2060(group, id);

    if (m == NULL) {
        return;
    }
    if (mode == 1 && ((m->flags & 2) || (m->flags & 4))) {
        m->refs--;
        m->flags &= ~mode;
        return;
    }
    if (mode == 4 && (m->flags & 2)) {
        m->refs--;
        m->flags &= ~mode;
        return;
    }
    m->refs = 1;
    func_001D2010(m);
}

static EnemyModel *func_001D1FC0(s32 mode) {
    EnemyModel *m;
    s32 i;

    for (m = D_00321390, i = 0; i < 0x10; i++, m++) {
        if (m->refs == 0) {
            return m;
        }
    }
    return NULL;
}

void func_001B0540(Slot1468 *m);

void func_001D2010(EnemyModel *m) {
    if (--m->refs == 0) {
        func_001B0540(m->model);
        m->flags = 0;
        m->group = 0;
    }
}

static EnemyModel *func_001D2060(u8 group, u16 id) {
    EnemyModel *m;
    s32 i;

    for (m = D_00321390, i = 0; i < 0x10; i++, m++) {
        if (m->refs != 0 && m->group == group && m->id == id) {
            return m;
        }
    }
    return NULL;
}

/* Gives an object's model a copy of a slot's (only the parts with shared). */
void func_001D20D0(Slot1468 *src, Slot1468 *dst, s32 shared) {
    if (shared == 0) {
        memcpy(dst->unk0, src->unk0, 0x200);
        if (src->unk81C == 0) {
            memcpy(dst->unk4, src->unk4, 0x200);
        }
        memcpy(dst->ids, src->ids, 0x800);
        memcpy(dst->unk818, src->unk818, 0x840);
    }
    memcpy(dst->buf, src->buf, 0x1300);
    dst->unk80C = src->unk80C;
    dst->unk810 = src->unk810;
    dst->nparts = src->nparts;
    dst->nids = src->nids;
    dst->nblocks = src->nblocks;
    dst->unk81C = src->unk81C;
    src->unk80C = 0;
}

/* Lets go of every model slot of group (-1: all) for mode. */
void func_001D2190(s32 mode, s32 group) {
    EnemyModel *m;
    s32 i;

    for (m = D_00321390, i = 0; i < 0x10; i++, m++) {
        if (m->refs != 0 && (group == -1 || m->group == group)) {
            m->flags &= ~mode;
            if (m->flags == 0) {
                m->refs = 1;
                func_001D2010(m);
            } else {
                m->refs--;
                if (m->refs == 0) {
                    m->refs = 1;
                }
            }
        }
    }
}

void func_001D24E0(u16 id, Slot1468 *m, s16 *tex, u32 flags, s32 load, s32 shared, s32 group,
                   Slot1468 *owner);

/* Loads model id with textures tex (or takes the slots that have them) for owner (NULL: just
   keep them loaded); flags 0x80000000 the scenario holds them, 0x40000000 (2), else the room;
   0x20000000 the _N variant. */
s32 func_001D2260(Slot1468 *owner, u16 id, u16 texId, u32 flags, s32 shared);
#ifdef NON_MATCHING   /* first draft (registers) */
s32 func_001D2260(Slot1468 *owner, u16 id, u16 texId, u32 flags, s32 shared) {
    EnemyModel *m;
    EnemyTex *t;
    s16 *tex;
    s32 group = 0;
    s32 mode;
    s32 load;
    s32 alt;
    u16 n;
    s32 i;

    if (D_0023A0C4 >= 0x1200 && D_0023A0C4 < 0x1400) {
        group = 1;
    }
    if (D_0023A0C4 >= 0x1400 && D_0023A0C4 < 0x1800) {
        group = 2;
    }
    if (group == 0) {
        return 0;
    }
    if (flags & 0x80000000) {
        mode = 4;
    } else if (flags & 0x40000000) {
        mode = 2;
    } else {
        mode = 1;
    }
    alt = (flags & 0x20000000) != 0;
    load = 0;
    n = alt << 15;
    m = func_001D2060(group, id | n);
    if (m != NULL) {
        m->flags = mode | (m->flags & ~mode);
        if (owner != NULL) {
            m->refs++;
        }
    } else {
        load = 2;
        if (mode == 4 && owner != NULL) {
            return 0;
        }
        m = func_001D1FC0(mode);
        if (m == NULL) {
            return 0;
        }
        m->flags = mode;
        m->id = id | n;
        m->refs = 1;
        m->group = group;
    }
    if ((t = func_001D1970(group, texId | n)) == NULL) {
        load++;
        i = func_001D19E0(group, texId | n, mode);
        if (i == -1) {
            return 0;
        }
        tex = D_00321450[i].tex;
    } else {
        t->flags = mode | (t->flags & ~mode);
        if (owner != NULL) {
            t->refs++;
        }
        tex = t->tex;
    }
    if (group == 1) {
        alt = 0;
    }
    func_001D24E0(id, m->model, tex, flags & 0x1FFFFFFF, load | (alt << 7), shared, group, owner);
    if (owner != NULL) {
        func_001D20D0(m->model, owner, alt);
    }
    return 1;
}
#endif

/* The same, held by the scenario when it is for no object. */
void func_001D24C0(Slot1468 *owner, u16 id, u16 texId, u32 flags, s32 shared, s32 unused) {
    if (owner == NULL) {
        flags |= 0x80000000;
    }
    func_001D2260(owner, id, texId, flags, shared);
}

void func_001AA150(const char *name, Slot1468 *m, s16 *tex, s32 base, u32 flags, s32 load,
                   Slot1468 *owner);
void func_001D5700(Slot1468 *m, void *model, s16 *tex);
void func_001B1D30(Slot1468 *m);
void func_001D5920(Slot1468 *m, void *model, u8 mode);
void func_001D11E0(s32 id, Slot1468 *m, void *motion);
extern char D_00238098[];   /* ".AMO" */
extern char D_002380A0[];   /* ".AHI" */
extern char D_00238148[];   /* "_N.AMO" */

/* Loads a model (load & 0x7F >= 2: its mesh, then its skeleton when for an object; 0x80: the _N
   variant, without one). */
#ifdef NON_MATCHING   /* first draft (registers) */
void func_001D24E0(u16 id, Slot1468 *m, s16 *tex, u32 flags, s32 load, s32 shared, s32 group,
                   Slot1468 *owner) {
    char name[0x100];
    char *path;
    char *p;
    char *q;
    u8 *buf;
    s32 base = D_0023A0C4;
    s32 alt = (load & 0x80) != 0;

    path = func_001D0960(base, id, 1, 0);
    if (path == NULL) {
        return;
    }
    if (D_00306590.unk17 != 0) {
        p = strrchr(path, '\\');
        if (p != NULL) {
            p++;
        }
        q = p;
        if (*p == 'H') {
            q = p + 1;
        }
        if (*q == 'E') {
            sprintf(name, D_00238138, p);
        } else {
            sprintf(name, D_00238140, p);
        }
        if (alt != 1) {
            m->unk81C = shared;
        }
        func_001AA150(name, m, tex, base, flags, load, owner);
        return;
    }
    if ((load & 0x7F) < 2) {
        if (owner == NULL) {
            return;
        }
    } else {
        strcpy(name, path);
        if (alt == 0) {
            strcat(name, D_00238098);
        } else {
            strcat(name, D_00238148);
        }
        buf = D_0023BC7C;
        if (func_001CFBB0(name, buf, 1, 0) > 0) {
            func_001D5700(m, buf, tex);
            func_001B1D30(m);
            func_001D5920(m, buf, flags);
        }
    }
    if (owner != NULL && alt != 1) {
        strcpy(name, path);
        strcat(name, D_002380A0);
        buf = D_0023BC7C;
        if (func_001CFBB0(name, buf, 1, 0) > 0) {
            m->unk81C = shared;
            func_001D11E0(base, m, buf);
        }
    }
}
#endif

/* Whether two models share a part group. */
static s32 func_001D27B0(Slot1468 *a, Slot1468 *b) {
    u32 *p;
    u32 *q;
    s32 na;
    s32 nb;
    s32 i;
    s32 j;
    u32 *qs;

    p = (u32 *)a->buf;
    if (p == NULL) {
        return 0;
    }
    na = a->nparts;
    if (na <= 0) {
        return 0;
    }
    qs = (u32 *)b->buf;
    if (qs == NULL) {
        return 0;
    }
    nb = b->nparts;
    if (nb <= 0) {
        return 0;
    }
    for (i = 0; i < na; i++, p += 0x98 / 4) {
        if (*p != 0) {
            for (q = qs, j = 0; j < nb; j++, q += 0x98 / 4) {
                if (*q != 0 && *p == *q) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Whether a scenario model shares part groups with m. */
s32 func_001D2870(Slot1468 *m) {
    EnemyModel *e;
    s32 i;

    if (m == NULL) {
        return 0;
    }
    for (e = D_00321390, i = 0; i < 0x10; i++, e++) {
        if (e->refs != 0 && (e->flags & 4) && e->model != NULL && func_001D27B0(e->model, m) != 0) {
            return 1;
        }
    }
    return 0;
}

/* The same test as func_001D2870 (another caller's copy). */
s32 func_001D3470(Slot1468 *m) {
    EnemyModel *e;
    s32 i;

    if (m == NULL) {
        return 0;
    }
    for (e = D_00321390, i = 0; i < 0x10; i++, e++) {
        if (e->refs != 0 && (e->flags & 4) && e->model != NULL && func_001D27B0(e->model, m) != 0) {
            return 1;
        }
    }
    return 0;
}

/* Motion buffers. */

void func_001B0C50(u16 *anims);

void func_001D2900(u16 type, u16 kind) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && s->kind == kind && s->type == type) {
            func_001B0C50(s->buf->anims);
            memset(s->buf->anims, 0, sizeof(s->buf->anims));
            s->used = 0;
            s->unkA = 0;
            return;
        }
    }
}

void func_001D29A0(void) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0) {
            func_001D2900(s->type, s->kind);
        }
    }
}

static EnemyMotionSlot *func_001D2A00(void) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used == 0) {
            return s;
        }
    }
    return NULL;
}

static EnemyMotionSlot *func_001D2A50(u16 type, u16 kind) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && s->kind == kind && s->type == type) {
            return s;
        }
    }
    return NULL;
}

static EnemyMotionSlot *func_001D2AC0(u16 type, s32 kind) {
    EnemyMotionSlot *s;
    s32 i;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && s->type == type) {
            return s;
        }
    }
    return NULL;
}

/* A copy of type's motions. */
s32 func_001D2B20(EnemyMotions *dst, u16 type, s32 kind, s16 a) {
    EnemyMotionSlot *s = func_001D2AC0(type, kind);

    if (s == NULL) {
        return 0;
    }
    memcpy(dst, s->buf, sizeof(EnemyMotions));
    s->unkA = a;
    return 1;
}

void func_001D4B20(u16 *file, EnemyMotions *out, s32 size, s32 per, s32 base);
extern char D_00238150[];   /* "%se%02d_%03d.bin" */
extern char D_00238170[];   /* "..\\data\\rom\\motion\\enemy\\" */

/* Loads type's motion file kind into a free buffer. */
void func_001D2B90(u16 type, s16 sub, GAME_T(u8, u16) kind);
#ifdef NON_MATCHING   /* first draft (registers) */
void func_001D2B90(u16 type, s16 sub, GAME_T(u8, u16) kind) {
    char name[0x100];
    EnemyMotionSlot *s;
    s32 size;

    if (func_001D2A50(type, kind) != NULL) {
        return;
    }
    s = func_001D2A00();
    if (s == NULL) {
        return;
    }
    sprintf(name, D_00238150, D_00238170, type, kind);
    size = func_001CFBB0(name + 3, D_0023BC80, 1, 0);
    if (size > 0) {
        func_001D4B20((u16 *)D_0023BC80, s->buf, size, 200, 0);
        s->used = 1;
        s->sub = sub;
        s->type = type;
        s->kind = kind;
    }
}
#endif

/* Whether a motion handle is in a buffer. */
s32 func_001D2C60(u16 anim) {
    EnemyMotionSlot *s;
    EnemyMotions *b;
    s32 i;
    s32 j;

    for (s = D_00321350, i = 0; i < 4; i++, s++) {
        if (s->used != 0 && (b = s->buf) != NULL) {
            for (j = 0; j < 0x640; j++) {
                if (b->anims[j] != 0 && b->anims[j] == anim) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* What the scenario holds now: model kinds, texture kinds and motion buffers {type, kind}. */
void func_001D2CE0(u16 *models, u16 *texs, u16 *motions) {
    EnemyModel *m = D_00321390;
    EnemyTex *t = D_00321450;
    EnemyMotionSlot *s = D_00321350;
    s32 i;

    for (i = 0; i < 0x10; i++, m++, t++) {
        if (m->refs != 0 && m->group == 1 && (m->flags & 4)) {
            *models++ = m->id;
        }
        if (t->refs != 0 && t->group == 1 && (m->flags & 4)) {
            *texs++ = t->id;
        }
        if (i < 4) {
            if (s->used != 0) {
                motions[0] = s->type;
                motions[1] = s->kind;
                motions += 2;
            }
            s++;
        }
    }
}

void func_0018D730(void);
void func_001D0440(s32 base);
void func_001D3560(void);
extern u8 D_0048C030[];

/* Loads what the room's enemy groups need for the scenario and lets go of what they no longer
   do. */
void func_001D2DC0(void);
#ifdef NON_MATCHING   /* first draft (registers) */
void func_001D2DC0(void) {
    u16 models[0x10];
    u16 texs[0x10];
    u16 motions[4][2];
    ThingDef *defs;
    ThingDef *d;
    s32 g;
    s32 i;
    s32 j;
    s32 k;
    u16 type;
    u16 sub;

    memset(models, 0xFF, sizeof(models));
    memset(texs, 0xFF, sizeof(texs));
    memset(motions, 0xFF, sizeof(motions));
    func_001D2CE0(models, texs, (u16 *)motions);
    if (D_0048BF60.unk28 != 1) {
        for (g = 0; g < GAME(2, 3); g++) {
            if (D_0048AC10.type[g] == 0xFFFF) {
                continue;
            }
            for (i = 0; i < 0x20; i++) {
                k = D_0048A810.kinds[g][i];
                if (k == -1) {
                    continue;
                }
                d = &D_00357500[D_0048AC10.type[g]].defs[k];
                for (j = 0; j < 0x10; j++) {
                    if (d->model == models[j]) {
                        models[j] = 0xFFFF;
                        break;
                    }
                }
                for (j = 0; j < 0x10; j++) {
                    if (d->tex == texs[j]) {
                        texs[j] = 0xFFFF;
                        break;
                    }
                }
            }
        }
        for (g = 0; g < GAME(2, 3); g++) {
            type = D_0048AC10.type[g];
            if (type == 0xFFFF) {
                continue;
            }
            for (i = 0; i < 0x20; i++) {
                k = D_0048A810.models[g][i];
                if (k == -1) {
                    continue;
                }
                for (j = 0; j < 4; j++) {
                    if (type == motions[j][0] && (u16)k == motions[j][1]) {
                        motions[j][0] = 0xFFFF;
                        motions[j][1] = 0xFFFF;
                        break;
                    }
                }
            }
        }
    }
    for (j = 0; j < 0x10; j++) {
        if (models[j] != 0xFFFF) {
            func_001D1EF0(4, 1, models[j]);
        }
        if (texs[j] != 0xFFFF) {
            func_001D1A90(4, 1, texs[j]);
        }
    }
    for (j = 0; j < 4; j++) {
        if (motions[j][0] != 0xFFFF) {
            func_001D2900(motions[j][0], motions[j][1]);
            D_0048C030[motions[j][0]] = 0xFF;
        }
    }
    func_0018D730();
    if (D_0048BF60.unk28 != 1) {
        func_001D0440(0x1200);
        func_001D3560();
        for (g = 0; g < GAME(2, 3); g++) {
            type = D_0048AC10.type[g];
            if (type == 0xFFFF) {
                continue;
            }
            defs = D_00357500[type].defs;
            for (i = 0; i < 0x20; i++) {
                k = D_0048A810.kinds[g][i];
                if (k != -1) {
                    d = &defs[k];
                    func_001D2260(NULL, d->model, d->tex, 0x80000002, d->shared);
                }
            }
        }
        for (g = 0; g < GAME(2, 3); g++) {
            type = D_0048AC10.type[g];
            if (type == 0xFFFF) {
                continue;
            }
            sub = D_0048AC10.sub[g];
            for (i = 0; i < 0x20; i++) {
                k = D_0048A810.models[g][i];
                if (k != -1) {
                    func_001D2B90(type, sub, k);
                }
            }
        }
        func_0018D730();
    }
}
#endif


/* The scenario's NPC models (texture ids 0x1400..). */
void func_001D33D0(void) {
    NpcModel *m;
    s32 i;
    u16 id;
    u16 b;

    func_001D0440(0x1400);
    func_001D3560();
    for (i = 0, m = D_0048A010[D_00306590.unk1C]; i < 4; i++) {
        id = m->model;
        b = m->unk2;
        m++;
        if (id == 0xFFFF && b == 0) {
            continue;
        }
        if (id != 0xFFFF) {
            func_001D24C0(NULL, id, id, 3, 0, -1);
        }
    }
}

/* The NPC models and textures (group 2) held. */
void func_001D31F0(u16 *models, u16 *texs) {
    EnemyModel *m = D_00321390;
    EnemyTex *t = D_00321450;
    s32 i;

    for (i = 0; i < 0x10; i++, m++, t++) {
        if (m->refs != 0 && m->group == 2) {
            *models++ = m->id;
        }
        if (t->refs != 0 && t->group == 2) {
            *texs++ = t->id;
        }
    }
}

/* The NPC models and textures (group 2) no longer needed by the scenario's NPCs let go. */
void func_001D3270(void);
#ifdef NON_MATCHING   /* 0xFFFF loaded with dli where the original has ori, and the texture loop's address CSE differs */
void func_001D3270(void) {
    u16 models[0x10];
    u16 texs[0x10];
    NpcModel *m;
    s32 j;
    s32 i;
    s32 id;
    s32 b;
    EnemyTex *t;

    memset(models, 0xFF, sizeof(models));
    memset(texs, 0xFF, sizeof(texs));
    func_001D31F0(models, texs);
    for (i = 0, m = D_0048A010[D_00306590.unk22]; i < 4; i++) {
        id = m->model;
        b = m->unk2;
        m++;
        if (id == 0xFFFF && b == 0) {
            continue;
        }
        if (id != 0xFFFF) {
            for (j = 0; j < 0x10; j++) {
                if (id == models[j]) {
                    models[j] = 0xFFFF;
                }
                if (id == texs[j]) {
                    texs[j] = 0xFFFF;
                }
            }
        }
    }
    for (j = 0; j < 0x10; j++) {
        if (models[j] != 0xFFFF) {
            func_001D1EF0(4, 2, models[j]);
        }
        if (texs[j] != 0xFFFF) {
            if ((t = func_001D1970(2, texs[j])) != NULL) {
                t->refs = 1;
            }
            func_001D1A90(4, 2, texs[j]);
        }
    }
}
#endif

/* A model of enemy type n (kind 0) or NPC type n (kind 1, D_00357E60), variant sub, into slot
   (textures from 0x1200/0x1300 + slot * 4); shared models (D_0023BB98 not 1) get 0x80000000. */
extern ThingKind D_00357E60[];
extern s16 D_0023BB98;
extern Slot1468 D_0042A2C0[];
u8 *func_001B1AD0(s32 count, s32 owner);
void func_001B1BF0(u8 *buf);
void func_001D0440(s32 base);

void func_001D3AE0(u8 kind, u8 slot, u8 n, u8 sub, s32 shared);
#ifdef NON_MATCHING   /* first draft */
void func_001D3AE0(u8 kind, u8 slot, u8 n, u8 sub, s32 shared) {
    u32 flags = 0;
    ThingDef *list;
    ThingDef *e;
    Slot1468 *m;

    if (D_0023BB98 != 1 && shared != 0) {
        flags = 0x80000000;
    }
    if (kind != 1) {
        list = D_00357500[n].defs;
        func_001D0440(slot * 4 + 0x1200);
    } else {
        list = D_00357E60[n].defs;
        func_001D0440(slot * 4 + 0x1300);
        flags |= 0x20000000;
    }
    func_001D3560();
    m = &D_0042A2C0[slot];
    m->buf = func_001B1AD0(0x20, 9);
    e = &list[sub];
    m->unk0 = (u32 *)m->unk820;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (func_001D2260(m, e->model, e->tex, flags | 2, e->shared) == 0) {
        func_001B1BF0(m->buf);
        m->buf = NULL;
    }
}
#endif

/* A 500-anim motion bank (an enemy type's extra motions). */
typedef struct {
    u8 count;
    u8 per;
    u8 unk2;            /* 0x2: 2 once loaded */
    u8 unk3;
    u16 anims[500];
} EnemyMotions500;      /* 0x3EC */

void func_001D4B50(u16 *file, EnemyMotions500 *out, s32 size) {
    func_001D4B20(file, (EnemyMotions *)out, size, 500, 0);
    out->unk2 = 2;
}

extern u8 D_0048C030[];             /* by enemy type: its motion bank (0xFF: none) */
extern EnemyMotions D_0048FDB0[6];
extern EnemyMotions500 D_0048E620[6];
extern char *D_00358050[];          /* motion files by def unk2 */
extern char *D_00358110[];          /* extra motion files (< 50) */

/* Enemy type's motions into a free bank (copied from a loaded slot, or read), and its extra
   motions. */
void func_001D6700(s32 unused, u8 type, u8 variant);
#ifdef NON_MATCHING   /* first draft */
void func_001D6700(s32 unused, u8 type, u8 variant) {
    u8 *bank = &D_0048C030[type];
    s32 i;
    ThingDef *defs;
    EnemyMotions *m;
    u8 *buf;
    s32 size;
    u8 k;

    if (*bank != 0xFF) {
        return;
    }
    for (i = 0; i < 6; i++) {
        if (D_0048FDB0[i].per == 0) {
            break;
        }
    }
    if (i == 6) {
        return;
    }
    *bank = i;
    defs = D_00357500[type].defs;
    m = &D_0048FDB0[i];
    if (func_001D2B20(m, type, variant, i) != 1) {
        buf = (u8 *)D_00306590.unk4C;
        func_001D4B20((u16 *)buf, m, func_001CFBB0(D_00358050[defs[variant].unk2], buf, 0x20001, 0), 200, 0);
    }
    buf = (u8 *)D_00306590.unk4C;
    k = defs[variant].unk2;
    if (k < GAME(50, 27)) {
        size = func_001CFBB0(D_00358110[k], buf, 1, 0);
        if (size > 0) {
            func_001D4B50((u16 *)buf, &D_0048E620[i], size);
        }
    }
}
#endif

extern Slot1468 D_003F3090[];       /* the NPCs' models */
char *func_001D0960(s32 id, u32 arg, s32 kind, s32 alt);
s32 func_001D2720(Slot1468 *m, s32 mode, void *model, void *motion, s16 *tex);
void func_0018D730(void);
s32 sprintf(char *s, const char *f, ...);
char *strcat(char *d, const char *s);
void func_001AE9C0(s32 cmd, u32 arg);
void *memcpy(void *d, const void *s, u32 n);
extern char D_002380A8[];           /* "COMMON\\%s" */
extern char D_002380B8[];           /* "_N.NBD" */
extern u8 D_00355A40[][0x14];       /* (submain's: how a character's parts are drawn; 0xC: the see-through ones) */
extern u8 D_003B9490[][0x824];      /* what each NPC holds: [0] whether, 4: its model */

/* A character file's model into m, with the textures tex. */
void func_001AA280(Slot1468 *m, u8 *file, s32 mode, s16 *tex);
#ifdef NON_MATCHING   /* registers */
void func_001AA280(Slot1468 *m, u8 *file, s32 mode, s16 *tex) {
    s32 hdr[0x20];

    if (m == NULL) {
        return;
    }
    memcpy(hdr, file, 0x80);
    if (hdr[5] == 0) {
        return;
    }
    if (hdr[9] == 0) {
        return;
    }
    func_001D2720(m, (u8)mode, file + hdr[5], NULL, tex);
    func_0018D730();
}
#endif

/* Loads the "_N" model of what arg names in id's range, with the textures it has already. */
s32 func_001D1490(u32 arg, s32 id, Slot1468 *m, s32 mode) {
    char name[0x100];
    s32 r = 0;
    char *path;
    u8 *buf;
    s32 group;
    EnemyTex *t;

    if (id == -1) {
        id = D_0023A0C4;
        if (id == -1) {
            return 0;
        }
    }
    path = func_001D0960(id, arg, 1, 0);
    if (path == NULL) {
        return 0;
    }
    sprintf(name, D_002380A8, path + 15);
    strcat(name, D_002380B8);
    buf = D_0023BC7C;
    if (func_001CFBB0(name, buf, 1, 0) > 0) {
        group = 0;
        if (id >= 0x1200 && id < 0x1400) {
            group = 1;
        }
        if (id >= 0x1400 && id < 0x1800) {
            group = 2;
        }
        if (group != 0 && (t = func_001D1970(group, arg)) != NULL) {
            func_001AA280(m, buf, (u8)mode, t->tex);
            r = 1;
        }
    }
    return r;
}

/* What NPC `held` holds, by its model: only those that have see-through parts. */
void func_001D38A0(s32 held, u8 model);
#ifdef NON_MATCHING   /* registers */
void func_001D38A0(s32 held, u8 model) {
    u8 *h = D_003B9490[(u8)held];
    Slot1468 *m;

    h[0] = 0;
    if (FIELD(D_00355A40[model], s32, 0xC) == 0) {
        return;
    }
    func_001AE9C0(0x15, 2);
    func_001AE9C0(1, 0x800);
    func_001AE9C0(0x12, 0x8000);
    func_001AE9C0(0x62, 1);
    func_001AE9C0(0xC, 0);
    func_001AE9C0(0x66, 1);
    func_001AE9C0(2, 0);
    func_001AE9C0(0, 0);
    h[0] = 1;
    m = (Slot1468 *)(h + 4);
    m->buf = func_001B1AD0(0x20, 3);
    m->unk818 = NULL;
    func_001D1490(model, -1, m, 3);
}
#endif

/* NPC slot's model (textures 0x1400 + slot * 8; 0x1600 for kind 1, which also gets its held
   item). */
void func_001D39C0(u8 slot, u8 model, u8 kind, s8 held);
#ifdef NON_MATCHING   /* first draft */
void func_001D39C0(u8 slot, u8 model, u8 kind, s8 held) {
    Slot1468 *m;

    if (kind == 1) {
        func_001D0440(slot * 8 + 0x1600);
    } else {
        func_001D0440(slot * 8 + 0x1400);
    }
    func_001D3560();
    m = &D_003F3090[slot];
    m->buf = func_001B1AD0(0x20, (kind == 1 ? 3 : 2) | (model << 16));
    m->unk0 = (u32 *)m->unk820;
    m->unk4 = (u32 *)m->unkA20;
    m->unk818 = m->unkC20;
    if (kind != 1) {
        held = -1;
    }
    func_001D24C0(m, model, model, 3, 0, held);
    if (kind == 1) {
        func_001D38A0(held, model);
    }
}
#endif

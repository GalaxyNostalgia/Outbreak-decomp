#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "npc.h"
#include "thing.h"
#include "message.h"
#include "vecinl.h"

/* What a cutscene's lists of moves do to its characters, faces, things, lights and camera, and the
   characters' updates while it runs. */

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
s32 sprintf(char *s, const char *fmt, ...);

/* A set's move (0x24 bytes): what it is about, then up to 7 words. */
typedef struct {
    u8 unk0;
    u8 op;              /* 0x01 */
    u16 time;           /* 0x02 */
    union {
        s32 i[8];
        f32 f[8];
        s16 h[16];
    } u;                /* 0x04 */
} MsgSetMove;

/* Degrees to 65536ths of a turn. */
#define DEG(x) ((u32)(0.5f + (65536.0f * (x)) / 360.0f))

void func_005A5FC0(DrawObjFull *obj);
s32 func_001ACDD0(s32 n, const char *name);
void func_0064A980(DrawObjFull *o, u16 file, u16 a, u16 b);
extern f32 D_006E6CB0[][3];     /* per character: its scale */
typedef struct {
    f32 scale;          /* 0x08 of an NPC model's entry */
    u8 unk4[0x10];
} NpcScale;
extern NpcScale D_006E2498[];
extern char D_0070A230[];       /* "VO%03d%02d%02d_%01d.adx" */

/* A character's move: 0 put it somewhere, 1 a motion, 2 where it looks, 3 a voice line, 4 its shadow, 5 its
   breathing, 6 walk on its own. */
void func_005BDFF0(DrawObjFull *o, MsgSetMove *m) {
    char name[0x80];

    if (o == NULL) {
        return;
    }
    o->active = 1;
    o->act[0] = 6;
    o->unkB38 = 2;
    o->unkB3C |= 1 << m->op;
    switch (m->op) {
    case 0:
        o->unk38[0] = m->u.f[0];
        o->unk38[1] = m->u.f[1];
        o->unk38[2] = m->u.f[2];
        o->unk90 = DEG((f32)m->u.h[6]);
        o->unk92 = DEG((f32)m->u.h[7]);
        o->unk94 = DEG((f32)m->u.h[8]);
        o->visible = 1;
        break;
    case 1:
        if (m->u.i[0] != 0) {
            o->unkB40 = 1;
            o->unkB43 = m->u.i[1];
            o->unkB44 = m->u.i[5];
            if (m->u.i[4] != 0 && (u8)o->unkB99 != 0) {
                o->unkB43 += 100;
            }
        } else {
            o->unkB40 = 0;
            o->unkB43 = o->unkB98 + m->u.i[1] * 8;
            o->unkB41 = m->u.i[2];
            o->unkB42 = m->u.i[3];
            o->unkB44 = m->u.i[5];
        }
        o->unkB8B = m->u.i[6];
        if (o->unkB8B == 0) {
            o->unkB4[2] = o->unkB4[1] = o->unkB4[0] = 1.0f;
            func_005A5FC0(o);
        } else {
            if (o->type == 0) {
                *(Vec3 *)o->unkB4 = *(Vec3 *)D_006E6CB0[o->unkB98];
            } else if (o->type == 1) {
                o->unkB4[0] = o->unkB4[1] = o->unkB4[2] = D_006E2498[o->unkBB4].scale;
            } else {
                o->unkB4[0] = o->unkB4[1] = o->unkB4[2] = D_00357500[o->kind].defs[GAME(o->unk54D, FIELD((u8 *)o, u16, 0xBD2))].scale;
            }
            func_005A5FC0(o);
        }
        o->unkB38 = 1;
        break;
    case 2:
        o->unkB48 = m->u.h[0];
        o->unkB50 = m->u.i[1];
        *(Vec3 *)o->unkB54 = *(Vec3 *)&m->u.f[2];
        o->unkB60 = m->u.i[5];
        o->unkB4C = (void *)D_0035FFD0.sets[m->u.h[1]].id;
        break;
    case 3:
        sprintf(name, D_0070A230, D_00306590.unk1A, D_0035FFD0.a, m->u.h[1],
                (s8)(o->type == 0 ? o->unkB98 + 1 : 0));
        func_001ACDD0(GAME(2, 1), name);
        func_0064A980(o, m->u.h[2], D_0035FFD0.a, m->u.h[1]);
        break;
    case 4:
        o->unk553 = m->u.i[4];
        break;
    case 5:
        o->unkB64[0] = m->u.h[0];
        o->unkB64[1] = m->u.h[1];
        o->unkB64[2] = m->u.h[2];
        o->unkC50 = o->unkB64[0];
        break;
    case 6:
        o->unkB70 = m->u.f[0];
        o->unkB6C = m->u.f[2];
        o->unkB6E = m->u.f[1];
        o->unkB74 = m->u.i[4];
        o->unkB78 = m->u.i[5];
        break;
    default:
        o->unkB38 = 0;
        break;
    }
}

/* Makes o the character chr, in the simple or the detailed model. */
void func_00631740(DrawObjFull *o, u8 chr, u8 high) {
    o->unkB98 = chr;
    o->unk54D = high;
    o->costume = 0;
    o->unk553 = 1;
}

extern Npc *D_0023BE04;             /* the NPCs in use */
void func_005E9220(DrawObjFull *o);
void func_00638790(DrawObjFull *o);

/* Each frame of a scene: its characters' and NPCs' updates. */
void func_005BBF80(void) {
    s32 i;
    DrawObjFull *o;
    Npc *n;

    o = D_0035FFD0.objs;
    if (o != NULL) {
        for (i = 0; i < 8; i++, o++) {
            if (o->active != 0) {
                func_005E9220(o);
                func_00638790(o);
            }
        }
    }
    for (n = D_0023BE04; n != NULL; n = n->next) {
        if (n->active != 0) {
            func_005E9220((DrawObjFull *)n);
            func_00638790((DrawObjFull *)n);
        }
    }
}

void func_0064A530(DrawObjFull *o);
void func_005E9390(DrawObjFull *o);

/* Then their heads. */
void func_005BC080(void) {
    s32 i;
    DrawObjFull *o;
    Npc *n;

    o = D_0035FFD0.objs;
    if (o != NULL) {
        for (i = 0; i < 8; i++, o++) {
            if (o->active != 0 && o->visible != 0) {
                func_0064A530(o);
                func_005E9390(o);
            }
        }
    }
    n = D_0023BE04;
    while (n != NULL) {
        if (n->active == 0 || n->visible == 0) {
            n = n->next;
        } else {
            func_0064A530((DrawObjFull *)n);
            func_005E9390((DrawObjFull *)n);
            n = n->next;
        }
    }
}

void func_0062F9B0(DrawObjFull *o, u8 mode);
extern f32 D_00239E18;          /* 2 pi */

/* Turns a character's head as its last look move says (once its time is up the head's angles are kept). */
void func_0064A530(DrawObjFull *o) {
    ObjModel *m;

    if (o->unkB3C & 4) {
        o->unkB3C &= ~4;
        if (o->unkB48 == 2) {
            func_0062F9B0(o, 0);
            return;
        }
        if (o->unkB60 == 0) {
            o->unkBD1 = 0;
            o->unkBD2 = 0;
            o->unkB60 = -1;
            func_0062F9B0(o, 4);
            return;
        }
    }
    if (o->unkB60 != 0) {
        if (o->unkB60 == -1) {
            func_0062F9B0(o, 4);
            return;
        }
        o->unkBD1 = 0;
        o->unkBD2 = 0;
        func_0062F9B0(o, 4);
        o->unkB60 = -1;
        return;
    }
    m = o->model;
    o->unkBD8[0] = (s32)(0.5f + (65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x110)) / D_00239E18);
    o->unkBD8[1] = (s32)(0.5f + (65536.0f * FIELD(FIELD(m, u8 *, 0x874), f32, 0x114)) / D_00239E18);
}

void func_0018F7C0(f32 *m);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
void func_005A6460(DrawObjFull *o, s32 left, u8 phase);
void func_0064A420(DrawObjFull *o);

/* Takes a new motion up, breathes and walks on its own. */
void func_0064A0C0(DrawObjFull *o);
#ifdef NON_MATCHING   /* a scheduling difference */
void func_0064A0C0(DrawObjFull *o) {
    f32 m[16];
    f32 d[3];
    f32 v[3];

    if (o->unkB3C & 2) {
        o->act[1] = 0x23;
        o->unkB3C &= ~2;
        o->unkB42 = 0;
        o->act[3] = 0;
        o->act[2] = 0;
    }
    if (o->unkB41 == 0) {
        o->unk54A |= 8;
    }
    if (o->unkB64[0] != 0) {
        func_005A6460(o, o->unkB64[0], 0);
        if (--o->unkB64[0] == 0) {
            o->unkC50 = o->unkB64[1];
        }
    } else if (o->unkB64[1] != 0) {
        func_005A6460(o, o->unkB64[1], 1);
        if (--o->unkB64[1] == 0) {
            o->unkC50 = o->unkB64[2];
        }
    } else if (o->unkB64[2] != 0) {
        func_005A6460(o, o->unkB64[2], 2);
        if (--o->unkB64[2] == 0) {
            o->unkC50 = 0;
        }
    }
    if (o->unkB78 != 0) {
        func_0018F7C0(m);
        func_00340310(o->unkB6C, o->unkB6E, 0, m);
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = o->unkB70;
        func_001913A0(d, v, m);
        vec_add(o->unk38, d);
        o->unk92 += (s16)o->unkB74;
        o->unkB78--;
        if (o->unkB78 == 0) {
            o->unkB70 = o->unkB6C = o->unkB6E = o->unkB74 = 0;
        }
    }
}
#endif

/* Its action: only 0x23 here. */
void func_0064A290(DrawObjFull *o) {
    if (o->act[1] == 0x23) {
        func_0064A420(o);
    }
}

/* A character's actions in a scene. */
void func_0064A2C0(DrawObjFull *o) {
    u8 i;

    switch (o->unkB38) {
    case 0:
        o->act[0] = 6;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        o->unk4E4[0] = 0.0f;
        o->unk4E4[1] = 0.0f;
        o->unk4E4[2] = 0.0f;
        for (i = 0; i < 12; i++) {
            memset((u8 *)o + i * 0x20 + 0x1E4, 0, 0x20);
        }
        break;
    case 1:
        o->visible = 1;
        o->unkB38++;
        o->act[1] = 0;
        o->act[2] = 0;
        o->act[3] = 0;
        /* fallthrough */
    case 2:
        func_0064A0C0(o);
        func_0064A290(o);
        break;
    }
    if (o->unkBA4 & 2) {
        o->unk54A |= 0x40;
    }
}

/* Faces: a voice line has a file (lip<text>_<line>_<speaker>.bin) of how much of 5 mouth shapes shows over time;
   the shapes themselves, a matrix for each of 8 face bones, come from the character's hp / hn file. */

typedef struct {
    s32 time;           /* 0x00: (-1: the end) */
    f32 amount;         /* 0x04: 0-100 */
} LipKey;

typedef struct {
    u8 on;              /* 0x00 */
    u8 unk1;
    u8 shapes;          /* 0x02: its character's shapes */
    u8 unk3;
    DrawObjFull *o;     /* 0x04 */
    LipKey *keys[5];    /* 0x08 */
    s32 frame;          /* 0x1C */
} LipSync;              /* 0x20 */

typedef struct {
    s32 *data;          /* 0x00: offsets of its 5 lists of keys */
    u16 text;           /* 0x04 */
    u16 line;           /* 0x06 */
} LipFile;

typedef struct {
    u8 chr;             /* 0x00 */
    u8 unk1[3];
    void *o;            /* 0x04 */
} LipShapes;

extern s32 D_0023BF18;          /* files loaded */
extern s32 D_0023BF1C;          /* shapes loaded */
extern LipSync D_0070F7B0[8];
extern LipShapes D_0070F770[8];
extern LipFile D_0070F670[0x20];
extern char D_0070F570[0x100];
extern char D_0070B910[];       /* "data\\rom\\motion\\face\\hp%02d.mat" */
extern char D_0070B930[];       /* "data\\rom\\motion\\face\\hn%02d.mat" */
extern char D_0070B950[];       /* "FACE MOT NUM OVER" */
extern char D_0070B970[];       /* "data\\rom\\motion\\face\\r%03d\\lip%02d_%02d_%01d.bin" */
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 size);
void func_001B2870(const char *fmt, ...);

/* Loads what o needs to speak a line. */
void func_0064A6F0(DrawObjFull *o, s32 text, s32 line, s32 chr);
#ifdef NON_MATCHING   /* register allocation */
void func_0064A6F0(DrawObjFull *o, s32 text, s32 line, s32 chr) {
    u8 load = 0;
    s32 i;
    s32 who;
    s32 size;
    u8 *data;

    if (D_0023BF1C != 0) {
        for (i = 0; i < D_0023BF1C; i++) {
            if (D_0070F770[i].o != o) {
                load = 1;
            } else if ((u16)chr != D_0070F770[i].chr) {
                load = 1;
            }
        }
    } else {
        load = 1;
    }
    switch (o->type) {
    case 0:
        if (o->unk54D != 1) {
            return;
        }
        who = o->unkB98 + 1;
        sprintf(D_0070F570, D_0070B910, o->unkB98);
        break;
    case 1:
        if (o->unk54D != 1) {
            return;
        }
        who = 0;
        sprintf(D_0070F570, D_0070B930, o->unkBB4);
        break;
    default:
        return;
    }
    if (load) {
        func_001CFBB0(D_0070F570, D_00306590.unk74 + D_0023BF1C * 0xC00, 0x20001, 0);
        D_0070F770[D_0023BF1C].o = o;
        D_0070F770[D_0023BF1C].chr = chr;
        D_0023BF1C++;
    }
    if (D_0023BF18 >= 0x20) {
        func_001B2870(D_0070B950);
    }
    sprintf(D_0070F570, D_0070B970, D_00306590.unk1A, (u16)text, (u16)line, who);
    size = func_001CFBB0(D_0070F570, D_0070F670[D_0023BF18].data, 0x20001, 0);
    D_0070F670[D_0023BF18].text = text;
    D_0070F670[D_0023BF18].line = line;
    data = (u8 *)D_0070F670[D_0023BF18].data;
    D_0023BF18++;
    if (D_0023BF18 < 0x20) {
        D_0070F670[D_0023BF18].data = (s32 *)(size + data);
    }
}
#endif

/* Starts a line's mouth moves. */
#ifdef NON_MATCHING   /* register allocation */
void func_0064A980(DrawObjFull *o, u16 chr, u16 text, u16 line) {
    s32 i;
    s32 j;
    s32 k;
    s32 *data;

    for (i = 0; i < 8; i++) {
        if (D_0070F7B0[i].on != 0) {
            continue;
        }
        for (j = 0; j < D_0023BF1C; j++) {
            if (D_0070F770[j].o == o && chr == D_0070F770[j].chr) {
                D_0070F7B0[i].shapes = j;
                break;
            }
        }
        for (j = 0; j < D_0023BF18; j++) {
            if (text == D_0070F670[j].text && line == D_0070F670[j].line) {
                data = D_0070F670[j].data;
                for (k = 0; k < 5; k++) {
                    D_0070F7B0[i].keys[k] = (LipKey *)((u8 *)data + data[k]);
                }
                break;
            }
        }
        D_0070F7B0[i].on = 1;
        D_0070F7B0[i].frame = 0;
        D_0070F7B0[i].o = o;
        break;
    }
}
#endif

void func_0064AD80(f32 *mtx, f32 *w, u8 *shapes, s32 n);

/* Each frame: the mouths. */
void func_0064AAC0(void);
#ifdef NON_MATCHING   /* the mouth weights' addresses in s registers */
void func_0064AAC0(void) {
    f32 w[6];
    LipSync *l;
    LipKey *k;
    FlBone **b;
    u8 *shapes;
    s32 i;
    s32 j;
    s32 n;

    for (i = 0, l = D_0070F7B0; i < 8; i++, l++) {
        if (l->on == 0) {
            continue;
        }
        for (j = 0; j < 5; j++) {
            k = l->keys[j];
            w[j] = k[0].amount + ((k[1].amount - k[0].amount) * (f32)(l->frame - (k[0].time - 1))) /
                                 (f32)(k[1].time - k[0].time);
            if (w[j] < 0.0f) {
                w[j] = 0.0f;
            }
        }
        w[5] = 100.0f - w[0] - w[1] - w[2] - w[3] - w[4];
        if (w[5] < 0.0f) {
            w[5] = 0.0f;
        }
        l->frame += 2;
        for (j = 0; j < 5; j++) {
            while (l->keys[j]->time < l->frame) {
                l->keys[j]++;
                if (l->keys[j]->time < 0) {
                    l->on = 0;
                    l->o = NULL;
                    return;
                }
            }
        }
        w[0] /= 100.0f;
        w[1] /= 100.0f;
        w[2] /= 100.0f;
        w[3] /= 100.0f;
        w[4] /= 100.0f;
        w[5] /= 100.0f;
        n = 0;
        shapes = D_00306590.unk74 + l->shapes * 0xC00;
        b = (FlBone **)((Slot1468 *)l->o->model)->unk0;
        for (j = 0; j < ((Slot1468 *)l->o->model)->nblocks; j++, b++) {
            if ((*b)->layer == 4) {
                func_0064AD80((*b)->local[0], w, shapes, n);
                n++;
            }
        }
    }
}
#endif

void func_001A4570(f32 *m, f32 *x, f32 *y);
void func_00190ED0(f32 *dst, f32 *src);

/* The 6 shapes' matrices of face bone n, mixed. */
#define MIX(k)                                                                      \
    (w[0] * s[(k)] + w[1] * s[(k) + 0x80] + w[2] * s[(k) + 0x100] +                 \
     w[3] * s[(k) + 0x180] + w[4] * s[(k) + 0x200] + w[5] * s[(k) + 0x280])

#ifdef NON_MATCHING   /* shapes + n * 0x40 worked out twice in the original */
void func_0064AD80(f32 *mtx, f32 *w, u8 *shapes, s32 n) {
    f32 m[16];
    f32 x[3];
    f32 y[3];
    f32 *s = (f32 *)(shapes + n * 0x40);

    x[0] = MIX(0);
    x[1] = MIX(1);
    x[2] = MIX(2);
    y[0] = MIX(4);
    y[1] = MIX(5);
    y[2] = MIX(6);
    func_0018F7C0(m);
    m[12] = MIX(12);
    m[13] = MIX(13);
    m[14] = MIX(14);
    func_001A4570(m, x, y);
    func_00190ED0(mtx, m);
}
#endif

/* A cut's file: at 0x24 its channels' keys. */
typedef struct {
    s32 unk0;
    s32 flags;          /* 0x04: 0x20 << channel */
    s32 n;              /* 0x08: keys */
    s32 size;           /* 0x0C: of the whole entry */
    f32 keys[1][4];     /* 0x10: value, time, slopes */
} CutTrack;

typedef struct {
    u8 unk0[0x1C];
    u32 n;              /* 0x1C */
    u8 unk20[4];
    CutTrack tracks[1]; /* 0x24 */
} CutFile;

typedef struct {
    s8 on;              /* 0x00 */
    u8 unk1[3];
    f32 time;           /* 0x04 */
    f32 end;            /* 0x08 */
    void *keys[12];     /* 0x0C */
} CutStart;

extern CutStart D_0035FF60;

/* Starts a camera cut (func_005908A0 plays it). */
void func_005907C0(CutFile *f);
#ifdef NON_MATCHING   /* register allocation */
void func_005907C0(CutFile *f) {
    u8 *p;
    u32 count;
    u32 i;
    u32 k;
    f32 (*keys)[4];
    s32 size;
    s32 n;
    s32 flags;

    D_0035FF60.time = 0.0f;
    D_0035FF60.on = 1;
    count = f->n;
    p = (u8 *)f->tracks;
    for (i = 0; i < 12; i++) {
        D_0035FF60.keys[i] = NULL;
    }
    for (i = 0; i < count; i++) {
        flags = ((CutTrack *)p)->flags;
        n = ((CutTrack *)p)->n;
        size = ((CutTrack *)p)->size;
        keys = ((CutTrack *)p)->keys;
        for (k = 0; k < 12; k++) {
            if (flags & (0x20 << k)) {
                D_0035FF60.keys[k] = keys;
                if (k == 1) {
                    D_0035FF60.end = keys[n - 1][1];
                }
                break;
            }
        }
        p += size & ~3;
    }
}
#endif

/* One of a message's 16 things (as gametask.c has it). */
typedef struct {
    s8 on;              /* 0x00 */
    s8 shown;           /* 0x01 */
    u8 type;            /* 0x02: 10 */
    u8 unk3;
    u8 step;            /* 0x04 */
    u8 playing;         /* 0x05: a motion */
    u8 unk6[0x18 - 6];
    s16 rot[3];         /* 0x18 */
    u8 unk1E[2];
    f32 pos[3];         /* 0x20 */
    u8 unk2C[4];
    f32 mtx[16];        /* 0x30 */
    Slot1468 *model;    /* 0x70: (a model slot starts here: its bones) */
    u8 unk74[0x1150 - 0x74];
    u8 layer[0x20];     /* 0x1150: its motion */
    u8 unk1170[8];
    s32 *placed;        /* 0x1178: the move that placed it */
    u32 motion;         /* 0x117C: group * 100 + motion */
    s32 id;             /* 0x1180 */
    u8 unk1184[8];
    s32 flags;          /* 0x118C: 1 motion set, 2 placed, 4 */
} SceneThing;

void func_00541150(SceneThing *t);
void func_005412D0(SceneThing *t);
void func_0055C540(FlBone *root, void *layer, s32 motion, f32 start);
s8 func_0055C5D0(FlBone *root, void *layer, f32 speed);
void func_00340210(s32 rx, s32 ry, s32 rz, f32 *m);
void func_0018FA40(f32 *m, f32 x, f32 y, f32 z);
void func_00192BE0(FlBone *b, f32 *parent);
extern u8 D_0048C070[];         /* the things' motions */

/* A thing's update. */
void func_005410F0(SceneThing *t) {
    switch (t->step) {
    case 0:
        t->step++;
        func_0018F7C0(t->mtx);
        /* fallthrough */
    case 1:
        func_00541150(t);
        break;
    case 2:
        break;
    }
}

#ifndef VERSION_F2
void func_00541150(SceneThing *t) {
    FlBone ***m = (FlBone ***)&t->model;

    if (t->flags & 1) {
        func_0055C540(**m, t->layer, ((u16 *)(D_0048C070 + 4))[t->motion % 100 + t->motion / 100 * 200], 0.0f);
        t->playing = 0;
    }
    t->flags ^= 2;
    func_005412D0(t);
    func_0018F7C0(t->mtx);
    func_00340210(t->rot[0], t->rot[1], t->rot[2], t->mtx);
    func_0018FA40(t->mtx, t->pos[0], t->pos[1], t->pos[2]);
    if (t->flags & 4) {
        t->flags ^= 4;
    }
    switch (t->playing) {
    case 0:
        if (t->flags & 1) {
            t->flags ^= 1;
            t->playing = 1;
        }
        break;
    case 1:
        if (func_0055C5D0(**m, t->layer, 0.5f) == 1) {
            t->playing = 0;
        }
        break;
    }
    func_00192BE0(**m, t->mtx);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u16 D_0048C074[];

void func_00541150(SceneThing *t) {
    f32 sp30[0x10];         /* (what is known: its address is handed on) */
    s32 temp_v1;
    s32 temp_v1_2;

    u32 temp_a2;

    if (FIELD(t, s32, 0x118C) & 1) {
        temp_a2 = FIELD(t, u32, 0x117C);
        func_0055C540(*FIELD(t, FlBone **, 0x70), (u8 *)(u8 *)t + 0x1150, (s32)D_0048C074[(temp_a2 % 100) + ((temp_a2 / 100) * 0xC8)], 0.0f);
        FIELD(t, u8, 5) = 0;
    }
    FIELD(t, s32, 0x118C) = (s32)(FIELD(t, s32, 0x118C) ^ 2);
    func_005412D0(t);
    func_00190ED0(sp30, (f32 *)((const f32 *)((u8 *)(u8 *)t + 0x30)));
    func_00340210((s32)FIELD(t, s16, 0x18), (s32)FIELD(t, s16, 0x1A), (s32)FIELD(t, s16, 0x1C), (f32 *)sp30);
    func_0018FA40((f32 *)sp30, FIELD(t, f32, 0x20), FIELD(t, f32, 0x24), FIELD(t, f32, 0x28));
    temp_v1 = FIELD(t, s32, 0x118C);
    if (temp_v1 & 4) {
        FIELD(t, s32, 0x118C) = (s32)(temp_v1 ^ 4);
    }
    switch (FIELD(t, u8, 5)) {
    case 0:
        temp_v1_2 = FIELD(t, s32, 0x118C);
        if (temp_v1_2 & 1) {
            FIELD(t, s32, 0x118C) = (s32)(temp_v1_2 ^ 1);
            FIELD(t, u8, 5) = 1;
        }
        break;
    case 1:
        if ((s8)func_0055C5D0(*FIELD(t, FlBone **, 0x70), (u8 *)(u8 *)t + 0x1150, 0.5f) == 1) {
            FIELD(t, u8, 5) = 0;
        }
        break;
    }
    func_00192BE0(*FIELD(t, FlBone **, 0x70), sp30);
}
#endif

/* A thing's place at a time (0x24 bytes, like the others). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    Vec3 pos;           /* 0x04 */
    s16 ang[3];         /* 0x10: degrees */
    u8 unk16[2];
    f32 tan[3];         /* 0x18 */
} SceneThingKey;

void func_003415E0(Vec3 *from, f32 *tan, Vec3 *to, Vec3 *out, f32 t);

#define BETWEEN(a, b) ((a) != (b) ? DEG((f32)(a) + t * (f32)((b) - (a))) : DEG((f32)(a)))

/* Moves it between the place it was put at last and the next. */
#ifdef NON_MATCHING   /* register allocation */
void func_005412D0(SceneThing *o) {
    SceneThingKey *k = (SceneThingKey *)o->placed;
    s32 n;
    f32 t;

    if (k == NULL) {
        return;
    }
    if (k[1].time == 0xFFFF) {
        o->pos[0] = k->pos.x;
        o->pos[1] = k->pos.y;
        o->pos[2] = k->pos.z;
        o->rot[0] = DEG((f32)k->ang[0]);
        o->rot[1] = DEG((f32)k->ang[1]);
        o->rot[2] = DEG((f32)k->ang[2]);
        return;
    }
    n = k[1].time - k->time;
    if (n == 0) {
        t = 1.0f;
    } else {
        t = (f32)(D_0035FFD0.frames - k->time) / (f32)n;
    }
    func_003415E0(&k->pos, k->tan, &k[1].pos, (Vec3 *)o->pos, t);
    o->rot[0] = BETWEEN(k->ang[0], k[1].ang[0]);
    o->rot[1] = BETWEEN(k->ang[1], k[1].ang[1]);
    o->rot[2] = BETWEEN(k->ang[2], k[1].ang[2]);
}
#endif

/* The scene's lights: the room's as func_00680D00 made them. */
typedef struct {
    f32 color[4];       /* 0x00 */
    f32 color2[4];      /* 0x10 */
    f32 pos[3];         /* 0x20 */
    f32 range;          /* 0x2C */
    f32 reach;          /* 0x30 */
} LightDef;

typedef struct {
    u8 on;              /* 0x00 */
    u8 group;           /* 0x01 */
    u8 kind;            /* 0x02: 2 off, 3 on */
    u8 pad3;
    LightDef def;       /* 0x04 */
} SceneLight;

/* A light's state at a time (0x30 bytes). */
typedef struct {
    u8 unk0;
    u8 on;              /* 0x01: (the second list) */
    u16 time;           /* 0x02 */
    s16 on2;            /* 0x04 */
    s16 list;           /* 0x06: 0: the first list */
    Vec3 pos;           /* 0x08 */
    f32 tan[3];         /* 0x14 */
    f32 reach;          /* 0x20 */
    u8 color[4];        /* 0x24 */
    u8 color2[4];       /* 0x28 */
    f32 range;          /* 0x2C */
} SceneLightKey;

extern SceneLight *D_007122A0[32];
extern SceneLightKey *D_0035FE60[32][2];
extern SceneLight *D_0023BF58;
void func_0067FC90(u8 n);
void func_0067FCD0(u8 i);
void func_0067FEB0(u8 n);
SceneLight *func_00680950(void *def, u8 group);
SceneLight *func_00680D00(void *def, u8 group, u8 kind);
f32 func_005E5B80(const f32 *p, u8 *sub, s32 want);

/* The lights of the room a scene plays in, and 32 of the scene's own. */
void func_006814A0(void) {
    s32 i;

    func_0067FC90(0);
    for (i = 0; i < 0x20; i++) {
        func_0067FCD0(i);
    }
    func_0067FEB0(0);
    for (i = 0; i < 0x20; i++) {
        D_007122A0[i] = func_00680D00(NULL, 0, 3);
    }
    D_0023BF58 = func_00680950(NULL, 0);
}

/* Light i's next state. */
void func_00681570(SceneLightKey *k, s8 i);
#ifdef NON_MATCHING   /* colour conversions' shifts */
void func_00681570(SceneLightKey *k, s8 i) {
    LightDef d;
    u8 group;

    if (k->list == 0) {
        D_0035FE60[i][0] = k;
        if (k == NULL || D_007122A0 == NULL) {
            return;
        }
        d.color[0] = k->color[0] / 255.0f;
        d.color[1] = k->color[1] / 255.0f;
        d.color[2] = k->color[2] / 255.0f;
        d.color[3] = 0.0f;
        d.color2[0] = k->color2[0] / 255.0f;
        d.color2[1] = k->color2[1] / 255.0f;
        d.color2[2] = k->color2[2] / 255.0f;
        d.color2[3] = 0.0f;
        *(Vec3 *)d.pos = k->pos;
        d.reach = k->reach;
        d.range = k->range;
        func_005E5B80(d.pos, &group, 0xFF);
        memcpy(&D_007122A0[i & 0x1F]->def, &d, sizeof(LightDef));
        D_007122A0[i & 0x1F]->group = group;
        D_007122A0[i & 0x1F]->kind = (k->on2 & 1) + 2;
    } else {
        D_0035FE60[i][1] = k;
    }
}
#endif

#define STEP(field) (((f32)k[1].field - (f32)k->field) / 255.0f) / n

/* Each frame: light i on its way to its next state. */
void func_00681820(s8 i);
#ifdef NON_MATCHING   /* colour conversions' shifts */
void func_00681820(s8 i) {
    SceneLightKey *k = D_0035FE60[i][0];
    SceneLightKey **on;
    SceneLight **l;
    LightDef *d;
    f32 n;
    f32 t;

    if (k == NULL) {
        return;
    }
    on = &D_0035FE60[i][1];
    if (*on == NULL) {
        return;
    }
    l = &D_007122A0[i & 0x1F];
    if (*l == NULL) {
        return;
    }
    d = &(*l)->def;
    if (k[1].time == 0xFFFF) {
        *(Vec3 *)d->pos = k->pos;
        func_005E5B80(d->pos, &(*l)->group, 0xFF);
        d->reach = k->reach;
        d->color[0] = k->color[0] / 255.0f;
        d->color[1] = k->color[1] / 255.0f;
        d->color[2] = k->color[2] / 255.0f;
        d->color2[0] = k->color2[0] / 255.0f;
        d->color2[1] = k->color2[1] / 255.0f;
        d->color2[2] = k->color2[2] / 255.0f;
        d->range = k->range;
    } else {
        n = k[1].time - k->time;
        if (n == 0.0f) {
            t = 1.0f;
        } else {
            t = (f32)(D_0035FFD0.frames - k->time) / n;
        }
        func_003415E0(&k->pos, k->tan, &k[1].pos, (Vec3 *)d->pos, t);
        func_005E5B80(d->pos, &(*l)->group, 0xFF);
        if (D_00306590.unkC != 0) {
            n /= 2.0f;
        }
        if (!(n <= 1.0f)) {
            d->reach += (k[1].reach - k->reach) / n;
            d->color[0] += STEP(color[0]);
            d->color[1] += STEP(color[1]);
            d->color[2] += STEP(color[2]);
            d->color2[0] += STEP(color2[0]);
            d->color2[1] += STEP(color2[1]);
            d->color2[2] += STEP(color2[2]);
            d->range += (k[1].range - k->range) / n;
        }
    }
    if ((*l)->kind == 2) {
        D_0023BF58->group = (*l)->group;
        memcpy(&D_0023BF58->def, d, sizeof(LightDef));
    }
    if ((s8)(*on)->on == 0) {
        d->range = 0.0f;
    }
}
#endif

void func_00680EF0(f32 *p, s32 group);

/* The lights that reach p. */
void func_00681F90(f32 *p) {
    u8 group;

    func_005E5B80(p, &group, 0xFF);
    func_00680EF0(p, group);
}

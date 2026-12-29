#include "common.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "thing.h"
#include "model.h"
#include "scene.h"
#ifdef PLATFORM_PC   /* (used below without a declaration: the original too, but here that must be an error) */
void *memset(void *p, int v, __SIZE_TYPE__ n);
void *memcpy(void *d, const void *s, __SIZE_TYPE__ n);
#endif

/* GAME.BIN: the horde behind the barricade of scenario 1's main street, far off: enemy kinds 0x11 (rows that sway; a
   thing is a group of 4) and 0x25 (12 single figures of six parts that wander about). A thing here only keeps which ones
   are its own (from unkCD8 on, unkCD9 of them); they are drawn by it from submain's ingame.c. */

u16 func_001ADEF0(s32 which);
void func_001AE9C0(s32 cmd, void *arg);
f32 func_003400C0(s16 a);
u16 func_00340140(const f32 *a, const f32 *b);
f32 func_001916E0(const f32 *a, const f32 *b);
void func_00340310(s32 rx, s32 ry, s32 rz, Mat44 *m);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_001913A0(f32 *out, const f32 *v, const f32 *m);
s16 func_006034E0(s16 d, s16 max);
void func_0018F7C0(Mat44 *m);
void func_0018F8E0(f32 x, f32 y, f32 z, Mat44 *m);
void func_0018FCA0(f32 rx, f32 ry, f32 rz, Mat44 *m);
s32 func_0018BC50(u32 n, s32 unused);
s32 func_00344AB0(u8 n);
void func_00346B30(void *o);
void func_001922B0(s32 h, u32 a);
void func_00192350(void *p, s32 h);
void func_00681440(void);

/* One of a row. */
typedef struct {
    s8 group;           /* 0x00 */
    u8 unk1;
    s8 phase;           /* 0x02 */
    u8 unk3;
    Vec3 pos;           /* 0x04 */
    f32 sway;           /* 0x10: added to its x */
} Swayer;               /* 0x14 */

/* A figure. */
typedef struct {
    s8 group;           /* 0x00 */
    s8 walks;           /* 0x01: (0: it stands) */
    s8 key[6];          /* 0x02: per part, where it is on its curves */
    s16 frame[6];       /* 0x08 */
    Vec3 home;          /* 0x14 */
    Vec3 pos;           /* 0x20 */
    Vec3 to;            /* 0x2C */
    s32 heading;        /* 0x38 */
    s32 wait;           /* 0x3C: until it makes up its mind again */
} Walker;               /* 0x40 */

typedef struct {
    Vec3 pos;
    s16 reach;          /* 0x0C */
    u16 period;         /* 0x0E: in frames (0: it stands still) */
} SwayPlace;

typedef struct {
    Vec3 pos;
    s32 heading;
} WalkPlace;

/* A part's curve: from here on this value, at that frame (-1: the end). */
typedef struct {
    f32 value;
    f32 frame;
} CurveKey;

extern s8 D_0023BF40;           /* how many are in use */
extern s8 D_0023BF3C;
extern Swayer D_003873D0[0x20];
extern Walker D_00386BD0[0x20];
extern Vec3 D_00710A80[0x20];   /* where each is drawn */
extern Vec3 D_00710900[0x20];
extern s32 D_00710880[0x20];
extern s8 D_0023AD20[4];        /* how many a group has */
extern s8 D_0023AD24[4];
extern SwayPlace D_006E3F30[][4];
extern WalkPlace D_006E3FF0[][12];
extern CurveKey *D_006E4930[6][6];  /* per part: rotation, translation (NULL: none) */
extern Vec4f D_006E49C0;        /* the rows' light: its colour */
extern Vec3 D_006E49D0;         /* its direction */
extern u8 D_004BEEF0[][0x4C];

#define FIRST(t) FIELD(t, s8, 0xCD8)
#define COUNT(t) FIELD(t, s8, 0xCD9)

void func_00663060(Thing *t);
Swayer *func_00663240(s8 group);

/* Kind 0x11. */
void func_00662EB0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00662EB0(Thing *t) {
    Swayer *s;
    s8 i;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->unk54A = 7;
        t->unk1D8 = NULL;
        t->unkC94 |= 1;
        FIRST(t) = D_0023BF40;
        for (i = 0; i < D_0023AD20[t->unkBA7]; i++) {
            s = func_00663240(t->unkBA7);
            if (s == NULL) {
                break;
            }
            s->pos = D_006E3F30[s->group][i].pos;
            if (D_006E3F30[s->group][i].period != 0) {
                s->phase = (func_001ADEF0(1) & 0xFFFF) % D_006E3F30[s->group][i].period;
            }
            D_00710A80[FIRST(t) + i] = s->pos;
        }
        COUNT(t) = i;
        break;
    case 1:
        func_00663060(t);
        break;
    }
}
#endif

/* They sway. */
void func_00663060(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00663060(Thing *t) {
    s8 first = FIRST(t);
    Swayer *s;
    s8 i;

    for (i = 0; i < COUNT(t); i++) {
        s = &D_003873D0[first + i];
        if (D_006E3F30[s->group][i].period != 0) {
            s->sway = (f32)D_006E3F30[s->group][i].reach * func_003400C0((s16)(0x10000 / D_006E3F30[s->group][i].period) * s->phase);
            s->phase++;
            if (s->phase >= D_006E3F30[s->group][i].period) {
                s->phase = 0;
            }
        }
    }
}
#endif

/* One more of a row, or NULL. */
Swayer *func_00663240(s8 group) {
    Swayer *s;

    if (D_0023BF40 >= 0x20) {
        return NULL;
    }
    memset(&D_003873D0[D_0023BF40], 0, sizeof(Swayer));
    s = &D_003873D0[D_0023BF40];
    s->group = group;
    D_0023BF40++;
    return s;
}

/* One more figure, or NULL. */
Walker *func_006632D0(s8 group) {
    Walker *w;

    if (D_0023BF3C >= 0x20) {
        return NULL;
    }
    memset(&D_00386BD0[D_0023BF3C], 0, sizeof(Walker));
    w = &D_00386BD0[D_0023BF3C];
    w->group = group;
    D_0023BF3C++;
    return w;
}

/* The rows are drawn, by a light of their own. */
void func_00663350(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00663350(Thing *t) {
    Vec3 dir = D_006E49D0;
    Mat44 m;
    Light l;
    Vec4f col = D_006E49C0;
    Slot1468 *model;
    Swayer *s;
    s32 i;

    func_001AE9C0(0x67, (void *)-1);
    memcpy(&l.w[13], &dir, sizeof(Vec3));
    memcpy(&l.w[9], &col, sizeof(Vec4f));
    memcpy(&l.w[1], &col, sizeof(Vec4f));
    func_001AE9C0(0x5A, &l);
    model = t->model;
    for (i = 0; i < ((s32 *)model->buf)[1]; i++) {
        func_001AE9C0((u8)(i + 0x3A), D_004BEEF0[model->ids[((s32 *)model->buf)[2 + i]]]);
    }
    for (i = FIRST(t); i < FIRST(t) + COUNT(t); i++) {
        s = &D_003873D0[i];
        if (s->group == t->unkBA7) {
            func_0018F8E0(0.0f, 0.0f, 0.0f, &m);
            func_0018FCA0(0.0f, 0.0f, 0.0f, &m);
            func_001AE9C0(0x19, &m);
            func_001AE9C0(0x5E, (void *)0x32);
            func_0018F7C0(&m);
            func_0018F8E0(s->sway + D_00710A80[i].x, D_00710A80[i].y, D_00710A80[i].z, &m);
            func_001AE9C0(0x1A, &m);
            func_0018BC50(*(u32 *)model->buf, 0);
        }
    }
    func_00681440();
}
#endif

void func_00663A40(Thing *t);

/* A place about there, from 30 to 100 hundredths of far away (added to it by the caller). */
void func_006641D0(s32 heading, Vec3 *out, f32 far) {
    Vec3 v;
    Mat44 m;

    v.z = 0.0f;
    v.x = 0.0f;
    v.z = far * (f32)((func_001ADEF0(1) & 0xFFFF) % 70 + 30) / 100.0f;
    func_00340310(0, heading, 0, &m);
    func_001913A0(&out->x, &v.x, (f32 *)&m);
}

/* Kind 0x25. */
void func_00663760(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00663760(Thing *t) {
    Walker *w;
    s8 i;
    s8 k;

    switch (t->act[0]) {
    case 0:
        t->act[0]++;
        t->visible = 1;
        t->unk54A = 7;
        t->unk1D8 = NULL;
        t->unkC94 |= 1;
        FIRST(t) = D_0023BF3C;
        for (i = 0; i < D_0023AD24[t->unkBA7]; i++) {
            w = func_006632D0(t->unkBA7);
            if (w == NULL) {
                break;
            }
            w->pos = D_006E3FF0[w->group][i].pos;
            w->home = w->pos;
            w->heading = D_006E3FF0[w->group][i].heading;
            w->walks = (func_001ADEF0(1) & 0xFFFF) % 5;
            for (k = 0; k < 6; k++) {
                if (D_006E4930[k][0] != NULL) {
                    w->key[k] = (func_001ADEF0(1) & 0xFFFF) % 15;
                    w->frame[k] = 0;
                    w->frame[k] = (s32)D_006E4930[k][0][w->key[k]].frame;
                }
            }
            D_00710900[FIRST(t) + i] = w->pos;
            D_00710880[FIRST(t) + i] = w->heading;
            w->wait = ((func_001ADEF0(1) & 0xFFFF) % 10) * 20 + 300;
            func_006641D0(w->heading, &w->to, 250.0f);
            func_003404F0(&w->to, &w->to, &w->home);
        }
        COUNT(t) = i;
        break;
    case 1:
        func_00663A40(t);
        break;
    }
}
#endif

/* They move their limbs, and most of them wander: each to a place near its own, slower the straighter it goes. */
void func_00663A40(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00663A40(Thing *t) {
    Walker *w;
    CurveKey *c;
    Mat44 m;
    Vec3 step;
    Vec3 v;
    s32 n;
    s32 j;
    s32 turns;
    s16 to;
    s32 d;
    f32 far;
    s8 i;
    s8 k;

    for (i = FIRST(t); i < FIRST(t) + COUNT(t); i++) {
        w = &D_00386BD0[i];
        n = (D_00306590.unkC == 0) ? 1 : 2;
        for (j = 0; j < n; j++) {
            for (k = 0; k < 6; k++) {
                c = D_006E4930[k][0];
                if (c == NULL) {
                    continue;
                }
                w->frame[k]++;
                if (c[w->key[k] + 1].frame <= (f32)w->frame[k]) {
                    w->key[k]++;
                    if (c[w->key[k] + 1].frame == -1.0f) {
                        w->frame[k] = 0;
                        w->key[k] = 0;
                    }
                }
            }
        }
        if (--w->wait == 0) {
            w->wait = ((func_001ADEF0(1) & 0xFFFF) % 10) * 20 + 300;
            w->walks = (func_001ADEF0(1) & 0xFFFF) % 5;
            func_006641D0(func_001ADEF0(1) & 0xFFFF, &w->to, 250.0f);
            func_003404F0(&w->to, &w->to, &w->home);
        } else if (w->walks != 0) {
            to = func_00340140(&w->pos.x, &w->to.x);
            far = func_001916E0(&w->pos.x, &w->home.x);
            turns = 0;
            d = to - (s16)w->heading;
            if (!(far <= 300.0f)) {
                if ((u32)d > 0x100) {
                    w->heading += func_006034E0(d, 0x200);
                    turns = 1;
                } else {
                    w->heading += func_006034E0(d, 0x80);
                }
            } else {
                w->heading += func_006034E0(d, 0x80);
            }
            if (turns == 0) {
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 0.5f;
                func_00340310(0, w->heading, 0, &m);
                func_001913A0(&step.x, &v.x, (f32 *)&m);
                func_003404F0(&w->pos, &w->pos, &step);
            }
        }
        D_00710900[i] = w->pos;
        D_00710880[i] = w->heading;
    }
}
#endif

/* The value of part k's curve c for figure w. */
static inline f32 curve(CurveKey *c, Walker *w, s32 k) {
    c += w->key[k];
    return c[0].value + ((f32)w->frame[k] - c[0].frame) * (c[1].value - c[0].value) / (c[1].frame - c[0].frame);
}

/* The figures are drawn: the model posed for each. */
void func_00663DC0(Thing *t);
#ifdef NON_MATCHING   /* first draft */
void func_00663DC0(Thing *t) {
    s32 work = func_00344AB0(0xFF);
    Slot1468 *model;
    Walker *w;
    FlBone *b;
    CurveKey **c;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    s32 k;

    func_001AE9C0(0x67, (void *)-1);
    model = t->model;
    for (i = 0; i < ((s32 *)model->buf)[1]; i++) {
        func_001AE9C0((u8)(i + 0x3A), D_004BEEF0[model->ids[((s32 *)model->buf)[2 + i]]]);
    }
    for (i = FIRST(t); i < FIRST(t) + COUNT(t); i++) {
        w = &D_00386BD0[i];
        if (w->group != t->unkBA7) {
            continue;
        }
        for (k = 0; k < 6; k++) {
            c = D_006E4930[k];
            b = (FlBone *)model->unk0[k];
            rx = ry = rz = 0.0f;
            x = b->local[3][0];
            y = b->local[3][1];
            z = b->local[3][2];
            if (c[0] != NULL) {
                rx = curve(c[0], w, k);
            }
            if (c[1] != NULL) {
                ry = curve(c[1], w, k);
            }
            if (c[2] != NULL) {
                rz = curve(c[2], w, k);
            }
            if (c[3] != NULL) {
                x = curve(c[3], w, k);
            }
            if (c[4] != NULL) {
                y = curve(c[4], w, k);
            }
            if (c[5] != NULL) {
                z = curve(c[5], w, k);
            }
            func_0018FCA0(rx, ry, rz, (Mat44 *)b->local);
            b->local[3][0] = x;
            b->local[3][1] = y;
            b->local[3][2] = z;
        }
        func_00340310(0, D_00710880[i], 0, (Mat44 *)t->mtx);
        t->mtx[12] = D_00710900[i].x;
        t->mtx[13] = D_00710900[i].y;
        t->mtx[14] = D_00710900[i].z;
        func_00346B30(t);
        func_001922B0(work, model->unk0[0]);
        func_00192350(model->unk818, work);
        func_0018BC50(*(u32 *)model->buf, 0);
    }
}
#endif

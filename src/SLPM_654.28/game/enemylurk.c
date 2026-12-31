#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "game.h"
#include "enemy.h"

/* GAME.BIN: enemy kind 0x1B (D_006D7110): it lies in wait until someone comes within 500, comes out,
   grabs who is in its reach, and goes back when they stay away. */

typedef struct {
    s16 v[4];
} Rot4;

extern EnemySet D_0071A030[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern void (*D_006FFED0[])(Thing *t);  /* its states, by action */
extern void (*D_0023B240[2])(Thing *t);  /* 1: hidden, by step */
extern void (*D_0023B248[2])(Thing *t);  /* 2: out */
extern void (*D_0023B250[1])(Thing *t); /* 3: going back in */
extern void (*D_0023B254[1])(Thing *t);  /* 4: dead */
extern void (*D_0023B258[2])(Thing *t);  /* 5: not in this room */
extern void (*D_0023B270[2])(Thing *t);  /* (1, 0)'s steps */
extern void (*D_0023B278[2])(Thing *t);  /* (1, 1)'s */
extern void (*D_006FFFB8[])(Thing *t);  /* (2, 0)'s */
extern void (*D_006FFFD0[])(Thing *t);  /* (2, 1)'s */
extern void (*D_006F74F0[])(Thing *t, s32 a);   /* the wounds, by unk141 */
extern u8 D_006FFEE8[];
extern u8 D_0023B260[8];
extern void *D_0023B268;
extern u8 D_0023BFD8[4];         /* its motion dead, by unkB9E */
extern u8 D_0023BFDC[4];         /* away, by unkC2B */

void *memset(void *p, s32 c, u32 n);
u16 func_001ADEF0(s32 n);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_00340310(s16 rx, s16 ry, s16 rz, f32 *m);
s16 func_00346C50(const f32 *a, const f32 *b);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
void func_00576690(Thing *t, s8 n);
void func_005777B0(void *tbl, void *w);
void func_00577870(Thing *t, void *defs, void *ks);
void func_00577CA0(Thing *t, u8 motion);
void func_00578150(Thing *t, s16 motion, f32 start, f32 blend);
void func_00579A40(Thing *t, void *target);
s32 func_00579C10(Thing *t);
void func_006031B0(Thing *t);
s16 func_00603480(void);
s32 func_00604000(Thing *t, s32 a);
void func_00604750(Thing *t, f32 a, f32 b, s32 c, u8 d);
u8 *func_00605D80(Thing *t);
void func_0060EB00(Thing *t);
s32 func_0060F0C0(Thing *t, u8 *a, s16 n);
void func_0062CA30(Thing *t);
void func_006352F0(u8 *a);
void func_00635610(Thing *t);

void func_006BBB60(Thing *t, u8 act, u8 step);
void func_006BBBD0(Thing *t);
s32 func_006BBC80(Thing *t, s32 n);
void func_006BBF30(Thing *t, s32 motion);
s32 func_006BBFC0(Thing *t);
void func_006BC010(Thing *t);

#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: it can be hit */
#define TOLD(t)     FIELD(t, u8, 0xB1E)     /* what the one it grabs, or it, is told */
#define OF54F(o)    FIELD(o, u8, 0x54F)

/* Each frame. */
void func_006BADD0(Thing *t) {
    *(Vec3 *)t->prevPos = *(Vec3 *)t->pos;
    *(Rot4 *)t->prevRot = *(Rot4 *)t->rot;
    t->unk54A = 0x10;
    t->unkBA5 = 0;
    t->unkC82 = 0;
    t->unk32 = 0;
    t->unkC36 = 0;
    func_00579A40(t, t->target);
    func_0060EB00(t);
    if (t->unk13F != 0 && func_006BBC80(t, 0) != 0) {
        func_006BBBD0(t);
        func_00576690(t, 2);
    }
    t->unkC29 = t->unkBA3;
    if (t->hp <= 0) {
        t->unkC94 |= 0x201;
    } else {
        t->unkC94 &= ~0x201;
    }
    t->unkC94 &= ~8;
    D_006FFED0[t->act[0]](t);
    t->unk54A |= 0x25;
    t->unkBA5 = 1;
    if (t->unkC82 == 0) {
        func_0062CA30(t);
    }
    func_006031B0(t);
    func_00577870(t, D_006FFEE8, t->unkD1C);
    func_00576690(t, t->unkC36);
}

/* Action 0: starts, as its set says. */
void func_006BAF40(Thing *t) {
    s32 away;

    func_00340310(t->rot[0], t->rot[1], t->rot[2], (f32 *)((u8 *)t + 0x50));
    t->visible = 1;
    FIELD(t, f32, 0xF0) = 1.0f;
    t->unkC80 = 0;
    t->unk520 = -1;
    t->unkC2E = 0;
    t->unkBA5 = 1;
    t->unkC94 |= 0x201;
    FIELD(t, u8, 0xC9A) = 0xFF;
    t->unkC9B = 0xFF;
    t->unk190 = 0x20FFFF;
    t->unk194 = 0;
    t->unk1A8 = 0;
    t->unk1D8 = D_0023B268;
    t->unk551 = 0;
    t->unk552 = 0;
    t->unkD2C = 0;
    t->unkD40 = 0;
    memset(t->unkBE8, 0, 4);
    memset(&t->unkC, 0, 8);
    if (D_00306590.unk1C != D_0071A030[t->set].room) {
        t->act[0] = 5;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        return;
    }
    if (D_0071A030[t->set].unk45 & 3) {
        func_006BBF30(t, D_0023BFD8[t->unkB9E]);
        t->act[0] = 4;
        t->act[1] = t->unkB9E;
        t->act[2] = 0;
        t->act[3] = 0;
        t->hp = 0;
        t->visible = 0;
    } else if ((away = t->unkC2B) != 0) {
        func_006BBF30(t, D_0023BFDC[(u8)away]);
        t->act[0] = 5;
        t->act[1] = t->unkC2B;
        t->act[2] = 0;
        t->act[3] = 0;
        t->visible = 0;
        return;
    } else {
        func_006BBF30(t, 0);
        t->unkBA3 = 0;
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        func_006BBBD0(t);
    }
    t->unkC36 = 1;
}

/* Action 1: in hiding. */
#ifndef VERSION_F2
void func_006BB110(Thing *t) {
    if (t->unkB9C != 1) {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, t->unkD55);
    }
    func_00604000(t, 0xFA0);
    D_0023B240[t->act[1]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006BB110(Thing *t) {
    if (t->unkB9C != 1) {
        func_00604750(t, t->unkBCC, t->unkBD0, t->unkC8C, t->unkD55);
    }
    ((s16 (*)(Thing *)) D_0023B240[t->act[1]])(t);
}
#endif

void func_006BB180(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 0;
    D_0023B270[t->act[2]](t);
}

void func_006BB1C0(Thing *t) {
    t->act[2]++;
    t->unk10 = 0x1E;
    func_006BBF30(t, (func_001ADEF0(1) & 0xFFFF) % 3);
    func_0055C4E0(t);
}

/* Someone within its reach of 250 and 500 away. */
#define NEAR(t) (func_00604000(t, 0xFA) != 0 && (t)->target != NULL && (t)->unkBD4 <= 500.0f)

/* Makes a sound now and then. */
void func_006BB230(Thing *t) {
    if (--t->unk10 <= 0) {
        t->unk10 = GAME(0x1E, 0x96);
        func_001B79B0(t, (func_001ADEF0(1) & 0xFFFF) % 2 + 0x32, 0);
    }
    if (NEAR(t)) {
        func_006BBB60(t, 2, 0);
    }
}

#ifndef VERSION_F2
void func_006BB2F0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 0;
    D_0023B278[t->act[2]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006BB2F0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    t->visible = 0;
    ((s16 (*)(Thing *)) D_0023B278[t->act[2]])(t);
}
#endif

void func_006BB330(Thing *t) {
    t->act[2]++;
}

/* Waits out unkE first. */
void func_006BB340(Thing *t) {
    if (t->unkE <= 0) {
        t->unkE = 0;
        if (NEAR(t)) {
            func_006BBB60(t, 2, 0);
        }
    } else {
        t->unkE--;
    }
}

/* Action 2: out. */
void func_006BB3C0(Thing *t) {
    if (t->target != NULL) {
        D_0023B248[t->act[1]](t);
    }
}

void func_006BB400(Thing *t) {
    D_006FFFB8[t->act[2]](t);
}

void func_006BB420(Thing *t) {
    t->act[2]++;
    t->visible = 1;
    t->unk32 = 0xFF;
    func_006BBF30(t, 9);
}

void func_006BB450(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        TOLD(t) = 0;
        HURT(t) &= 0xFE;
        t->unkE = 0;
        func_006BBF30(t, (func_001ADEF0(1) & 0xFFFF) % 3);
        func_0055C4E0(t);
    }
}

/* Told (1) that someone is in its arms: holds them; else back after 300 frames with nobody near. */
#ifndef VERSION_F2
void func_006BB4E0(Thing *t) {
    func_0055C030(t, 1.0f);
    if (TOLD(t) == 1) {
        if (func_00579C10(t) != 0) {
            if (t->unkB1F == 0) {
                t->unkC39 = 0;
            } else {
                t->unkC39 = 1;
            }
            func_006BBB60(t, 2, 1);
        }
    } else if (!(t->unkBD4 < 500.0f)) {
        if (t->unkE != 0) {
            if (--t->unkE <= 0) {
                HURT(t) |= 1;
                func_006BBB60(t, 3, 0);
            }
        } else {
            t->unkE = 0x12C / D_0023BF7C;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006BB4E0(Thing *t) {
    func_0055C030(t, 1.0f);
    if (t->unkB1E == 1) {
        if (func_00579C10(t) != 0) {
            if (t->unkB1F == 0) {
                t->unkC39 = 0;
            } else {
                t->unkC39 = 1;
            }
            func_006BBB60(t, 2, 1);
            t->unkC94 |= 0x2000;
        }
    } else if (!(t->unkBD4 < 500.0f)) {
        if (t->unkE != 0) {
            t->unkE--;
            if (t->unkE <= 0) {
                t->parts[0x21] |= 1;
                func_006BBB60(t, 3, 0);
            }
        } else {
            t->unkE = (s16)(0x12C / (s32)D_0023BF7C);
        }
    }
}
#endif

/* Its motion for the side they are on (unkC39). */
#define SIDE_MOTION(t, a, b) \
    do { \
        if ((t)->unkC39 != 0) { \
            func_006BBF30(t, a); \
        } else { \
            func_006BBF30(t, b); \
        } \
    } while (0)

/* Holds its target (their motion 0xB0); goes back when they get loose. */
#ifndef VERSION_F2
void func_006BB5E0(Thing *t) {
    u8 *o = t->target;

    t->unk54A = 0x2C;
    if (OF54F(o) != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        func_006BBB60(t, 3, 0);
    }
    D_006FFFD0[t->act[2]](t);
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006BB5E0(Thing *t) {
    t->unk54A = 0x2C;
    t->unkC94 |= 0x2000;
    if (FIELD(t->target, u8, 0x54B) != 0xB0) {
        if ((t->act[2] >= 2) && (t->act[2] < 5)) {
            func_006BBB60(t, 3, 0);
            t->unkC94 &= ~0x2000;
        }
    }
    ((s16 (*)(Thing *)) D_006FFFD0[t->act[2]])(t);
}
#endif

void func_006BB660(Thing *t) {
    t->act[2]++;
    t->unk10 = 0x3C / D_0023BF7C;
    HURT(t) |= 1;
}

#ifndef VERSION_F2
void func_006BB6A0(Thing *t) {
    u8 *o = t->target;

    if (OF54F(o) == 0xB0) {
        t->act[2] += 2;
        t->unkE = 3;
        SIDE_MOTION(t, 4, 7);
        func_0055C4E0(t);
        TOLD(o) = 0x62;
    } else if (--t->unk10 <= 0) {
        func_006BBB60(t, 3, 0);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006BB6A0(Thing *t) {
    u8 *temp_s0;

    temp_s0 = t->target;
    if (FIELD(temp_s0, u8, 0x54B) == 0xB0) {
        t->act[2] += 2;
        t->unkE = 3;
        if (t->unkC39 != 0) {
            func_006BBF30(t, 4);
        } else {
            func_006BBF30(t, 7);
        }
        func_0055C4E0(t);
        FIELD(temp_s0, s8, 0xB36) = 0x62;
        return;
    }
    t->unk10--;
    if (t->unk10 <= 0) {
        func_006BBB60(t, 3, 0);
        t->unkC94 &= ~0x2000;
    }
}
#endif

void func_006BB750(Thing *t) {
    if (TOLD(t) == 6) {
        t->act[2] = 5;
        SIDE_MOTION(t, 5, 8);
        t->unk32 = 0xFF;
    } else if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 3;
        SIDE_MOTION(t, 4, 7);
        func_0055C4E0(t);
    }
}

/* Three turns of its motion, then it lets go (0x63); sooner when told so (4 to 6). */
void func_006BB820(Thing *t) {
    u8 *o = t->target;

    if (TOLD(t) == 5) {
        t->act[2] = 5;
        SIDE_MOTION(t, 5, 8);
        t->unk32 = 0xFF;
    } else if (TOLD(t) == 4 || TOLD(t) == 6) {
        t->act[2] = 5;
        SIDE_MOTION(t, 5, 8);
        t->unk32 = 0xFF;
    } else if (func_0055C030(t, 1.0f) == 1 && --t->unkE <= 0) {
        t->act[2] = 5;
        TOLD(o) = 0x63;
    }
}

void func_006BB920(Thing *t) {
    t->unk32 = 0xFF;
    if (func_0055C030(t, 1.0f) > 0) {
        func_006BBB60(t, 3, 0);
    }
}

/* Action 3: back into hiding (dead: action 4). */
void func_006BB970(Thing *t) {
    D_0071A030[t->set].unk45 |= 0x10;
    D_0023B250[t->act[1]](t);
}

void func_006BB9C0(Thing *t) {
    t->unk32 = 0xFF;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_006BBF30(t, 0xA);
        HURT(t) |= 1;
        break;
    case 1:
        if (func_0055C030(t, 1.0f) > 0) {
            if (D_0071A030[t->set].unk45 & 1) {
                func_006BBB60(t, 4, 0);
            } else {
                func_006BBB60(t, 1, 1);
            }
        }
        break;
    }
}

/* Action 4: dead. */
void func_006BBAA0(Thing *t) {
    D_0023B254[t->act[1]](t);
}

void func_006BBAC0(Thing *t) {
    t->visible = 0;
    t->unk32 = 0xFF;
}

/* Action 5: away; into hiding when it's here. */
void func_006BBAD0(Thing *t) {
    D_0023B258[t->act[1]](t);
}

void func_006BBAF0(Thing *t) {
    t->unk32 = 0xFF;
    t->unkC94 |= 0x209;
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        t->visible = 0;
        func_006BBF30(t, 0);
        t->act[0] = 1;
        t->act[1] = 0;
        t->act[2] = 0;
        t->act[3] = 0;
        break;
    }
}

/* To action act, step step. */
void func_006BBB60(Thing *t, u8 act, u8 step) {
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    t->act[0] = act;
    t->act[1] = step;
    t->act[2] = 0;
    t->act[3] = 0;
    func_006BBBD0(t);
    t->unkC36 = 1;
}

/* (does nothing) */
void func_006BBBB0(Thing *t);
#ifdef NON_MATCHING   /* the original keeps the tests of an empty switch */
void func_006BBBB0(Thing *t) {
    if (t->target != NULL) {
        switch (t->act[2]) {
        case 0:
            break;
        }
    }
}
#endif

/* The timers of its new action. */
#ifdef NON_MATCHING   /* its registers */
void func_006BBBD0(Thing *t) {
    t->unkE = 0;
    t->unkC = 0;
    switch (t->act[0]) {
    case 1:
        switch (t->act[1]) {
        case 0:
            t->unkE = func_00603480();
            break;
        case 1:
            t->unkE = 0x5A;
            break;
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        break;
    }
    func_006BBBB0(t);
}
#endif

/* Hit (unk13F): it lets go, and goes back in or dies (func_0060F0C0: 1). */
s32 func_006BBC80(Thing *t, s32 n) {
    u8 *o = func_00605D80(t);
    u8 dead;

    t->unk11C = (struct DrawObjFull *)o;
    if (t->unkB1E == 1) {
        t->unkB1E = 0;
        if (o != NULL && (o[2] == 0 || o[2] == 1)) {
            TOLD(o) = 6;
        }
    }
    if (o != NULL) {
        t->unkB1F = (u32)(u16)((u16)(func_00346C50(t->pos, (f32 *)(o + 0x38)) - t->rot[1]) + 0x4000) >> 15;
    } else {
        t->unkB1F = 0;
    }
    D_006F74F0[FIELD(t, u8, 0x141)](t, 0x3B);
    if (FIELD(t, s32, 0x138) > 0) {
        func_006352F0(o);
    }
    dead = func_0060F0C0(t, o, 0x3E8);
    if (dead == 2) {
        dead = 0;
    }
    t->unkBE8[0] = t->act[0];
    t->unkBE8[1] = t->act[1];
    func_001B79B0(t, (func_001ADEF0(1) & 0xFFFF) % 2 + 0x30, 0);
    if (t->act[0] == 2) {
        HURT(t) |= 1;
        switch (t->act[1]) {
        case 1:
            if (t->act[2] < 5) {
                if (FIELD(t, u8 *, 0xB24) != NULL) {
                    TOLD(FIELD(t, u8 *, 0xB24)) = 6;
                    t->unkB1E = 6;
                }
                func_00635610(t);
                if (dead) {
                    func_006BC010(t);
                } else {
                    func_006BBFC0(t);
                }
            } else if (dead) {
                func_006BC010(t);
            } else {
                func_005777B0(D_0023B260, t->unkD1C);
            }
            break;
        default:
            if (dead) {
                func_006BC010(t);
            } else {
                func_006BBFC0(t);
            }
            break;
        }
    } else if (t->act[0] == 3) {
        func_005777B0(D_0023B260, t->unkD1C);
    } else if (t->act[0] == 4) {
        func_005777B0(D_0023B260, t->unkD1C);
    } else if (dead) {
        func_006BC010(t);
    } else {
        func_006BBFC0(t);
    }
    if (dead == 1) {
        func_00577CA0(t, 0);
        D_0071A030[t->set].unk45 = 1;
    }
    return 1;
}

/* Its motion goes on, or motion starts (over 10 frames). */
#ifndef VERSION_F2
void func_006BBF30(Thing *t, s32 motion) {
    f32 blend = 10.0f * D_0023BF7C;

    if (t->unk520 != motion) {
        if (t->act[0] == 0) {
            blend = 0.0f;
        }
        func_00578150(t, motion, 0.0f, blend);
    } else {
        func_0055C030(t, 1.0f);
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_0057CB50(DrawObjFull *arg0, s32 arg1, f32 fparg0, f32 fparg1);

void func_006BBF30(Thing *t, s32 motion) {
    f32 var_f0;

    f32 var_f13;

    if ((s32)D_0023BF7C >= 0) {
        var_f0 = (f32)D_0023BF7C;
    } else {
        var_f0 = 2.0f * (f32)(((u8)D_0023BF7C >> 1) | (D_0023BF7C & 1));
    }
    var_f13 = 10.0f * var_f0;
    if (t->unk520 != motion) {
        if (t->act[0] == 0) {
            var_f13 = 0.0f;
        }
        F2_func_0057CB50((DrawObjFull *) t, (s16)((s64)motion), 0.0f, var_f13);
        return;
    }
    func_0055C030(t, 1.0f);
}
#endif

/* Hurt: back in. */
#ifndef VERSION_F2
s32 func_006BBFC0(Thing *t) {
    s32 r = 0;

    t->act[0] = 3;
    switch (FIELD(t, u8, 0x140)) {
    case 0:
    case 1:
    case 2:
        t->act[1] = 0;
        r = 1;
        break;
    }
    t->act[2] = 0;
    t->act[3] = 0;
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 func_006BBFC0(Thing *t) {
    t->act[0] = 3;
    t->act[1] = 0;
    t->act[2] = 0;
    t->act[3] = 0;
    return 1;
}
#endif

/* Dead. */
void func_006BC010(Thing *t) {
    t->act[0] = 4;
    t->act[1] = 0;
    t->act[2] = 0;
}

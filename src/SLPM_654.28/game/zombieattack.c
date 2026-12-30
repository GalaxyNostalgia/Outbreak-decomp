#include "common.h"
#include "thing.h"
#include "object.h"
#include "options.h"
#include "effect.h"
#include "game.h"
#include "enemy.h"

/* GAME.BIN: the zombies' attacks (their action 2, D_006E4AB0 by act[1]): they take hold of the one
   they go for (unk54F 0xB0: that one is held) and bite until it breaks loose, from the front (0),
   from behind (1), lying at its feet (2), through a window (7, 8); 0xA drops down on it. What the
   two tell each other goes through unkB1E: 2 bitten down, 3 falling, 4 let go, 5 hit off, 6 free,
   7 kicked, 0x62 held, 0x63 done. */

extern EnemySet D_0071A030[];
extern u8 D_0023BF7C;           /* frames per game frame */
extern f32 D_00239E18;          /* 2 pi */
extern u32 D_0048AD90[];        /* scene flags */
extern u8 D_00386310[];         /* per enemy set: a timer */
extern u8 D_006F75E0[4][8][8];  /* what it starts at: by difficulty, by unkC85, at random */
extern void (*D_006E4AB0[])(Thing *t);  /* the attacks */
extern void (*D_006E5440[])(Thing *t);  /* 0's steps */
extern void (*D_006E54A0[])(Thing *t);  /* 1's */
extern void (*D_006E54F0[])(Thing *t);  /* 2's */
extern void (*D_006E5580[])(Thing *t);  /* 8's */
extern Vec3 D_006E5428;         /* where it stands from the one it holds, by attack and step */
extern Vec3 D_006E5460;
extern Vec3 D_006E5470;
extern Vec3 D_006E5480;
extern Vec3 D_006E5490;
extern Vec3 D_006E54C0;
extern Vec3 D_006E54D0;
extern Vec3 D_006E54E0;
extern Vec3 D_006E5508;
extern Vec3 D_006E5548;         /* (from the window) */
extern Vec3 D_006E5568;
extern Vec3 D_006E5598;

u16 func_001ADEF0(s32 n);
s32 func_001AF440(u16 id);
s32 func_001AF4D0(void);
s32 func_001AF510(void);
void func_001B79B0(Thing *t, s32 sound, s32 a);
void func_0018F7C0(f32 *m);
void func_00191590(f32 *v, f32 a);
void func_00340310(s32 rx, s32 ry, s32 rz, f32 *m);
void func_003404F0(Vec3 *out, Vec3 *a, Vec3 *b);
void func_00340560(Vec3 *out, Vec3 *a, Vec3 *b);
void func_005403E0(s32 id, s32 on);
s8 func_0055C030(Thing *t, f32 speed);
void func_0055C4E0(Thing *t);
void func_0055BBD0(Thing *t, f32 a, void *set, s32 m, f32 b);
void func_00576690(Thing *t, s8 n);
u16 func_005795F0(Thing *t, s8 p);
u16 func_00579960(Thing *t, s8 n);
s32 func_00579C10(Thing *t);
void func_005A9960(Thing *t, u8 sound, s32 a);
void func_005AC3D0(Thing *t, f32 *m, f32 *pos, s32 kind);
f32 func_005E5B40(const f32 *p, u8 *sub, s32 want);
void func_006037B0(Thing *t, f32 *v, f32 *out);
void func_00676B70(Thing *t);
void func_00678180(Thing *t, u8 act, u8 step);
void func_00678E60(Thing *t, s32 motion, s8 mode);
void func_00679280(Thing *t, s32 motion, s8 mode, f32 frame);
void func_00679370(Thing *t, s32 motion, s8 mode);

void func_0060DC80(Thing *t, u8 n);
void func_0066BA50(Thing *t);
void func_0067AB10(Thing *t);

#define HURT(t)     FIELD(t, u8, 0x115)     /* & 1: it can be hit */
#define TOLD(t)     FIELD(t, u8, 0xB1E)     /* what the one it holds, or it, is told */
#define OF54F(o)    FIELD(o, u8, 0x54F)
#define MOVEX(t)    ((t)->unkCC)
#define MOVEY(t)    ((t)->unkD0)
#define MOVEZ(t)    ((t)->unkD4)
#define OPOS(o)     ((f32 *)((u8 *)(o) + 0x38))

/* v turned the way it faces. */
#define FACING(t, v)    func_00191590(&(v).x, D_00239E18 * ((t)->rot[1] & 0xFFFF) / 65536.0f)

/* At v from the one it holds. */
#define STAND(t, o, v) \
    (t)->pos[0] = OPOS(o)[0] + (v).x; \
    (t)->pos[2] = OPOS(o)[2] + (v).z;

/* At v from where its set placed it. */
#define ATSET(t, v) \
    (t)->pos[0] = (v).x + D_0071A030[(t)->set].pos[0]; \
    (t)->pos[2] = (v).z + D_0071A030[(t)->set].pos[2];

/* Its timer starts, by the difficulty and n. */
#ifdef NON_MATCHING   /* registers */
void func_0060DC80(Thing *t, u8 n) {
    s32 r = func_001ADEF0(1) & 0xFFFF;
    u8 *e = &D_00386310[t->set];

    *e = (&D_006F75E0[D_0048BF60.unkBA & 3][n][0])[r & 7];
}
#endif

/* It is away: its timer starts, longer when its room isn't this one's scenario. */
void func_00577CA0(Thing *t, u8 motion) {
    if (func_001AF510() == 1) {
        if (D_0048BF60.unk1D != func_001AF440(t->scenario)) {
            D_00386310[t->set] = D_006F75E0[D_0048BF60.unkBA & 3][6][7];
            if (D_00386310[t->set] < 0xFD) {
                D_00386310[t->set] += 2;
            }
        } else {
            func_0060DC80(t, t->unkC85);
        }
    } else {
        func_0060DC80(t, t->unkC85);
    }
    t->unkB9E = motion;
    func_00576690(t, 9);
}

/* The turn to o (a player or an NPC); without one, the last. */
s32 func_00579B30(Thing *t, DrawObjFull *o) {
    s32 d = t->unkBD8;

    if (o == NULL) {
        return d;
    }
    if (FIELD(o, u8, 2) == 0) {
        d = (s16)func_005795F0(t, FIELD(o, s8, 3));
    } else if (FIELD(o, u8, 2) == 1) {
        d = (s16)func_00579960(t, FIELD(o, s8, 3));
    }
    return d;
}

/* Motion m of its own set, on every layer. */
void func_0055BC70(Thing *t, f32 start, s32 m, f32 blend) {
    func_0055BBD0(t, start, t->anims, m, blend);
}

/* Its motion 0x64, played on. */
void func_00579B90(Thing *t) {
    switch (t->act[2]) {
    case 0:
        t->act[2]++;
        func_0055BC70(t, 0.0f, 0x64, 0.0f);
        func_0055C4E0(t);
        break;
    case 1:
        func_0055C030(t, 1.0f);
        break;
    }
}

void func_00603F90(f32 *pos, s16 *rot) {
    f32 m[16];

    func_0018F7C0(m);
    func_00340310(rot[0], rot[1], rot[2], m);
    func_005AC3D0(NULL, m, pos, 1);
}

/* An attack, by step (none without someone to hold, but 0xB). */
void func_0066A950(Thing *t) {
    void *o = t->target;
    u8 step = t->act[1];

    if (step == 0xB || o != NULL) {
        D_006E4AB0[step](t);
    }
}

/* Attack 0: from the front. */
void func_0066A9A0(Thing *t) {
    void *o = t->target;

    t->unk54A = 0x2C;
    if (OF54F(o) != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        func_0067AB10(t);
        return;
    }
    D_006E5440[t->act[2]](t);
}

/* It has a second to get hold. */
void func_0066AA20(Thing *t) {
    t->act[2]++;
    t->unk10 = 60 / D_0023BF7C;
}

/* Held: it goes there in five frames. */
void func_0066AA50(Thing *t) {
    void *o = t->target;
    Vec3 v;

    if (OF54F(o) == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x3E, 0);
        v = D_006E5428;
        FACING(t, v);
        func_003404F0(&v, (Vec3 *)OPOS(o), &v);
        func_00340560((Vec3 *)&MOVEX(t), &v, (Vec3 *)t->pos);
        t->unkC = 5;
        TOLD(o) = 0x62;
        FIELD(t, u8, 0xCEF) = 0;
    } else if (--t->unk10 <= 0) {
        func_0067AB10(t);
    }
}

void func_0066AB50(Thing *t) {
    if (t->unkC > 0) {
        t->unkC--;
        t->pos[0] += MOVEX(t) / 5.0f;
        t->pos[2] += MOVEZ(t) / 5.0f;
    }
    t->unkC82 = 0;
    if (t->unkB1E == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x40, 0);
        return;
    }
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        t->unk10 = 0;
        func_00678E60(t, 0x5E, 0);
        func_0055C4E0(t);
    }
}

/* It bites, up to five times. */
void func_0066AC30(Thing *t) {
    void *o = t->target;
    Vec3 v = D_006E5460;
    u8 told;

    FACING(t, v);
    STAND(t, o, v);
    told = t->unkB1E;
    if (told == 5) {
        t->act[2] = 6;
        t->unk10 = 0x8A;
        func_00678E60(t, 0x41, 0);
    } else if (told == 3) {
        t->act[2]++;
        func_00678E60(t, 0x4C, 0);
        t->rot[1] += (s16)func_00579B30(t, o);
    } else if (told == 4 || told == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x40, 0);
    } else if (func_0055C030(t, 1.0f) == 1) {
        if (--t->unkE < 0) {
            t->act[2] = 6;
            func_00678E60(t, 0x40, 0);
            TOLD(o) = 0x63;
            return;
        }
        if (t->unkE & 1) {
            func_00678E60(t, 0x5D, 0);
        } else {
            func_00678E60(t, 0x5E, 0);
        }
        func_0055C4E0(t);
    }
}

/* On top of the one that fell. */
void func_0066AE30(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, GAME(0x5F, 0x29), 0);
        func_0055C4E0(t);
    }
}

/* It bites the one lying. */
void func_0066AEA0(Thing *t) {
    void *o = t->target;
    Vec3 v = D_006E5470;
    u8 told;

    FACING(t, v);
    STAND(t, o, v);
    told = t->unkB1E;
    if (told == 5) {
        t->act[2] = 6;
        t->unk10 = 0x6A;
        func_00678E60(t, 0x4F, 0);
    } else if (told == 4) {
        t->act[2] = 6;
        func_00678E60(t, 0x4E, 0);
    } else if (told == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    } else if (func_0055C030(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            t->act[2] = 7;
            TOLD(o) = 2;
            func_00678E60(t, 0x50, 0);
            return;
        }
        if (t->unkE & 1) {
            func_00678E60(t, 0x5F, 0);
        } else {
            func_00678E60(t, 0x60, 0);
        }
        func_0055C4E0(t);
    }
}

/* It is pushed off; at frame unk10 it is hurt by it. */
void func_0066B070(Thing *t) {
    t->unk54A &= ~0x20;
    if (func_0055C030(t, 1.0f) > 0) {
        func_0067AB10(t);
        return;
    }
    if (t->unk10 != 0 && t->layers[0].unk0 >= t->unk10) {
        t->unk10 = 0;
        t->hp -= 500;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        func_0066BA50(t);
    }
}

/* It gets up from it. */
void func_0066B120(Thing *t) {
    void *o = t->target;
    Vec3 v = D_006E5480;

    FACING(t, v);
    STAND(t, o, v);
    if (func_0055C030(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, GAME(0x52, 0x2E), 0);
    }
}

/* Attack 1: from behind. */
void func_0066B200(Thing *t) {
    void *o = t->target;

    t->unk54A = 0x2C;
    if (OF54F(o) != 0xB0 && t->act[2] > 1 && t->act[2] < 6) {
        func_0067AB10(t);
        return;
    }
    D_006E54A0[t->act[2]](t);
}

/* It has a second to get hold. */
void func_0066B280(Thing *t) {
    t->act[2]++;
    t->unk10 = 60 / D_0023BF7C;
}

/* Held: it goes there in five frames. */
void func_0066B2B0(Thing *t) {
    void *o = t->target;
    Vec3 v;

    if (OF54F(o) == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x42, 0);
        v = D_006E5490;
        FACING(t, v);
        func_003404F0(&v, (Vec3 *)OPOS(o), &v);
        func_00340560((Vec3 *)&MOVEX(t), &v, (Vec3 *)t->pos);
        t->unkC = 5;
        TOLD(o) = 0x62;
        FIELD(t, u8, 0xCEF) = 0;
    } else if (--t->unk10 <= 0) {
        func_0067AB10(t);
    }
}

void func_0066B3B0(Thing *t) {
    if (t->unkC > 0) {
        t->unkC--;
        t->pos[0] += MOVEX(t) / 5.0f;
        t->pos[2] += MOVEZ(t) / 5.0f;
    }
    if (t->unkB1E == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x44, 0);
        return;
    }
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        t->unk10 = 0;
        func_00678E60(t, 0x65, 0);
        func_0055C4E0(t);
    }
}

/* It bites, up to five times. */
void func_0066B490(Thing *t) {
    void *o = t->target;
    Vec3 v = D_006E54C0;
    u8 told;

    FACING(t, v);
    STAND(t, o, v);
    told = t->unkB1E;
    if (told == 5) {
        t->act[2] = 6;
        t->unk10 = 0x66;
        func_00678E60(t, 0x45, 0);
    } else if (told == 3) {
        t->act[2]++;
        func_00678E60(t, 0x53, 0);
        t->rot[1] += (s16)func_00579B30(t, o);
    } else if (told == 4 || told == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x44, 0);
    } else if (func_0055C030(t, 1.0f) == 1) {
        if (--t->unkE < 0) {
            t->act[2] = 6;
            TOLD(o) = 0x63;
            func_00678E60(t, 0x44, 0);
            return;
        }
        if (t->unkE & 1) {
            func_00678E60(t, 0x64, 0);
        } else {
            func_00678E60(t, 0x65, 0);
        }
    }
}

/* On top of the one that fell. */
void func_0066B680(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, GAME(0x5F, 0x29), 0);
        func_0055C4E0(t);
    }
}

/* It bites the one lying. */
void func_0066B6F0(Thing *t) {
    void *o = t->target;
    Vec3 v = D_006E54D0;
    u8 told;

    FACING(t, v);
    STAND(t, o, v);
    told = t->unkB1E;
    if (told == 5) {
        t->act[2] = 6;
        t->unk10 = 0x6C;
        func_00678E60(t, 0x4F, 0);
    } else if (told == 4) {
        t->act[2] = 6;
        func_00678E60(t, 0x4E, 0);
    } else if (told == 6) {
        t->act[2] = 6;
        func_00678E60(t, 0x52, 0);
    } else if (func_0055C030(t, 1.0f) == 2) {
        if (--t->unkE < 0) {
            t->act[2] = 7;
            TOLD(o) = 2;
            func_00678E60(t, 0x50, 0);
            return;
        }
        if (t->unkE & 1) {
            func_00678E60(t, 0x5F, 0);
        } else {
            func_00678E60(t, 0x60, 0);
        }
        func_0055C4E0(t);
    }
}

/* It is pushed off; at frame unk10 it is hurt by it. */
void func_0066B8C0(Thing *t) {
    t->unk54A &= ~0x20;
    if (func_0055C030(t, 1.0f) > 0) {
        func_0067AB10(t);
        return;
    }
    if (t->unk10 != 0 && t->layers[0].unk0 >= t->unk10) {
        t->unk10 = 0;
        t->hp -= 500;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        func_0066BA50(t);
    }
}

/* It gets up from it. */
void func_0066B970(Thing *t) {
    void *o = t->target;
    Vec3 v = D_006E54E0;

    FACING(t, v);
    STAND(t, o, v);
    if (func_0055C030(t, 1.0f) == 1) {
        t->act[2] = 6;
        func_00678E60(t, GAME(0x52, 0x2E), 0);
    }
}

/* Blood from its head (or what it has for one), backwards. */
void func_0066BA50(Thing *t) {
    Vec3 pos;
    Vec3 d;
    Vec3 v;
    s16 rot[4];
    Mat44 m = *FIELD(&FIELD(t->model, Mat44 *, 0x820), Mat44 *, (u8)((t->unkB9B & 1) ? 0xE : 0x15) * 4);

    pos.x = FIELD(&m, f32, 0x30);
    pos.y = FIELD(&m, f32, 0x34);
    pos.z = FIELD(&m, f32, 0x38);
    v.z = 10.0f;
    v.x = 0;
    v.y = 0;
    func_006037B0(t, &v.x, &d.x);
    pos.x += d.x;
    pos.y += d.y;
    pos.z += d.z;
    rot[0] = 0;
    rot[1] = t->rot[1] - 0x8000;
    rot[2] = 0;
    func_00603F90(&pos.x, rot);
}

/* Attack 2: lying, at its feet. */
void func_0066BB60(Thing *t) {
    void *o = t->target;

    t->unk54A = 0x2C;
    if (OF54F(o) != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        func_00678180(t, 1, 0x1C);
        return;
    }
    D_006E54F0[t->act[2]](t);
}

/* It has a second to get hold. */
void func_0066BBE0(Thing *t) {
    t->act[2]++;
    t->unk10 = 60 / D_0023BF7C;
}

void func_0066BC10(Thing *t) {
    void *o = t->target;
    Vec3 v = D_006E5508;

    if (OF54F(o) == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x48, 0);
        FACING(t, v);
        STAND(t, o, v);
        TOLD(o) = 0x62;
        FIELD(t, u8, 0xCEF) = 0;
    } else if (--t->unk10 <= 0) {
        func_00678180(t, 1, 0x19);
    }
}

/* On top of the one that fell. */
void func_0066BD10(Thing *t) {
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 4;
        func_00678E60(t, GAME(0x63, 0x25), 0);
        func_0055C4E0(t);
    }
}

/* It bites the leg until it is kicked or let go. */
void func_0066BD80(Thing *t) {
    void *o = t->target;

    if (t->unkB1E == 7) {
        t->act[2] = 5;
        t->hp -= 10;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        func_00678E60(t, GAME(0x4B, 0x27), 0);
    } else if (t->unkB1E == 4) {
        t->act[2] = 5;
        t->hp -= 10;
        if (t->hp <= 0) {
            t->hp = 1;
        }
        func_00678E60(t, GAME(0x4A, 0x26), 0);
    } else if (func_0055C030(t, 1.0f) == 1) {
        if (--t->unkE < 0) {
            t->act[2] = 5;
            TOLD(o) = 0x63;
            func_00678E60(t, GAME(0x4B, 0x27), 0);
        }
    }
}

void func_0066BEA0(Thing *t) {
    t->unk54A &= ~0x20;
    if (func_0055C030(t, 1.0f) > 0) {
        func_00678180(t, 1, 0x24);
    }
}

extern void (*D_006E5558[])(Thing *t);  /* 7's steps */

/* Attack 7: it breaks in through the window and waits there for someone to come near. */
void func_0066C600(Thing *t) {
    t->unk54A = 0xD;
    t->unkC82 = 1;
    D_006E5558[t->act[2]](t);
}

/* It goes there in 16 frames; its flag is set. */
void func_0066C630(Thing *t);
#ifdef NON_MATCHING   /* loads in another order */
void func_0066C630(Thing *t) {
    Vec3 v;
    f32 x;
    f32 z;

    t->unk32 = 0xFF;
    t->act[2]++;
    t->unk10 = 360 / D_0023BF7C;
    if ((D_0048AD90[t->unkBAC[3] >> 5] & (1 << (t->unkBAC[3] & 0x1F))) == 0) {
        func_005403E0(t->unkBAC[3], 1);
    }
    v = D_006E5548;
    FACING(t, v);
    x = (v.x + D_0071A030[t->set].pos[0] - t->pos[0]) / 16.0f;
    z = (v.z + D_0071A030[t->set].pos[2] - t->pos[2]) / 16.0f;
    MOVEX(t) = x;
    MOVEZ(t) = z;
    func_00678E60(t, 0x6A, 0);
}
#endif

void func_0066C790(Thing *t) {
    Vec3 v;

    t->unk32 = 0xFF;
    t->pos[0] += MOVEX(t);
    t->pos[2] += MOVEZ(t);
    func_0055C030(t, 1.0f);
    if (t->layers[0].unk0 >= 18.0f) {
        t->act[2]++;
        t->unkB1E = 0;
        HURT(t) &= ~1;
        func_00678E60(t, GAME(0x6B, 0x3A), 0);
        func_0055C4E0(t);
        v = D_006E5548;
        FACING(t, v);
        ATSET(t, v);
    }
}

/* It moans every six seconds; told 1, and with someone near, it reaches for them (8). */
void func_0066C8F0(Thing *t) {
    Vec3 v;

    func_0055C030(t, 1.0f);
    if (--t->unk10 <= 0) {
        t->unk10 = 360 / D_0023BF7C;
        func_001B79B0(t, (func_001ADEF0(1) & 0xFFFF) % 16 + 0x48, 0);
    }
    if (t->unkB1E == 1 && func_00579C10(t) != 0) {
        func_001B79B0(t, 0xE, 0);
        func_00678180(t, 2, 8);
    }
    v = D_006E5548;
    FACING(t, v);
    ATSET(t, v);
}

/* Attack 8: through the window. */
void func_0066CA80(Thing *t) {
    void *o = t->target;

    t->unk54A = 0x2C;
    t->unkC82 = 1;
    if (OF54F(o) != 0xB0 && t->act[2] > 1 && t->act[2] < 5) {
        func_00678180(t, 2, 7);
        return;
    }
    D_006E5580[t->act[2]](t);
}

/* It has a second to get hold. */
void func_0066CB00(Thing *t) {
    t->act[2]++;
    t->unk10 = 60 / D_0023BF7C;
}

void func_0066CB30(Thing *t) {
    void *o = t->target;
    Vec3 v;

    if (OF54F(o) == 0xB0) {
        t->act[2]++;
        func_00678E60(t, 0x6F, 0);
        v = D_006E5568;
        FACING(t, v);
        ATSET(t, v);
        TOLD(o) = 0x62;
    } else if (--t->unk10 <= 0) {
        func_00678180(t, 2, 7);
    }
}

void func_0066CC60(Thing *t) {
    Vec3 v = D_006E5568;

    FACING(t, v);
    ATSET(t, v);
    if (t->unkB1E == 6) {
        t->act[2] = 5;
        func_00678E60(t, GAME(0x23, 0x3E), 0);
        t->unk32 = 0xFF;
        return;
    }
    if (func_0055C030(t, 1.0f) > 0) {
        t->act[2]++;
        t->unkE = 5;
        func_00678E60(t, GAME(0x70, 0x3C), 0);
        func_0055C4E0(t);
    }
}

void func_0066CDB0(Thing *t) {
    void *o = t->target;
    Vec3 v = D_006E5568;
    u8 told;

    FACING(t, v);
    ATSET(t, v);
    told = t->unkB1E;
    if (told == 5) {
        t->act[2] = 5;
        func_00678E60(t, GAME(0x25, 0x3E), 0);
        t->unk32 = 0xFF;
    } else if (told == 3) {
        t->act[2]++;
        func_00678E60(t, GAME(0x6C, 0x3D), 0);
        t->unk32 = 0xFF;
    } else if (told == 4 || told == 6) {
        t->act[2] = 5;
        func_00678E60(t, GAME(0x25, 0x3E), 0);
        t->unk32 = 0xFF;
    } else if (func_0055C030(t, 1.0f) == 1) {
        if (--t->unkE <= 0) {
            t->act[2] = 4;
            TOLD(o) = 0x63;
            func_00678E60(t, GAME(0x6C, 0x3D), 0);
            t->unk32 = 0xFF;
            return;
        }
        func_00678E60(t, GAME(0x70, 0x3C), 0);
    }
}

/* It comes in over the one it pulled down. */
void func_0066CFA0(Thing *t) {
    void *o = t->target;

    t->unkC82 = 0;
    t->unk32 = 0xFF;
    if (func_0055C030(t, 1.0f) == 1) {
        TOLD(o) = 2;
        func_00678180(t, 5, 0x11);
        t->unkC2B = 0x11;
        func_00576690(t, 0x32);
    }
}

/* It falls back out and is away. */
void func_0066D030(Thing *t) {
    Vec3 v;

    t->unkC82 = 0;
    t->unk32 = 0xFF;
    v = D_006E5598;
    FACING(t, v);
    t->pos[0] += v.x;
    t->pos[2] += v.z;
    if (func_0055C030(t, 1.0f) > 0) {
        func_00577CA0(t, 8);
        D_0071A030[t->set].unk45 = 1;
        func_00678180(t, 4, 8);
    }
}

extern void (*D_006E55C8[])(Thing *t);  /* 0xA's steps */

/* Attack 0xA: it drops from above. */
void func_0066D380(Thing *t) {
    t->unk54A = 0x2C;
    t->unkBA5 = 1;
    t->unk32 = 0xFF;
    D_006E55C8[t->act[2]](t);
}

void func_0066D3C0(Thing *t) {
    t->act[2]++;
    MOVEY(t) = -12.0f;
    func_00679280(t, 0x24, 0, 50.0f);
    HURT(t) &= ~1;
    func_005A9960(t, 0x53, 1);
}

/* It falls, faster each frame, to the floor. */
void func_0066D430(Thing *t) {
    u8 kind;
    f32 y;

    func_0055C030(t, 0.0f);
    y = func_005E5B40(t->pos, &kind, 0xFF);
    t->pos[1] += MOVEY(t);
    if (t->pos[1] <= y) {
        t->act[2]++;
        t->pos[1] = y;
        HURT(t) |= 1;
    }
    MOVEY(t) -= 4.5f;
    if (MOVEY(t) <= -300.0f) {
        MOVEY(t) = -300.0f;
    }
}

void func_0066D4D0(Thing *t) {
    t->unkBA5 = 0;
    if (func_0055C030(t, 1.0f) > 0) {
        func_00678180(t, 4, 3);
    }
}

extern void (*D_0023AE10[2])(Thing *t); /* 0xB's steps */

/* Attack 0xB: it gets up to go on. */
void func_0066D520(Thing *t) {
    t->unk54A = 0xD;
    t->unk32 = 0xFF;
    D_0023AE10[t->act[2]](t);
}

void func_0066D550(Thing *t) {
    t->act[2]++;
    func_00679370(t, 0x73, 0);
    HURT(t) &= ~1;
}

void func_0066D5A0(Thing *t) {
    if (func_0055C030(t, 1.5f) > 0) {
        HURT(t) |= 1;
        func_00676B70(t);
    }
}

/* It let go: it stands again (0x1F with the network game on). */
void func_0067AB10(Thing *t) {
    if (func_001AF4D0() == 1) {
        func_00678180(t, 1, 0x1F);
    } else {
        func_00678180(t, 1, 6);
    }
}

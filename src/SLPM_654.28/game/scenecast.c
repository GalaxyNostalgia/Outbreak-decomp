#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "model.h"
#include "npc.h"
#include "thing.h"
#include "message.h"

/* A cutscene's file (dm<text><text><speaker>.bin of the room) and its cast: which players' characters,
   NPCs and enemies play its roles, and its things (gametask.c runs it). */

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
s32 sprintf(char *s, const char *fmt, ...);

/* A role (0x24 bytes, the last of a set's lists; 0xFFFF time: none). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 kind;           /* 0x04: 0 a character, 1 an NPC, 2 an enemy, 3 one of the players here */
    s16 id;             /* 0x06: the character; the NPC's model; the enemy's kind * 100 + its def; (3) 0: the owner */
    s16 unk8;
    s16 low;            /* 0x0A: 0: the detailed model */
    u8 unkC[8];
    s32 hands;          /* 0x14: -> 0xB8B (0: none, its scale is 1 then) */
    s32 shown;          /* 0x18: a bit per model part */
    u8 unk1C[8];
} MsgRole;

/* A motion a role needs (0x24 bytes, the fourth of a set's lists). */
typedef struct {
    u16 unk0;
    u16 time;           /* 0x02 */
    s16 unk4;
    s16 a;              /* 0x06 */
    s32 b;              /* 0x08 */
    u8 unkC[0x18];
} MsgRoleMotion;

extern void *D_00360E80[16][8];
extern void *D_00360AE0[16][7];
extern void *D_003612A0[][2];
extern void *D_003613B0[][2];
extern void *D_0023BD54;
extern void *D_0023BD58;
extern void *D_0023BD5C;
extern void *D_0023BD60;
extern void *D_0023BD64;
extern void *D_0023BD70;
extern void *D_0023BE88;
extern void *D_0023BE8C;
extern u8 *D_0023BD50;          /* the loaded messages' data */
extern s16 D_0023BB98;
extern DrawObjFull D_00476DD0[];

/* The players' characters in the scene already, by a role of their own and as one of the players here. */
extern s8 D_0070E4F0[0x20];
extern s8 D_0070E510[0x20];
extern s8 D_0023BE80;
extern s8 D_0023BE84;

void func_005BAFB0(s32 a);
void func_001D03A0(s32 base);
void func_001B0730(ObjModel *model);
s32 func_00191F70(u16 handle);
void func_001B0EF0(void);
void func_001B0C50(u16 *anims);
extern u8 D_0048D990[];
extern u8 D_0048CD00[];
extern u8 D_0048C070[];
void func_00651040(void);
void func_00687E90(void);
void func_00551DB0(void);
void func_005A9740(void);
void func_00590B60(void);
void func_005A74C0(void);
void func_006AC300(void);
void func_006200C0(void);
void func_00543580(void);
void func_00543C80(void);
void func_005A9C70(void);
void func_001B1C90(void);
void func_0018D730(void);

/* A scene's end: its things, motions and objects let go. */
void func_005BC690(void) {
    s32 i;
    u8 *t;
    s32 h;

    func_005BAFB0(0);
    func_001D03A0(0x10);
    t = D_0035FFD0.things;
    for (i = 0; i < 0x10; i++, t += 0x11A0) {
        if (*(s32 *)(t + 0x878) != 0) {
            func_001B0730((ObjModel *)(t + 0x70));
            if ((h = *(u16 *)(t + 0x1170)) != 0) {
                func_00191F70(h);
            }
        }
    }
    func_001B0EF0();
    func_001B0C50((u16 *)(D_0048D990 + 4));
    D_0048D990[0] = 0;
    D_0048D990[1] = 0;
    func_001B0C50((u16 *)(D_0048CD00 + 4));
    D_0048CD00[0] = 0;
    D_0048CD00[1] = 0;
    func_001B0C50((u16 *)(D_0048C070 + 4));
    D_0048C070[0] = 0;
    D_0048C070[1] = 0;
    func_00651040();
    func_00687E90();
    func_00551DB0();
    func_005A9740();
    func_00590B60();
    func_005A74C0();
    func_006AC300();
    func_006200C0();
    func_00543580();
    func_00543C80();
    func_005A9C70();
    func_001B1C90();
    func_0018D730();
}

extern char D_0070A1E0[];       /* "data/edit/eve/r%03d/dm%02d%02d%c.bin" */
extern char D_0070A210[];       /* "dm%02d%02d%c.bin" */
s32 func_0018D530(const char *name);
s32 func_001CFBB0(const char *name, void *buf, s32 flags, s32 size);
s32 func_001A96E0(const char *name, void *buf);
s32 func_005C08C0(s32 *file);

/* Loads the scene's file (1: it isn't there). */
s32 func_005BCD80(void) {
    char name[0x80];
    s32 n;

    if (D_0023BB98 != 1) {
        D_0023BD50 = D_00306590.unk68 + 0x40000;
        memset(name, 0, 0x80);
        if (D_00306590.unk17 == 0) {
            sprintf(name, D_0070A1E0, D_00306590.unk1A, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who + 'a');
            n = func_0018D530(name);
            if (func_001CFBB0(name, D_0023BD50, 1, n) == 0) {
                return 1;
            }
        } else {
            sprintf(name, D_0070A210, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who + 'a');
            n = func_001A96E0(name, D_0023BD50);
            if (n == 0) {
                return 1;
            }
        }
        *(s32 *)(D_0023BD50 + n) = -1;
    }
    return func_005C08C0((s32 *)D_0023BD50);
}

void func_005C00E0(void);
void func_005BFF40(void);
void func_005BFE90(s32 i);
void func_00631740(DrawObjFull *o, u8 chr, u8 low);
void func_005BB5A0(s32 slot, DrawObjFull *obj);
void func_005A5FC0(DrawObjFull *obj);
DrawObjFull *func_00651B20(u16 model, u8 high);
Thing *func_006881C0(u8 slot, u8 kind, u8 def, u8 high);
s32 func_00347340(void *o, s8 table, s32 index);
void func_00347580(void *o, s32 slot);
u8 *func_005C06B0(void);
extern char D_0070A270[];       /* "data\rom\tex\demo\r%03d\obj%02d_%02d_%c_%02d.tex" */
extern char D_0070A2B0[];       /* "data\rom\model\demo\r%03d\obj%02d_%02d_%c_%02d" */
extern char D_00320B50[][0x40];
extern char D_00320F50[][0x40];

/* What a role's file entry says of its object: its scale when it holds nothing, its parts. */
#define ROLE_PARTS(o, field, r, j)          \
    for (j = 0; j < 0x20; j++) {            \
        if ((r)->shown & (1 << j)) {        \
            (o)->field[j] = 1;              \
        } else {                            \
            (o)->field[j] = 0;              \
        }                                   \
    }

/* Puts the scene's characters and things in place. */
void func_005BF950(void);
#ifdef NON_MATCHING   /* register allocation */
void func_005BF950(void) {
    s32 i;
    s32 j;
    s32 enemies;
    MsgRole *r;
    DrawObjFull *o;
    Thing *e;
    u8 *t;
    s32 k;
    s32 *m;
    s32 id;

    func_005C00E0();
    func_005BFF40();
    enemies = 0;
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        r = D_00360E80[i][7];
        if (r->time == 0xFFFF) {
            continue;
        }
        switch (r->kind) {
        case 0:
            o = (DrawObjFull *)D_0035FFD0.sets[i].id;
            if (o == NULL) {
                break;
            }
            o->unk1E2 = D_00306590.unk1C;
            func_00631740(o, o->unkB98, o->unk54D);
            func_005BB5A0(o->kind, o);
            o->unkB8B = r->hands;
            if (o->unkB8B == 0) {
                o->unkB4[2] = o->unkB4[1] = o->unkB4[0] = 1.0f;
                func_005A5FC0(o);
            }
            ROLE_PARTS(o, unkF4, r, j)
            func_005BFE90(i);
            break;
        case 1:
            o = func_00651B20(r->id, r->low ^ 1);
            o->unk1E2 = D_00306590.unk1C;
            for (j = 0; j < ((Slot1468 *)o->model)->nparts; j++) {
                o->unkF4[j] = 1;
            }
            D_0035FFD0.sets[i].type = 1;
            D_0035FFD0.sets[i].id = (s32)o;
            o->unkB8B = r->hands;
            if (o->unkB8B == 0) {
                o->unkB4[2] = o->unkB4[1] = o->unkB4[0] = 1.0f;
                func_005A5FC0(o);
            }
            if (D_00306590.unk17 == 0) {
                if (func_00347340(o, 0, o->unkBB4) != 0) {
                    func_00347580(o, o->unkBB4);
                }
            }
            ROLE_PARTS(o, unkF4, r, j)
            func_005BFE90(i);
            break;
        case 2:
            id = r->id;
            e = func_006881C0(enemies, id / 100, id % 100, r->low ^ 1);
            D_0035FFD0.sets[i].type = 2;
            D_0035FFD0.sets[i].id = (s32)e;
            e->unkBA6 = 1;
            FIELD(e, u8, 0xB8B) = r->hands;
            enemies++;
            if (FIELD(e, u8, 0xB8B) == 0) {
                e->scale[2] = e->scale[1] = e->scale[0] = 1.0f;
            }
            ROLE_PARTS(e, parts, r, j)
            break;
        case 3:
            o = (DrawObjFull *)D_0035FFD0.sets[i].id;
            if (o == NULL) {
                break;
            }
            o->unk1E2 = D_00306590.unk1C;
            if (o->unkB98 == 0xFF) {
                break;
            }
            func_00631740(o, o->unkB98, o->unk54D);
            func_005BB5A0(o->kind, o);
            o->unkB8B = r->hands;
            if (o->unkB8B == 0) {
                o->unkB4[2] = o->unkB4[1] = o->unkB4[0] = 1.0f;
                func_005A5FC0(o);
            }
            ROLE_PARTS(o, unkF4, r, j)
            func_005BFE90(i);
            break;
        }
    }
    *(s32 *)D_0035FFD0.unk38 = enemies;
    for (k = 0; k < D_0035FFD0.unk18; k++) {
        m = D_00360AE0[k][2];

        if (((u16 *)m)[1] == 0xFFFF) {
            continue;
        }
        t = func_005C06B0();
        if (t == NULL) {
            continue;
        }
        FIELD(t, s32, 0x117C) = m[1];
        FIELD(t, s32, 0x1180) = m[2];
        t[3] = 0;
        sprintf(D_00320F50[k], D_0070A270, D_00306590.unk1A, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who + 'a', m[2]);
        sprintf(D_00320B50[k], D_0070A2B0, D_00306590.unk1A, D_0035FFD0.a, D_0035FFD0.b, D_0035FFD0.who + 'a', m[2]);
    }
}
#endif

/* The motions a set's character needs (func_0064A6F0 loads them). */
#ifdef NON_MATCHING   /* the original keeps &sets[i].n in t0 */
void func_005BFE90(s32 i) {
    MsgRoleMotion *m = D_00360E80[i][3];
    s32 j;

    D_0035FFD0.sets[i].n = 0;
    if (m->time == 0xFFFF) {
        return;
    }
    for (j = 0; j < 15; j++) {
        if (m->time == 0xFFFF) {
            break;
        }
        D_0035FFD0.sets[i].n++;
        *(s32 *)D_0035FFD0.sets[i].a[j] = m->a;
        *(s32 *)D_0035FFD0.sets[i].b[j] = m->b;
        m++;
    }
}
#endif

void func_005BB710(s32 slot, DrawObjFull *obj);
void func_001B0E90(void);

/* The players' models let go. */
void func_005BFF40(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        func_005BB710(i, &D_00476DD0[i]);
    }
    func_001B0E90();
}

/* No characters in the scene yet but these, which have roles of their own. */
void func_005BFFA0(s8 *list, s8 n) {
    memset(D_0070E510, 0x88, 0x20);
    memset(D_0070E4F0, 0x88, 0x20);
    D_0023BE84 = 0;
    D_0023BE80 = 0;
    memcpy(D_0070E510, list, n);
    D_0023BE84 = n;
}

/* Is a character in the scene already (or none)? */
s32 func_005C0020(s32 chr) {
    s32 i;

    if (chr == 0xFF) {
        return 1;
    }
    for (i = 0; i < D_0023BE84; i++) {
        if (D_0070E510[i] == chr) {
            return 1;
        }
    }
    for (i = 0; i < D_0023BE80; i++) {
        if (D_0070E4F0[i] == chr) {
            return 1;
        }
    }
    return 0;
}

void func_005C00B0(s8 chr) {
    D_0070E4F0[D_0023BE80] = chr;
    D_0023BE80++;
}

DrawObjFull *func_005C0650(void);
void func_005C0720(DrawObjFull *o, MsgSet *s, s32 high);

/* Gives role i (r) to the player's character *who. */
#define CAST_PLAYER(i, r, who)                                      \
    {                                                               \
        o = func_005C0650();                                        \
        o->unkB98 = *(who);                                         \
        func_005C00B0(o->unkB98);                                   \
        func_005C0720(o, &D_0035FFD0.sets[i], (r)->low ^ 1);        \
        owner = 1;                                                  \
        cast++;                                                     \
    }

/* Which characters play the roles: their own ones, the one who set the scene off and the other
   players here, as long as there are some. */
#ifdef NON_MATCHING   /* register allocation (k across the leaves) */
void func_005C00E0(void) {
    s8 list[0x20];
    s32 cast;
    s32 owner;
    u8 *who;
    s32 i;
    MsgRole *r;
    s32 kinds;
    s32 k;
    s8 n;
    DrawObjFull *o;

    kinds = 0;
    cast = 0;
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        r = D_00360E80[i][7];
        if (r->time == 0xFFFF) {
            continue;
        }
        switch (r->kind) {
        case 0:
            kinds |= 1;
            break;
        case 3:
            kinds |= 2;
            break;
        }
    }
    if (kinds == 0) {
        return;
    }
    owner = 1;
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        r = D_00360E80[i][7];
        if (r->time != 0xFFFF && r->kind == 3 && r->id == 0) {
            owner = 0;
        }
    }
    n = 0;
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        r = D_00360E80[i][7];
        if (r->time != 0xFFFF && r->kind == 0) {
            list[n] = r->id;
            n++;
        }
    }
    func_005BFFA0(list, n);
    for (i = 0; i < D_0035FFD0.unk16; i++) {
        r = D_00360E80[i][7];
        if (r->time == 0xFFFF) {
            continue;
        }
        switch (r->kind) {
        case 0:
            o = func_005C0650();
            o->unkB98 = r->id;
            func_005C0720(o, &D_0035FFD0.sets[i], r->low ^ 1);
            func_005C00B0(o->unkB98);
            cast++;
            break;
        case 3:
            if (r->id == 0) {
                if (D_0035FFD0.owner == 0) {
                    for (k = 0; k < D_0035FFD0.n; k++) {
                        who = &D_0035FFD0.chr[k];
                        if (func_005C0020(*who) == 0) {
                            CAST_PLAYER(i, r, who)
                            break;
                        }
                    }
                } else if (func_005C0020(D_0035FFD0.chr[D_0035FFD0.owner - 1]) == 0) {
                    CAST_PLAYER(i, r, &D_0035FFD0.chr[D_0035FFD0.owner - 1])
                } else {
                    for (k = 0; k < D_0035FFD0.n; k++) {
                        who = &D_0035FFD0.chr[k];
                        if (func_005C0020(*who) == 0) {
                            CAST_PLAYER(i, r, who)
                            break;
                        }
                    }
                }
            } else if (D_0035FFD0.n - (cast + 1) >= 0 && owner != 0) {
                for (k = 0; k < D_0035FFD0.n; k++) {
                    who = &D_0035FFD0.chr[k];
                    if (func_005C0020(*who) == 0) {
                        CAST_PLAYER(i, r, who)
                        break;
                    }
                }
            }
            break;
        }
    }
}
#endif

/* One of the message's 8 characters not in use. */
DrawObjFull *func_005C0650(void) {
    DrawObjFull *o = D_0035FFD0.objs;
    s32 i;

    if (o == NULL) {
        return NULL;
    }
    for (i = 0; i < 8; i++, o++) {
        if (o->active == 0) {
            o->kind = i;
            return o;
        }
    }
    return NULL;
}

/* One of its 16 things. */
#ifdef NON_MATCHING   /* the address of 0x1198 in a register */
u8 *func_005C06B0(void) {
    u8 *t = D_0035FFD0.things;
    s32 i;

    if (t == NULL) {
        return NULL;
    }
    for (i = 0; i < 0x10; i++, t += 0x11A0) {
        if ((s8)t[0] == 0 && FIELD(t, s32, 0x1198) == 0) {
            t[2] = 10;
            FIELD(t, s32, 0x1198) = 1;
            return t;
        }
    }
    return NULL;
}
#endif

/* Sets one of the message's characters up as unkB98, from the player who is it when there is one (whose
   model it takes when it's the detailed one). */
#ifdef NON_MATCHING   /* the character's copy for the loop */
#ifndef VERSION_F2
void func_005C0720(DrawObjFull *o, MsgSet *s, s32 high) {
    s32 i;
    u8 chr;
    s8 who;
    u8 kind;
    s32 c;

    who = -1;
    chr = o->unkB98;
    c = chr;
    for (i = 0; i < 8; i++) {
        if (D_0035FFD0.chr[i] == c) {
            s->unk1[1] = 0;
            kind = o->kind;
            memcpy(o, &D_00476DD0[i], sizeof(DrawObjFull));
            o->kind = kind;
            who = i;
            goto found;
        }
    }
    s->unk1[1] = 1;
found:
    o->active = 1;
    o->visible = 0;
    o->act[0] = 6;
    o->act[3] = 0;
    o->act[2] = 0;
    o->act[1] = 0;
    o->unkB38 = 0;
    o->unkBB4 = 0;
    o->unkB98 = chr;
    o->unk1E2 = D_00306590.unk1C;
    memset(&o->unkB3C, 0, 0x50);
    s->type = 0;
    s->id = (s32)o;
    s->unk1[2] = high;
    o->unk54D = high;
    s->unk1[0] = who;
    if (who != -1 && (s8)s->unk1[2] == 1) {
        s->unk1[1] = 1;
        func_005BB710(who, &D_00476DD0[who]);
        D_0035FFD0.chr[who] = 0xFF;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_005C0720(DrawObjFull *o, MsgSet *s, s32 high) {
    s64 temp_s3_2;
    s64 var_s4;
    s64 var_s6;
    u8 temp_s3;

    u8 temp_s5;

    var_s6 = 0;
    var_s4 = -1;
    temp_s5 = o->unkB98;
loop_4:
    if (var_s6 >= 8) {
        s->unk1[1] = 1;
    } else if (D_0035FFD0.chr[var_s6] == temp_s5) {
        s->unk1[1] = 0;
        temp_s3 = o->kind;
        memcpy(o, &D_00476DD0[var_s6], 0x1100);
        o->kind = temp_s3;
        var_s4 = (s8)(var_s6);
    } else {
        var_s6 += 1;
        goto loop_4;
    }
    o->active = 1;
    o->visible = 0;
    o->act[0] = 6;
    o->act[3] = 0;
    o->act[2] = 0;
    o->act[1] = 0;
    o->unkB38 = 0;
    o->unkBB4 = 0;
    o->unkB98 = temp_s5;
    o->unk1E2 = D_00306590.unk1C;
    memset(&o->unkB3C, 0, 0x50);
    s->type = 0;
    s->id = (s32)o;
    temp_s3_2 = (s8)(var_s4);
    s->unk1[2] = (u8)high;
    o->unk54D = (u8)high;
    s->unk1[0] = (u8)var_s4;
    if ((temp_s3_2 != -1) && ((s8)s->unk1[2] == 1)) {
        s->unk1[1] = 1;
        func_005BB710((s32)temp_s3_2, &D_00476DD0[temp_s3_2]);
        D_0035FFD0.chr[temp_s3_2] = 0xFF;
    }
}
#endif
#endif

#define ALIGNED(n) ((n) & ~3)

/* Finds the parts of a scene's file: 0, or 1 when it ends after the actions. */
s32 func_005C08C0(s32 *file) {
    u8 *p = (u8 *)file;
    s32 n;
    s32 i;
    s32 j;
    s32 m;

    D_0035FFD0.room2[0] = file[1];
    D_0035FFD0.room2[1] = file[2];
    D_0035FFD0.room2[2] = file[3];
    D_0035FFD0.count = file[8];
    n = file[9];
    D_0035FFD0.unk14 = n;
    p += 0x28;
    D_0023BD60 = p;
    p += ALIGNED(n * 0x10);
    n--;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            m = *(s32 *)p;
            p += 4;
            D_003613B0[i][j] = p;
            p += ALIGNED(m * 0x38);
        }
    }
    n = *(s32 *)p;
    p += 4;
    D_0023BD74 = (MsgCue *)p;
    p += ALIGNED(n * 0x18);
    n = *(s32 *)p;
    p += 4;
    D_0035FFD0.unk2E = n;
    D_0023BD70 = p;
    p += ALIGNED(n * 0x24);
    n = *(s32 *)p;
    p += 4;
    D_0035FFD0.unk16 = n;
    D_0023BD58 = p;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 8; j++) {
            m = *(s32 *)p;
            p += 4;
            D_00360E80[i][j] = p;
            p += ALIGNED(m * 0x24);
        }
    }
    n = *(s32 *)p;
    p += 4;
    D_0035FFD0.unk18 = n;
    D_0023BD54 = p;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 7; j++) {
            m = *(s32 *)p;
            p += 4;
            D_00360AE0[i][j] = p;
            p += ALIGNED(m * 0x24);
        }
    }
    n = *(s32 *)p;
    p += 4;
    D_0023BD6C = (MsgAction *)p;
    D_0035FFD0.n2 = n;
    p += ALIGNED(n * 0x28);
    n = *(s32 *)p;
    p += 4;
    if (n == -1) {
        D_0035FFD0.unk1C = 0;
        D_0023BD5C = NULL;
        D_0035FFD0.n3 = 0;
        D_0023BD68 = NULL;
        return 1;
    }
    D_0035FFD0.unk1C = n;
    D_0023BD5C = p;
    for (i = 0; i < n; i++) {
        for (j = 0; j < 2; j++) {
            m = *(s32 *)p;
            p += 4;
            D_003612A0[i][j] = p;
            p += ALIGNED(m * 0x30);
        }
    }
    n = *(s32 *)p;
    p += 4;
    D_0035FFD0.n3 = n;
    D_0023BD68 = (MsgCall *)p;
    p += ALIGNED(n * 0x28);
    n = *(s32 *)p;
    p += 4;
    D_0035FFD0.unk22 = n;
    D_0023BD64 = p;
    p += ALIGNED(n * 0x28);
    n = *(s32 *)p;
    p += 4;
    D_0035FFD0.unk20 = n;
    D_0023BE8C = p;
    p += ALIGNED(n * 0x10);
    D_0023BE88 = p;
    return 0;
}

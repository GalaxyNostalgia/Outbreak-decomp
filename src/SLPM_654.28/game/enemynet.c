#include "common.h"
#include "game.h"
#include "thing.h"
#include "enemy.h"
#include "options.h"

/* GAME.BIN: an enemy's events passed to the other players. Each event fills the message at
   D_0071A000 (0x30 bytes: the event, its kind, the enemy's set, then what the event needs),
   some of it as a bit stream (func_0060E700). */

/* Packs the low n bits of v at bit `bit` of *p (bits fill each byte from the bottom); the bit
   position after them goes to *out. Returns where the stream goes on. */
u8 *func_0060E700(s32 v, u8 *p, s8 bit, s8 n, s8 *out);
#ifdef NON_MATCHING   /* s8 locals' registers and re-extensions */
u8 *func_0060E700(s32 v, u8 *p, s8 bit, s8 n, s8 *out) {
    s8 done;
    s8 k;

    if (p == NULL) {
        return p;
    }
    if (n <= 0 || n > 32) {
        return p;
    }
    if (bit < 0 || bit >= 8) {
        return p;
    }
    for (done = 0; done < n; done += k) {
        k = 8 - bit;
        if (k >= n - done) {
            k = n - done;
        }
        *p &= (1 << bit) - 1;
        *p |= (v & ((1 << k) - 1)) << bit;
        bit += k;
        if (bit >= 8) {
            p++;
            bit = 0;
        }
        v >>= k;
    }
    *out = bit;
    return p;
}
#endif

/* A position, each coordinate as 18 bits. */
u8 *func_0060E940(f32 *v, u8 *p, s8 bit, s8 *out) {
    s8 b = bit;

    p = func_0060E700(v[0], p, b, 18, &b);
    p = func_0060E700(v[1], p, b, 18, &b);
    p = func_0060E700(v[2], p, b, 18, &b);
    *out = b;
    return p;
}

extern u8 D_0071A000[0x30];         /* the message */
extern EnemySet D_0071A030[];
extern u8 D_006DC780[];             /* per event: its kind */
extern u8 D_00386310[];

#define MSG8(o) (*(u8 *)&D_0071A000[o])
#define MSGS8(o) (*(s8 *)&D_0071A000[o])
#define MSG16(o) (*(s16 *)&D_0071A000[o])
#define MSGU16(o) (*(u16 *)&D_0071A000[o])
#define MSG32(o) (*(s32 *)&D_0071A000[o])
#define TF(T, o) (*(T *)((u8 *)t + (o)))
#define EF(T, o) (*(T *)((u8 *)e + (o)))

/* The enemy's place and heading kept in its set entry. */
#define SET_E_POS()                         \
    do {                                    \
        EF(s32, 0x10) = (s32)t->pos[0];     \
        EF(s32, 0x14) = (s32)t->pos[1];     \
        EF(s32, 0x18) = (s32)t->pos[2];     \
        EF(s32, 0xC) = TF(s16, 0x92);       \
    } while (0)

/* Its position into the bit stream at q (18 bits a coordinate, from bit 0). */
#define STREAM_POS(q)                                                   \
    (p = func_0060E700((s32)t->pos[0], (q), 0, 18, &bit),               \
     p = func_0060E700((s32)t->pos[1], p, bit, 18, &bit),               \
     func_0060E700((s32)t->pos[2], p, bit, 18, &bit))

void func_00605BA0(EnemySet *e);

void func_00605BA0(EnemySet *e) {
    e->unk45 &= 0xDF;
}

void func_0060EB40(Thing *t);

/* Enemy t's event se, for the other players: the message filled in (and some of the enemy's
   state kept in its set entry), *done counted up. Not for enemies of other scenarios. */
void func_00606500(Thing *t, s8 se, u8 *done);
#ifdef NON_MATCHING   /* written for the PC from the asm case by case (3048 insns); not attempted for matching */
void func_00606500(Thing *t, s8 se, u8 *done) {
    EnemySet *e;
    u8 *p;
    s8 bit;
    s32 i;
    s32 j;
    s32 x;

    if (t->unkB9C == 1) {
        return;
    }
    if (t->unkB9A != 0 && t->scenario != D_0071A030[t->set].room) {
        return;
    }
    (*done)++;
    MSGS8(0) = se;
    MSG8(1) = D_006DC780[se];
    MSG8(3) = t->set;
    e = &D_0071A030[t->set];
    switch (se) {
    case 0:
        SET_E_POS();
        EF(u8, 0x20) = TF(u8, 0xBA3);
        for (i = 0; i < 4; i++) {
            MSG8(4 + i) = t->act[i];
        }
        for (i = 0; i < 2; i++) {
            MSG16(8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xC) = TF(s16, 0x92);
        MSG8(0x27) = e->unk45;
        bit = 0;
        p = STREAM_POS(&D_0071A000[0xE]);
        p = func_0060E700(TF(u8, 0xBA3), p, bit, 4, &bit);
        for (i = 0; i < 4; i++) {
            p = func_0060E700(TF(s16, 0xBF8 + i * 2), p, bit, 13, &bit);
        }
        for (i = 0; i < 4; i++) {
            p = func_0060E700(TF(s16, 0xC0C + i * 2), p, bit, 13, &bit);
        }
        MSG8(0x26) = TF(u8, 0xC26);
        if (TF(u8 *, 0x24)[2] == 1) {
            MSG8(0x26) |= 0x80;
        }
        EF(u8, 7) = MSG8(0x26);
        func_00605BA0(e);
        break;
    case 1:
        SET_E_POS();
        EF(u8, 0x20) = TF(u8, 0xBA3);
        for (i = 0; i < 4; i++) {
            MSG8(4 + i) = t->act[i];
        }
        for (i = 0; i < 2; i++) {
            MSG16(8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xC) = TF(s16, 0x92);
        MSG8(0x1D) = e->unk45;
        bit = 0;
        p = STREAM_POS(&D_0071A000[0xE]);
        p = func_0060E700(TF(u8, 0xBA3), p, bit, 4, &bit);
        for (i = 0; i < 4; i++) {
            p = func_0060E700(TF(s16, 0xBF8 + i * 2), p, bit, 13, &bit);
        }
        MSG8(0x1C) = TF(u8, 0xC26);
        if (TF(u8 *, 0x24)[2] == 1) {
            MSG8(0x1C) |= 0x80;
        }
        EF(u8, 7) = MSG8(0x1C);
        func_00605BA0(e);
        break;
    case 2:
        SET_E_POS();
        EF(s16, 0x1C) = TF(s16, 0x544);
        for (i = 0; i < 4; i++) {
            MSG8(4 + i) = t->act[i];
        }
        for (i = 0; i < 2; i++) {
            MSG16(8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xC) = TF(s16, 0x92);
        MSG16(0xE) = TF(s16, 0x544);
        MSG8(0x10) = TF(u8, 0x149);
        MSG8(0x11) = TF(u8, 0x14B);
        MSG8(0x1D) = e->unk45;
        bit = 0;
        p = STREAM_POS(&D_0071A000[0x12]);
        p = func_0060E700(TF(u8, 0x148), p, bit, 5, &bit);
        p = func_0060E700(TF(u8, 0x14A), p, bit, 5, &bit);
        p = func_0060E700(TF(u8, 0x140), p, bit, 3, &bit);
        p = func_0060E700(TF(u8, 0x141), p, bit, 5, &bit);
        p = func_0060E700(TF(u8, 0xB1F), p, bit, 3, &bit);
        x = TF(s16, 0xC2E);
        if (x >= 0x400) {
            x = 0x3FF;
        }
        p = func_0060E700((s16)x, p, bit, 10, &bit);
        func_00605BA0(e);
        break;
    case 6:
        SET_E_POS();
        EF(u8, 0x20) = TF(u8, 0xBA3);
        for (i = 0; i < 4; i++) {
            MSG8(4 + i) = t->act[i];
        }
        MSG16(8) = TF(s16, 0xE);
        MSG16(0xA) = TF(s16, 0x92);
        MSG8(0x28) = e->unk45;
        MSG8(0xC) = (s32)(1.5f * TF(f32, 0xD00));
        MSG8(0xD) = (s32)(1.5f * TF(f32, 0xD04));
        MSG8(0xE) = (s32)(1.5f * TF(f32, 0xD08));
        bit = 0;
        p = STREAM_POS(&D_0071A000[0x10]);
        p = func_0060E700(TF(u8, 0xBA3), p, bit, 2, &bit);
        for (i = 0; i < 4; i++) {
            p = func_0060E700(TF(s16, 0xBF8 + i * 2), p, bit, 13, &bit);
        }
        for (i = 0; i < 6; i++) {
            p = func_0060E700(TF(s16, 0xC0C + i * 2), p, bit, 13, &bit);
        }
        MSG8(0xF) = TF(u8, 0xC26);
        if (TF(u8, 0xC25) == 1) {
            MSG8(0xF) |= 0x80;
        }
        EF(u8, 7) = MSG8(0xF);
        func_00605BA0(e);
        break;
    case 7:
        SET_E_POS();
        EF(u8, 0x20) = TF(u8, 0xBA3);
        for (i = 0; i < 4; i++) {
            MSG8(4 + i) = t->act[i];
        }
        MSG16(8) = TF(s16, 0xE);
        MSG16(0xA) = TF(s16, 0x92);
        MSG8(0x1E) = e->unk45;
        MSG8(0xC) = (s32)(1.5f * TF(f32, 0xD00));
        MSG8(0xD) = (s32)(1.5f * TF(f32, 0xD04));
        MSG8(0xE) = (s32)(1.5f * TF(f32, 0xD08));
        bit = 0;
        p = STREAM_POS(&D_0071A000[0x10]);
        p = func_0060E700(TF(u8, 0xBA3), p, bit, 2, &bit);
        for (i = 0; i < 4; i++) {
            p = func_0060E700(TF(s16, 0xBF8 + i * 2), p, bit, 13, &bit);
        }
        MSG8(0xF) = TF(u8, 0xC26);
        if (TF(u8 *, 0x24)[2] == 1) {
            MSG8(0xF) |= 0x80;
        }
        EF(u8, 7) = MSG8(0xF);
        func_00605BA0(e);
        break;
    case 8:
        EF(s16, 0x1C) = TF(s16, 0x544);
        MSG16(4) = TF(s16, 0x544);
        break;
    case 9:
        EF(u8, 0x21) = TF(u8, 0xB9E);
        MSG8(4) = D_00386310[t->set];
        MSG8(5) = TF(u8, 0xB9E);
        break;
    case 0xA:
        SET_E_POS();
        EF(u8, 0x20) = TF(u8, 0xBA3);
        EF(s16, 0x1C) = TF(s16, 0x544);
        for (i = 0; i < 4; i++) {
            MSG8(4 + i) = t->act[i];
        }
        for (i = 0; i < 2; i++) {
            MSG16(8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xC) = TF(s16, 0x92);
        MSG16(0xE) = TF(s16, 0x544);
        MSG8(0x18) = e->unk45;
        bit = 0;
        p = STREAM_POS(&D_0071A000[0x10]);
        p = func_0060E700(TF(u8, 0xBA3), p, bit, 4, &bit);
        break;
    case 0xE:
        SET_E_POS();
        for (i = 0; i < 4; i++) {
            MSG16(0xC + i * 2) = TF(s16, 0xBF8 + i * 2);
        }
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0x14) = TF(s16, 0x92);
        MSG16(0x16) = TF(s16, 0xE);
        MSG8(0x18) = t->act[1];
        MSG8(0x19) = TF(u8, 0xD21);
        MSG8(0x1A) = TF(u8, 0xC9B);
        MSG8(0x1B) = TF(u8, 0xD23);
        MSG8(0x1C) = TF(u8, 0xD24);
        break;
    case 0x11:
        SET_E_POS();
        EF(s16, 0x1C) = TF(s16, 0x544);
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0x10) = TF(s16, 0x92);
        MSG16(0x12) = TF(s16, 0x544);
        MSG8(0x16) = t->act[1];
        MSG16(0xC) = TF(s16, 0x10);
        MSG8(0x1D) = TF(u8, 0xB1F);
        MSG8(0x17) = TF(u8, 0x140);
        MSG8(0x18) = TF(u8, 0x148);
        MSG8(0x19) = TF(u8, 0x149);
        MSG8(0x1A) = TF(u8, 0x14A);
        MSG8(0x1B) = TF(u8, 0x14B);
        MSG8(0x1C) = TF(u8, 0x141);
        MSG8(0x1E) = TF(u8, 0x13E);
        MSG8(0x1F) = TF(u8, 0xD22);
        MSG8(0x20) = TF(u8, 0xD25);
        MSG16(0xE) = TF(s16, 0xD16);
        if (TF(s16, 0xD16) != 0) {
            MSG8(0x21) = TF(u8, 0xC26);
        }
        MSG16(0x14) = TF(s16, 0xC2E);
        break;
    case 0x12:
        SET_E_POS();
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = TF(s16, 0x92);
        MSG8(0xE) = TF(u8, 0xD21);
        MSG8(0xF) = TF(u8, 0xD25);
        MSG8(0x10) = TF(u8, 0xC26);
        MSG8(0x11) = TF(u8, 0xD26);
        break;
    case 0x13:
        SET_E_POS();
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = TF(s16, 0x92);
        for (i = 0; i < 4; i++) {
            MSG16(0xE + i * 2) = TF(s16, 0xBF8 + i * 2);
        }
        MSG8(0x16) = t->act[1];
        MSG8(0x17) = TF(u8, 0xC26);
        break;
    case 0x14:
        MSG16(0x4) = (s32)t->pos[0];
        break;
    case 0x18:
        for (i = 0; i < 4; i++) {
            MSG8(0x4 + i) = t->act[i];
            MSG16(0xC + i * 2) = TF(s16, 0xBF8 + i * 2);
        }
        for (i = 0; i < 2; i++) {
            MSG16(0x8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        break;
    case 0x19:
        for (i = 0; i < 4; i++) {
            MSG8(0x4 + i) = t->act[i];
            MSG16(0x8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        for (i = 0; i < 2; i++) {
            MSG16(0x8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        bit = 0;
        p = &MSG8(0xC);
        for (i = 0; i < 4; i++) {
            p = func_0060E700(TF(s16, 0xBF8 + i * 2), p, bit, 13, &bit);
        }
        for (i = 0; i < 6; i++) {
            p = func_0060E700(TF(s16, 0xC0C + i * 2), p, bit, 13, &bit);
        }
        break;
    case 0x1C:
        e->pos[0] = (s32)t->pos[0];
        e->pos[1] = (s32)t->pos[1];
        e->pos[2] = (s32)t->pos[2];
        e->rot[1] = t->rot[1];
        MSG8(0x6) = t->act[1];
        MSG16(0x4) = t->unkE;
        MSG8(0x7) = TF(u8, 0xCE7);
        break;
    case 0x1D:
        e->pos[0] = (s32)t->pos[0];
        e->pos[1] = (s32)t->pos[1];
        e->pos[2] = (s32)t->pos[2];
        e->rot[1] = t->rot[1];
        e->hp = t->hp;
        MSG16(0x4) = (s32)t->pos[0];
        MSG16(0x6) = (s32)t->pos[1];
        MSG16(0x8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = t->hp;
        MSG16(0x10) = TF(s16, 0xCE4);
        MSG8(0x12) = TF(u8, 0x148);
        MSG8(0x13) = TF(u8, 0x149);
        MSG8(0x14) = TF(u8, 0x14A);
        MSG8(0x15) = TF(u8, 0x14B);
        MSG8(0x16) = TF(u8, 0x141);
        break;
    case 0x1E:
        e->pos[0] = (s32)t->unkC44[0];
        e->pos[1] = (s32)t->unkC44[1];
        e->pos[2] = (s32)t->unkC44[2];
        e->unk2A = t->unkC2B;
        MSG8(0xB) = t->unkC2B;
        bit = 0;
        func_0060E940(t->unkC44, &MSG8(0x4), 0, &bit);
        break;
    case 0x1F:
        e->pos[0] = (s32)t->pos[0];
        e->pos[1] = (s32)t->pos[1];
        e->pos[2] = (s32)t->pos[2];
        e->rot[1] = t->rot[1];
        e->hp = t->hp;
        e->unk39 = TF(u8, 0xD7B);
        for (i = 0; i < 4; i++) {
            MSG8(0x4 + i) = t->act[i];
        }
        for (i = 0; i < 2; i++) {
            MSG16(0x8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = t->hp;
        MSG8(0x18) = e->unk43[0];
        MSG8(0x19) = e->unk45;
        MSG8(0x1A) = e->unk39;
        bit = 0;
        p = func_0060E940(t->pos, &MSG8(0x10), 0, &bit);
        func_0060E700(t->unkBA3, p, bit, 4, &bit);
        break;
    case 0x20:
        e->pos[0] = (s32)t->pos[0];
        e->pos[1] = (s32)t->pos[1];
        e->pos[2] = (s32)t->pos[2];
        e->rot[1] = t->rot[1];
        e->hp = t->hp;
        e->unk39 = TF(u8, 0xD7B);
        for (i = 0; i < 4; i++) {
            MSG8(0x4 + i) = t->act[i];
        }
        for (i = 0; i < 2; i++) {
            MSG16(0x8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = t->hp;
        MSG8(0x18) = e->unk43[0];
        MSG8(0x19) = e->unk45;
        bit = 0;
        p = func_0060E940(t->pos, &MSG8(0x10), 0, &bit);
        func_0060E700(t->unkBA3, p, bit, 4, &bit);
        break;
    case 0x21:
        e->rot[1] = t->rot[1];
        e->hp = t->hp;
        for (i = 0; i < 4; i++) {
            MSG8(0x4 + i) = t->act[i];
        }
        for (i = 0; i < 2; i++) {
            MSG16(0x8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = t->hp;
        MSG8(0x10) = e->unk45;
        break;
    case 0x22:
        for (i = 0; i < 4; i++) {
            MSG8(0x4 + i) = t->act[i];
        }
        MSG16(0x8) = t->rot[1];
        bit = 0;
        func_0060E940(t->pos, &MSG8(0xA), 0, &bit);
        break;
    case 0x28:
        e->pos[0] = (s32)t->pos[0];
        e->pos[1] = (s32)t->pos[1];
        e->pos[2] = (s32)t->pos[2];
        e->rot[1] = t->rot[1];
        e->unk20 = t->unkBA3;
        /* fall into 0x2B's code */
    case 0x2B:
        for (i = 0; i < 2; i++) {
            MSG8(0x4 + i) = t->act[i];
            MSG16(0x6 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG8(0x1A) = t->act[3];
        MSG16(0xA) = t->rot[1];
        MSG8(0x1C) = e->unk45;
        bit = 0;
        p = func_0060E700((s32)t->pos[0], &MSG8(0xC), 0, 18, &bit);
        p = func_0060E700((s32)t->pos[1], p, bit, 18, &bit);
        p = func_0060E700((s32)t->pos[2], p, bit, 18, &bit);
        p = func_0060E700(t->unkBA3, p, bit, 4, &bit);
        for (i = 0; i < 4; i++) {
            p = func_0060E700(TF(s16, 0xBF8 + i * 2), p, bit, 13, &bit);
        }
        MSG8(0x1B) = t->unkC26;
        if (((u8 *)t->target)[2] == 1) {
            MSG8(0x1B) |= 0x80;
        }
        e->unk7 = MSG8(0x1B);
        func_00605BA0(e);
        break;
    case 0x29:
        e->pos[0] = (s32)t->pos[0];
        e->pos[1] = (s32)t->pos[1];
        e->pos[2] = (s32)t->pos[2];
        e->rot[1] = t->rot[1];
        e->unk20 = t->unkBA3;
        /* fall into 0x2C's code */
    case 0x2C:
        for (i = 0; i < 2; i++) {
            MSG8(0x4 + i) = t->act[i];
            MSG16(0x6 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG8(0x24) = t->act[3];
        MSG16(0xA) = t->rot[1];
        MSG8(0x26) = e->unk45;
        bit = 0;
        p = func_0060E700((s32)t->pos[0], &MSG8(0xC), 0, 18, &bit);
        p = func_0060E700((s32)t->pos[1], p, bit, 18, &bit);
        p = func_0060E700((s32)t->pos[2], p, bit, 18, &bit);
        p = func_0060E700(t->unkBA3, p, bit, 4, &bit);
        for (i = 0; i < 4; i++) {
            p = func_0060E700(TF(s16, 0xBF8 + i * 2), p, bit, 13, &bit);
        }
        for (i = 0; i < 6; i++) {
            p = func_0060E700(TF(s16, 0xC0C + i * 2), p, bit, 13, &bit);
        }
        MSG8(0x25) = t->unkC26;
        if (((u8 *)t->target)[2] == 1) {
            MSG8(0x1B) |= 0x80;     /* (0x1B, not 0x25, in the original) */
        }
        e->unk7 = MSG8(0x25);
        func_00605BA0(e);
        break;
    case 0x2A:
        e->pos[0] = (s32)t->pos[0];
        e->pos[1] = (s32)t->pos[1];
        e->pos[2] = (s32)t->pos[2];
        e->rot[1] = t->rot[1];
        /* fall into 0x2D's code */
    case 0x2D:
        e->hp = t->hp;
        e->unk20 = t->unkBA3;
        for (i = 0; i < 4; i++) {
            MSG8(0x4 + i) = t->act[i];
        }
        for (i = 0; i < 2; i++) {
            MSG16(0x8 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = t->hp;
        MSG8(0x11) = TF(u8, 0x149);
        MSG8(0x10) = TF(u8, 0x14B);
        MSG8(0x1D) = TF(u8, 0xB1E);
        MSG8(0x1E) = e->unk45;
        bit = 0;
        p = func_0060E700((s32)t->pos[0], &MSG8(0x12), 0, 18, &bit);
        p = func_0060E700((s32)t->pos[1], p, bit, 18, &bit);
        p = func_0060E700((s32)t->pos[2], p, bit, 18, &bit);
        p = func_0060E700(t->unkBA3, p, bit, 4, &bit);
        p = func_0060E700(TF(u8, 0x148), p, bit, 5, &bit);
        p = func_0060E700(TF(u8, 0x14A), p, bit, 5, &bit);
        p = func_0060E700(TF(u8, 0x140), p, bit, 3, &bit);
        p = func_0060E700(TF(u8, 0x141), p, bit, 5, &bit);
        p = func_0060E700(TF(u8, 0xB1F), p, bit, 1, &bit);
        x = t->unkC2E;
        if (x >= 0x400) {
            x = 0x3FF;
        }
        func_0060E700((s16)x, p, bit, 10, &bit);
        func_00605BA0(e);
        break;
    case 0x2E:
        e->pos[0] = (s32)t->pos[0];
        e->pos[1] = (s32)t->pos[1];
        e->pos[2] = (s32)t->pos[2];
        e->rot[1] = t->rot[1];
        /* 0x2F's code (shared in the original) */
        for (i = 0; i < 2; i++) {
            MSG8(0x4 + i) = t->act[i];
            MSG16(0x6 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xA) = t->rot[1];
        MSG8(0x14) = TF(u8, 0xB1E);
        bit = 0;
        p = func_0060E700((s32)t->pos[0], &MSG8(0xC), 0, 18, &bit);
        p = func_0060E700((s32)t->pos[1], p, bit, 18, &bit);
        p = func_0060E700((s32)t->pos[2], p, bit, 18, &bit);
        p = func_0060E700(TF(u8, 0xB1F), p, bit, 2, &bit);
        MSG8(0x15) = t->unkC26;
        if (TF(u8 *, 0xB24)[2] == 1) {
            MSG8(0x15) |= 0x80;
        }
        e->unk7 = MSG8(0x15);
        break;
    case 0x2F:
        for (i = 0; i < 2; i++) {
            MSG8(4 + i) = t->act[i];
            MSG16(6 + i * 2) = TF(s16, 0xC + i * 2);
        }
        MSG16(0xA) = t->rot[1];
        MSG8(0x14) = TF(u8, 0xB1E);
        bit = 0;
        p = func_0060E700((s32)t->pos[0], &D_0071A000[0xC], 0, 18, &bit);
        p = func_0060E700((s32)t->pos[1], p, bit, 18, &bit);
        p = func_0060E700((s32)t->pos[2], p, bit, 18, &bit);
        p = func_0060E700(TF(u8, 0xB1F), p, bit, 2, &bit);
        MSG8(0x15) = t->unkC26;
        if (TF(u8 *, 0xB24)[2] == 1) {
            MSG8(0x15) |= 0x80;
        }
        EF(u8, 0x7) = MSG8(0x15);
        break;
    case 0x32:
        MSG8(4) = t->index;
        MSG8(5) = t->unkC2B;
        EF(u8, 0x2A) = MSG8(5);
        break;
    case 0x34:
        MSG8(4) = t->index;
        MSG8(5) = EF(u8, 0x39);
        EF(u8, 0x39) = MSG8(5);
        break;
    case 0x35:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        bit = 0;
        func_0060E940(t->pos, &D_0071A000[4], 0, &bit);
        break;
    case 0x37:
        EF(u8, 0x7) = TF(u8, 0xB1D);
        for (i = 0; i < 4; i++) {
            MSG8(0xA + i) = t->act[i];
        }
        MSG16(4) = TF(s16, 0xC);
        MSG16(6) = TF(s16, 0x12);
        MSG8(8) = t->unkC26;
        if (TF(u8, 0xC25) == 1) {
            MSG8(8) |= 0x80;
        }
        break;
    case 0x38:
        MSG8(4) = t->unkC9B;
        MSG8(5) = t->unkC9A;
        break;
    case 0x3B:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = t->unkE;
        MSG8(0x10) = t->act[0];
        MSG8(0x11) = t->act[1];
        MSG8(0x12) = t->unkC9B;
        func_0060EB40(t);
        break;
    case 0x3C:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG8(0x10) = t->act[0];
        MSG8(0x11) = t->act[1];
        if (t->kind == 0x2B) {
            MSG16(0xE) = TF(s16, 0xD56);
        }
        break;
    case 0x3D:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = t->unkE;
        MSG8(0x10) = t->act[0];
        MSG8(0x11) = t->act[1];
        break;
    case 0x3E:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        EF(s16, 0x1C) = t->hp;
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xE) = t->rot[1];
        MSG8(0x16) = TF(u8, 0x148);
        MSG8(0x17) = TF(u8, 0x149);
        MSG8(0x18) = TF(u8, 0x14A);
        MSG8(0x19) = TF(u8, 0x14B);
        MSG8(0x1A) = TF(u8, 0x141);
        MSG8(0x1C) = TF(u8, 0x13E);
        MSG8(0x1B) = TF(u8, 0xB1F);
        MSG8(0x14) = t->act[1];
        MSG16(0x10) = t->hp;
        MSG16(0x12) = t->unkC2E;
        break;
    case 0x3F:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        EF(s16, 0x1C) = t->hp;
        MSG16(4) = t->hp;
        MSG8(6) = TF(u8, 0x148);
        MSG8(7) = TF(u8, 0x149);
        MSG8(8) = TF(u8, 0x14A);
        MSG8(9) = TF(u8, 0x14B);
        MSG8(0xA) = TF(u8, 0x141);
        MSG8(0xC) = TF(u8, 0x13E);
        MSG8(0xB) = TF(u8, 0xB1F);
        break;
    case 0x40:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        EF(s16, 0x1C) = t->hp;
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = t->hp;
        MSG16(0x10) = t->unkE;
        MSG8(0x1A) = t->act[0];
        MSG8(0x1B) = t->act[1];
        MSG8(0x1C) = 0;
        MSG8(0x1D) = t->act[3];
        MSG8(0x1E) = t->unkC26;
        func_0060EB40(t);
        break;
    case 0x41:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = TF(s16, 0x12);
        MSG8(0x10) = t->act[1];
        MSG8(0x11) = t->unkC9B;
        if (t->kind == 0x2B) {
            MSG8(0x12) = TF(u8, 0xD22);
        }
        break;
    case 0x42:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        EF(s16, 0x1C) = t->hp;
        EF(u8, 0x45) |= 1;
        MSG8(4) = TF(u8, 0xCE8);
        break;
    case 0x43:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        EF(s16, 0x1C) = t->hp;
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG8(0xE) = t->act[1];
        break;
    case 0x44:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        MSG8(4) = t->unkC9B;
        MSG8(5) = t->unkC9A;
        break;
    case 0x45:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        EF(s16, 0x1C) = t->hp;
        MSG16(4) = t->hp;
        MSG8(6) = TF(u8, 0x148);
        MSG8(7) = TF(u8, 0x149);
        MSG8(8) = TF(u8, 0x14A);
        MSG8(9) = TF(u8, 0x14B);
        MSG8(0xA) = TF(u8, 0x141);
        MSG8(0xC) = TF(u8, 0x13E);
        MSG8(0xB) = TF(u8, 0xB1F);
        break;
    case 0x46:
    case 0x59:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        t->hp = -1;
        EF(s16, 0x1C) = -1;
        MSG8(4) = t->act[1];
        MSG8(0xB) = TF(u8, 0xB1F);
        MSG8(5) = TF(u8, 0x140);
        MSG8(6) = TF(u8, 0x148);
        MSG8(7) = TF(u8, 0x149);
        MSG8(8) = TF(u8, 0x14A);
        MSG8(9) = TF(u8, 0x14B);
        MSG8(0xA) = TF(u8, 0x141);
        MSG8(0xC) = TF(u8, 0x13E);
        break;
    case 0x47:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        EF(s16, 0x1C) = t->hp;
        MSG8(0xE) = t->act[0];
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG8(0xF) = TF(u8, 0xAD0);
        break;
    case 0x48:
        MSG8(4) = t->act[0];
        MSG8(5) = t->act[1];
        break;
    case 0x4A:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG16(0xE) = TF(s16, 0x12);
        MSG8(0x10) = t->act[1];
        MSG8(0x11) = TF(u8, 0xCF2);
        break;
    case 0x50:
        MSG8(4) = t->scenario;
        MSG8(5) = TF(u8, 0xAD0);
        break;
    case 0x51:
        break;
    case 0x57:
        EF(s32, 0x10) = (s32)t->pos[0];
        EF(s32, 0x14) = (s32)t->pos[1];
        EF(s32, 0x18) = (s32)t->pos[2];
        EF(s32, 0xC) = t->rot[1];
        MSG16(4) = (s32)t->pos[0];
        MSG16(6) = (s32)t->pos[1];
        MSG16(8) = (s32)t->pos[2];
        MSG16(0xC) = t->rot[1];
        MSG8(0x16) = t->act[0];
        MSG8(0x17) = t->act[1];
        MSG8(0x18) = t->act[3];
        MSG8(0x18) = TF(u8, 0xD6F);
        MSG8(0x19) = t->unkC26;
        func_0060EB40(t);
        break;
    case 0x58:
        MSG8(5) = EF(u8, 0x45);
        MSG8(4) = t->unkC26;
        func_00605BA0(e);
        break;
    }
}
#endif

s32 func_0064FD50(s32 type, s32 id);
s32 func_001AF440(u16 room);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);

/* The message func_00606500 filled sent on (kind 8), when the enemy's slot (or its scenario's
   room) is ours. */
void func_006094A0(Thing *t) {
    s32 n;

    switch (t->kind) {
    case 0x13:
    case 0x14:
    case 0x1D:
    case 0x2B:
    case 0x34:
        n = 3;
        break;
    default:
        n = 2;
        break;
    }
    if (t->unkB9A != 0) {
        if (func_0064FD50(2, t->set) == 0) {
            return;
        }
    } else if (D_0048BF60.unk1D != func_001AF440(t->scenario)) {
        return;
    }
    if (D_0071A000[0] == 0x32) {
        func_001AF000(8, D_0071A000, 0, 4);
    } else {
        func_001AF000(8, D_0071A000, 0, n);
    }
}

s32 func_001AF510(void);

/* Whether enemy t is ours to run: not when func_001AF510() is 1 and its scenario's room belongs
   to another player. */
s32 func_0060EF30(Thing *t);
#ifdef NON_MATCHING   /* ours reads D_0048BF60.unk1D before the call into s0; the original after it */
s32 func_0060EF30(Thing *t) {
    if (func_001AF510() == 1) {
        if (func_001AF440(t->scenario) != D_0048BF60.unk1D) {
            return 0;
        }
    }
    return 1;
}
#endif

/* Unpacks n bits at bit `bit` of *p into *out (func_0060E700's reverse). */
u8 *func_0060E830(s32 *out, u8 *p, s8 bit, s8 n, s8 *outbit);
#ifdef NON_MATCHING   /* s8 locals' registers and re-extensions (as func_0060E700) */
u8 *func_0060E830(s32 *out, u8 *p, s8 bit, s8 n, s8 *outbit) {
    s32 v;
    s8 done;
    s8 k;

    if (p == NULL) {
        return p;
    }
    if (n <= 0 || n > 32) {
        return p;
    }
    if (bit < 0 || bit >= 8) {
        return p;
    }
    v = 0;
    for (done = 0; done < n; done += k) {
        k = 8 - bit;
        if (k >= n - done) {
            k = n - done;
        }
        v &= (1 << done) - 1;
        v |= ((*p >> bit) & ((1 << k) - 1)) << done;
        bit += k;
        if (bit >= 8) {
            p++;
            bit = 0;
        }
    }
    *out = v;
    *outbit = bit;
    return p;
}
#endif

/* Unpacks a position: three signed 18-bit values. */
u8 *func_0060E9D0(s32 *out, u8 *p, s8 bit, s8 *outbit) {
    s32 v;
    u16 i;
    s8 b = bit;

    for (i = 0; i < 3; i++) {
        p = func_0060E830(&v, p, b, 18, &b);
        if (v & 0x20000) {
            v = (v & 0x3FFFF) | 0xFFFC0000;
        }
        *out++ = v;
    }
    *outbit = b;
    return p;
}

extern Thing D_003FFCA0[50];

/* Set e's thing, when it's here to be updated: not while the room is being set up, nor when
   it's in another room variant (then it's only put at the set's place). */
Thing *func_0060D670(EnemySet *e) {
    Thing *t;
    s8 i;
    Thing *x;

    if (D_00306590.unk10[2] == 1) {
        return NULL;
    }
    if (e->obj == 0xFF) {
        return NULL;
    }
    t = NULL;
    for (i = 0; i < 50; i++) {
        x = &D_003FFCA0[i];
        if (x->active != 0 && e->index == x->set) {
            t = x;
            break;
        }
    }
    if (t == NULL) {
        return NULL;
    }
    if (D_00306590.unk1C != e->room) {
        t->pos[0] = e->pos[0];
        t->pos[1] = e->pos[1];
        t->pos[2] = e->pos[2];
        return NULL;
    }
    if (t->act[0] == 0) {
        return NULL;
    }
    t->unkC98 = 1;
    return t;
}

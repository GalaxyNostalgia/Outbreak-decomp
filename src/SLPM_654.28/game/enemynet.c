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

void func_0060EB40(Thing *t, u16 *out);

/* Enemy t's event se, for the other players: the message filled in (and some of the enemy's
   state kept in its set entry), *done counted up. Not for enemies of other scenarios. */
void func_00606500(Thing *t, s8 se, u8 *done);
#ifdef NON_MATCHING   /* written for the PC from the asm case by case (3048 insns); not attempted for matching */
#ifndef VERSION_F2
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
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
        MSG8(0x18) = e->unk43;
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
        MSG8(0x18) = e->unk43;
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
        func_0060EB40(t, (u16 *)&D_0071A000[0x14]);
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
        func_0060EB40(t, (u16 *)&D_0071A000[0x12]);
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
        func_0060EB40(t, (u16 *)&D_0071A000[0xE]);
        break;
    case 0x58:
        MSG8(5) = EF(u8, 0x45);
        MSG8(4) = t->unkC26;
        func_00605BA0(e);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A001;
extern u8 D_0071A003;
extern u8 D_0071A052[];
void F2_func_006E8950(u8 *arg0, EnemySet *arg1);
void F2_func_006E8D00(u8 *arg0, EnemySet *arg1);
void F2_func_006E90D0(u8 *arg0, EnemySet *arg1);
void F2_func_006E9580(void *arg0, EnemySet *arg1);
void F2_func_006E9A60(void *arg0);
void F2_func_006E9AD0(void *arg0, EnemySet *arg1);
void F2_func_006E9EE0(void *arg0, EnemySet *arg1);
void F2_func_006EA2C0(void *arg0, void *arg1);
void F2_func_006EA340(void *arg0, void *arg1);
void F2_func_006EA3E0(void *arg0, void *arg1);
void F2_func_006EA670(void *arg0, void *arg1);
void F2_func_006EA910(void *arg0, void *arg1);
void F2_func_006EABC0(void *arg0, void *arg1);
void F2_func_006EAD50(void *arg0, void *arg1);
void F2_func_006EAFC0(void *arg0);
void F2_func_006EB050(void *arg0, void *arg1);
void F2_func_006EB1F0(s32 arg0);
void F2_func_006EB390(void *arg0, void *arg1);
void F2_func_006EB460(void *arg0, void *arg1);
void F2_func_006EB630(void *arg0, void *arg1);
void F2_func_006EB720(void *arg0, void *arg1);
void F2_func_006EB9E0(void *arg0, void *arg1);
void F2_func_006EBC80(void *arg0, void *arg1);
void F2_func_006EBDD0(void *arg0);
void F2_func_006EC020(void *arg0, void *arg1);
void F2_func_006EC250(void *arg0, void *arg1);
void F2_func_006EC4A0(void *arg0, void *arg1);
void F2_func_006EC7E0(void *arg0, EnemySet *arg1);
void F2_func_006ECA70(void *arg0, EnemySet *arg1);
void F2_func_006ECD30(void *arg0, EnemySet *arg1);
void F2_func_006ED170(void *arg0, void *arg1);
void F2_func_006ED330(void *arg0, void *arg1);
void F2_func_006ED570(void *arg0, void *arg1);
void F2_func_006ED6E0(void *arg0, void *arg1);
void F2_func_006ED740(void *arg0, void *arg1);
void F2_func_006ED870(void *arg0, void *arg1);
void F2_func_006ED940(void *arg0);
void F2_func_006ED9B0(void *arg0);
u16 F2_func_006EDAE0(void *arg0, void *arg1);
void F2_func_006EDE40(void *arg0, void *arg1);
void F2_func_006EE020(void *arg0, void *arg1);
void F2_func_006EE220(void *arg0, void *arg1);
void F2_func_006EE470(void *arg0, void *arg1);
u8 F2_func_006EE5A0(void *arg0, void *arg1);
void F2_func_006EE890(void *arg0, void *arg1);
void F2_func_006EEA70(void *arg0, void *arg1);
void F2_func_006EEB60(void *arg0, void *arg1);
void F2_func_006EEDC0(void *arg0, void *arg1);
void F2_func_006EF040(void *arg0, void *arg1);
void F2_func_006EF170(void *arg0, void *arg1);
void F2_func_006EF330(void *arg0, void *arg1);
void F2_func_006EF530(void *arg0, void *arg1);
void F2_func_006EF5F0(void *arg0, void *arg1);
u8 F2_func_006EF970(void *arg0, void *arg1);
void F2_func_006EFB60(EnemySet *arg0, void *arg1);
void F2_func_006EFC10(s32 a0, s32 a1);
void F2_func_006EFCF0(void *arg0, void *arg1);

void func_00606500(Thing *t, s8 se, u8 *done) {
    EnemySet *temp_v1;

    if ((t->unkB9C != 1) && ((t->unkB9A == 0) || (t->scenario == FIELD((D_0071A052 + (t->set * 0x60)), u8, 0)))) {
        *done += 1;
        *D_0071A000 = (u8)se;
        D_0071A001 = D_006DC780[se];
        D_0071A003 = t->set;
        temp_v1 = &D_0071A030[t->set];
        switch (se) {
        case 0:
            F2_func_006E8950((u8 *) t, temp_v1);
            return;
        case 1:
            F2_func_006E8D00((u8 *) t, temp_v1);
            return;
        case 2:
            F2_func_006E90D0((u8 *) t, temp_v1);
            return;
        case 3:
            F2_func_006E9580((u8 *) t, temp_v1);
            return;
        case 4:
            F2_func_006E9A60((u8 *) t);
            return;
        case 6:
            F2_func_006E9AD0((u8 *) t, temp_v1);
            return;
        case 7:
            F2_func_006E9EE0((u8 *) t, temp_v1);
            return;
        case 8:
            F2_func_006EA2C0((u8 *) t, &temp_v1->index);
            return;
        case 9:
            F2_func_006EA340((u8 *) t, &temp_v1->index);
            return;
        case 0xA:
            F2_func_006EA3E0((u8 *) t, &temp_v1->index);
            return;
        case 0xE:
            F2_func_006EA670((u8 *) t, &temp_v1->index);
            return;
        case 0x11:
            F2_func_006EA910((u8 *) t, &temp_v1->index);
            return;
        case 0x12:
            F2_func_006EABC0((u8 *) t, &temp_v1->index);
            return;
        case 0x13:
            F2_func_006EAD50((u8 *) t, &temp_v1->index);
            return;
        case 0x14:
            F2_func_006EAFC0((u8 *) t);
            return;
        case 0x18:
            F2_func_006EB050((u8 *) t, &temp_v1->index);
            return;
        case 0x19:
            F2_func_006EB1F0((s32)t);
            return;
        case 0x1C:
            F2_func_006EB390((u8 *) t, &temp_v1->index);
            return;
        case 0x1D:
            F2_func_006EB460((u8 *) t, &temp_v1->index);
            return;
        case 0x1E:
            F2_func_006EB630((u8 *) t, &temp_v1->index);
            return;
        case 0x1F:
            F2_func_006EB720((u8 *) t, &temp_v1->index);
            return;
        case 0x20:
            F2_func_006EB9E0((u8 *) t, &temp_v1->index);
            return;
        case 0x21:
            F2_func_006EBC80((u8 *) t, &temp_v1->index);
            return;
        case 0x22:
            F2_func_006EBDD0((u8 *) t);
            return;
        case 0x28:
            F2_func_006EC020((u8 *) t, &temp_v1->index);
            return;
        case 0x29:
            F2_func_006EC250((u8 *) t, &temp_v1->index);
            return;
        case 0x2A:
            F2_func_006EC4A0((u8 *) t, &temp_v1->index);
            return;
        case 0x2B:
            F2_func_006EC7E0((u8 *) t, temp_v1);
            return;
        case 0x2C:
            F2_func_006ECA70((u8 *) t, temp_v1);
            return;
        case 0x2D:
            F2_func_006ECD30((u8 *) t, temp_v1);
            return;
        case 0x2E:
            F2_func_006ED170((u8 *) t, &temp_v1->index);
            return;
        case 0x2F:
            F2_func_006ED330((u8 *) t, &temp_v1->index);
            return;
        case 0x32:
            F2_func_006ED570((u8 *) t, &temp_v1->index);
            return;
        case 0x34:
            F2_func_006ED6E0((u8 *) t, &temp_v1->index);
            return;
        case 0x35:
            F2_func_006ED740((u8 *) t, &temp_v1->index);
            return;
        case 0x37:
            F2_func_006ED870((u8 *) t, &temp_v1->index);
            return;
        case 0x38:
            F2_func_006ED940((u8 *) t);
            return;
        case 0x39:
            F2_func_006ED9B0((u8 *) t);
            return;
        case 0x3B:
            F2_func_006EDAE0((u8 *) t, &temp_v1->index);
            return;
        case 0x3C:
            F2_func_006EDE40((u8 *) t, &temp_v1->index);
            return;
        case 0x3D:
            F2_func_006EE020((u8 *) t, &temp_v1->index);
            return;
        case 0x3E:
            F2_func_006EE220((u8 *) t, &temp_v1->index);
            return;
        case 0x3F:
            F2_func_006EE470((u8 *) t, &temp_v1->index);
            return;
        case 0x40:
            F2_func_006EE5A0((u8 *) t, &temp_v1->index);
            return;
        case 0x41:
            F2_func_006EE890((u8 *) t, &temp_v1->index);
            return;
        case 0x42:
            F2_func_006EEA70((u8 *) t, &temp_v1->index);
            return;
        case 0x43:
            F2_func_006EEB60((u8 *) t, &temp_v1->index);
            return;
        case 0x44:
            F2_func_006EEDC0((u8 *) t, &temp_v1->index);
            return;
        case 0x45:
            F2_func_006EF040((u8 *) t, &temp_v1->index);
            return;
        case 0x46:
            F2_func_006EF170((u8 *) t, &temp_v1->index);
            return;
        case 0x47:
            F2_func_006EF330((u8 *) t, &temp_v1->index);
            return;
        case 0x48:
            F2_func_006EF530((u8 *) t, &temp_v1->index);
            return;
        case 0x4A:
            F2_func_006EF5F0((u8 *) t, &temp_v1->index);
            return;
        case 0x57:
            F2_func_006EF970((u8 *) t, &temp_v1->index);
            return;
        case 0x58:
            F2_func_006EFB60((u8 *) t, temp_v1);
            return;
        case 0x59:
            F2_func_006EFC10((s32)t, (s32)temp_v1);
            return;
        case 0x5A:
            F2_func_006EFCF0((u8 *) t, &temp_v1->index);
            break;
        }
    }
}
#endif
#endif
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_0071A001;
extern u8 D_0071A003;
extern u8 D_0071A052[];
void F2_func_006E8950(u8 *arg0, EnemySet *arg1);
void F2_func_006E8D00(u8 *arg0, EnemySet *arg1);
void F2_func_006E90D0(u8 *arg0, EnemySet *arg1);
void F2_func_006E9580(void *arg0, EnemySet *arg1);
void F2_func_006E9A60(void *arg0);
void F2_func_006E9AD0(void *arg0, EnemySet *arg1);
void F2_func_006E9EE0(void *arg0, EnemySet *arg1);
void F2_func_006EA2C0(void *arg0, void *arg1);
void F2_func_006EA340(void *arg0, void *arg1);
void F2_func_006EA3E0(void *arg0, void *arg1);
void F2_func_006EA670(void *arg0, void *arg1);
void F2_func_006EA910(void *arg0, void *arg1);
void F2_func_006EABC0(void *arg0, void *arg1);
void F2_func_006EAD50(void *arg0, void *arg1);
void F2_func_006EAFC0(void *arg0);
void F2_func_006EB050(void *arg0, void *arg1);
void F2_func_006EB1F0(s32 arg0);
void F2_func_006EB390(void *arg0, void *arg1);
void F2_func_006EB460(void *arg0, void *arg1);
void F2_func_006EB630(void *arg0, void *arg1);
void F2_func_006EB720(void *arg0, void *arg1);
void F2_func_006EB9E0(void *arg0, void *arg1);
void F2_func_006EBC80(void *arg0, void *arg1);
void F2_func_006EBDD0(void *arg0);
void F2_func_006EC020(void *arg0, void *arg1);
void F2_func_006EC250(void *arg0, void *arg1);
void F2_func_006EC4A0(void *arg0, void *arg1);
void F2_func_006EC7E0(void *arg0, EnemySet *arg1);
void F2_func_006ECA70(void *arg0, EnemySet *arg1);
void F2_func_006ECD30(void *arg0, EnemySet *arg1);
void F2_func_006ED170(void *arg0, void *arg1);
void F2_func_006ED330(void *arg0, void *arg1);
void F2_func_006ED570(void *arg0, void *arg1);
void F2_func_006ED6E0(void *arg0, void *arg1);
void F2_func_006ED740(void *arg0, void *arg1);
void F2_func_006ED870(void *arg0, void *arg1);
void F2_func_006ED940(void *arg0);
void F2_func_006ED9B0(void *arg0);
u16 F2_func_006EDAE0(void *arg0, void *arg1);
void F2_func_006EDE40(void *arg0, void *arg1);
void F2_func_006EE020(void *arg0, void *arg1);
void F2_func_006EE220(void *arg0, void *arg1);
void F2_func_006EE470(void *arg0, void *arg1);
u8 F2_func_006EE5A0(void *arg0, void *arg1);
void F2_func_006EE890(void *arg0, void *arg1);
void F2_func_006EEA70(void *arg0, void *arg1);
void F2_func_006EEB60(void *arg0, void *arg1);
void F2_func_006EEDC0(void *arg0, void *arg1);
void F2_func_006EF040(void *arg0, void *arg1);
void F2_func_006EF170(void *arg0, void *arg1);
void F2_func_006EF330(void *arg0, void *arg1);
void F2_func_006EF530(void *arg0, void *arg1);
void F2_func_006EF5F0(void *arg0, void *arg1);
u8 F2_func_006EF970(void *arg0, void *arg1);
void F2_func_006EFB60(EnemySet *arg0, void *arg1);
void F2_func_006EFC10(s32 a0, s32 a1);
void F2_func_006EFCF0(void *arg0, void *arg1);

void func_00606500(Thing *t, s8 se, u8 *done) {
    EnemySet *temp_v1;

    if ((t->unkB9C != 1) && ((t->unkB9A == 0) || (t->scenario == FIELD((D_0071A052 + (t->set * 0x60)), u8, 0)))) {
        *done += 1;
        *D_0071A000 = (u8)se;
        D_0071A001 = D_006DC780[se];
        D_0071A003 = t->set;
        temp_v1 = &D_0071A030[t->set];
        switch (se) {
        case 0:
            F2_func_006E8950((u8 *)t, temp_v1);
            return;
        case 1:
            F2_func_006E8D00((u8 *)t, temp_v1);
            return;
        case 2:
            F2_func_006E90D0((u8 *)t, temp_v1);
            return;
        case 3:
            F2_func_006E9580(t, temp_v1);
            return;
        case 4:
            F2_func_006E9A60(t);
            return;
        case 6:
            F2_func_006E9AD0(t, temp_v1);
            return;
        case 7:
            F2_func_006E9EE0(t, temp_v1);
            return;
        case 8:
            F2_func_006EA2C0(t, temp_v1);
            return;
        case 9:
            F2_func_006EA340(t, temp_v1);
            return;
        case 0xA:
            F2_func_006EA3E0(t, temp_v1);
            return;
        case 0xE:
            F2_func_006EA670(t, temp_v1);
            return;
        case 0x11:
            F2_func_006EA910(t, temp_v1);
            return;
        case 0x12:
            F2_func_006EABC0(t, temp_v1);
            return;
        case 0x13:
            F2_func_006EAD50(t, temp_v1);
            return;
        case 0x14:
            F2_func_006EAFC0(t);
            return;
        case 0x18:
            F2_func_006EB050(t, temp_v1);
            return;
        case 0x19:
            F2_func_006EB1F0((s32)t);
            return;
        case 0x1C:
            F2_func_006EB390(t, temp_v1);
            return;
        case 0x1D:
            F2_func_006EB460(t, temp_v1);
            return;
        case 0x1E:
            F2_func_006EB630(t, temp_v1);
            return;
        case 0x1F:
            F2_func_006EB720(t, temp_v1);
            return;
        case 0x20:
            F2_func_006EB9E0(t, temp_v1);
            return;
        case 0x21:
            F2_func_006EBC80(t, temp_v1);
            return;
        case 0x22:
            F2_func_006EBDD0(t);
            return;
        case 0x28:
            F2_func_006EC020(t, temp_v1);
            return;
        case 0x29:
            F2_func_006EC250(t, temp_v1);
            return;
        case 0x2A:
            F2_func_006EC4A0(t, temp_v1);
            return;
        case 0x2B:
            F2_func_006EC7E0(t, temp_v1);
            return;
        case 0x2C:
            F2_func_006ECA70(t, temp_v1);
            return;
        case 0x2D:
            F2_func_006ECD30(t, temp_v1);
            return;
        case 0x2E:
            F2_func_006ED170(t, temp_v1);
            return;
        case 0x2F:
            F2_func_006ED330(t, temp_v1);
            return;
        case 0x32:
            F2_func_006ED570(t, temp_v1);
            return;
        case 0x34:
            F2_func_006ED6E0(t, temp_v1);
            return;
        case 0x35:
            F2_func_006ED740(t, temp_v1);
            return;
        case 0x37:
            F2_func_006ED870(t, temp_v1);
            return;
        case 0x38:
            F2_func_006ED940(t);
            return;
        case 0x39:
            F2_func_006ED9B0(t);
            return;
        case 0x3B:
            F2_func_006EDAE0(t, temp_v1);
            return;
        case 0x3C:
            F2_func_006EDE40(t, temp_v1);
            return;
        case 0x3D:
            F2_func_006EE020(t, temp_v1);
            return;
        case 0x3E:
            F2_func_006EE220(t, temp_v1);
            return;
        case 0x3F:
            F2_func_006EE470(t, temp_v1);
            return;
        case 0x40:
            F2_func_006EE5A0(t, temp_v1);
            return;
        case 0x41:
            F2_func_006EE890(t, temp_v1);
            return;
        case 0x42:
            F2_func_006EEA70(t, temp_v1);
            return;
        case 0x43:
            F2_func_006EEB60(t, temp_v1);
            return;
        case 0x44:
            F2_func_006EEDC0(t, temp_v1);
            return;
        case 0x45:
            F2_func_006EF040(t, temp_v1);
            return;
        case 0x46:
            F2_func_006EF170(t, temp_v1);
            return;
        case 0x47:
            F2_func_006EF330(t, temp_v1);
            return;
        case 0x48:
            F2_func_006EF530(t, temp_v1);
            return;
        case 0x4A:
            F2_func_006EF5F0(t, temp_v1);
            return;
        case 0x57:
            F2_func_006EF970(t, temp_v1);
            return;
        case 0x58:
            F2_func_006EFB60((EnemySet *) t, temp_v1);
            return;
        case 0x59:
            F2_func_006EFC10((s32)t, (s32)temp_v1);
            return;
        case 0x5A:
            F2_func_006EFCF0(t, temp_v1);
            break;
        }
    }
}
#endif
#endif

s32 func_0064FD50(s32 type, s32 id);
s32 func_001AF440(u16 room);
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3);

/* The message func_00606500 filled sent on (kind 8), when the enemy's slot (or its scenario's
   room) is ours. */
#ifndef VERSION_F2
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
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void func_006094A0(Thing *t) {
    s32 var_s0;

    var_s0 = 2;
    switch (t->kind) {
    case 0xF:
    case 0x13:
    case 0x14:
    case 0x1D:
    case 0x29:
    case 0x2A:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x33:
    case 0x36:
    case 0x3A:
    case 0x40:
        var_s0 = 3;
        break;
    case 0x21:
        if (t->def == 0) {
            var_s0 = 3;
        }
        break;
    case 0x20:
        var_s0 = 3;
        if (*D_0071A000 == 0x23) {
            var_s0 = 4;
        }
        break;
    }
    if (t->unkB9A != 0) {
        if (func_0064FD50(2, (s32)t->set) == 0) {
            return;
        }
        goto block_25;
    }
    if (D_0048BF60.unk1D == func_001AF440((s32)t->scenario)) {
block_25:
        if ((*D_0071A000 == 0x32) || (*D_0071A000 == 4)) {
            func_001AF000(8, D_0071A000, 0, 4);
            return;
        }
        func_001AF000(8, D_0071A000, 0, var_s0);
    }
}
#endif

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

#define P8(o) (*(u8 *)&p[o])
#define PS8(o) (*(s8 *)&p[o])
#define P16(o) (*(s16 *)&p[o])
#define PU16(o) (*(u16 *)&p[o])
#define P32(o) (*(s32 *)&p[o])
#define TH(T, o) (*(T *)((u8 *)th + (o)))

s32 func_0060F1E0(Thing *t);
void func_0060F200(Thing *t);
void func_0060D780(Thing *t, u8 v);
s32 func_00605A10(Thing *t);
void *func_00605D80(Thing *t);
void func_00577EE0(Thing *t);
void func_00602250(f32 *out, u8 i);
void func_00578910(Thing *t, EnemySet *e);
void func_00554600(Thing *t, s32 n);
void func_0060EE50(Thing *t, u16 *src);
s32 func_0060EF90(EnemySet *e, Thing *t, u8 mode);
s32 func_00551550(u8 n, Thing *t, f32 *pos, void *out, s32 x);
void func_0060F230(Thing *t);
s8 func_005CD370(f32 *out, s8 a, s8 b);
void func_00340560(f32 *out, const f32 *a, const f32 *b);
void func_00191750(f32 *v);
void func_0060F260(Thing *t);
void func_0060DD00(u8 a, u8 b);
void func_0060F290(Thing *t, u8 n);
u8 *func_00602EA0(u16 a, u16 b, u16 c);
extern s32 D_0023A7F4[];
extern u8 D_003E8230[][0x1170];
extern u8 D_00476DD0[][0x10E0];
extern u8 D_006E7C90[][0x20];
extern u8 D_006E0750[][0x20];
extern u8 D_006D6010[][0x20];

/* Another player's enemy event (func_00606500's message m) applied here: the set entry
   updated and, when the enemy is here to be updated (func_0060D670), its thing. Messages of our
   own are skipped. */
void func_00609590(s32 n, u8 *m, s32 a);
#ifdef NON_MATCHING   /* written for the PC from the asm case by case (4152 insns); checked with tools/dev/accesscmp.py, not attempted for matching */
void func_00609590(s32 n, u8 *m, s32 a) {
    Thing *th;
    EnemySet *e;
    u8 *p;
    u8 *q;
    s8 bit;
    s32 pos[3];
    s32 v[28];
    s32 w4[4];
    s32 w6[6];
    s32 i;
    s32 j;
    u8 old45;
    f32 fw[3];
    f32 fv[3];
    s16 dmg;
    u8 sel;
    u8 *row;
    void *src;
    u8 *r;

    if (m[2] == D_0048BF60.unk1D) {
        return;
    }
    e = &D_0071A030[m[3]];
    p = m + 4;
    th = NULL;
    switch (m[0]) {
    case 0x0:
        bit = 0;
        q = func_0060E9D0(pos, p + 0xA, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->rot[1] = P16(8);
        e->unk7 = P8(0x22);
        EF(u8, 0x20) = v[0];
        e->unk45 = P8(0x23);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = P8(i);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xCC6 + i * 2) = P16(4 + i * 2);
        }
        TH(s16, 0xCBE) = P16(8);
        TH(f32, 0xCA4) = pos[0];
        TH(f32, 0xCA8) = pos[1];
        TH(f32, 0xCAC) = pos[2];
        TH(u8, 0xCCB) = v[0];
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = pos[0];
            th->pos[1] = pos[1];
            th->pos[2] = pos[2];
            th->rot[1] = P16(8);
            for (i = 0; i < 4; i++) {
                th->act[i] = P8(i);
            }
            for (i = 0; i < 2; i++) {
                TH(s16, 0xC + i * 2) = P16(4 + i * 2);
            }
        }
        th->unkBA3 = v[0];
        for (i = 0; i < 4; i++) {
            q = func_0060E830(&w4[i], q, bit, 13, &bit);
            TH(s16, 0xBF8 + i * 2) = w4[i];
        }
        for (i = 0; i < 6; i++) {
            q = func_0060E830(&w6[i], q, bit, 13, &bit);
            TH(s16, 0xC0C + i * 2) = w6[i];
        }
        func_0060D780(th, P8(0x22));
        func_00605A10(th);
        break;
    case 0x1:
        bit = 0;
        q = func_0060E9D0(pos, p + 0xA, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->rot[1] = P16(8);
        e->unk7 = P8(0x18);
        EF(u8, 0x20) = v[0];
        e->unk45 = P8(0x19);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = P8(i);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xCC6 + i * 2) = P16(4 + i * 2);
        }
        TH(s16, 0xCBE) = P16(8);
        TH(f32, 0xCA4) = pos[0];
        TH(f32, 0xCA8) = pos[1];
        TH(f32, 0xCAC) = pos[2];
        TH(u8, 0xCCB) = v[0];
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = pos[0];
            th->pos[1] = pos[1];
            th->pos[2] = pos[2];
            th->rot[1] = P16(8);
            for (i = 0; i < 4; i++) {
                th->act[i] = P8(i);
            }
            for (i = 0; i < 2; i++) {
                TH(s16, 0xC + i * 2) = P16(4 + i * 2);
            }
        }
        th->unkBA3 = v[0];
        for (i = 0; i < 4; i++) {
            q = func_0060E830(&w4[i], q, bit, 13, &bit);
            TH(s16, 0xBF8 + i * 2) = w4[i];
        }
        func_0060D780(th, P8(0x18));
        func_00605A10(th);
        break;
    case 0x2:
        bit = 0;
        q = func_0060E9D0(pos, p + 0xE, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->rot[1] = P16(8);
        e->hp = P16(0xA);
        e->unk45 = P8(0x19);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        th->rot[1] = P16(8);
        th->hp = P16(0xA);
        TH(u8, 0x14B) = P8(0xD);
        TH(u8, 0x149) = P8(0xC);
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xC + i * 2) = P16(4 + i * 2);
        }
        q = func_0060E830(&v[0], q, bit, 5, &bit);
        TH(u8, 0x148) = v[0];
        q = func_0060E830(&v[0], q, bit, 5, &bit);
        TH(u8, 0x14A) = v[0];
        q = func_0060E830(&v[0], q, bit, 3, &bit);
        TH(u8, 0x140) = v[0];
        q = func_0060E830(&v[0], q, bit, 5, &bit);
        TH(u8, 0x141) = v[0];
        q = func_0060E830(&v[0], q, bit, 3, &bit);
        TH(u8, 0xB1F) = v[0];
        q = func_0060E830(&v[0], q, bit, 10, &bit);
        TH(s16, 0xC2E) = v[0];
        TH(s32, 0x11C) = (s32)func_00605D80(th);
        TH(u8, 0x115) |= 1;
        func_00605A10(th);
        break;
    case 0x6:
    case 0x7:
        bit = 0;
        q = func_0060E9D0(pos, p + 0xC, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 2, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->rot[1] = P16(6);
        e->unk7 = P8(0xB);
        EF(u8, 0x20) = v[0];
        e->unk45 = m[0] == 6 ? P8(0x24) : P8(0x1A);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = P8(i);
        }
        TH(s16, 0xCC6) = 0;
        TH(s16, 0xCC8) = P16(4);
        TH(s16, 0xCBE) = P16(6);
        TH(f32, 0xCA4) = pos[0];
        TH(f32, 0xCA8) = pos[1];
        TH(f32, 0xCAC) = pos[2];
        TH(u8, 0xCCB) = v[0];
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = pos[0];
            th->pos[1] = pos[1];
            th->pos[2] = pos[2];
            th->rot[1] = P16(6);
            for (i = 0; i < 4; i++) {
                th->act[i] = P8(i);
            }
            TH(s16, 0x12) = 0;
            TH(s16, 0x10) = 0;
            TH(s16, 0xC) = 0;
            TH(s16, 0xE) = P16(4);
        }
        th->unkBA3 = v[0];
        TH(f32, 0xD00) = PS8(8);
        TH(f32, 0xD04) = PS8(9);
        TH(f32, 0xD08) = PS8(0xA);
        func_00577EE0(th);
        for (i = 0; i < 4; i++) {
            q = func_0060E830(&w4[i], q, bit, 13, &bit);
            TH(s16, 0xBF8 + i * 2) = w4[i];
        }
        func_0060D780(th, P8(0xB));
        func_00605A10(th);
        break;
    case 0x8:
        e->hp = P16(0);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        D_00386310[th->set] = 0xFF;
        th->hp = P16(0);
        break;
    case 0x9:
        D_00386310[m[3]] = P8(0);
        D_00386310[m[3]]++;
        if (D_00386310[m[3]] == 0xFF) {
            D_00386310[m[3]] = 0xFE;
        }
        EF(u8, 0x21) = P8(1);
        break;
    case 0xA:
        bit = 0;
        q = func_0060E9D0(pos, p + 0xC, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        EF(u8, 0x20) = v[0];
        e->rot[1] = P16(8);
        e->hp = P16(0xA);
        e->unk45 = P8(0x14);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        th->rot[1] = P16(8);
        th->hp = P16(0xA);
        th->unkBA3 = EF(u8, 0x20);
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xC + i * 2) = P16(4 + i * 2);
        }
        break;
    case 0xE:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->act[0] = 1;
        th->act[1] = P8(0x14);
        th->act[2] = 0;
        th->act[3] = 0;
        TH(u8, 0xC9B) = P8(0x16);
        func_00602250(&TH(f32, 0xC44), TH(u8, 0xC9B));
        TH(u8, 0xD21) = P8(0x15);
        TH(u8, 0xD23) = P8(0x17);
        TH(u8, 0xD24) = P8(0x18);
        for (i = 0; i < 4; i++) {
            TH(s16, 0xBF8 + i * 2) = P16(8 + i * 2);
        }
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = th->act[i];
        }
        TH(s16, 0xCC6) = 0;
        TH(s16, 0xCC8) = P16(0x12);
        TH(s16, 0xCBE) = P16(0x10);
        TH(f32, 0xCA4) = P16(0);
        TH(f32, 0xCA8) = P16(2);
        TH(f32, 0xCAC) = P16(4);
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
            break;
        }
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(0x10);
        break;
    case 0x11:
        e->rot[1] = P16(0xC);
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->hp = P16(0xE);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0x115) |= 1;
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(0xC);
        th->hp = P16(0xE);
        th->act[0] = 3;
        th->act[1] = P8(0x12);
        th->act[2] = 0;
        th->act[3] = 0;
        TH(s16, 0x10) = P16(8);
        TH(u8, 0xB1F) = P8(0x19);
        TH(u8, 0x140) = P8(0x13);
        TH(u8, 0x148) = P8(0x14);
        TH(u8, 0x149) = P8(0x15);
        TH(u8, 0x14A) = P8(0x16);
        TH(u8, 0x14B) = P8(0x17);
        TH(u8, 0x141) = P8(0x18);
        TH(u8, 0x13E) = P8(0x1A);
        TH(u8, 0xD21) = P8(0x1B);
        TH(u8, 0xD25) = P8(0x1C);
        TH(s16, 0xD16) = P16(0xA);
        if (P16(0xA) != 0) {
            TH(u8, 0xC26) = P8(0x1D);
        }
        TH(s16, 0xC2E) = P16(0x10);
        break;
    case 0x12:
        e->rot[1] = P16(8);
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(8);
        TH(u8, 0xD21) = P8(0xA);
        TH(u8, 0xD25) = P8(0xB);
        TH(u8, 0xC26) = P8(0xC);
        TH(u8, 0xD26) = P8(0xD);
        break;
    case 0x13:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->act[0] = 5;
        th->act[1] = P8(0x12);
        th->act[2] = 0;
        th->act[3] = 0;
        TH(u8, 0xC26) = P8(0x13);
        TH(u8, 0xC25) = 0;
        th->target = D_00476DD0[TH(u8, 0xC26)];
        for (i = 0; i < 4; i++) {
            TH(s16, 0xBF8 + i * 2) = P16(0xA + i * 2);
        }
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = th->act[i];
        }
        TH(s16, 0xCC6) = 0;
        TH(s16, 0xCBE) = P16(8);
        TH(f32, 0xCA4) = P16(0);
        TH(f32, 0xCA8) = P16(2);
        TH(f32, 0xCAC) = P16(4);
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
            break;
        }
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(8);
        break;
    case 0x14:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = P16(0);
        th->act[0] = 2;
        th->act[1] = 3;
        th->act[3] = 0;
        th->act[2] = 0;
        TH(u8, 0xC37) = 1;
        TH(u8, 0x115) |= 1;
        break;
    case 0x18:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
            TH(s16, 0xBF8 + i * 2) = P16(8 + i * 2);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xC + i * 2) = P16(4 + i * 2);
        }
        break;
    case 0x19:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
            TH(s16, 0xC + i * 2) = P16(4 + i * 2);
        }
        q = p + 8;
        bit = 0;
        for (i = 0; i < 4; i++) {
            q = func_0060E830(&w4[i], q, bit, 13, &bit);
            TH(s16, 0xBF8 + i * 2) = w4[i];
        }
        for (i = 0; i < 6; i++) {
            q = func_0060E830(&w6[i], q, bit, 13, &bit);
            TH(s16, 0xC0C + i * 2) = w6[i];
        }
        break;
    case 0x1C:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->act[0] = 1;
        th->act[1] = P8(2);
        th->act[2] = 0;
        th->act[3] = 0;
        th->unkE = P16(0);
        TH(u8, 0xCE7) = P8(3);
        break;
    case 0x1D:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0x115) |= 1;
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(8);
        TH(s16, 0xCE4) = P16(0xC);
        th->hp = P16(0xA);
        TH(u8, 0x148) = P8(0xE);
        TH(u8, 0x149) = P8(0xF);
        TH(u8, 0x14A) = P8(0x10);
        TH(u8, 0x14B) = P8(0x11);
        TH(u8, 0x141) = P8(0x12);
        th->act[0] = 3;
        th->act[1] = 0;
        th->act[2] = 0;
        th->act[3] = 0;
        break;
    case 0x1E:
        bit = 0;
        q = func_0060E9D0(pos, p, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        EF(u8, 0x2A) = P8(7);
        break;
    case 0x1F:
        bit = 0;
        q = func_0060E9D0(pos, p + 0xC, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        EF(u8, 0x20) = v[0];
        e->rot[1] = P16(8);
        e->hp = P16(0xA);
        EF(u8, 0x43) = P8(0x14);
        e->unk45 = P8(0x15);
        EF(u8, 0x39) = P8(0x16);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        th->rot[1] = P16(8);
        th->hp = P16(0xA);
        TH(u8, 0xD7B) = P8(0x16);
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xC + i * 2) = P16(4 + i * 2);
        }
        break;
    case 0x20:
        bit = 0;
        q = func_0060E9D0(pos, p + 0xC, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        EF(u8, 0x20) = v[0];
        e->rot[1] = P16(8);
        e->hp = P16(0xA);
        EF(u8, 0x43) = P8(0x14);
        e->unk45 = P8(0x15);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        th->rot[1] = P16(8);
        th->hp = P16(0xA);
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xC + i * 2) = P16(4 + i * 2);
        }
        break;
    case 0x21:
        e->rot[1] = P16(8);
        e->hp = P16(0xA);
        e->unk45 = P8(0xC);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->rot[1] = P16(8);
        th->hp = P16(0xA);
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xC + i * 2) = P16(4 + i * 2);
        }
        break;
    case 0x22:
        bit = 0;
        func_0060E9D0(pos, p + 6, 0, &bit);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
        }
        th->rot[1] = P16(4);
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        if (e->type == 1) {
            TH(f32, 0xD48) = th->pos[0];
            TH(f32, 0xD4C) = th->pos[1];
            TH(f32, 0xD50) = th->pos[2];
        }
        break;
    case 0x23:
        bit = 0;
        func_0060E9D0(pos, p + 4, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->room = P8(0);
        EF(u8, 0x24) = P8(1);
        EF(s16, 0x3E) = P16(2);
        EF(u8, 0x40) = P8(0xB);
        EF(u8, 0x39) = 0;
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        th->scenario = P8(0);
        func_00578910(th, e);
        break;
    case 0x28:
        bit = 0;
        q = func_0060E9D0(pos, p + 8, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        EF(u8, 0x20) = v[0];
        e->rot[1] = P16(6);
        EF(u8, 7) = P8(0x17);
        e->unk45 = P8(0x18);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 2; i++) {
            TH(u8, 0xCC2 + i) = P8(i);
            TH(s16, 0xCC6 + i * 2) = P16(2 + i * 2);
        }
        TH(u8, 0xCC5) = P8(3);
        TH(s16, 0xCBE) = P16(6);
        TH(f32, 0xCA4) = pos[0];
        TH(f32, 0xCA8) = pos[1];
        TH(f32, 0xCAC) = pos[2];
        TH(u8, 0xCCB) = v[0];
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = pos[0];
            th->pos[1] = pos[1];
            th->pos[2] = pos[2];
            th->rot[1] = P16(6);
            th->act[3] = P8(0x16);
            for (i = 0; i < 2; i++) {
                th->act[i] = P8(i);
                TH(s16, 0xC + i * 2) = P16(2 + i * 2);
            }
        }
        th->unkBA3 = v[0];
        for (i = 0; i < 4; i++) {
            q = func_0060E830(&w4[i], q, bit, 13, &bit);
            TH(s16, 0xBF8 + i * 2) = w4[i];
        }
        func_0060D780(th, P8(0x17));
        th->act[2] = 0;
        func_00605A10(th);
        break;
    case 0x2B:
        bit = 0;
        q = func_0060E9D0(pos, p + 8, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        EF(u8, 7) = P8(0x17);
        e->unk45 = P8(0x18);
        EF(u8, 0x20) = v[0];
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->act[3] = P8(0x16);
        th->unkBA3 = v[0];
        for (i = 0; i < 2; i++) {
            th->act[i] = P8(i);
            TH(s16, 0xC + i * 2) = P16(2 + i * 2);
        }
        for (i = 0; i < 4; i++) {
            q = func_0060E830(&w4[i], q, bit, 13, &bit);
            TH(s16, 0xBF8 + i * 2) = w4[i];
        }
        func_0060D780(th, P8(0x17));
        th->act[2] = 0;
        func_00605A10(th);
        break;
    case 0x29:
        bit = 0;
        q = func_0060E9D0(pos, p + 8, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        EF(u8, 0x20) = v[0];
        e->rot[1] = P16(6);
        EF(u8, 7) = P8(0x21);
        e->unk45 = P8(0x22);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 2; i++) {
            TH(u8, 0xCC2 + i) = P8(i);
            TH(s16, 0xCC6 + i * 2) = P16(2 + i * 2);
        }
        TH(u8, 0xCC4) = 0;
        TH(u8, 0xCC5) = P8(3);
        TH(s16, 0xCBE) = P16(6);
        TH(f32, 0xCA4) = pos[0];
        TH(f32, 0xCA8) = pos[1];
        TH(f32, 0xCAC) = pos[2];
        TH(u8, 0xCCB) = v[0];
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = pos[0];
            th->pos[1] = pos[1];
            th->pos[2] = pos[2];
            th->rot[1] = P16(6);
            th->act[3] = P8(0x20);
            for (i = 0; i < 2; i++) {
                th->act[i] = P8(i);
                TH(s16, 0xC + i * 2) = P16(2 + i * 2);
            }
        }
        th->unkBA3 = v[0];
        for (i = 0; i < 4; i++) {
            q = func_0060E830(&w4[i], q, bit, 13, &bit);
            TH(s16, 0xBF8 + i * 2) = w4[i];
        }
        for (i = 0; i < 6; i++) {
            q = func_0060E830(&w6[i], q, bit, 13, &bit);
            TH(s16, 0xC0C + i * 2) = w6[i];
        }
        func_0060D780(th, P8(0x21));
        th->act[2] = 0;
        func_00605A10(th);
        break;
    case 0x2C:
        bit = 0;
        q = func_0060E9D0(pos, p + 8, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        EF(u8, 7) = P8(0x21);
        e->unk45 = P8(0x22);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->act[3] = P8(0x20);
        th->unkBA3 = v[0];
        for (i = 0; i < 2; i++) {
            th->act[i] = P8(i);
            TH(s16, 0xC + i * 2) = P16(2 + i * 2);
        }
        for (i = 0; i < 4; i++) {
            q = func_0060E830(&w4[i], q, bit, 13, &bit);
            TH(s16, 0xBF8 + i * 2) = w4[i];
        }
        for (i = 0; i < 6; i++) {
            q = func_0060E830(&w6[i], q, bit, 13, &bit);
            TH(s16, 0xC0C + i * 2) = w6[i];
        }
        func_0060D780(th, P8(0x21));
        th->act[2] = 0;
        func_00605A10(th);
        break;
    case 0x2A:
        bit = 0;
        q = func_0060E9D0(pos, p + 0xE, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->rot[1] = P16(8);
        e->hp = P16(0xA);
        old45 = e->unk45;
        e->unk45 = P8(0x1A);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        th->unkBA3 = v[0];
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xC + i * 2) = P16(4 + i * 2);
        }
        th->rot[1] = P16(8);
        th->hp = P16(0xA);
        TH(u8, 0x14B) = P8(0xC);
        TH(u8, 0x149) = P8(0xD);
        TH(u8, 0xB1E) = P8(0x19);
        q = func_0060E830(&v[0], q, bit, 5, &bit);
        TH(u8, 0x148) = v[0];
        q = func_0060E830(&v[0], q, bit, 5, &bit);
        TH(u8, 0x14A) = v[0];
        q = func_0060E830(&v[0], q, bit, 3, &bit);
        TH(u8, 0x140) = v[0];
        q = func_0060E830(&v[0], q, bit, 5, &bit);
        TH(u8, 0x141) = v[0];
        q = func_0060E830(&v[0], q, bit, 1, &bit);
        TH(u8, 0xB1F) = v[0];
        q = func_0060E830(&v[0], q, bit, 10, &bit);
        TH(s16, 0xC2E) = v[0];
        TH(s32, 0x11C) = (s32)func_00605D80(th);
        TH(u8, 0x115) |= 1;
        if ((e->unk45 & 8) && !(old45 & 8)) {
            func_00554600(th, 3);
        }
        func_00605A10(th);
        break;
    case 0x2D:
        bit = 0;
        q = func_0060E9D0(pos, p + 0xE, 0, &bit);
        q = func_0060E830(&v[0], q, bit, 4, &bit);
        e->hp = P16(0xA);
        e->unk45 = P8(0x1A);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(i);
        }
        for (i = 0; i < 2; i++) {
            TH(s16, 0xC + i * 2) = P16(4 + i * 2);
        }
        th->hp = P16(0xA);
        TH(u8, 0x14B) = P8(0xC);
        TH(u8, 0x149) = P8(0xD);
        TH(u8, 0xB1E) = P8(0x19);
        th->unkBA3 = v[0];
        q = func_0060E830(&v[0], q, bit, 5, &bit);
        TH(u8, 0x148) = v[0];
        q = func_0060E830(&v[0], q, bit, 5, &bit);
        TH(u8, 0x14A) = v[0];
        q = func_0060E830(&v[0], q, bit, 3, &bit);
        TH(u8, 0x140) = v[0];
        q = func_0060E830(&v[0], q, bit, 5, &bit);
        TH(u8, 0x141) = v[0];
        q = func_0060E830(&v[0], q, bit, 1, &bit);
        TH(u8, 0xB1F) = v[0];
        q = func_0060E830(&v[0], q, bit, 10, &bit);
        TH(s16, 0xC2E) = v[0];
        TH(s32, 0x11C) = (s32)func_00605D80(th);
        TH(u8, 0x115) |= 1;
        func_00605A10(th);
        break;
    case 0x2E:
        bit = 0;
        q = func_0060E9D0(pos, p + 8, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->rot[1] = P16(6);
        EF(u8, 7) = P8(0x11);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        th->rot[1] = P16(6);
        TH(u8, 0xB1E) = P8(0x10);
        for (i = 0; i < 2; i++) {
            th->act[i] = P8(i);
            TH(s16, 0xC + i * 2) = P16(2 + i * 2);
        }
        q = func_0060E830(&v[0], q, bit, 2, &bit);
        TH(u8, 0xB1F) = v[0];
        func_0060D780(th, P8(0x11));
        TH(void *, 0xB24) = th->target;
        th->act[2] = 0;
        break;
    case 0x2F:
        bit = 0;
        q = func_0060E9D0(pos, p + 8, 0, &bit);
        EF(u8, 7) = P8(0x11);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0xB1E) = P8(0x10);
        for (i = 0; i < 2; i++) {
            th->act[i] = P8(i);
            TH(s16, 0xC + i * 2) = P16(2 + i * 2);
        }
        q = func_0060E830(&v[0], q, bit, 2, &bit);
        TH(u8, 0xB1F) = v[0];
        func_0060D780(th, P8(0x11));
        TH(void *, 0xB24) = th->target;
        th->act[2] = 0;
        break;
    case 0x32:
        EF(u8, 0x2A) = P8(1);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->unkC2B = P8(1);
        break;
    case 0x33:
        bit = 0;
        func_0060E9D0(pos, p + 2, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->room = P8(0);
        EF(u8, 0x24) = P8(1);
        EF(u8, 0x39) = 0;
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        th->scenario = P8(0);
        func_00578910(th, e);
        break;
    case 0x34:
        EF(u8, 0x39) = P8(1);
        break;
    case 0x35:
        bit = 0;
        func_0060E9D0(pos, p, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        EF(u8, 0x39) = 0;
        break;
    case 0x36:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->act[0] = 2;
        th->act[1] = 0;
        th->act[2] = 0;
        th->act[3] = 0;
        TH(s32, 0x1D8) = D_0023A7F4[0];
        th->hp = -1;
        break;
    case 0x37:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        for (i = 0; i < 4; i++) {
            th->act[i] = P8(6 + i);
        }
        TH(u8, 0xC26) = P8(4) & ~0x80;
        if (P8(4) & 0x80) {
            TH(u8, 0xC25) = 1;
            th->target = D_003E8230[TH(u8, 0xC26) % 10];
        } else {
            TH(u8, 0xC25) = 0;
            th->target = D_00476DD0[TH(u8, 0xC26) & 3];
        }
        break;
    case 0x38:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0xC9B) = P8(0);
        TH(u8, 0xC9A) = P8(1);
        break;
    case 0x39:
        EF(u8, 0x40) = P8(0);
        break;
    case 0x3A:
        bit = 0;
        func_0060E9D0(pos, p + 4, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->room = P8(0);
        EF(u8, 0x24) = P8(1);
        EF(s16, 0x3E) = P16(2);
        EF(u8, 0x39) = 0;
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = pos[0];
        th->pos[1] = pos[1];
        th->pos[2] = pos[2];
        th->scenario = P8(0);
        func_00578910(th, e);
        break;
    case 0x3B:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->rot[1] = P16(8);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->unkE = P16(0xA);
        th->act[0] = P8(0xC);
        th->act[1] = P8(0xD);
        th->act[2] = 0;
        th->act[3] = 0;
        TH(u8, 0xC9B) = P8(0xE);
        func_00602250(th->unkC44, TH(u8, 0xC9B));
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = th->act[i];
        }
        TH(s16, 0xCC6) = 0;
        TH(s16, 0xCC8) = P16(0xA);
        TH(s16, 0xCBE) = P16(8);
        TH(f32, 0xCA4) = P16(0);
        TH(f32, 0xCA8) = P16(2);
        TH(f32, 0xCAC) = P16(4);
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = P16(0);
            th->pos[1] = P16(2);
            th->pos[2] = P16(4);
            th->rot[1] = P16(8);
        }
        if (th->kind == 0x2B) {
            TH(u8, 0xD65) = 1;
        }
        break;
    case 0x3C:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->rot[1] = P16(8);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(8);
        th->act[0] = P8(0xC);
        th->act[1] = P8(0xD);
        th->act[2] = 0;
        th->act[3] = 0;
        if (th->kind == 0x2B) {
            TH(s16, 0xD56) = P16(0xA);
        }
        break;
    case 0x3D:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->rot[1] = P16(8);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->unkE = P16(0xA);
        th->act[0] = P8(0xC);
        th->act[1] = P8(0xD);
        th->act[2] = 0;
        th->act[3] = 0;
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = th->act[i];
        }
        TH(s16, 0xCC6) = 0;
        TH(s16, 0xCC8) = P16(0xA);
        TH(s16, 0xCBE) = P16(8);
        TH(f32, 0xCA4) = P16(0);
        TH(f32, 0xCA8) = P16(2);
        TH(f32, 0xCAC) = P16(4);
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = P16(0);
            th->pos[1] = P16(2);
            th->pos[2] = P16(4);
            th->rot[1] = P16(8);
        }
        break;
    case 0x3E:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->rot[1] = P16(0xA);
        e->hp = P16(0xC);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0x115) |= 1;
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(0xA);
        th->hp = P16(0xC);
        th->act[0] = 3;
        th->act[1] = P8(0x10);
        th->act[2] = 0;
        th->act[3] = 0;
        TH(u8, 0x148) = P8(0x12);
        TH(u8, 0x149) = P8(0x13);
        TH(u8, 0x14A) = P8(0x14);
        TH(u8, 0x14B) = P8(0x15);
        TH(u8, 0x141) = P8(0x16);
        TH(u8, 0x13E) = P8(0x18);
        TH(u8, 0xB1F) = P8(0x17);
        TH(s16, 0xC2E) = P16(0xE);
        break;
    case 0x3F:
        e->hp = P16(0xC);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0xD3F) = 1;
        th->hp = P16(0);
        TH(u8, 0x148) = P8(2);
        TH(u8, 0x149) = P8(3);
        TH(u8, 0x14A) = P8(4);
        TH(u8, 0x14B) = P8(5);
        TH(u8, 0x141) = P8(6);
        TH(u8, 0x13E) = P8(8);
        TH(u8, 0xB1F) = P8(7);
        break;
    case 0x40:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->rot[1] = P16(8);
        e->hp = P16(0xA);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->unkE = P16(0xC);
        th->act[0] = P8(0x16);
        th->act[1] = P8(0x17);
        th->act[2] = 0;
        th->act[3] = P8(0x19);
        TH(u8, 0xC26) = P8(0x1A);
        th->target = D_00476DD0[TH(u8, 0xC26)];
        func_0060EE50(th, (u16 *)&D_0071A000[0x12]);
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = th->act[i];
        }
        TH(s16, 0xCC6) = 0;
        TH(s16, 0xCC8) = P16(0xC);
        TH(s16, 0xCBE) = P16(8);
        TH(f32, 0xCA4) = P16(0);
        TH(f32, 0xCA8) = P16(2);
        TH(f32, 0xCAC) = P16(4);
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = P16(0);
            th->pos[1] = P16(2);
            th->pos[2] = P16(4);
            th->rot[1] = P16(8);
        }
        break;
    case 0x41:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->rot[1] = P16(8);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(8);
        TH(s16, 0x12) = P16(0xA);
        TH(u8, 0xC9B) = P8(0xD);
        func_00602250(&TH(f32, 0xC44), TH(u8, 0xC9B));
        th->act[0] = 2;
        th->act[1] = P8(0xC);
        th->act[2] = 0;
        th->act[3] = 0;
        if (th->kind == 0x2B) {
            TH(u8, 0xD21) = P8(0xE);
        }
        break;
    case 0x42:
        e->hp = -1;
        e->unk45 = 1;
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0x32) = 0xFF;
        TH(u8, 0x115) |= 1;
        TH(u8, 0xCE8) = P8(0);
        th->act[0] = 4;
        th->act[1] = 0;
        th->act[2] = 0;
        th->act[3] = 0;
        th->hp = -1;
        break;
    case 0x43:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->act[0] = 1;
        th->act[1] = P8(0xA);
        th->act[2] = 0;
        th->act[3] = 0;
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = th->act[i];
        }
        TH(s16, 0xCC6) = 0;
        TH(s16, 0xCBE) = P16(8);
        TH(f32, 0xCA4) = P16(0);
        TH(f32, 0xCA8) = P16(2);
        TH(f32, 0xCAC) = P16(4);
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = P16(0);
            th->pos[1] = P16(2);
            th->pos[2] = P16(4);
            th->rot[1] = P16(8);
        }
        break;
    case 0x44:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0xC9B) = P8(0);
        TH(u8, 0xC9A) = P8(1);
        func_00602250(&TH(f32, 0xC44), TH(u8, 0xC9B));
        break;
    case 0x45:
        e->hp = P16(0);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0xD2C) = 1;
        th->hp = P16(0);
        TH(u8, 0x148) = P8(2);
        TH(u8, 0x149) = P8(3);
        TH(u8, 0x14A) = P8(4);
        TH(u8, 0x14B) = P8(5);
        TH(u8, 0x141) = P8(6);
        TH(u8, 0x13E) = P8(8);
        TH(u8, 0xB1F) = P8(7);
        break;
    case 0x46:
        e->hp = -1;
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0x32) = 0xFF;
        TH(u8, 0x115) |= 1;
        th->act[0] = 4;
        th->act[1] = P8(0);
        th->act[2] = 0;
        th->act[3] = 0;
        TH(u8, 0xB1F) = P8(7);
        TH(u8, 0x140) = P8(1);
        TH(u8, 0x148) = P8(2);
        TH(u8, 0x149) = P8(3);
        TH(u8, 0x14A) = P8(4);
        TH(u8, 0x14B) = P8(5);
        TH(u8, 0x141) = P8(6);
        TH(u8, 0x13E) = P8(8);
        th->hp = -1;
        break;
    case 0x47:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->rot[1] = P16(8);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        TH(u8, 0xAD0) = P8(0xB);
        th->act[0] = P8(0xA);
        th->act[1] = 0;
        th->act[2] = 0;
        th->act[3] = 0;
        for (i = 0; i < 4; i++) {
            TH(u8, 0xCC2 + i) = th->act[i];
        }
        TH(s16, 0xCC6) = 0;
        TH(s16, 0xCBE) = P16(8);
        TH(f32, 0xCA4) = P16(0);
        TH(f32, 0xCA8) = P16(2);
        TH(f32, 0xCAC) = P16(4);
        if (func_0060F1E0(th) != 0) {
            func_0060F200(th);
        } else {
            th->pos[0] = P16(0);
            th->pos[1] = P16(2);
            th->pos[2] = P16(4);
            th->rot[1] = P16(8);
        }
        break;
    case 0x48:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->act[0] = P8(0);
        th->act[1] = P8(1);
        th->act[2] = 0;
        th->act[3] = 0;
        break;
    case 0x49:
        D_00386310[e->index] = P8(0);
        break;
    case 0x4A:
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->rot[1] = P16(8);
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(8);
        TH(s16, 0x12) = P16(0xA);
        TH(u8, 0xCF2) = P8(0xD);
        th->act[0] = 2;
        th->act[1] = P8(0xC);
        th->act[2] = 0;
        th->act[3] = 0;
        break;
    case 0x4C:
        bit = 0;
        func_0060E9D0(pos, p, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        EF(u8, 0x2A) = P8(7);
        break;
    case 0x4D:
        bit = 0;
        func_0060E9D0(pos, p, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->hp = P16(8);
        e->unk45 = P8(0xA);
        EF(u8, 0x40) = P8(7);
        if (e->type == 1 && EF(u8, 0x46) == 1) {
            e->unk39 = 0;
        }
        break;
    case 0x4E:
        bit = 0;
        func_0060E9D0(pos, p, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        e->hp = P16(8);
        e->unk45 = P8(0xA);
        EF(u8, 0x40) = P8(7);
        break;
    case 0x4F:
        bit = 0;
        func_0060E9D0(pos, p, 0, &bit);
        e->pos[0] = pos[0];
        e->pos[1] = pos[1];
        e->pos[2] = pos[2];
        EF(u8, 0x2A) = P8(7);
        EF(u8, 0x40) = P8(8);
        break;
    case 0x50:
        th = func_0060D670(e);
        if (func_0060EF90(e, th, 0) == 0) {
            break;
        }
        e->unk45 = 0;
        if (e->hp <= 0) {
            e->hp = 1;
        }
        D_00386310[e->index] = 0xFF;
        if (th == NULL) {
            break;
        }
        if (th->hp <= 0) {
            th->hp = 1;
        }
        TH(u8, 0xCCF) = 0xFF;
        TH(u8, 0xCCE) = 0xFF;
        TH(u8, 0xCCD) = 0xFF;
        TH(u8, 0xCCC) = 0xFF;
        th->scenario = P8(0);
        TH(u8, 0xAD0) = P8(1);
        func_00551550(P8(1), th, th->pos, &TH(s32, 0xAC8), 0);
        th->rot[1] = TH(s32, 0xAC8);
        func_0060F230(th);
        break;
    case 0x51:
        th = func_0060D670(e);
        if (func_0060EF90(e, th, 0) == 0) {
            break;
        }
        func_005CD370(fv, PS8(0), (s8)e->room);
        e->room = P8(0);
        EF(u8, 0x24) = P8(1);
        e->unk39 = 0;
        e->pos[0] = (s32)fv[0];
        e->pos[1] = (s32)fv[1];
        e->pos[2] = (s32)fv[2];
        e->unk45 = 0;
        if (e->hp <= 0) {
            e->hp = 1;
        }
        D_00386310[e->index] = 0xFF;
        if (th == NULL) {
            break;
        }
        th->scenario = P8(0);
        th->pos[0] = fv[0];
        th->pos[1] = fv[1];
        th->pos[2] = fv[2];
        if (th->hp <= 0) {
            th->hp = 1;
        }
        TH(u8, 0xCCF) = 0xFF;
        TH(u8, 0xCCE) = 0xFF;
        TH(u8, 0xCCD) = 0xFF;
        TH(u8, 0xCCC) = 0xFF;
        func_00578910(th, e);
        break;
    case 0x52:
        th = func_0060D670(e);
        if (func_0060EF90(e, th, 1) == 0) {
            break;
        }
        if (th != NULL) {
            dmg = 0;    /* the original leaves it unset when the hit can't hurt (hp 0x7FFF or <= 0) */
            if (th->hp != 0x7FFF && th->hp > 0) {
                dmg = P16(4);
                if (dmg >= th->hp) {
                    dmg = th->hp - 1;
                }
            }
            switch ((PU16(0) >> 12) & 0xFF) {
            case 0:
                sel = 0;
                break;
            case 1:
                sel = 1;
                break;
            case 2:
                sel = 2;
                break;
            case 3:
                sel = 3;
                break;
            case 4:
                sel = 5;
                break;
            case 5:
                sel = 9;
                break;
            default:
                sel = 0xFF;
                break;
            }
            TH(u8, 0x14A) = sel;
            TH(u8, 0x14B) = PU16(0) & 0xFFF;
            TH(u8, 0x148) = sel;
            TH(u8, 0x149) = PU16(0) & 0xFFF;
            src = func_00605D80(th);
            if (src == NULL) {
                fw[2] = 0;
                fw[1] = 0;
                fw[0] = 0;
            } else {
                fw[0] = ((f32 *)((u8 *)src + 0x38))[0];
                fw[1] = ((f32 *)((u8 *)src + 0x38))[1];
                fw[2] = ((f32 *)((u8 *)src + 0x38))[2];
            }
            func_00340560(fw, th->pos, fw);
            func_00191750(fw);
            switch ((P8(3) >> 3) & 3) {
            case 0:
                row = D_006E7C90[P8(2)];
                break;
            case 1:
                row = D_006E0750[P8(2)];
                break;
            case 2:
                row = D_006D6010[P8(2)];
                break;
            default:
                row = D_006E7C90[P8(2)];
                break;
            }
            TH(void *, 0x11C) = src;
            TH(f32, 0x120) = th->pos[0];
            TH(f32, 0x124) = th->pos[1];
            TH(f32, 0x128) = th->pos[2];
            TH(f32, 0x12C) = fw[0];
            TH(f32, 0x130) = fw[1];
            TH(f32, 0x134) = fw[2];
            TH(s32, 0x138) = dmg;
            TH(u8, 0x13C) = row[6];
            TH(u8, 0x13D) = row[4];
            TH(u8, 0x13E) = 0;
            TH(u8, 0x13F) = 0;
            TH(u8, 0x140) = P8(3) & 3;
            if (P8(3) & 4) {
                TH(u8, 0x141) = 9;
            } else {
                TH(u8, 0x141) = row[0x12];
            }
            TH(u8, 0x142) = P8(2);
            TH(u8, 0x143) = row[0x17];
            TH(s32, 0x144) = 0;
            TH(u8, 0x14C) = 0;
            TH(u8, 0x14D) = 0;
            TH(s16, 0x14E) = 0;
            func_0060F260(th);
            e->hp = th->hp;
        } else {
            if (e->hp != 0x7FFF && e->hp > 0) {
                e->hp = e->hp - P16(4);
                if (e->hp <= 0) {
                    e->hp = 1;
                }
            }
        }
        e->unk45 &= 0xFE;
        D_00386310[e->index] = 0xFF;
        break;
    case 0x53:
        th = func_0060D670(e);
        if (func_0060EF90(e, th, 2) == 0) {
            break;
        }
        if (th != NULL) {
            dmg = th->hp;
            switch ((PU16(0) >> 12) & 0xFF) {
            case 0:
                sel = 0;
                break;
            case 1:
                sel = 1;
                break;
            case 2:
                sel = 2;
                break;
            case 3:
                sel = 3;
                break;
            case 4:
                sel = 5;
                break;
            case 5:
                sel = 9;
                break;
            default:
                sel = 0xFF;
                break;
            }
            TH(u8, 0x14A) = sel;
            TH(u8, 0x14B) = PU16(0) & 0xFFF;
            TH(u8, 0x148) = sel;
            TH(u8, 0x149) = PU16(0) & 0xFFF;
            src = func_00605D80(th);
            if (src == NULL) {
                fw[2] = 0;
                fw[1] = 0;
                fw[0] = 0;
            } else {
                fw[0] = ((f32 *)((u8 *)src + 0x38))[0];
                fw[1] = ((f32 *)((u8 *)src + 0x38))[1];
                fw[2] = ((f32 *)((u8 *)src + 0x38))[2];
            }
            func_00340560(fw, th->pos, fw);
            func_00191750(fw);
            switch ((P8(3) >> 3) & 3) {
            case 0:
                row = D_006E7C90[P8(2)];
                break;
            case 1:
                row = D_006E0750[P8(2)];
                break;
            case 2:
                row = D_006D6010[P8(2)];
                break;
            default:
                row = D_006E7C90[P8(2)];
                break;
            }
            TH(void *, 0x11C) = src;
            TH(f32, 0x120) = th->pos[0];
            TH(f32, 0x124) = th->pos[1];
            TH(f32, 0x128) = th->pos[2];
            TH(f32, 0x12C) = fw[0];
            TH(f32, 0x130) = fw[1];
            TH(f32, 0x134) = fw[2];
            TH(s32, 0x138) = dmg;
            TH(u8, 0x13C) = row[6];
            TH(u8, 0x13D) = row[4];
            TH(u8, 0x13E) = 0;
            TH(u8, 0x13F) = 0;
            TH(u8, 0x140) = P8(3) & 3;
            if (P8(3) & 4) {
                TH(u8, 0x141) = 9;
            } else {
                TH(u8, 0x141) = row[0x12];
            }
            TH(u8, 0x142) = P8(2);
            TH(u8, 0x143) = row[0x17];
            TH(s32, 0x144) = 0;
            TH(u8, 0x14C) = 0;
            TH(u8, 0x14D) = 0;
            TH(s16, 0x14E) = 0;
            func_0060F260(th);
            TH(u8, 0xB9E) = P8(4);
            e->hp = th->hp;
        } else {
            e->hp = 0;
        }
        e->unk45 = 1;
        func_0060DD00(e->index, EF(u8, 0x4F));
        EF(u8, 0x21) = P8(4);
        break;
    case 0x54:
        th = func_0060D670(e);
        if (func_0060EF90(e, th, 2) == 0) {
            break;
        }
        if (th != NULL) {
            th->hp = 0;
            TH(u8, 0xB9E) = P8(0);
            func_0060F290(th, P8(1));
        }
        e->hp = 0;
        e->unk45 = 1;
        func_0060DD00(e->index, EF(u8, 0x4F));
        EF(u8, 0x21) = P8(0);
        break;
    case 0x55:
        r = func_00602EA0(P8(1), P8(2), P8(0));
        if (r == NULL) {
            break;
        }
        e->pos[0] = ((s32 *)(r + 4))[0];
        e->pos[1] = ((s32 *)(r + 4))[1];
        e->pos[2] = ((s32 *)(r + 4))[2];
        e->rot[1] = *(u16 *)(r + 2);
        e->hp = e->maxHp;
        e->unk39 = 0;
        e->unk45 = 0;
        EF(u8, 0x43) = r[1];
        th = func_0060D670(e);
        if (th != NULL) {
            th->pos[0] = ((s32 *)(r + 4))[0];
            th->pos[1] = ((s32 *)(r + 4))[1];
            th->pos[2] = ((s32 *)(r + 4))[2];
            th->rot[1] = *(u16 *)(r + 2);
            th->hp = th->maxHp;
            th->act[0] = 5;
            th->act[1] = r[0];
            th->act[2] = 0;
            th->act[3] = 0;
        }
        D_00386310[e->index] = 0xFF;
        break;
    case 0x57:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        e->pos[0] = P16(0);
        e->pos[1] = P16(2);
        e->pos[2] = P16(4);
        e->rot[1] = P16(8);
        th->pos[0] = P16(0);
        th->pos[1] = P16(2);
        th->pos[2] = P16(4);
        th->rot[1] = P16(8);
        TH(u8, 0xD6F) = P8(0x14);
        th->act[0] = P8(0x12);
        th->act[1] = P8(0x13);
        th->act[2] = 0;
        th->act[3] = 0;
        TH(u8, 0xC25) = 0;
        TH(u8, 0xC26) = P8(0x15);
        th->target = D_00476DD0[TH(u8, 0xC26)];
        func_0060EE50(th, (u16 *)&D_0071A000[0xE]);
        break;
    case 0x58:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        e->unk45 = P8(1);
        TH(u8, 0xC26) = P8(0);
        th->target = D_00476DD0[TH(u8, 0xC26)];
        func_00605A10(th);
        break;
    case 0x59:
        th = func_0060D670(e);
        if (th == NULL) {
            break;
        }
        if (th->act[0] == 4) {
            break;
        }
        e->hp = -1;
        TH(u8, 0x32) = 0xFF;
        TH(u8, 0x115) |= 1;
        th->act[0] = 4;
        th->act[1] = P8(0);
        th->act[2] = 0;
        th->act[3] = 0;
        TH(u8, 0xB1F) = P8(7);
        TH(u8, 0x140) = P8(1);
        TH(u8, 0x148) = P8(2);
        TH(u8, 0x149) = P8(3);
        TH(u8, 0x14A) = P8(4);
        TH(u8, 0x14B) = P8(5);
        TH(u8, 0x141) = P8(6);
        TH(u8, 0x13E) = P8(8);
        th->hp = -1;
        break;
    }
    if (th != NULL) {
        th->prevPos[0] = th->pos[0];
        th->prevPos[1] = th->pos[1];
        th->prevPos[2] = th->pos[2];
    }
}
#endif

s8 func_005CD130(f32 *out, s8 a, s8 b, s8 c, s8 d);

/* func_005CD130 for any (its third: -1). */
s8 func_005CD370(f32 *out, s8 a, s8 b) {
    return func_005CD130(out, a, -1, b, 0);
}

/* By the thing's kind. */
s32 func_0060F1E0(Thing *t) {
    extern s32 (*D_006DC7E0[])(Thing *t);

    return D_006DC7E0[t->kind](t);
}

void func_0060F200(Thing *t) {
    extern void (*D_006DC970[])(Thing *t);

    D_006DC970[t->kind](t);
}

void func_0060F230(Thing *t) {
    extern void (*D_006DCB00[])(Thing *t);

    D_006DCB00[t->kind](t);
}

void func_0060F260(Thing *t) {
    extern void (*D_006DCC90[])(Thing *t);

    D_006DCC90[t->kind](t);
}

void func_0060F290(Thing *t, u8 n) {
    extern void (*D_006DCE20[])(Thing *t, u8 n);

    D_006DCE20[t->kind](t, n);
}

s32 func_005510C0(u8 n, Thing *t, f32 *pos, void *out, s32 x);
s32 func_00551450(u8 n, Thing *t, f32 *pos, void *out, s32 x);

/* Place n: the first 16 are the one kind, the rest the other. */
s32 func_00551550(u8 n, Thing *t, f32 *pos, void *out, s32 x) {
    if (n >= 0x10) {
        return func_00551450(n - 0x10, t, pos, out, x);
    }
    return func_005510C0(n, t, pos, out, x);
}

/* The table's row for (a, b), its entry c. */
#ifdef NON_MATCHING   /* registers in the address */
u8 *func_00602EA0(u16 a, u16 b, u16 c) {
    typedef struct {
        u8 a;               /* 0xFF: the end */
        u8 b;
        u8 unk2[2];
        u16 ofs;
        u8 unk6[2];
    } Row;
    typedef struct {
        u8 v[0x14];
    } Ent;
    extern u8 *D_0030663C[];
    Row *r;

    for (r = (Row *)D_0030663C[0]; r->a != 0xFF; r++) {
        if (r->a == a && r->b == b) {
            return ((Ent *)(D_0030663C[0] + r->ofs))[c].v;
        }
    }
    return NULL;
}
#endif

u16 func_001ADEF0(s32 n);

/* Set a's kind, at random of row b's eight for the difficulty. */
#ifdef NON_MATCHING   /* registers in the address */
void func_0060DD00(u8 a, u8 b) {
    extern u8 D_006F75E0[][8][8];
    extern u8 D_00386310[];
    extern u8 D_0048C01A[];

    u16 r = func_001ADEF0(1);

    D_00386310[a] = D_006F75E0[D_0048C01A[0] & 3][b][r & 7];
}
#endif

/* Tells the other players about record r (message 0x49). */
void func_00577060(u8 *r) {
    if (func_001AF510() != 0 && r[0x2B] != 1) {
        D_0071A000[0] = 0x49;
        D_0071A000[1] = 6;
        D_0071A000[3] = r[0];
        D_0071A000[4] = 0xFF;
        func_001AF000(8, D_0071A000, 0, 4);
    }
}

/* For the message: the four things t notices most (unkBF8: players, then others): how much (0x1FF0), which list
   (<< 13) and number. It forgets the rest. */
void func_0060EB40(Thing *t, u16 *out);
#ifdef NON_MATCHING   /* first draft */
void func_0060EB40(Thing *t, u16 *out) {
    s16 (*lists)[10] = (s16 (*)[10])t->unkBF8;
    u16 who[4];
    u16 list[4];
    u16 much[4];
    s16 i;
    s16 j;
    s16 k;
    s16 l;

    for (i = 0; i < 4; i++) {
        much[i] = 0;
        list[i] = 0;
        who[i] = 0;
    }
    for (l = 0; l < 2; l++) {
        if ((l == 0 ? t->unkC20 : t->unkC21) == 0) {
            continue;
        }
        for (i = 0; i < (l == 0 ? 4 : 10); i++) {
            if (lists[l][i] == 0) {
                continue;
            }
            for (j = 0; j < 4; j++) {
                if (lists[l][i] >= much[j]) {
                    for (k = 3; k > j; k--) {
                        much[k] = much[k - 1];
                        list[k] = list[k - 1];
                        who[k] = who[k - 1];
                    }
                    much[j] = lists[l][i];
                    list[j] = l;
                    who[j] = i;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 10; i++) {
        lists[0][i] = 0;
        lists[1][i] = 0;
    }
    for (i = 0; i < 4; i++, out++) {
        if (much[i] != 0) {
            lists[list[i]][who[i]] = much[i] & 0x1FF0;
            much[i] &= 0x1FF0;
            much[i] |= who[i];
            list[i] <<= 13;
            much[i] |= list[i];
            *out = much[i];
        }
    }
}
#endif

/* ... and back out of one. */
void func_0060EE50(Thing *t, u16 *src);
#ifdef NON_MATCHING   /* first draft */
void func_0060EE50(Thing *t, u16 *src) {
    s16 (*lists)[10] = (s16 (*)[10])t->unkBF8;
    s16 i;

    for (i = 0; i < 4; i++) {
        lists[0][i] = 0;
    }
    for (i = 0; i < 10; i++) {
        lists[1][i] = 0;
    }
    for (i = 0; i < 4; i++, src++) {
        if (*src != 0) {
            lists[(*src & 0xE000) >> 13][*src & 0xF] = *src & 0x1FF0;
        }
    }
}
#endif

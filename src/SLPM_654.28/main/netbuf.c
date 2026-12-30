#include "common.h"
#include "netsess.h"

/* The buffers of the online match's messages: bytes in at the end, out from a place. Too much in or out ends the match (func_001CAB10). */

void *memcpy(void *d, const void *s, u32 n);
void *func_00107C00(void *d, const void *s, u32 n);     /* memmove */
void func_001CAB10(s32 n);

void func_001CAC30(NetBufX *q);
void func_001CC200(NetBuf *q);
void func_001CC220(NetBuf *q, const void *p, s32 n);
void func_001CC290(NetBuf *q, void *p, s32 n);
void func_001CC310(NetBuf *q);
void func_001CC320(NetBuf *q, u8 v);
u8 func_001CC350(NetBuf *q);
void func_001CC3B0(NetBuf *q, u16 v);
u16 func_001CC3E0(NetBuf *q);
void func_001CC410(NetBuf *q, f32 v);
f32 func_001CC440(NetBuf *q);
u16 func_001CC470(NetBuf *q);

/* The session's own names for them. */
void func_001CAB60(NetBufX *d, NetBufX *s) {
    memcpy(d, s, sizeof(NetBuf));
}

void func_001CAB50(NetBufX *d, NetBufX *s) {
    func_001CAB60(d, s);
}

/* What is left to read; what is in it; room. */
s32 func_001CAB70(NetBufX *q) {
    return q->b.len - q->b.pos;
}

s32 func_001CAB80(NetBufX *q) {
    return q->b.len;
}

s32 func_001CAB90(NetBufX *q) {
    return q->b.size - q->b.len;
}

u8 *func_001CABA0(NetBufX *q) {
    return q->b.data + q->b.pos;
}

void func_001CABB0(NetBufX *d, NetBufX *s) {
    memcpy(d, s, sizeof(NetBuf));
}

s32 func_001CABC0(NetBufX *q) {
    return q->b.len - q->b.pos;
}

void func_001CC1F0(NetBuf *q, void *p, s32 size) {
    q->data = p;
    q->size = size;
    func_001CC200(q);
}

void func_001CABD0(NetBufX *q, void *p, s32 size) {
    func_001CC1F0(&q->b, p, size);
    func_001CC200(&q->b);
}

/* Reads from the start again. */
void func_001CAC00(NetBufX *q) {
    func_001CC310(&q->b);
    q->unk14 = 0;
}

void func_001CAC30(NetBufX *q) {
    func_001CC200(&q->b);
    q->unk14 = 0;
}

void func_001CAC60(NetBufX *q, const void *p, s32 n) {
    func_001CC220(&q->b, p, n);
}

void func_001CAC70(NetBufX *q, void *p, s32 n) {
    func_001CC290(&q->b, p, n);
}

void func_001CAC80(NetBufX *q, u16 v) {
    func_001CC3B0(&q->b, v);
}

void func_001CAC90(NetBufX *q, u8 v) {
    func_001CC320(&q->b, v);
}

void func_001CACA0(NetBufX *q, f32 v) {
    func_001CC410(&q->b, v);
}

u16 func_001CACB0(NetBufX *q) {
    return func_001CC3E0(&q->b);
}

u8 func_001CACC0(NetBufX *q) {
    return func_001CC350(&q->b);
}

f32 func_001CACD0(NetBufX *q) {
    return func_001CC440(&q->b);
}

/* Takes the first n bytes out (none given: what has been read). */
void func_001CACE0(NetBufX *q, s32 n) {
    s32 left;

    if (n <= 0) {
        n = q->b.pos;
    }
    left = q->b.len - n;
    if (left <= 0) {
        func_001CAC30(q);
    } else {
        func_00107C00(q->b.data, q->b.data + n, left);
        q->b.len = left;
        q->b.pos = 0;
    }
}

/* Leaves out n bytes. */
void func_001CAD50(NetBufX *q, s32 n);
#ifdef NON_MATCHING   /* first draft */
void func_001CAD50(NetBufX *q, s32 n) {
    s32 to = q->b.pos + n;

    if (to > q->b.len) {
        func_001CAB10(1);
    } else {
        q->b.pos = to;
    }
}
#endif

u16 func_001CAD90(NetBufX *q) {
    return func_001CC470(&q->b);
}

u8 func_001CADA0(NetBufX *q) {
    return func_001CACC0(q);
}

void func_001CC200(NetBuf *q) {
    q->len = 0;
    q->pos = 0;
    q->unk0 = 0;
}

s32 func_001CC210(NetBuf *q) {
    return q->len - q->pos;
}

void func_001CC220(NetBuf *q, const void *p, s32 n) {
    if (q->len + n > q->size) {
        func_001CAB10(4);
    } else {
        memcpy(q->data + q->len, p, n);
        q->len += n;
    }
}

#ifdef NON_MATCHING   /* first draft */
void func_001CC290(NetBuf *q, void *p, s32 n) {
    if (q->pos + n > q->len) {
        func_001CAB10(GAME(4, 3));
    }
    memcpy(p, q->data + q->pos, n);
    q->pos += n;
}
#endif

void func_001CC310(NetBuf *q) {
    q->pos = 0;
}

void func_001CC320(NetBuf *q, u8 v) {
    func_001CC220(q, &v, 1);
}

u8 func_001CC350(NetBuf *q) {
    u8 v;

    func_001CC290(q, &v, 1);
    return v;
}

s32 func_001CC380(NetBuf *q) {
    s32 v;

    func_001CC290(q, &v, 4);
    return v;
}

void func_001CC3B0(NetBuf *q, u16 v) {
    func_001CC220(q, &v, 2);
}

u16 func_001CC3E0(NetBuf *q) {
    u16 v;

    func_001CC290(q, &v, 2);
    return v;
}

#ifdef NON_MATCHING   /* first draft */
void func_001CC410(NetBuf *q, f32 v) {
    f32 w = v;

    func_001CC220(q, &w, 4);
}
#endif

#ifdef NON_MATCHING   /* first draft */
f32 func_001CC440(NetBuf *q) {
    f32 v;

    func_001CC290(q, &v, 4);
    return v;
}
#endif

/* n bytes the other way round. */
void func_001CC4A0(u8 *p, s32 n);
#ifdef NON_MATCHING   /* first draft */
void func_001CC4A0(u8 *p, s32 n) {
    s32 half = n / 2;
    s32 i;
    u8 *a;
    u8 *b;
    u8 t;

    for (i = 0; i < half; i++) {
        a = &p[i];
        b = &p[n - 1 - i];
        t = *a;
        *a = *b;
        *b = t;
    }
}
#endif

u16 func_001CC4F0(u16 v) {
    func_001CC4A0((u8 *)&v, 2);
    return v;
}

/* Two bytes as the lobby's packets have them (the high one first). */
u16 func_001CC470(NetBuf *q) {
    u16 v;

    func_001CC290(q, &v, 2);
    v = func_001CC4F0(v);
    return v;
}

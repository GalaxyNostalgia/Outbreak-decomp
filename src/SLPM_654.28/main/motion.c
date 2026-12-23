#include "common.h"

/* Motion keys (chunk.c loads them): a track's first and last key times. Key layouts by kind:
   0x11 {u16, s16 time}, 0x12 {u16, s16 time, u16, u16}, 0x13 {u32, u16, s16 time, u16, u16},
   0x21 {f32, f32 time}, 0x22 {f32, f32 time, f32, f32}, 0x23 {u32, f32, f32 time, f32, f32}. */

typedef struct {
    u8 kind;
    u8 interp;
    u16 n;
    u32 keys;           /* offset from D_0023BACC */
} MotionTrack;

extern u32 D_0023BACC;          /* the motions' base address */

void func_001A42D0(u32 base) {
    D_0023BACC = base;
}

/* Hermite interpolation at time t between key (t0, p0) with slope m0 and key (t1, p1) with
   slope m1. */
f32 func_001A42E0(f32 t, f32 p0, f32 t0, f32 m0, f32 p1, f32 t1, f32 m1) {
    f32 x = t - t0;
    f32 inv = 1.0f / (t1 - t0);
    f32 inv2 = inv * inv;
    f32 x2 = x * x;
    f32 b = x2 * inv;
    f32 c = inv2 * (x2 * x);
    f32 e = 2.0f * c * inv;
    f32 a = 3.0f * x2 * inv2;

    return p0 * (1.0f + (e - a)) + p1 * (-e + a) + m0 * (x + (c - b - b)) + m1 * (c - b);
}

/* The first key's time. */
f32 func_001A4360(MotionTrack *t) {
    u8 *k = (u8 *)(t->keys + D_0023BACC);
    f32 f;

    switch (t->kind) {
    case 0x20:
        f = 0.0f;
        break;
    case 0x21:
        f = *(f32 *)(k + 4);
        break;
    case 0x22:
        f = *(f32 *)(k + 4);
        break;
    case 0x23:
        f = *(f32 *)(k + 8);
        break;
    case 0x10:
        f = 0.0f;
        break;
    case 0x11:
        f = *(s16 *)(k + 2);
        break;
    case 0x12:
        f = *(s16 *)(k + 2);
        break;
    case 0x13:
        f = *(s16 *)(k + 6);
        break;
    }
    return f;
}

f32 func_001A4440(MotionTrack *t);

f32 func_001A4430(MotionTrack *t) {
    return func_001A4440(t);
}

/* The last key's time. */
f32 func_001A4440(MotionTrack *t) {
    u8 *k = (u8 *)(t->keys + D_0023BACC);
    f32 f;

    switch (t->kind) {
    case 0x20:
        f = 0.0f;
        break;
    case 0x21:
        f = *(f32 *)(k + t->n * 8 - 4);
        break;
    case 0x22:
        f = *(f32 *)(k + t->n * 16 - 0xC);
        break;
    case 0x23:
        f = *(f32 *)(k + t->n * 20 - 0xC);
        break;
    case 0x10:
        f = 0.0f;
        break;
    case 0x11:
        f = *(s16 *)(k + t->n * 4 - 2);
        break;
    case 0x12:
        f = *(s16 *)(k + t->n * 8 - 6);
        break;
    case 0x13:
        f = *(s16 *)(k + t->n * 12 - 6);
        break;
    }
    return f;
}

f32 sqrtf(f32 x);

/* Vectors: length, to length 1, cross product. */
f32 func_001A46A0(f32 *v) {
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

void func_001A46D0(f32 *v) {
    f32 l = func_001A46A0(v);

    if (l == 0.0f) {
        v[0] = v[1] = v[2] = 0.0f;
        return;
    }
    v[0] /= l;
    v[1] /= l;
    v[2] /= l;
}

void func_001A4740(f32 *out, f32 *a, f32 *b) {
    out[0] = a[1] * b[2] - b[1] * a[2];
    out[1] = a[2] * b[0] - b[2] * a[0];
    out[2] = a[0] * b[1] - b[0] * a[1];
}

/* A rotation whose x axis is x and whose y axis is near y. */
void func_001A4570(f32 *m, f32 *x, f32 *y) {
    f32 ax[3];
    f32 ay[3];
    f32 az[3];
    f32 xx[3];
    f32 yy[3];

    xx[0] = x[0];
    xx[1] = x[1];
    xx[2] = x[2];
    yy[0] = y[0];
    yy[1] = y[1];
    yy[2] = y[2];
    func_001A46D0(xx);
    func_001A46D0(yy);
    ax[0] = xx[0];
    ax[1] = xx[1];
    ax[2] = xx[2];
    func_001A4740(az, ax, yy);
    func_001A46D0(az);
    func_001A4740(ay, az, ax);
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
    m[0] = ax[0];
    m[1] = ax[1];
    m[2] = ax[2];
    m[4] = ay[0];
    m[5] = ay[1];
    m[6] = ay[2];
    m[8] = az[0];
    m[9] = az[1];
    m[10] = az[2];
}

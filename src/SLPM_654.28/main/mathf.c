#include "common.h"

/* The game's float maths: wrappers around the C library's and around VU0 routines (vu0math). */

f32 acosf(f32 x);
f32 atanf(f32 x);
f32 atan2f(f32 y, f32 x);
f32 floorf(f32 x);
f32 modff(f32 x, f32 *ip);
f32 func_0018EDB0(f32 x);                   /* sin on VU0 */
f32 func_0018EED0(f32 x);                   /* cos on VU0 */
void func_0018EFC0(f32 *out, f32 x);        /* sin and cos on VU0 */
f32 func_00191BF0(f32 x);                   /* sqrt on VU0 */

/* A vector's copy. */
typedef struct {
    f32 x, y, z;
} Vec3f;

void func_001918A0(f32 *dst, const f32 *src) {
    *(Vec3f *)dst = *(const Vec3f *)src;
}

void func_00191B80(f32 *s, f32 *c, f32 x);

/* Turns v by angle about x. */
void func_00191510(f32 *v, f32 angle);
#ifdef NON_MATCHING   /* the copy's middle component is read through an address register (as func_00191590) */
void func_00191510(f32 *v, f32 angle) {
    Vec3f t;
    f32 sn;
    f32 c;

    t = *(Vec3f *)v;
    func_00191B80(&sn, &c, angle);
    v[1] = c * t.y - sn * t.z;
    v[2] = sn * t.y + c * t.z;
}
#endif

/* Turns v by angle about z. */
void func_00191610(f32 *v, f32 angle);
#ifdef NON_MATCHING   /* the copy's middle component is read through an address register (as func_00191590) */
void func_00191610(f32 *v, f32 angle) {
    Vec3f t;
    f32 sn;
    f32 c;

    t = *(Vec3f *)v;
    func_00191B80(&sn, &c, angle);
    v[0] = c * t.x - sn * t.y;
    v[1] = sn * t.x + c * t.y;
}
#endif

/* Turns v by angle about y. */
void func_00191590(f32 *v, f32 angle);
#ifdef NON_MATCHING   /* the copy's z is read through an address register */
void func_00191590(f32 *v, f32 angle) {
    Vec3f t;
    f32 sn;
    f32 c;

    t = *(Vec3f *)v;
    func_00191B80(&sn, &c, angle);
    v[0] = c * t.x + sn * t.z;
    v[2] = -sn * t.x + c * t.z;
}
#endif

/* |x| */
f32 func_00191A70(f32 x) {
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

f32 func_00191AD0(f32 x) {
    return acosf(x);
}

f32 func_00191B40(f32 x);

/* asin */
f32 func_00191AE0(f32 x) {
    return func_00191B40(x / func_00191BF0(1.0f + -x * x));
}

f32 func_00191B40(f32 x) {
    return atanf(x);
}

f32 func_00191B50(f32 y, f32 x) {
    return atan2f(y, x);
}

f32 func_00191B60(f32 x) {
    return func_0018EDB0(x);
}

f32 func_00191B70(f32 x) {
    return func_0018EED0(x);
}

void func_00191B80(f32 *s, f32 *c, f32 x);
#ifdef NON_MATCHING   /* the original keeps s and c in a2/t1 across the VU0 call */
void func_00191B80(f32 *s, f32 *c, f32 x) {
    f32 v[4];

    func_0018EFC0(v, x);
    *s = v[0];
    *c = v[1];
}
#endif

f32 func_00191BC0(f32 x) {
    return floorf(x);
}

/* the fractional part */
f32 func_00191BD0(f32 x) {
    f32 ip;

    return modff(x, &ip);
}

extern f32 D_00239C94;          /* pi */
extern f32 D_00239C98;          /* -2 pi */

f32 func_00191950(u32 a);
#ifdef NON_MATCHING   /* float registers differ */
/* A 16-bit angle (0x10000 = a full turn) in radians, -pi..pi */
f32 func_00191950(u32 a) {
    f32 r = D_00239C94 * (0.0054931640625f * a) / 180.0f;

    if (!(r <= D_00239C94)) {
        r += D_00239C98;
    }
    return r;
}
#endif

void func_0018F880(f32 x, f32 y, f32 z, f32 *m);    /* VU0: scale matrix */
void func_00190DB0(f32 *a, const f32 *b);           /* VU0: a = a * b */

/* Scales matrix m by s. */
void func_0018F9F0(f32 *m, const f32 *s) {
    f32 t[16];

    func_0018F880(s[0], s[1], s[2], t);
    func_00190DB0(m, t);
}

/* sqrt of |x| */
f32 func_00191AA0(f32 x) {
    return func_00191BF0(func_00191A70(x));
}

/* libgcc's __extendsfdf2 (fp-bit): a float widened to a (soft) double, unpacked by
   func_00111568 and packed again by func_00112180. */
double func_001115F8(f32 x);
#ifdef NON_MATCHING   /* the PC converts natively; the original is libgcc's software float */
double func_001115F8(f32 x) {
    return x;
}
#endif

/* newlib's strchr (the original reads 16 bytes at a time with the EE's 128-bit instructions). */
char *func_0010AA28(const char *s, s32 c);
#ifdef NON_MATCHING   /* plain C for the PC */
char *func_0010AA28(const char *s, s32 c) {
    c &= 0xFF;
    for (;; s++) {
        if ((u8)*s == c) {
            return (char *)s;
        }
        if (*s == 0) {
            return NULL;
        }
    }
}
#endif

/* Quaternion q (x, y, z, w) as a matrix. */
void func_00191C20(f32 *q, f32 *m);
#ifdef NON_MATCHING   /* first draft */
void func_00191C20(f32 *q, f32 *m) {
    f32 x = q[0];
    f32 y = q[1];
    f32 z = q[2];
    f32 w = q[3];
    f32 n = w * w + (z * z + (x * x + y * y));
    f32 s = 0.0f;
    f32 xx, yy, zz, xy, xz, yz, wx, wy, wz;

    if (!(n <= s)) {
        s = 2.0f / n;
    }
    xy = s * (x * y);
    xz = s * (x * z);
    wx = s * (w * x);
    yy = s * (y * y);
    xx = s * (x * x);
    yz = s * (y * z);
    wz = s * (w * z);
    wy = s * (w * y);
    zz = s * (z * z);
    m[0] = 1.0f - (yy + zz);
    m[1] = xy + wz;
    m[2] = xz - wy;
    m[4] = xy - wz;
    m[5] = 1.0f - (xx + zz);
    m[6] = yz + wx;
    m[8] = xz + wy;
    m[9] = yz - wx;
    m[10] = 1.0f - (xx + yy);
    m[11] = 0.0f;
    m[7] = 0.0f;
    m[3] = 0.0f;
    m[14] = 0.0f;
    m[13] = 0.0f;
    m[12] = 0.0f;
    m[15] = 1.0f;
}
#endif

/* Quaternion a and then b. */
void func_00191D30(const f32 *a, const f32 *b, f32 *out) {
    out[3] = a[3] * b[3] - a[0] * b[0] - a[1] * b[1] - a[2] * b[2];
    out[0] = a[3] * b[0] + a[0] * b[3] + a[1] * b[2] - a[2] * b[1];
    out[1] = a[3] * b[1] + a[1] * b[3] + a[2] * b[0] - a[0] * b[2];
    out[2] = a[3] * b[2] + a[2] * b[3] + a[0] * b[1] - a[1] * b[0];
}

/* atoi (newlib's) */
s32 func_00103820(const char *s);
#ifdef NON_MATCHING   /* a libc function, written anew */
s32 func_00103820(const char *s) {
    s32 n = 0;
    s32 minus = 0;

    while (*s == ' ' || (*s >= 9 && *s <= 13)) {
        s++;
    }
    if (*s == '-' || *s == '+') {
        minus = *s++ == '-';
    }
    while (*s >= '0' && *s <= '9') {
        n = n * 10 + (*s++ - '0');
    }
    return minus ? -n : n;
}
#endif

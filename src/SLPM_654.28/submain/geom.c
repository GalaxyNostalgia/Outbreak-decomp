#include "common.h"
#include "object.h"

/* Headings between points. */

f32 func_00191B50(f32 y, f32 x);
u32 func_001918C0(f32 rad);
extern f32 D_00239CE4;      /* (a tiny x, so the heading of straight up/down is defined) */

/* The heading (0x10000 a turn) from a to b, in the x-z plane. */
s16 func_00346C50(const f32 *a, const f32 *b);
#ifdef NON_MATCHING   /* the original keeps d on the stack */
s16 func_00346C50(const f32 *a, const f32 *b) {
    f32 d[3];

    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    if (d[0] == 0.0f) {
        d[0] = D_00239CE4;
    }
    return func_001918C0(func_00191B50(d[0], d[2]));
}
#endif

/* The heading from a to b the other way round: atan2(dx, dz). */
u16 func_00340140(const f32 *a, const f32 *b) {
    f32 x = b[0] - a[0];
    f32 z = b[2] - a[2];

    if (z == 0.0f) {
        z = D_00239CE4;
    }
    return func_001918C0(func_00191B50(x, z));
}

f32 func_00341890(f32 x);

/* The pitch from a to b: atan2(dy, the flat distance). */
u16 func_00340190(const f32 *a, const f32 *b) {
    f32 d[3];
    f32 h;

    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    h = func_00341890(d[0] * d[0] + d[2] * d[2]);
    if (h == 0.0f) {
        h = D_00239CE4;
    }
    return func_001918C0(func_00191B50(d[1], h));
}

/* The effect models loaded. */
typedef struct {
    u8 unk0[0x820];
    s16 count;          /* 0x820 */
    s16 unk822;
    s16 ids[0x100];     /* 0x824: (its real length matters: the PC compiler takes a loop over ids[1] to end at the first) */
} EffectModels;

extern EffectModels D_00389750;

/* Which loaded effect model id is (-1: none). */
s16 func_003426E0(s16 id) {
    s32 i;

    for (i = 0; i < D_00389750.count; i++) {
        if (id == D_00389750.ids[i]) {
            return i;
        }
    }
    return -1;
}

#include "model.h"

extern RoomObjModel D_0039A3D0;

/* Which of the room's object models is id (-1: none). */
#ifndef VERSION_F2
s16 func_00342450(s16 id) {
    s32 i;

    for (i = 0; i < D_0039A3D0.nroots; i++) {
        if (id == (s16)D_0039A3D0.rootId[i]) {
            return i;
        }
    }
    return -1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s16 D_003ACBF0;

s16 func_00342450(s16 id) {
    s64 var_a2;

    var_a2 = 0;
loop_4:
    if (var_a2 >= D_003ACBF0) {
        return -1;
    }
    if (id == FIELD(((u8 *)&D_0039A3D0 + (var_a2 * 4)), s16, 0x128E4)) {
        return (s16)(s16)var_a2;
    }
    var_a2 += 1;
    goto loop_4;
}
#endif

/* A sound requested for the next frame (D_00320A42: 1 asked, 2 played). */
extern u8 D_00320A42[];
extern u16 D_00320A44[];
void func_001CF620(u16 id);

void func_00341A70(void) {
    if (D_00320A42[0] == 1) {
        func_001CF620(D_00320A44[0]);
        D_00320A42[0] = 2;
    }
}

void func_001AEC00(void);
void func_001AEC40(void (*fn)(void));
void func_001B3920(void);
void func_00341AF0(void);

void func_001AE290(void);
void func_001B17C0(void);
void func_001B9CC0(void);

/* The per-frame work while a message is up (installed by func_00341B20/func_00341B50). */
void func_00341AF0(void) {
    func_001AE290();
    func_001B17C0();
    func_001B9CC0();
}

void func_00341B20(void) {
    func_001AEC00();
    func_001AEC40(func_00341AF0);
    func_001B3920();
}

/* The same, when a message comes up. */
void func_00341B50(void) {
    func_001AEC00();
    func_001AEC40(func_00341AF0);
    func_001B3920();
}

void func_001918A0(f32 *dst, const f32 *src);
void func_00191750(f32 *v);

/* out = p + s * the direction of dir. */
void func_00340FC0(f32 s, const f32 *dir, const f32 *p, f32 *out) {
    f32 d[4];

    func_001918A0(d, dir);
    func_00191750(d);
    out[0] = p[0] + d[0] * s;
    out[1] = p[1] + d[1] * s;
    out[2] = p[2] + d[2] * s;
}

f32 func_00191B70(f32 x);
extern f32 D_00239CD4;          /* 2 pi / 65536 */

f32 func_00191B60(f32 x);

/* The sine of a / 8 of a turn. */
f32 func_00340080(u8 a) {
    extern f32 D_00239CEC;          /* pi / 4 */

    return func_00191B60(D_00239CEC * (f32)(u32)a);
}

/* The sine of a game angle (0x10000 a turn). */
f32 func_003400C0(u16 a) {
    return func_00191B60(D_00239CD4 * (u32)a);
}

/* The cosine of a 16-bit angle. */
f32 func_00340100(u16 a) {
    return func_00191B70(D_00239CD4 * (u32)a);
}

/* The point on the line through a and b nearest p. */
void func_00341140(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 dx = b[0] - a[0];
    f32 dy = b[1] - a[1];
    f32 dz = b[2] - a[2];
    f32 t;

    t = (a[2] * dz + (a[1] * dy + (a[0] * dx - dx * p[0]) - dy * p[1]) - dz * p[2]) /
        (-(dx * dx) - dy * dy - dz * dz);
    out[0] = a[0] + dx * t;
    out[1] = a[1] + dy * t;
    out[2] = a[2] + dz * t;
}

void func_00340410(f32 *out, const f32 *a, const f32 *b);
f32 func_001916E0(const f32 *a, const f32 *b);
f32 func_001917C0(const f32 *a, const f32 *b);

/* Whether a sphere of radius r at p touches the segment a-b: its nearest point on the line
   within r, and between a and b (or a or b themselves within r). */
s32 func_00341050(f32 r, const f32 *a, const f32 *b, const f32 *p) {
    f32 da[4];
    f32 db[4];
    f32 c[4];

    func_00341140(a, b, p, c);
    if (!(func_001916E0(c, p) <= r)) {
        return 0;
    }
    func_00340410(da, a, c);
    func_00340410(db, b, c);
    if (func_001917C0(da, db) < 0.0f) {
        return 1;
    }
    if (func_001916E0(a, p) < r) {
        return 1;
    }
    if (func_001916E0(b, p) < r) {
        return 1;
    }
    return 0;
}

/* The point on the line through a and b nearest p (x, z pairs). */
void func_003411E0(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 dx = b[0] - a[0];
    f32 dz = b[1] - a[1];
    f32 t;

    t = (a[1] * dz + (a[0] * dx - dx * p[0]) - dz * p[1]) / (-(dx * dx) - dz * dz);
    out[0] = a[0] + dx * t;
    out[1] = a[1] + dz * t;
}

void func_00340480(f32 *out, const f32 *a, const f32 *b);
#ifdef NON_MATCHING   /* VU0 in the original */
/* out = a - b (x, z). */
void func_00340480(f32 *out, const f32 *a, const f32 *b) {
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
}
#endif

/* Point-in-polygon tests in the x-z plane (points are (x, z) pairs). */

/* Twice the signed area of the triangle a, b, c. */
f32 func_00340AA0(const f32 *a, const f32 *b, const f32 *c) {
    return (b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1]);
}

/* Whether p is in the triangle a, b, c: 1 when it is and the triangle turns clockwise, 2 when
   it is and it turns the other way, 0 when not (or it is flat). */
u8 func_00340AE0(const f32 *a, const f32 *b, const f32 *c, const f32 *p) {
    f32 t = func_00340AA0(a, b, c);

    if (t == 0.0f) {
        return 0;
    }
    if (t < 0.0f) {
        if (func_00340AA0(a, b, p) > 0.0f) {
            return 0;
        }
        if (func_00340AA0(b, c, p) > 0.0f) {
            return 0;
        }
        return func_00340AA0(c, a, p) > 0.0f ? 0 : 1;
    }
    if (func_00340AA0(a, b, p) < 0.0f) {
        return 0;
    }
    if (func_00340AA0(b, c, p) < 0.0f) {
        return 0;
    }
    if (func_00340AA0(c, a, p) < 0.0f) {
        return 0;
    }
    return 2;
}

/* Whether p is inside the n-sided polygon poly (counting the fan triangles it falls in). */
s32 func_00340C50(const f32 (*poly)[2], const f32 *p, s32 n) {
    s32 area = 0;
    s32 i;
    s8 in;
    s32 cw;
    s32 j;
    u8 r;

    for (i = 0; i < n - 2; i++) {
        area += (s32)func_00340AA0(poly[i], poly[i + 1], poly[i + 2]);
    }
    cw = area <= 0;
    in = 0;
    for (i = 0, j = 1; i < n - 2; i++, j++) {
        r = func_00340AE0(poly[0], poly[j], poly[j + 1], p);
        if (r != 0) {
            if (cw) {
                if (r == 1) {
                    in++;
                } else {
                    in--;
                }
            } else {
                if (r == 2) {
                    in++;
                } else {
                    in--;
                }
            }
        }
    }
    return in > 0;
}

/* Point-in-polygon tests on x-z integer points (a zone's corners). */

/* The cross product of b - a and c - a: > 0 when c is to the left of a to b. */
s32 func_00340750(const s32 *a, const s32 *b, const s32 *c) {
    s32 az = a[1];
    s32 ax = a[0];
    s32 bz = b[1];
    s32 bx = b[0];
    s32 cx = c[0];
    s32 cz = c[1];

    return (bx - ax) * (cz - az) - (cx - ax) * (bz - az);
}

/* Whether p is in the triangle a b c: 1 inside a clockwise one, 2 an anticlockwise one, 0 not
   (or a degenerate one). */
s32 func_00340790(const s32 *a, const s32 *b, const s32 *c, const s32 *p) {
    s32 s = func_00340750(a, b, c);

    if (s == 0) {
        return 0;
    }
    if (s < 0) {
        if (func_00340750(a, b, p) > 0) {
            return 0;
        }
        if (func_00340750(b, c, p) > 0) {
            return 0;
        }
        if (func_00340750(c, a, p) > 0) {
            return 0;
        }
        return 1;
    }
    if (func_00340750(a, b, p) < 0) {
        return 0;
    }
    if (func_00340750(b, c, p) < 0) {
        return 0;
    }
    if (func_00340750(c, a, p) < 0) {
        return 0;
    }
    return 2;
}

/* Whether p is in the polygon of n points pts (x, z pairs): fans it into triangles from the
   first point and counts the ones p is in, by their winding against the polygon's. */
s32 func_00340940(s32 (*pts)[2], const s32 *p, s32 n) {
    s32 j = 0;
    s32 i;
    s8 c;
    s32 cw;
    s32 r;

    for (i = 0; i < n - 2; i++) {
        j += func_00340750(pts[i], pts[i + 1], pts[i + 2]);
    }
    cw = j <= 0;
    c = 0;
    for (i = 0, j = 1; i < n - 2; i++, j++) {
        r = (u8)func_00340790(pts[0], pts[j], pts[j + 1], p);
        if (r) {
            if (cw) {
                if (r == 1) {
                    c++;
                } else {
                    c--;
                }
            } else if (r == 2) {
                c++;
            } else {
                c--;
            }
        }
    }
    return c > 0;
}


/* Whether p is in the 4-point polygon pts or within r of one of its edges. */
s32 func_00340DB0(s32 (*pts)[2], const s32 *p, s32 n, f32 r);
#ifdef NON_MATCHING   /* the original keeps the [1] element addresses of the locals in s registers */
s32 func_00340DB0(s32 (*pts)[2], const s32 *p, s32 n, f32 r) {
    f32 pf[2];
    f32 a[2];
    f32 b[2];
    f32 c[2];
    f32 u[2];
    f32 w[2];
    s32 i;

    if (func_00340940(pts, p, n) == 1) {
        return 1;
    }
    r = r * r;
    pf[0] = p[0];
    pf[1] = p[1];
    for (i = 0; i < 4; i++) {
        a[0] = pts[i][0];
        a[1] = pts[i][1];
        b[0] = pts[(i + 1) & 3][0];
        b[1] = pts[(i + 1) & 3][1];
        func_003411E0(a, b, pf, c);
        if ((c[0] - pf[0]) * (c[0] - pf[0]) + (c[1] - pf[1]) * (c[1] - pf[1]) <= r) {
            func_00340480(u, a, c);
            func_00340480(w, b, c);
            if (u[0] * w[0] + u[1] * w[1] < 0.0f) {
                return 1;
            }
            if ((pf[0] - a[0]) * (pf[0] - a[0]) + (pf[1] - a[1]) * (pf[1] - a[1]) < r) {
                return 1;
            }
            if ((pf[0] - b[0]) * (pf[0] - b[0]) + (pf[1] - b[1]) * (pf[1] - b[1]) < r) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

/* The per-frame turn from heading from to heading to over n frames (the short way round). */
s16 func_00346F20(u16 from, u16 to, s16 n) {
    return (s16)(to - from) / n;
}

void func_00340410(f32 *out, const f32 *a, const f32 *b);
void func_00191820(f32 *out, const f32 *a, const f32 *b);
f32 func_00191690(const f32 *v);

/* The unit normal of triangle b a p (p - b across a - b) into out; 0 when it is flat. */
s32 func_00340630(const f32 *a, const f32 *b, const f32 *p, f32 *out) {
    f32 u[4];
    f32 w[4];

    func_00340410(u, a, b);
    func_00340410(w, p, b);
    func_00191820(out, w, u);
    func_00191750(out);
    return func_00191690(out) != 0.0f;
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 w;
} Rot4;

f32 func_00341860(f32 x);

/* The angles from one point to another: its pitch and heading. */
void func_00346CD0(Rot4 *out, f32 *from, f32 *to);
#ifdef NON_MATCHING   /* the original keeps d on the stack */
void func_00346CD0(Rot4 *out, f32 *from, f32 *to) {
    extern f32 D_00239CE4;          /* (instead of 0) */
    Vec3 d;
    Rot4 r;
    f32 h;

    d.x = to[0] - from[0];
    d.y = to[1] - from[1];
    d.z = to[2] - from[2];
    if (d.x == 0.0f) {
        d.x = D_00239CE4;
    }
    h = func_00341860(d.x * d.x + d.z * d.z);
    if (h == 0.0f) {
        h = D_00239CE4;
    }
    r.y = func_001918C0(func_00191B50(d.x, d.z));
    r.x = func_001918C0(func_00191B50(d.y, h));
    r.z = 0;
    *out = r;
}
#endif

/* From one character to another. */
void func_00346DE0(DrawObjFull *from, DrawObjFull *to, Rot4 *out) {
    Rot4 r;

    func_00346CD0(&r, from->unk38, to->unk38);
    *out = r;
}

/* Turns angle a a step towards to, the short way; 1 when it is there. */
s32 func_00346BB0(s16 *a, s16 to, s16 step) {
    s16 d = to - *a;

    if ((u16)d > 0x8000) {
        *a -= step;
        if (d + step >= 0) {
            *a = to;
            return 1;
        }
    } else {
        *a += step;
        if (d - step <= 0) {
            *a = to;
            return 1;
        }
    }
    return 0;
}

/* From a bone of one character (its place when it has no bones) to one of another's. */
void func_00346E40(DrawObjFull *from, u16 bone, DrawObjFull *to, u16 toBone, Rot4 *out) {
    Rot4 r;
    f32 **m;
    f32 *p;
    f32 *q;

    m = (f32 **)((u8 *)from->model + 0x820);
    if (m[0] != NULL) {
        p = m[bone] + 12;
    } else {
        p = from->unk38;
    }
    m = (f32 **)((u8 *)to->model + 0x820);
    if (m[0] != NULL) {
        q = m[toBone] + 12;
    } else {
        q = to->unk38;
    }
    func_00346CD0(&r, p, q);
    *out = r;
}

/* The point at t on the (flat) curve from a to c by b. */
void func_00341740(const f32 *a, const f32 *b, const f32 *c, f32 *out, f32 t);
#ifdef NON_MATCHING   /* first draft */
void func_00341740(const f32 *a, const f32 *b, const f32 *c, f32 *out, f32 t) {
    f32 p[2];
    f32 q[2];
    f32 d[2];

    func_00340480(d, b, a);
    p[0] = a[0] + d[0] * t;
    p[1] = a[1] + d[1] * t;
    func_00340480(d, c, b);
    q[0] = b[0] + d[0] * t;
    q[1] = b[1] + d[1] * t;
    func_00340480(d, q, p);
    out[0] = p[0] + d[0] * t;
    out[1] = p[1] + d[1] * t;
}
#endif

f32 func_00191A70(f32 x);

/* The line from-to cut where it leaves the room's quarter (x and z are never negative). */
void func_00341250(f32 *from, f32 *to) {
    f32 t;
    f32 u;
    f32 d;

    if (to[0] < 0.0f || to[2] < 0.0f) {
        t = 0.0f;
        if (to[0] < 0.0f) {
            d = from[0] - to[0];
            if (d != 0.0f) {
                t = func_00191A70(to[0] / d);
            }
        }
        if (to[2] < 0.0f) {
            d = from[2] - to[2];
            if (d != 0.0f) {
                u = func_00191A70(to[2] / d);
                if (t < u) {
                    t = u;
                }
            }
        }
        to[0] = to[0] + t * (from[0] - to[0]);
        to[1] = to[1] + t * (from[1] - to[1]);
        to[2] = to[2] + t * (from[2] - to[2]);
        if (to[0] < 0.0f) {
            to[0] = 0.0f;
        }
        if (to[2] < 0.0f) {
            to[2] = 0.0f;
        }
    }
}

void func_00191820(f32 *out, const f32 *a, const f32 *b);

/* The axes of an edge: along n, from b to a, and across both. */
void func_00341460(const f32 *n, const f32 *a, const f32 *b, f32 *m) {
    f32 v[3];
    f32 x[4];

    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = 0.0f;
    m[15] = 0.0f;
    v[0] = a[0] - b[0];
    v[1] = a[1] - b[1];
    v[2] = a[2] - b[2];
    func_00191750(v);
    m[4] = n[0];
    m[5] = n[1];
    m[6] = n[2];
    m[8] = v[0];
    m[9] = v[1];
    m[10] = v[2];
    func_00191820(x, v, n);
    m[0] = x[0];
    m[1] = x[1];
    m[2] = x[2];
}

/* From one value to the other, eased (-1 to 1: slow or fast at first). */
f32 func_00341550(f32 from, f32 to, f32 t, f32 ease) {
    f32 a[2];
    f32 b[2];
    f32 c[2];
    f32 out[2];

    ease = (1.0f + ease) / 2.0f;
    a[0] = a[1] = 0.0f;
    b[0] = 1.0f - ease;
    b[1] = ease;
    c[0] = c[1] = 1.0f;
    func_00341740(a, b, c, out, t);
    return from + out[1] * (to - from);
}

/* The point at t (0 to 1) of the curve from, by tan, to. */
void func_003415E0(Vec3 *from, f32 *tan, Vec3 *to, Vec3 *out, f32 t) {
    f32 d[4];
    f32 p[4];
    f32 q[4];

    func_00340410(d, tan, &from->x);
    p[0] = from->x + d[0] * t;
    p[1] = from->y + d[1] * t;
    p[2] = from->z + d[2] * t;
    func_00340410(d, &to->x, tan);
    q[0] = tan[0] + d[0] * t;
    q[1] = tan[1] + d[1] * t;
    q[2] = tan[2] + d[2] * t;
    func_00340410(d, q, p);
    out->x = p[0] + d[0] * t;
    out->y = p[1] + d[1] * t;
    out->z = p[2] + d[2] * t;
}

void func_00191A10(f32 *out, const f32 *v);
void func_0018F7C0(f32 *m);
void func_001AE9C0(s32 id, void *a);

/* Is pos on the screen? */
s32 func_00346F60(Vec3 *pos);
#ifdef NON_MATCHING   /* ours reads the point through its address */
s32 func_00346F60(Vec3 *pos) {
    Mat44 m;
    f32 v[4];

    func_0018F7C0((f32 *)&m);
    func_001AE9C0(0x1A, &m);
    func_00191A10(v, &pos->x);
    if (v[0] < 0.0f || !(v[0] <= 640.0f)) {
        return 0;
    }
    if (v[1] < 0.0f || !(v[1] <= 448.0f)) {
        return 0;
    }
    if (v[2] < 0.0f || !(v[2] <= 1.0f)) {
        return 0;
    }
    return 1;
}
#endif

f32 func_00191950(u32 a);
void func_00190700(f32 rx, f32 ry, f32 rz, Mat44 *m);

/* As func_00340210, turned in func_00190700's order. */
void func_00340290(s32 rx, s32 ry, s32 rz, Mat44 *m);
#ifdef NON_MATCHING   /* order */
void func_00340290(s32 rx, s32 ry, s32 rz, Mat44 *m) {
    f32 x = func_00191950((u16)rx);
    f32 y = func_00191950((u16)ry);

    func_00190700(x, y, func_00191950((u16)rz), m);
}
#endif

void func_001913A0(f32 *out, const f32 *v, const f32 *m);

/* How far matrix m turns the x axis (an angle, without its direction). */
u16 func_003413D0(const f32 *m);
#ifdef NON_MATCHING   /* first draft */
u16 func_003413D0(const f32 *m) {
    Vec3 out;
    Vec3 x;
    f32 c;

    x.x = 1.0f;
    x.y = 0.0f;
    x.z = 0.0f;
    func_001913A0(&out.x, &x.x, m);
    func_00191750(&out.x);
    func_00191750(&x.x);
    c = func_001917C0(&out.x, &x.x);
    return func_001918C0(func_00191B50(func_00341890(1.0f - c * c), c));
}
#endif

extern Vec3 D_00358BB8;             /* straight ahead */
void func_00191590(f32 *v, f32 a);
extern f32 D_00239E18;              /* pi, about */

/* Moves pos by dist along a heading. */
void func_00347240(f32 *pos, u16 heading, f32 dist) {
    Vec3 v = D_00358BB8;

    func_00191590(&v.x, D_00239E18 * (f32)(s32)heading / 65536.0f);
    v.x *= dist;
    v.y *= dist;
    v.z *= dist;
    pos[0] += v.x;
    pos[1] += v.y;
    pos[2] += v.z;
}

/* 1: b lies to the one side of a, else -1. */
s16 func_00346EF0(s16 a, s16 b);
#ifdef NON_MATCHING   /* first draft */
s16 func_00346EF0(s16 a, s16 b) {
    s16 r = -1;

    if (((b - a) & 0x8000) == 0) {
        r = 1;
    }
    return r;
}
#endif

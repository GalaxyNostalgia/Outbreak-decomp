#include "system.h"
#include "ps2mem.h"
#include "fltex.h"

/* Flat 2D rectangles (fades, the screen clear) built as GS packets. */

s32 func_0018CA60(s32 mode, u32 entry, u32 *tag, DmaQueue *q);
u32 func_0018D850(u32 size, s32 align);

void func_00189618(u128 *src, u128 *dst, s32 n);   /* copy n quadwords (assembly) */

/* Queue a GS packet (DMA tag, VIF codes, GIF data) built in place: copied to the frame's packet buffer
   and sent through VIF1 DIRECT. */
s32 func_001937B0(u32 *pkt) {
    s32 n = (pkt[0] & 0x7FFF) + 1;
    u32 dst = func_0018D850(n * 16, 16);

    pkt[0] |= 0x80000000;
    pkt[2] = 0x13000000;            /* FLUSHA */
    pkt[3] = (n - 1) | 0x51000000;  /* DIRECT n - 1 */
    func_00189618((u128 *)pkt, (u128 *)dst, n);
    func_0018CA60(0, (dst & 0x0FFFFFFF) | 0x40000000, (u32 *)dst, &D_00281AF0);
    return 1;
}

#ifdef NON_MATCHING   /* register allocation: the byte pointers */
/* PS2 alpha (0-128) from 0-255: the alpha only, or (all 0) every channel. */
u32 func_001982C0(u32 c, s32 alphaOnly) {
    u8 b[4];
    s32 i;

    b[0] = c >> 16;
    b[1] = c >> 8;
    b[2] = c;
    b[3] = c >> 24;
    if (alphaOnly == 0) {
        for (i = 0; i < 4; i++) {
            if (b[i] == 0xFF) {
                b[i] = 0x80;
            } else if (b[i] != 0) {
                b[i] >>= 1;
                if (b[i] == 0) {
                    b[i] = 1;
                }
            }
        }
    } else {
        if (b[3] == 0xFF) {
            b[3] = 0x80;
        } else if (b[3] != 0) {
            b[3] >>= 1;
            if (b[3] == 0) {
                b[3] = 1;
            }
        }
    }
    return b[2] | ((b[1] << 8) | ((b[3] << 24) | (b[0] << 16)));
}
#endif

typedef struct {
    s16 x0, y0;
    s16 x1, y1;
    u32 color;      /* 0xAARRGGBB */
} Rect2D;

extern u32 D_00216460[];    /* sprite packet: tags, PRIM, RGBAQ, XYZ2 x2 */

#ifdef NON_MATCHING   /* register allocation, one instruction more */
/* Draw a rectangle given in 640x448 screen coordinates. */
s32 func_001AAE10(Rect2D *r) {
    s32 ox;
    s32 oy;
    s32 x0;
    s32 x1;
    s32 y0;
    s32 y1;
    f32 sx;
    u32 c;

    if (D_00281DB0.unk3F4 != 0) {
        return 1;
    }
    ox = (0x1000 - D_00281DB0.width) / 2 * 16;
    oy = (0x1000 - D_00281DB0.dispHeight) / 2 * 16;
    sx = D_00281DB0.width / 640.0f;
    y0 = r->y0 * 16;
    x0 = 16.0f * (r->x0 * sx);
    x1 = 16.0f * (r->x1 * sx);
    y1 = r->y1 * 16;
    if (D_00281DB0.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
    }
    x0 += ox;
    x1 += ox;
    y0 += oy;
    y1 += oy;
    func_00189618((u128 *)D_00216460, (u128 *)PS2_SPR(0x70000000), 3);
    c = func_001982C0(r->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
    *(u64 *)PS2_SPR(0x70000030) = ((u64)(u32)D_00281DB0.zMax << 32) | ((s64)x0 | ((s64)y0 << 16));
    *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)D_00281DB0.zMax << 32) | ((s64)x1 | ((s64)y1 << 16));
    func_001937B0((u32 *)PS2_SPR(0x70000000));
    return 1;
}
#endif

extern u64 D_00213520[];    /* full-screen packet */
extern s32 D_0023BA9C;
extern s32 D_0023BAA0;

#ifdef NON_MATCHING   /* load order of the offsets */
/* Clear the screen to a colour: mode 0 with Z test, 1 without. */
s32 func_001A0170(u8 mode, u32 c) {
    switch (mode) {
    case 0:
        D_00213520[4] = 0x3200F;
        break;
    case 1:
        D_00213520[4] = 0x30003;
        break;
    default:
        return 0;
    }
    D_00213520[8] = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) | ((u64)(c & 0xFF) << 16)) |
                    ((u64)1 << 32);
    D_00213520[10] = (D_00281DB0.offsetX << 4) | ((u64)(D_00281DB0.offsetY << 4) << 16);
    D_00213520[14] = D_00281DB0.test[0];
    D_00213520[12] = ((D_00281DB0.offsetX + D_0023BAA0) << 4) | ((u64)((D_00281DB0.offsetY + D_0023BA9C) << 4) << 16);
    func_001937B0((u32 *)D_00213520);
    return 0;
}
#endif

/* A textured rectangle (the current texture) in 640x448 screen coordinates. */
typedef struct {
    s16 x, y, w, h;
    u32 color;      /* 0xAARRGGBB */
    s16 u0, v0, u1, v1;
} Sprite2D;

extern u32 D_00216410[];    /* textured sprite packet: tags, PRIM, RGBAQ, UV, XYZ2, UV, XYZ2 */

#ifdef NON_MATCHING   /* first draft, like func_001AAE10 */
s32 func_001AAB10(Sprite2D *s) {
    s32 ox;
    s32 oy;
    s32 x;
    s32 y;
    s32 w;
    s32 h;
    f32 sx;
    u32 c;

    if (D_00281DB0.unk3F4 == 0) {
        ox = (0x1000 - D_00281DB0.width) / 2;
        oy = (0x1000 - D_00281DB0.dispHeight) / 2;
        y = s->y * 16;
        sx = D_00281DB0.width / 640.0f;
        x = 16.0f * (s->x * sx);
        w = 16.0f * (s->w * sx);
        h = s->h * 16;
        if (D_00281DB0.field == 0) {
            y >>= 1;
            h >>= 1;
        }
        x += ox * 16;
        y += oy * 16;
        func_00189618((u128 *)D_00216410, (u128 *)PS2_SPR(0x70000000), 3);
        c = func_001982C0(s->color, 0);
        *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                       ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
        *(u64 *)PS2_SPR(0x70000030) = (s64)(s->u0 * 16 + 8) | ((s64)(s->v0 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)D_00281DB0.zMax << 32) | ((s64)x | ((s64)y << 16));
        *(u64 *)PS2_SPR(0x70000040) = (s64)(s->u1 * 16 + 8) | ((s64)(s->v1 * 16 + 8) << 16);
        *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)D_00281DB0.zMax << 32) | ((s64)(x + w) | ((s64)(y + h) << 16));
        func_001937B0((u32 *)PS2_SPR(0x70000000));
    }
    return 1;
}
#endif

/* A textured triangle (the current texture) in 640x448 screen coordinates. */
typedef struct {
    s16 x0, y0, x1, y1, x2, y2;
    u32 color;      /* 0xAARRGGBB */
    s16 u0, v0, u1, v1, u2, v2;
} Tri2D;

extern u32 D_00216510[];    /* textured triangle packet: tags, PRIM, RGBAQ, (UV, XYZ2) x3 */

#ifdef NON_MATCHING   /* first draft, like func_001AAB10 */
s32 func_001AB4F0(Tri2D *t) {
    s32 ox;
    s32 oy;
    s32 x0, x1, x2;
    s32 y0, y1, y2;
    f32 sx;
    u32 c;

    if (D_00281DB0.unk3F4 != 0) {
        return 1;
    }
    ox = (0x1000 - D_00281DB0.width) / 2 * 16;
    oy = (0x1000 - D_00281DB0.dispHeight) / 2 * 16;
    sx = D_00281DB0.width / 640.0f;
    y0 = t->y0 * 16;
    y1 = t->y1 * 16;
    y2 = t->y2 * 16;
    x0 = 16.0f * (t->x0 * sx);
    x1 = 16.0f * (t->x1 * sx);
    x2 = 16.0f * (t->x2 * sx);
    if (D_00281DB0.field == 0) {
        y0 >>= 1;
        y1 >>= 1;
        y2 >>= 1;
    }
    x0 += ox;
    y0 += oy;
    x1 += ox;
    x2 += ox;
    y1 += oy;
    y2 += oy;
    func_00189618((u128 *)D_00216510, (u128 *)PS2_SPR(0x70000000), 3);
    c = func_001982C0(t->color, 0);
    *(u64 *)PS2_SPR(0x70000028) = ((u64)((c >> 16) & 0xFF) | ((u64)((c >> 8) & 0xFF) << 8) |
                                   ((u64)(c & 0xFF) << 16) | ((u64)((c >> 24) & 0xFF) << 24)) | ((u64)1 << 32);
    *(u64 *)PS2_SPR(0x70000030) = (s64)(t->u0 * 16 + 8) | ((s64)(t->v0 * 16 + 8) << 16);
    *(u64 *)PS2_SPR(0x70000038) = ((u64)(u32)D_00281DB0.zMax << 32) | ((s64)x0 | ((s64)y0 << 16));
    *(u64 *)PS2_SPR(0x70000040) = (s64)(t->u1 * 16 + 8) | ((s64)(t->v1 * 16 + 8) << 16);
    *(u64 *)PS2_SPR(0x70000048) = ((u64)(u32)D_00281DB0.zMax << 32) | ((s64)x1 | ((s64)y1 << 16));
    *(u64 *)PS2_SPR(0x70000050) = (s64)(t->u2 * 16 + 8) | ((s64)(t->v2 * 16 + 8) << 16);
    *(u64 *)PS2_SPR(0x70000058) = ((u64)(u32)D_00281DB0.zMax << 32) | ((s64)x2 | ((s64)y2 << 16));
    func_001937B0((u32 *)PS2_SPR(0x70000000));
    return 1;
}
#endif

/* Screen coordinates (640x448) less the drawing offset; y halves in field mode. */
s16 func_001981D0(s32 x);
#ifdef NON_MATCHING   /* the difference goes through a0; the parameter isn't sign-extended at entry */
s16 func_001981D0(s32 x) {
    s16 r = x - *(s16 *)&D_00281DB0.unk3AC;
    return r;
}
#endif

s16 func_001981F0(s32 y);
#ifdef NON_MATCHING   /* the difference goes through a0; the parameter isn't sign-extended at entry */
s16 func_001981F0(s32 y) {
    s16 r = y - *(s16 *)&D_00281DB0.unk3B0;
    if (D_00281DB0.field == 0) {
        r = r >> 1;
    }
    return r;
}
#endif

/* Whether a point is on the GS's drawing area and within the depth range. */
#ifdef NON_MATCHING   /* the compares come out inverted (c.le/bc1t for c.lt/bc1f) */
s32 func_00193860(f32 x, f32 y, f32 z) {
    x += D_00281DB0.offsetX;
    y += D_00281DB0.offsetY;
    if (x > 0xFFF) {
        return 0;
    }
    if (x < 0) {
        return 0;
    }
    if (y > 0xFFF) {
        return 0;
    }
    if (y < 0) {
        return 0;
    }
    if (z < 0) {
        return 0;
    }
    return !(z > D_00281DB0.zMax);
}
#endif

/* A GS XYZ2 value. */
#define XYZ(x, y) (((u64)(u32)D_00281DB0.zMax << 32) | \
                   (((D_00281DB0.offsetX + (x)) << 4) | ((u64)((D_00281DB0.offsetY + (y)) << 4) << 16)))
#define RGBAQ(c) (((u64)(((c) >> 16) & 0xFF) | ((u64)(((c) >> 8) & 0xFF) << 8) | \
                   ((u64)((c) & 0xFF) << 16) | ((u64)(((c) >> 24) & 0xFF) << 24)) | ((u64)1 << 32))

extern u32 D_002123C0[];    /* line packet: tags, PRIM, RGBAQ, XYZ2 x2 */
extern u32 D_00212450[];    /* flat triangle packet: XYZ2 x3 */
extern u32 D_002124A0[];    /* textured triangle packet: (UV, XYZ2) x3 */

s32 func_00193860(f32 x, f32 y, f32 z);

/* Draw a line (x0, y0)-(x1, y1) in 640x448 screen coordinates; 0 if an end is off the GS area. */
s32 func_00193920(Rect2D *l);
#ifdef NON_MATCHING   /* first draft */
s32 func_00193920(Rect2D *l) {
    s16 x;
    s16 y;
    u32 c;

    if (D_00281DB0.unk3F4 != 0) {
        return 1;
    }
    func_00189618((u128 *)D_002123C0, (u128 *)PS2_SPR(0x70000000), 3);
    c = func_001982C0(l->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = RGBAQ(c);
    x = func_001981D0(l->x0);
    y = func_001981F0(l->y0);
    if (!func_00193860(x, y, 1.0f)) {
        return 0;
    }
    *(u64 *)PS2_SPR(0x70000030) = XYZ(x, y);
    x = func_001981D0(l->x1);
    y = func_001981F0(l->y1);
    if (!func_00193860(x, y, 1.0f)) {
        return 0;
    }
    *(u64 *)PS2_SPR(0x70000038) = XYZ(x, y);
    func_001937B0((u32 *)PS2_SPR(0x70000000));
    return 1;
}
#endif

/* A triangle: three corners, a colour (flat) or texture places (func_001940B0). */
typedef struct {
    s16 xy[3][2];
    u32 color;
} FlatTri2D;

typedef struct {
    s16 xy[3][2];
    s16 uv[3][2];
} TexTri2D;

/* Draw a flat triangle in 640x448 screen coordinates. */
s32 func_00193E00(FlatTri2D *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_00193E00(FlatTri2D *t) {
    s16 x;
    s16 y;
    u32 c;

    if (D_00281DB0.unk3F4 != 0) {
        return 1;
    }
    func_00189618((u128 *)D_00212450, (u128 *)PS2_SPR(0x70000000), 3);
    c = func_001982C0(t->color, 1);
    *(u64 *)PS2_SPR(0x70000028) = RGBAQ(c);
    x = func_001981D0(t->xy[0][0]);
    y = func_001981F0(t->xy[0][1]);
    *(u64 *)PS2_SPR(0x70000030) = XYZ(x, y);
    x = func_001981D0(t->xy[1][0]);
    y = func_001981F0(t->xy[1][1]);
    *(u64 *)PS2_SPR(0x70000038) = XYZ(x, y);
    x = func_001981D0(t->xy[2][0]);
    y = func_001981F0(t->xy[2][1]);
    *(u64 *)PS2_SPR(0x70000040) = XYZ(x, y);
    func_001937B0((u32 *)PS2_SPR(0x70000000));
    return 1;
}
#endif

/* Clamps texture places to the texture's size. */
void func_00198190(FlTexture *t, u16 *u, u16 *v) {
    if (t->w < *u) {
        *u = t->w;
    }
    if (t->h < *v) {
        *v = t->h;
    }
}

extern u32 D_0023BAA8;      /* the current texture's handle (func_00195970 4) */

/* Draw a triangle of the current texture in 640x448 screen coordinates. */
s32 func_001940B0(TexTri2D *t);
#ifdef NON_MATCHING   /* first draft */
s32 func_001940B0(TexTri2D *t) {
    FlTexture *tex;
    s16 x;
    s16 y;
    s32 i;

    if (D_00281DB0.unk3F4 != 0) {
        return 1;
    }
    func_00189618((u128 *)D_002124A0, (u128 *)PS2_SPR(0x70000000), 3);
    tex = &D_0027AAC0[*(u16 *)&D_0023BAA8 - 1];
    *(u64 *)PS2_SPR(0x70000028) = 0x80808080 | ((u64)1 << 32);
    for (i = 0; i < 3; i++) {
        func_00198190(tex, (u16 *)&t->uv[i][0], (u16 *)&t->uv[i][1]);
        *(u64 *)PS2_SPR(0x70000030 + i * 0x10) = (s64)(t->uv[i][0] << 4) | ((s64)(t->uv[i][1] << 4) << 16);
        x = func_001981D0(t->xy[i][0]);
        y = func_001981F0(t->xy[i][1]);
        *(u64 *)PS2_SPR(0x70000038 + i * 0x10) = XYZ(x, y);
    }
    func_001937B0((u32 *)PS2_SPR(0x70000000));
    return 1;
}
#endif

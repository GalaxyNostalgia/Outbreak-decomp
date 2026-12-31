#ifndef COMMON_H
#define COMMON_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;

/* 128-bit quadwords (GIF tags, DMA tags with VIF codes, VU vectors). The PS2 compiler has a
   128-bit integer; 32-bit x86 doesn't, so on PC a quadword is a 16-byte struct and code that
   clears one writes U128_ZERO. */
#ifdef PLATFORM_PC
#ifdef VERSION_F2
typedef struct { u64 lo, hi; } __attribute__((packed, aligned(4), may_alias)) u128;     /* (the drafts copy with it from anywhere) */
#else
typedef struct { u64 lo, hi; } __attribute__((aligned(16))) u128;
#endif
#define U128_ZERO ((u128){0, 0})
#else
typedef unsigned __int128 u128;
#define U128_ZERO 0
#endif

/* A field not named in its struct yet (first drafts; grep for FIELD to name them). */
/* One source for both games: a number or a declaration that differs between them (config/SLPM_656.92, tools/share.py). */
#ifdef VERSION_F2
#define GAME(f1, f2) (f2)
#define GAME_T(f1, f2) f2       /* (a type) */
/* a number as the bits of the other kind (a float that is passed on in an integer register, and the like) */
static inline s32 float_bits(f32 x) {
    return *(s32 *)&x;
}

static inline f32 bits_float(s32 x) {
    return *(f32 *)&x;
}

#define F2_ONLY(x) x
#define F2_ARG(x) , x        /* one more parameter or argument in File 2 */
#define F1_ONLY(x)
#else
#define GAME(f1, f2) (f1)
#define GAME_T(f1, f2) f1
#define F2_ONLY(x)
#define F2_ARG(x)
#define F1_ONLY(x) x
#endif

#define FIELD(p, type, off) (*(type *)((u8 *)(p) + (off)))

#ifndef NULL
#define NULL 0
#endif

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Mat44 {
    f32 m[4][4];
} Mat44;

/* What a caller that reads a whole register calls the result of a function that returns less. The
   PS2's functions extend it themselves; on the PC the rest of the register is garbage. */
#ifdef PLATFORM_PC
typedef s8 ret_s8;
typedef u8 ret_u8;
typedef s16 ret_s16;
typedef u16 ret_u16;
#else
typedef s32 ret_s8;
typedef s32 ret_u8;
typedef s32 ret_s16;
typedef u32 ret_u16;
#endif

#include "f2names.h"
#endif

#include "common.h"

/* Capcom's wrapper round the TCP/IP library on the I/O processor (AVEWRAPM.IRX / AVEWRAPE.IRX, "Capcom_AVE_TCP_Wrapper"):
   each function is one call over SIF RPC with one shared buffer, under a semaphore. A negative result is an error
   (-0x21: the call itself failed). The PC port answers the calls itself, with the system's sockets. */

typedef struct {
    s32 arg[6];         /* 0x000: (cmd 5's and others' few numbers) */
    s32 result;         /* 0x018 */
    u8 data[0x400];     /* 0x01C */
} AveBuf;

typedef struct {
    u8 kind;            /* 0x00 */
    u8 unk1;
    s16 unk2;
    char *str[6];       /* 0x04 */
    s16 unk1C[5];
    u8 unk26;
    u8 unk27;
} AveDial;              /* how to connect (PPP) */

typedef struct {
    f32 v[11];
} AveInfo;              /* 0x2C bytes, copied as floats */

typedef struct {
    s32 unk0[10];
} SifClient;

extern SifClient D_00309050;
extern AveBuf D_00309080;
extern s32 D_00309030[];        /* its semaphore */
extern s16 D_00309040[];        /* 1: calls don't wait */
extern s8 D_00309480[];
extern s32 D_00309488[];
extern s32 D_00309490[];
extern s32 D_00309498[];

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, u32 n);
s32 sceSifCallRpc(void *cd, u32 cmd, u32 mode, void *send, s32 ssize, void *recv, s32 rsize, void *end, void *endArg);
s32 func_00117920(void *cd);    /* sceSifCheckStatRpc */
s32 WaitSema(s32 id);
s32 SignalSema(s32 id);
void FlushCache(s32 mode);

#define BUF     D_00309080
#define DATA    D_00309080.data
#define D16(o)  (*(s16 *)(DATA + (o)))
#define D32(o)  (*(s32 *)(DATA + (o)))
#define E16(o)  (*(s16 *)(d + (o)))
#define E32(o)  (*(s32 *)(d + (o)))
#define HEAD    0x20            /* what a call without data sends and gets */
#define PADDED(n) ((0x10 - (n) % 16) + (n))

s32 func_001C3D90(u32 cmd, s32 ssize, s32 rsize);
s16 func_001C3E60(void);

s32 func_001C3CA0(void) {
    memset(&D_00309050, 0, 0x28);
    return 0;
}

/* The call cmd: ssize bytes of the buffer sent, rsize got back; its result. */
s32 func_001C3CD0(u32 cmd, s32 ssize, s32 rsize);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C3CD0(u32 cmd, s32 ssize, s32 rsize) {
    if (D_00309040[0] != 0) {
        return func_001C3D90(cmd, ssize, rsize);
    }
    if (sceSifCallRpc(&D_00309050, cmd, 0, &BUF, PADDED(ssize), &BUF, PADDED(rsize), NULL, NULL) < 0) {
        return -0x21;
    }
    return *(s16 *)&BUF.result;
}
#endif

/* The same without waiting for its end. */
#ifdef NON_MATCHING   /* first draft */
s32 func_001C3D90(u32 cmd, s32 ssize, s32 rsize) {
    if (func_001C3E60() == 0) {
        return -0x21;
    }
    if (sceSifCallRpc(&D_00309050, cmd, 1, &BUF, PADDED(ssize), &BUF, PADDED(rsize), NULL, NULL) < 0) {
        return -0x21;
    }
    return 0;
}
#endif

/* 1: no call is on its way. */
#ifdef NON_MATCHING   /* first draft */
s16 func_001C3E60(void) {
    return func_00117920(&D_00309050) == 0;
}
#endif

void func_001C3E90(void) {
#ifndef PLATFORM_PC     /* (one thread, and nothing starts the IOP's side) */
    WaitSema(D_00309030[0]);
#endif
}

void func_001C3EA0(void) {
#ifndef PLATFORM_PC
    SignalSema(D_00309030[0]);
#endif
}

/* A call without data. */
#define SIMPLE(name, cmd) \
s16 name(void) { \
    s16 r; \
    func_001C3E90(); \
    r = func_001C3CD0(cmd, HEAD, HEAD); \
    func_001C3EA0(); \
    return r; \
}
/* One with a socket's number. */
#define ON_SOCKET(name, cmd) \
s16 name(s16 sock) { \
    s16 r; \
    func_001C3E90(); \
    D16(0) = sock; \
    r = func_001C3CD0(cmd, HEAD + 2, HEAD); \
    func_001C3EA0(); \
    return r; \
}
/* One with two words. */
#define TWO_WORDS(name, cmd) \
s16 name(s32 a, s32 b) { \
    s16 r; \
    u8 *d; \
    func_001C3E90(); \
    d = DATA; \
    E32(0) = a; \
    E32(4) = b; \
    r = func_001C3CD0(cmd, HEAD + 8, HEAD); \
    func_001C3EA0(); \
    return r; \
}

s16 func_001C3EB0(s32 a, s32 b) {
    s16 r;

    func_001C3E90();
    BUF.arg[0] = a;
    BUF.arg[1] = b;
    r = func_001C3CD0(5, HEAD, HEAD);
    func_001C3EA0();
    return r;
}

SIMPLE(func_001C3F10, 6)

s16 func_001C3F50(s32 a, s32 b, s32 c) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    E32(0) = a;
    E32(4) = b;
    E32(8) = c;
    r = func_001C3CD0(1, HEAD + 12, HEAD);
    func_001C3EA0();
    return r;
}

SIMPLE(func_001C3FC0, 2)

s16 func_001C4000(s16 a, s16 b, s16 len, void *p) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    E16(0) = a;
    E16(2) = b;
    E16(4) = len;
    memcpy(d + 6, p, len);
    r = func_001C3CD0(3, 0x126, HEAD);
    func_001C3EA0();
    return r;
}

s16 func_001C4090(s16 a, s16 b, s16 len, void *p);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4090(s16 a, s16 b, s16 len, void *p) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    E16(0) = a;
    E16(2) = b;
    E16(4) = len;
    r = func_001C3CD0(4, 0x126, 0x126);
    if (r < 0) {
        func_001C3EA0();
    } else {
        if (r <= len) {
            memcpy(p, d + 6, r);
        }
        func_001C3EA0();
    }
    return r;
}
#endif

s16 func_001C4160(s32 a, s16 b, s16 c) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    E32(0) = a;
    E16(4) = b;
    E16(6) = c;
    r = func_001C3CD0(7, HEAD + 8, HEAD);
    func_001C3EA0();
    return r;
}

ON_SOCKET(func_001C41D0, 0xB)
ON_SOCKET(func_001C4220, 0xD)

/* A socket's state: three numbers. */
s16 func_001C4270(s16 sock, u16 *a, u16 *b, u16 *c);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4270(s16 sock, u16 *a, u16 *b, u16 *c) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    E16(0) = sock;
    r = func_001C3CD0(0xF, HEAD + 10, HEAD + 10);
    if (r < 0) {
        func_001C3EA0();
    } else {
        *a = *(u16 *)(d + 2);
        *b = *(u16 *)(d + 6);
        *c = *(u16 *)(d + 8);
        func_001C3EA0();
    }
    return r;
}
#endif

#define MOST 0x3CA              /* bytes in one call */

/* Sends len bytes. */
s16 func_001C4320(s16 sock, u8 *p, s16 len);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4320(s16 sock, u8 *p, s16 len) {
    s16 n;
    s16 r = 0;
    u8 *d;
    volatile s32 i;

    func_001C3E90();
    d = DATA;
    E16(0) = sock;
    while (len > 0) {
        n = len > MOST ? MOST : len;
        E16(2) = n;
        memcpy(d + 4, p, n);
        BUF.arg[0] = 0;
        BUF.arg[1] = 0;
        r = func_001C3CD0(0x10, n + 0x26, n + 0x26);
        if (r < 0) {
            func_001C3EA0();
            return r;
        }
        len -= n;
        p += n;
        if (len <= 0) {
            break;
        }
        for (i = 0; i < 10000; i++) {
        }
    }
    func_001C3EA0();
    return r;
}
#endif

/* Takes up to len bytes that have come: how many. */
s16 func_001C4490(s16 sock, u8 *p, s16 len);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4490(s16 sock, u8 *p, s16 len) {
    s16 r;
    u8 *d;

    if (len <= 0) {
        return 0;
    }
    func_001C3E90();
    d = DATA;
    if (len > MOST) {
        len = MOST;
    }
    E16(0) = sock;
    E16(2) = len;
    r = func_001C3CD0(0x13, len + 0x26, len + 0x26);
    FlushCache(0);
    if (r < 0) {
        func_001C3EA0();
        return r;
    }
    if (len >= BUF.result) {
        len = BUF.result;
    }
    if (len > 0) {
        memcpy(p, d + 4, len);
    }
    func_001C3EA0();
    return len;
}
#endif

ON_SOCKET(func_001C45B0, 0x16)
TWO_WORDS(func_001C4600, 0x1E)
TWO_WORDS(func_001C4660, 0x1F)
SIMPLE(func_001C46C0, 0x21)
SIMPLE(func_001C4700, 0x22)

s16 func_001C4740(AveDial *c) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    BUF.arg[0] = c->unk1;
    BUF.arg[1] = c->unk26;
    BUF.arg[2] = c->unk27;
    memset(d, 0, 0x30E);
    E16(0) = c->kind;
    strcpy((char *)d + 4, c->str[0]);
    strcpy((char *)d + 0x104, c->str[1]);
    strcpy((char *)d + 0x204, c->str[2]);
    strcpy((char *)d + 0x244, c->str[3]);
    strcpy((char *)d + 0x284, c->str[4]);
    E16(2) = c->unk2;
    strcpy((char *)d + 0x2C4, c->str[5]);
    E16(0x304) = c->unk1C[0];
    E16(0x306) = c->unk1C[1];
    E16(0x308) = c->unk1C[2];
    E16(0x30A) = c->unk1C[3];
    E16(0x30C) = c->unk1C[4];
    r = func_001C3CD0(0x23, 0x32E, HEAD);
    func_001C3EA0();
    return r;
}

SIMPLE(func_001C4850, 0x24)

s16 func_001C4890(AveInfo *p);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4890(AveInfo *p) {
    s16 r;

    func_001C3E90();
    r = func_001C3CD0(0x25, HEAD, HEAD + 0x2C);
    if (r < 0) {
        func_001C3EA0();
    } else {
        *p = *(AveInfo *)DATA;
        func_001C3EA0();
    }
    return r;
}
#endif

s16 func_001C4960(s32 *a);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4960(s32 *a) {
    s16 r;

    func_001C3E90();
    r = func_001C3CD0(0x26, HEAD, HEAD + 0x2C);
    if (r < 0) {
        func_001C3EA0();
    } else {
        *a = D32(0);
        func_001C3EA0();
    }
    return r;
}
#endif

s16 func_001C49E0(s16 a, s16 len, void *p) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    E16(0) = a;
    E16(2) = len;
    memcpy(d + 4, p, len);
    r = func_001C3CD0(0x27, 0x124, HEAD);
    func_001C3EA0();
    return r;
}

SIMPLE(func_001C4A60, 0x29)
SIMPLE(func_001C4AA0, 0x2A)

s16 func_001C4AE0(s16 a) {
    s16 r;

    func_001C3E90();
    BUF.arg[0] = a;
    r = func_001C3CD0(0x2B, HEAD, HEAD);
    func_001C3EA0();
    return r;
}

SIMPLE(func_001C4B40, 0x2C)
SIMPLE(func_001C4B80, 0x2D)
SIMPLE(func_001C4BC0, 0x2E)
SIMPLE(func_001C4C00, 0x2F)

s16 func_001C4C40(char *name, s32 *a, s32 *b);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4C40(char *name, s32 *a, s32 *b) {
    s16 r;
    u8 *d;

    func_001C3E90();
    r = func_001C3CD0(0x30, HEAD, 0x128);
    if (r < 0) {
        func_001C3EA0();
    } else {
        d = DATA;
        strcpy(name, (char *)d);
        *a = E32(0x100);
        *b = E32(0x104);
        func_001C3EA0();
    }
    return r;
}
#endif

s16 func_001C4CF0(s32 *a);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4CF0(s32 *a) {
    s16 r;

    func_001C3E90();
    r = func_001C3CD0(0x31, HEAD, HEAD + 4);
    if (r < 0) {
        func_001C3EA0();
    } else {
        *a = D32(0);
        func_001C3EA0();
    }
    return r;
}
#endif

s16 func_001C4D70(s32 a, s32 b) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    E32(0) = a;
    E32(GAME(0x10, 4)) = b;
    r = func_001C3CD0(0x36, HEAD + GAME(0x14, 8), HEAD);
    func_001C3EA0();
    return r;
}

s16 func_001C4DD0(s32 *a, s32 *b, s32 *c);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4DD0(s32 *a, s32 *b, s32 *c) {
    s16 r;
    u8 *d;

    func_001C3E90();
    r = func_001C3CD0(0x37, HEAD, HEAD + 12);
    if (r < 0) {
        func_001C3EA0();
    } else {
        d = DATA;
        *a = E32(0);
        *b = E32(4);
        *c = E32(8);
        func_001C3EA0();
    }
    return r;
}
#endif

SIMPLE(func_001C4E70, 0x38)
TWO_WORDS(func_001C4EB0, 0x3A)

s16 func_001C4F10(char *name, s32 a, s32 b);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C4F10(char *name, s32 a, s32 b) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    if (name != NULL) {
        strcpy((char *)d, name);
    } else {
        d[0] = 0;
    }
    E32(0x100) = a;
    E32(0x104) = b;
    r = func_001C3CD0(0x3B, 0x128, HEAD);
    func_001C3EA0();
    return r;
}
#endif

SIMPLE(func_001C4FB0, 0x3C)

s16 func_001C4FF0(char *name) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    strncpy((char *)d, name, 0x200);
    d[0x1FF] = 0;
    r = func_001C3CD0(0x3D, 0x220, HEAD);
    func_001C3EA0();
    return r;
}

ON_SOCKET(func_001C5050, 0x3E)

s16 func_001C50A0(s16 a, s32 *b);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C50A0(s16 a, s32 *b) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    E16(0) = a;
    r = func_001C3CD0(0x3F, HEAD + 8, HEAD + 8);
    if (r >= 0) {
        *b = E32(4);
    }
    func_001C3EA0();
    return r;
}
#endif

s16 func_001C5120(s32 *a);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C5120(s32 *a) {
    s16 r;

    func_001C3E90();
    r = func_001C3CD0(0x46, HEAD, HEAD);
    if (r >= 0) {
        *a = BUF.arg[0];
    }
    func_001C3EA0();
    return r;
}
#endif

s16 func_001C5190(s32 a, s32 *x, s32 *y, s32 *z) {
    s16 r;
    u8 *d;

    func_001C3E90();
    BUF.arg[0] = a;
    r = func_001C3CD0(0x47, HEAD, 0x32C);
    d = DATA;
    *x = E32(0);
    *y = E32(4);
    *z = E32(8);
    func_001C3EA0();
    return r;
}

s16 func_001C5220(s32 a) {
    s16 r;

    func_001C3E90();
    BUF.arg[0] = a;
    r = func_001C3CD0(0x48, HEAD, HEAD);
    func_001C3EA0();
    return r;
}

s16 func_001C5270(s32 a, s32 len, void *p);
#ifdef NON_MATCHING   /* first draft */
s16 func_001C5270(s32 a, s32 len, void *p) {
    s16 r;
    u8 *d;

    func_001C3E90();
    d = DATA;
    E32(0) = a;
    E32(4) = len;
    r = func_001C3CD0(0x4A, 0x128, 0x128);
    if (r < 0) {
        func_001C3EA0();
    } else {
        if (len >= r) {
            memcpy(p, d + 8, r);
        }
        func_001C3EA0();
    }
    return r;
}
#endif

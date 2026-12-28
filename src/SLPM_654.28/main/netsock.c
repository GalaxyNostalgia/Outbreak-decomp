#include "common.h"
#include "system.h"
#ifdef PLATFORM_PC
#include "pcport.h"
#endif

/* Sockets as other systems have them (socket, connect, recv, send, close, gethostbyname, inet_aton ...), three at the most, made of the
   TCP wrapper's calls (avetcp.c). An error is -1, its number in D_0030A098 (looking up names: D_0030A090). A socket's calls can be
   stopped from outside (func_001C6C30). */

typedef struct {
    char name[0x100];   /* 0x000 */
    u32 addr;           /* 0x100 */
    u8 unk104[0x110 - 0x104];
    u32 *list[2];       /* 0x110: the addresses, their end */
    u8 unk118[8];
    /* the answer, as gethostbyname gives it */
    char *hname;        /* 0x120 */
    char **aliases;     /* 0x124 */
    s32 type;           /* 0x128 */
    s32 len;            /* 0x12C */
    u32 **addrs;        /* 0x130 */
} NetHost;              /* 0x134 */

typedef struct {
    u8 unk0[2];
    u16 port;           /* 0x2 */
    u32 addr;           /* 0x4 */
} NetAddr;

typedef struct {
    s32 count;
    s32 maxCount;       /* 0x04 */
    s32 initCount;      /* 0x08 */
    s32 unkC[3];
} SemaParam;

extern s32 D_003096C0[];        /* a semaphore, taken */
extern s32 D_003096C8[];        /* the one that guards what is here */
extern s32 D_003096D0[];        /* the next of the eight kept answers */
extern NetHost D_003096E0[8];
extern s32 D_0030A080[3];       /* by socket: 1 its calls are to stop */
extern s32 D_0030A090[];        /* the last error of a look-up */
extern s32 D_0030A098[];        /* the last error */
extern s32 D_0030A0A0[3];       /* by socket: the wrapper's number (-1 free, -2 not connected) */

#define TIMES   0x41A0          /* how often a socket is asked before it is given up */
#define FAILS(n) { D_0030A098[0] = (n); return -1; }

void *memset(void *p, s32 c, u32 n);
s32 strncmp(const char *a, const char *b, u32 n);
char *strncpy(char *d, const char *s, u32 n);
s32 WaitSema(s32 id);
s32 SignalSema(s32 id);
s32 CreateSema(SemaParam *p);
s32 GetThreadId(void);
s32 SleepThread(void);
s32 CancelWakeupThread(s32 id);
s32 SetAlarm(u16 time, void (*fn)(s32 id, u16 time, void *arg), void *arg);
s32 func_00115210(s32 id);      /* iWakeupThread */

s16 func_001C4160(s32 addr, s16 port, s16 own);
s16 func_001C4220(s16 sock);
s16 func_001C4270(s16 sock, u16 *state, u16 *space, u16 *waiting);
s16 func_001C4320(s16 sock, u8 *p, s16 len);
s16 func_001C4490(s16 sock, u8 *p, s16 len);
s16 func_001C45B0(s16 sock);
s16 func_001C4FF0(const char *name);
s16 func_001C5050(s16 id);
s16 func_001C50A0(s16 id, s32 *addr);
s32 func_001C69A0(const char *s);
void func_001C7970(void);
void func_001C79C0(s32 time);

void func_001C6980(void) {
    WaitSema(D_003096C8[0]);
}

void func_001C6990(void) {
    SignalSema(D_003096C8[0]);
}

s32 func_00103820(const char *s);               /* atoi */
u32 strlen(const char *s);

/* inet_addr(): "a.b.c.d" as the network has it (a in the low byte), 0 if it isn't one: at the most three digits in a row, three dots. */
#ifdef NON_MATCHING   /* first draft */
s32 func_001C69A0(const char *s) {
    s32 dots = 0;
    s32 digits = 0;
    const char *p;
    u32 at = 0;
    u8 a;
    u8 b;
    u8 c;
    u8 d;

    for (p = s; *p != 0; p++) {
        if (*p >= '0' && *p < '0' + 10) {
            if (++digits == 4) {
                return 0;
            }
        } else if (*p == '.') {
            if (++dots == 4) {
                return 0;
            }
            digits = 0;
        } else {
            return 0;
        }
    }
    a = func_00103820(s);
    while (at < strlen(s) && s[at] != '.') {
        at++;
    }
    if (at < strlen(s)) {
        at++;
    }
    b = func_00103820(s + at);
    while (at < strlen(s) && s[at] != '.') {
        at++;
    }
    if (at < strlen(s)) {
        at++;
    }
    c = func_00103820(s + at);
    while (at < strlen(s) && s[at] != '.') {
        at++;
    }
    if (at < strlen(s)) {
        at++;
    }
    d = func_00103820(s + at);
    return a | ((b << 8) & 0xFF00) | ((c << 16) & 0xFF0000) | ((d << 24) & 0xFF000000);
}
#endif

/* htons */
u16 func_001C6BC0(u16 n) {
    return ((n << 8) & 0xFF00) | ((n >> 8) & 0xFF);
}

/* inet_aton */
s32 func_001C6BE0(const char *s, s32 *addr) {
    *addr = func_001C69A0(s);
    return *addr != 0;
}

/* Where the error's number is. */
s32 *func_001C6C10(void) {
    return D_0030A098;
}

s32 *func_001C6C20(void) {
    return D_0030A090;
}

/* Stops what socket s is waiting for. */
s32 func_001C6C30(s32 s);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C6C30(s32 s) {
    if (s < 0 || s >= 3) {
        return -1;
    }
    func_001C6980();
    if (D_0030A0A0[s] == -2) {
        D_0030A080[s] = 1;
        func_001C6990();
        return 0;
    }
    func_001C6990();
    if (D_0030A0A0[s] < 0) {
        return -1;
    }
    func_001C6980();
    D_0030A080[s] = 1;
    func_001C6990();
    return 0;
}
#endif

s32 func_001C6D10(void) {
    return -1;
}

/* socket(): only kind 1 (a stream). */
s32 func_001C6D20(s32 family, s32 kind);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C6D20(s32 family, s32 kind) {
    s32 i;

    if (kind != 1) {
        FAILS(0x16)
    }
    func_001C6980();
    for (i = 0; i < 3; i++) {
        if (D_0030A0A0[i] == -1) {
            break;
        }
    }
    if (i == 3) {
        D_0030A098[0] = 0xC;
        func_001C6990();
        return -1;
    }
    D_0030A0A0[i] = -2;
    func_001C6990();
    return i;
}
#endif

/* connect() */
s32 func_001C6DD0(s32 s, NetAddr *to);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C6DD0(s32 s, NetAddr *to) {
    u16 state = 0;
    u16 space;
    u16 waiting;
    s16 n;
    s16 id;

    if (s < 0 || s >= 3) {
        FAILS(9)
    }
    if (D_0030A0A0[s] != -2) {
        FAILS(9)
    }
    id = func_001C4160(to->addr, to->port, 0);
    if (id < 0) {
        FAILS(0x76)
    }
    func_001C6980();
    D_0030A0A0[s] = id;
    func_001C6990();
    for (n = 0; n++ < TIMES;) {
        func_001C6980();
        if (D_0030A080[s] == 1) {
            D_0030A080[s] = -1;
            D_0030A098[0] = 0x71;
            func_001C6990();
            return -1;
        }
        func_001C6990();
        if (func_001C4270(D_0030A0A0[s], &state, &space, &waiting) < 0) {
            FAILS(0x68)
        }
        if ((s16)state != 2 && (s16)state != 3) {
            break;
        }
        func_001C7970();
    }
    if ((s16)state != 4) {
        FAILS(0x68)
    }
    return 0;
}
#endif

/* gethostbyname(): the last eight answers are kept. */
void *func_001C6FD0(const char *name);
#ifdef NON_MATCHING   /* first draft */
void *func_001C6FD0(const char *name) {
    NetHost *h;
    s16 i;
    s16 id;
    s16 r;

    func_001C6980();
    h = D_003096E0;
    for (i = 0; i < 8; i++, h++) {
        if (strncmp(h->name, name, 0x100) == 0) {
            goto found;
        }
    }
    h = &D_003096E0[D_003096D0[0]];
    id = func_001C4FF0(name);
    if (id == -1 || id == -0x21) {
        D_0030A090[0] = -1;
        goto fails;
    }
    func_001C6990();
    for (;;) {
        func_001C6980();
        for (i = 0; i < 3; i++) {
            if (D_0030A080[i] == 1) {
                D_0030A080[i] = -1;
                func_001C5050(id);
                D_0030A090[0] = 0x71;
                goto fails;
            }
        }
        r = func_001C50A0(id, (s32 *)&h->addr);
        if (r == -1 || r == -6) {
            func_001C5050(id);
            D_0030A090[0] = 1;
            goto fails;
        }
        if (r > 0) {
            func_001C5050(id);
            func_001C6990();
            break;
        }
        func_001C6990();
        func_001C7970();
    }
    func_001C6980();
    strncpy(h->name, name, 0x100);
    D_003096D0[0]++;
    D_003096D0[0] = D_003096D0[0] % 8;
found:
    h->aliases = NULL;
    h->type = 2;
    h->len = 4;
    h->list[0] = &h->addr;
    h->addrs = h->list;
    func_001C6990();
    return &h->hname;
fails:
    func_001C6990();
    return NULL;
}
#endif

/* The address that name is, written out or looked up; -1: none. */
s32 func_001C7240(const char *name);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C7240(const char *name) {
    s32 r = func_001C69A0(name);
    char **h;
    u32 *a;

    if (r != 0) {
        return r;
    }
    h = func_001C6FD0(name);
    if (h == NULL) {
        return -1;
    }
    a = ((u32 ***)h)[4][0];
    return ((u8 *)a)[0] | ((u8 *)a)[1] << 8 | ((u8 *)a)[2] << 16 | ((u8 *)a)[3] << 24;
}
#endif

/* recv(): waits until something has come; 0: the other side has closed. */
s32 func_001C72E0(s32 s, u8 *p, u32 len);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C72E0(s32 s, u8 *p, u32 len) {
    u16 state = 0;
    u16 space;
    u16 waiting;
    s16 n;
    s16 r;

    if (s < 0 || s >= 3) {
        FAILS(9)
    }
    if (D_0030A0A0[s] < 0) {
        FAILS(9)
    }
    for (;;) {
        func_001C6980();
        if (D_0030A080[s] == 1) {
            D_0030A080[s] = -1;
            D_0030A098[0] = 0x71;
            func_001C6990();
            return -1;
        }
        func_001C6990();
        for (n = 0; n++ < TIMES;) {
            if (func_001C4270(D_0030A0A0[s], &state, &space, &waiting) < 0) {
                FAILS(0x68)
            }
            if ((s16)state != 2 && (s16)state != 3) {
                break;
            }
            func_001C7970();
        }
        if ((s16)state == 5 || (s16)state == -1) {
            break;              /* (what had come before is still there) */
        }
        if ((s16)state != 4) {
            FAILS(0x68)
        }
        if ((s16)waiting > 0) {
            break;
        }
        func_001C7970();
    }
    if ((s16)waiting == 0) {
        return 0;
    }
    if (len > (u32)(s16)waiting) {
        len = (s16)waiting;
    }
    r = func_001C4490(D_0030A0A0[s], p, len);
    if (r < 0) {
        FAILS(0x68)
    }
    if (((s16)state == 5 || (s16)state == -1) && (u32)r == len && r == (s16)waiting) {
        D_0030A098[0] = 0x68;
    }
    return r;
}
#endif

/* send() */
s32 func_001C75C0(s32 s, u8 *p, s32 len);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C75C0(s32 s, u8 *p, s32 len) {
    u16 state = 0;
    u16 space;
    u16 waiting;
    s16 n;

    if (s < 0 || s >= 3) {
        FAILS(9)
    }
    if (D_0030A0A0[s] < 0) {
        FAILS(9)
    }
    for (n = 0; n++ < TIMES;) {
        if (func_001C4270(D_0030A0A0[s], &state, &space, &waiting) < 0) {
            FAILS(0x68)
        }
        if ((s16)state != 2 && (s16)state != 3) {
            break;
        }
        func_001C7970();
    }
    if (func_001C4320(D_0030A0A0[s], p, len) < 0) {
        FAILS(0x68)
    }
    return len;
}
#endif

/* close() */
s32 func_001C7740(s32 s);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C7740(s32 s) {
    if (s < 0 || s >= 3) {
        FAILS(9)
    }
    func_001C6980();
    if (D_0030A0A0[s] == -2) {
        D_0030A0A0[s] = -1;
        D_0030A080[s] = -1;
        func_001C6990();
        return 0;
    }
    func_001C6990();
    if (D_0030A0A0[s] < 0) {
        FAILS(9)
    }
    func_001C6980();
    func_001C4220(D_0030A0A0[s]);
    func_001C45B0(D_0030A0A0[s]);
    D_0030A0A0[s] = -1;
    D_0030A080[s] = -1;
    func_001C6990();
    return 0;
}
#endif

s32 func_001C7850(void) {
    return 0;
}

s32 func_001C7860(void) {
    return 0;
}

/* Forgets the names that were looked up. */
void func_001C7870(void) {
    func_001C6980();
    memset(D_003096E0, 0, sizeof(D_003096E0));
    D_003096D0[0] = 0;
    func_001C6990();
}

void func_001C78B0(void);
#ifdef NON_MATCHING   /* first draft */
void func_001C78B0(void) {
    SemaParam p;

    if (D_003096C8[0] == 0) {
        memset(&p, 0, sizeof(p));
        p.initCount = 1;
        p.maxCount = 1;
        D_003096C8[0] = CreateSema(&p);
    }
    if (D_003096C0[0] == 0) {
        memset(&p, 0, sizeof(p));
        p.maxCount = 1;
        p.initCount = 0;
        D_003096C0[0] = CreateSema(&p);
    }
    memset(D_0030A0A0, 0xFF, sizeof(D_0030A0A0));
    memset(D_0030A080, 0xFF, sizeof(D_0030A080));
    D_0030A098[0] = 0;
    D_0030A090[0] = 0;
}
#endif

/* A short rest between two questions. */
void func_001C7970(void) {
    func_001C79C0(0x40);
}

void func_001C7980(void) {
    func_001C79C0(0x40);
}

/* The alarm's end: wakes the thread again. */
void func_001C7990(s32 id, u16 time, void *arg) {
    func_00115210(*(s32 *)arg);
    SYNC_EI();
}

/* Rests for time lines of the screen. */
void func_001C79C0(s32 time) {
    s32 thread = GetThreadId();

#ifdef PLATFORM_PC
    pc_rest(time);
    return;
#endif
    SetAlarm(time, func_001C7990, &thread);
    SleepThread();
    CancelWakeupThread(thread);
}

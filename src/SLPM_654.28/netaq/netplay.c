#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "netsess.h"

/* NETAQ.BIN: playing with others, between the game and the match (main's netmatch.c, netsess.c). It lies where the offline game's
   SINGLE.BIN does. The game's messages (a kind 1 to 9, and up to 0xB0 bytes: number, length, sender, ...) go out through func_00820860 and
   come back from all consoles, our own too, in the same order everywhere: nothing happens before it has come back. A second list, for the
   messages of kind 7 that ask for something, is only answered by the match's first console. That one also says who owns a room (its
   enemies, its doors): the first of those who are in it. */

typedef struct {
    u8 state;           /* 0x00: 1 on the way, 2 in the match, 3 it has ended */
    u8 unk1[2];
    s8 room;            /* 0x03: fifths of the message slots that are free */
    s8 up;              /* 0x04 */
    s8 first;           /* 0x05: we are the match's first console */
    u8 unk6;
    u8 me;              /* 0x07 */
    s32 tick;           /* 0x08: the match's own count of frames */
    s32 ms;             /* 0x0C */
    s32 result;         /* 0x10 */
    s32 ip[4];          /* 0x14: the server's */
    s32 sent;           /* 0x24: messages in this frame, their bytes */
    s32 bytes;          /* 0x28 */
    s32 unk2C[2];
    u8 asked[4];        /* 0x34 */
    u8 here[4];         /* 0x38: by console */
    s32 vb;             /* 0x3C */
    s32 out;            /* 0x40: bytes in this frame, in the last minute's count, in the minute before */
    s32 in;             /* 0x44 */
    s32 since;          /* 0x48 */
    s32 now;            /* 0x4C */
    s32 outSum;         /* 0x50 */
    s32 inSum;          /* 0x54 */
    s32 outMinute;      /* 0x58 */
    s32 inMinute;       /* 0x5C */
} Aq;

/* A console's small messages of one frame, sent as one. */
typedef struct {
    s16 to;             /* 0x0: -1 none */
    s16 len;            /* 0x2 */
    u8 *data;           /* 0x4 */
    u8 *at;             /* 0x8 */
} AqPack;

/* The messages of one kind that have come (main's netmatch.c). */
typedef struct {
    s32 first;          /* 0x0 */
    s32 last;           /* 0x4 */
    u8 count;           /* 0x8 */
    u8 max;             /* 0x9 */
    u8 size;            /* 0xA */
    u8 dirty;           /* 0xB */
    u8 *pool;           /* 0xC */
} AqQueue;

typedef struct {
    s32 unk0;
    u16 id;             /* 0x4 */
    u16 unk6;
    AqQueue q[2];       /* 0x8: what happens; what the first console is asked */
} AqList;               /* 0x28 */

/* A message as it lies in a queue. */
typedef struct {
    s32 time;           /* 0x0 */
    u16 num;            /* 0x4 */
    u8 unk6;
    u8 from;            /* 0x7 */
    u8 data[4];         /* 0x8 */
} AqMsg;

/* A question to the first console, copied. */
typedef struct {
    s32 on;             /* 0x0 */
    s32 time;           /* 0x4 */
    u8 msg[0x20];       /* 0x8 */
} AqAsk;

typedef struct {
    s32 unk0;
    u8 n;               /* 0x04 */
    u8 unk5[3];
    u8 kind[4];         /* 0x08 */
    u8 dress[4];        /* 0x0C */
    s16 unk10[4];
} Cast;

#define ROOMS 0x80
#define NOBODY 0xFF

extern u8 D_00825400[4][3];         /* each console's character, clothes, ... */
extern u8 D_00825410[ROOMS][4];     /* who is in each room, in the order they came: as the first console has it, as it told the others last, as we know it */
extern u8 D_00825610[ROOMS][4];
extern u8 D_00825810[ROOMS][4];
extern u8 D_00825A10[4][0xAC];
extern AqPack D_00825CC0[4];
extern Aq D_00825CF0;
extern u8 D_00825D50[0x200];
extern u8 D_00825F50[0x6000];
extern AqList D_008B4850[9];
extern u8 *D_008245B0[];            /* by kind: the queues' messages, where the second queue's begin, a message's size */
extern s32 D_008245E0[];
extern s32 D_00824610[];
extern char *D_00824580[];
extern char D_008246E8[];
extern char D_00824748[];
extern char D_00824780[];
extern char D_008247A0[];
extern char D_008247B8[];
extern char D_008247C0[];
extern char D_00824800[];
extern char D_00824818[];
extern char D_00824830[];
extern char D_00824850[];
extern char D_00824868[];
extern char D_00824878[];
extern char D_00824880[];
extern char D_00824890[];
extern char D_008248B0[];
extern char D_008248C0[];
extern s32 D_0023C26C;
extern u8 D_0023B9B0[][4];          /* servers */
extern NetSess *D_0023B9B8;
extern s16 D_0023BBA0;
extern u8 D_0023BB28;
extern u8 D_0023C270;
extern f32 D_0023C274;
extern u8 D_0023C278[8];
extern s8 D_0023C290;
extern Cast D_002F88B0;
extern DrawObjFull D_00476DD0[];

#define A D_00825CF0
#define ME D_0048BF60.unk1D
#define ONLINE(o) FIELD(&D_00306590, u8, o)     /* 0x12 paused, 0x3A on, 0x3B connected */
#define GAME(o) FIELD(&D_0048BF60, u8, o)
#define SHOWN (func_001B6980(0) != 0 && func_001B6980(0x68) != 0)       /* the makers' numbers on the screen */
#define SEEN(k, y, ...) if (SHOWN) { \
    func_001B27B0((k) % 4 * 6 + 13, (k) / 4 + (y), __VA_ARGS__); \
}
#define SENT(k) if (SHOWN) { \
    func_001B2600((k) % 4 * 6 + 13, (k) / 4 + 12, 0xFFFF0000, D_008247B8, k); \
}
#define FAILED(text, n) { \
    if (SHOWN) { \
        func_001B2600(15, 3, 0xFFFF0000, text, n); \
    } \
}

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
s32 sprintf(char *d, const char *f, ...);
void func_001AA7C0(void);
s32 func_001AB8E0(void);
s32 func_001AF500(void);
s32 func_001AF510(void);
s32 func_001B6980(s32 id);
void func_001B2600(s32 x, s32 y, s32 colour, const char *f, ...);
void func_001B27B0(s32 x, s32 y, const char *f, ...);
s32 func_001CAAE0(void);
s32 func_001C7C30(AqList *l, u8 which, u32 time);
void func_001C7F60(NetSess *s);
s32 func_001C7FB0(NetSess *s, NetMsg *m);
void func_001C8390(NetSess *s);
void func_001C83B0(NetSess *s);
void func_001C83C0(NetSess *s);
void func_001C83D0(NetSess *s);
s32 func_001C8420(NetSess *s);
s32 func_001C8430(NetSess *s);
s32 func_001C8490(NetSess *s, u8 now);
s32 func_001C8590(NetSess *s);
NetMsg *func_001C8650(NetSess *s);
s32 func_001C8680(NetSess *s, AqList *l, u8 which);
void func_001C8690(NetSess *s);
s32 func_001C86E0(NetSess *s);
u8 func_001C86F0(NetSess *s);
u8 func_001C8710(NetSess *s);
u8 func_001C8730(NetSess *s);
void func_001C8770(NetSess *s, u8 *p, u16 size, u8 slot);
void func_001C87A0(NetSess *s, u8 *p, u16 size);
void func_001C87C0(NetSess *s, char *name);
void func_001C87E0(NetSess *s, u16 max);
f32 func_001C87F0(NetSess *s);
u8 func_001C8820(NetSess *s);
void func_001CCB50(s32 a, s32 b);
void func_005810A0(u8 item, u8 who);
void func_005810E0(u8 item, u8 who);
s32 func_00581140(u8 item, u8 who);
void func_00609590(s32 n, u8 *m, s32 a);
void func_00637ED0(DrawObjFull *o);
void func_0064C130(u8 *m, s32 from);
void func_0064C5E0(u8 *m);
void func_0064D140(s32 n, u8 *m, s32 a);
void func_0064E590(u8 a, u8 b, u8 c);
void func_0064E9F0(void);
void func_0064EE00(void);
void func_0064FCB0(u8 n, u8 *m, s32 a);
void func_00650100(u8 *m);
void func_006531C0(u8 *m, s32 a);
void func_0067D060(u8 item);
void func_0067D0C0(u8 item);
s8 func_0067D110(u8 item);
s8 func_0067E0F0(u8 slot, u16 ang);
void func_0067E290(u8 slot);

void func_00820560(AqMsg *m, s32 no);
void func_00820720(AqAsk *q, u8 who);
void func_00820A80(s32 to, u8 *m, s32 kind);
void func_00820CC0(void);
void func_00820E90(s32 to, u8 *m, s32 a);
void func_00820F40(void);
void func_008210B0(u8 *m);
void func_00821130(u8 who, u8 room, s32 set);
void func_008212F0(u8 who, u8 room, s32 set);
s32 func_008214A0(u8 who);
void func_008215D0(u8 who);
void func_00821670(AqAsk *q, u8 who, s32 check);
void func_00821850(u8 who);
void func_008218F0(u8 *m);
void func_00821A80(void);
void func_00821CB0(s32 kind);
void func_008223D0(void);
s32 func_00822420(AqList *l, u8 which, u32 time);
void func_00822430(void);
void func_00822600(s32 ask);
void func_00822760(void);
void func_00822800(s32 to, u8 *m, s32 kind, s32 prio);
void func_008229F0(void);
void func_00822A20(void);

/* What a message that has come does.  */
void func_00820080(s32 kind, u8 *m);
#ifdef NON_MATCHING   /* first draft */
void func_00820080(s32 kind, u8 *m) {
    u8 who;

    SEEN(kind, 7, D_008246E8, kind)
    who = m[2];
    switch (kind) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
    case 4:             /* several in one, from console kind - 1 */
        if (who != ME) {
            func_00820E90(kind, m, 0);
        }
        break;
    case 5:
        if (D_0048BF60.unkA6 == 0 && who != ME) {
            func_0064C130(m, 0);
        }
        break;
    case 6:             /* the match's own course */
        if (D_0048BF60.state == 7) {        /* before it begins */
            switch (m[0]) {
            case 0:
                D_0048BF60.step2++;
                D_0023BBA0 = m[6] | (m[7] << 8);
                break;
            case 1:
                D_00825400[m[4]][0] = m[5];
                D_00825400[m[4]][1] = m[6];
                D_00825400[m[4]][2] = m[7];
                break;
            case 2:
                D_0048BF60.unk62 = m[4];
                break;
            case 3:
                D_0048BF60.unkB7 = 1;
                break;
            case 5:
                if (who != ME) {
                    D_0048BF60.unkBA = m[4];
                    D_0048BF60.unkBB = 1;
                }
                break;
            case 6:
                if (who != ME) {
                    D_0023BB28 = m[4];
                    D_0048BF60.unkC5 = 1;
                }
                break;
            case 7:
                if (D_0048BF60.step == 3 && !(D_0048BF60.unkB6 & (1 << who))) {
                    D_0048BF60.unkB6 |= 1 << who;
                }
                break;
            }
        } else {
            switch (m[0]) {
            case 0:
                if (who != ME) {
                    func_0064C5E0(m);
                }
                break;
            case 1:
                func_00650100(m);
                break;
            case 4:     /* a console's player is through */
                if (!(D_0048BF60.unkB6 & (1 << m[4]))) {
                    D_0048BF60.unkB6 |= 1 << m[4];
                    if ((u8)D_0048BF60.unkBF != 0) {
                        D_0048BF60.unkBF--;
                    }
                }
                if (A.here[m[4]] != 0) {
                    A.here[m[4]] = 0;
                    if ((u8)D_0048BF60.unk62 != 0) {
                        D_0048BF60.unk62--;
                    }
                }
                break;
            }
        }
        break;
    case 7:             /* what the first console said to something asked */
        switch (m[0]) {
        case 0:
            if (m[4] == ME + 1) {
                func_0064E590(m[4], m[5], m[6]);
            }
            break;
        case 1:
            if (A.first == 0 && m[8] == ME) {
                A.tick = *(s32 *)&m[4];
            }
            break;
        case 2:
            func_008218F0(m);
            break;
        case 3:
            m[0] = m[3];
            func_0064C130(m, 0);
            break;
        case 4:
            switch (m[4]) {
            case 0:
                func_00821130(m[5], m[6], 1);
                break;
            case 1:
                func_008212F0(m[5], m[6], 1);
                break;
            case 2:
                break;
            }
            break;
        }
        break;
    case 8:
        if (who & 0x80) {
            func_0064FCB0(kind, m, 0);
        } else if (D_0048BF60.unkA6 == 0) {
            func_00609590(kind, m, 0);
        }
        break;
    case 9:
        if (D_0048BF60.unkA6 == 0) {
            func_006531C0(m, 0);
        }
        break;
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_00820560(AqMsg *m, s32 no) {
    AqAsk q;
    s32 who = m->num;
    s32 n;

    q.on = 1;
    q.time = m->time;
    n = m->data[1];
    if (n > 0x20) {
        n = 0x20;
    }
    memcpy(q.msg, m->data, n);
    if (no == 0) {
        func_00820720(&q, who - 1);
    }
}
#endif

/* The same for what is asked. */
void func_008205E0(s32 kind, AqMsg *m) {
    SEEN(kind, 7, D_00824748, kind)
    switch (kind) {
    case 1:
    case 2:
    case 3:
    case 4:
        func_00820560(m, 0);
        break;
    case 7:
        func_00820560(m, 0);
        break;
    case 0:
    case 5:
    case 6:
    case 8:
        break;
    }
}

/* The first console's answer to console to: what (1 yes, 2 no), and the number it was asked with. */
void func_008206C0(u8 to, u8 what, u8 num);
#ifdef NON_MATCHING   /* first draft */
void func_008206C0(u8 to, u8 what, u8 num) {
    u8 m[8];

    m[4] = to + 1;
    m[2] = ME;
    m[5] = what;
    m[6] = num;
    m[1] = 7;
    m[0] = 0;
    m[3] = 0;
    func_00822800(7, m, 0, 4);
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_00820720(AqAsk *q, u8 who) {
    s32 t;
    u8 m[12];

    if (q->on == 0) {
        return;
    }
    switch (q->msg[3]) {
    case 0:
        if (A.first != 0) {
            func_00821670(q, who, 0);
        }
        break;
    case 1:             /* what time it is */
        if (A.first != 0) {
            t = A.tick;
            m[1] = 10;
            m[8] = who;
            m[0] = 1;
            m[3] = 1;
            m[2] = 0;
            *(s32 *)&m[4] = t + 6;
            A.tick = q->time;
            func_00822800(7, m, 0, 4);
            A.tick = t;
        }
        break;
    case 2:             /* where we are */
        if (who != ME) {
            func_00821850(who);
        }
        break;
    case 3:
        func_0064C130(q->msg, 0);
        break;
    case 4:
        switch (q->msg[4]) {
        case 0:
            break;
        case 1:
            break;
        case 2:
            func_008210B0(q->msg);
            break;
        }
        break;
    }
}
#endif

/* The game sends message m to: 1 to 4 a console's own, 5 to 9 by what it is about; 10: 8 with the sender left as it is. */
void func_00820860(s32 to, u8 *m, s32 kind, s32 prio);
#ifdef NON_MATCHING   /* first draft */
void func_00820860(s32 to, u8 *m, s32 kind, s32 prio) {
    s32 total;

    if (A.up == 0) {
        return;
    }
    if (A.tick == 0 && to != 6 && to != 7) {
        return;
    }
    if (to == 10) {
        to = 8;
    } else {
        if (to <= 0 || to >= 10) {
            return;
        }
        m[2] = ME;
    }
    if (to > 0 && to < 5 && kind == 0) {
        func_00820A80(to, m, kind);
        return;
    }
    if (A.room < 2) {
        FAILED(D_00824780, A.room)
        return;
    }
    total = A.bytes;
    if (D_00825CC0[ME].len != 0) {
        total += D_00825CC0[ME].len + 0x10;
    }
    if (total >= 0x200) {
        FAILED(D_008247A0, total)
        return;
    }
    func_00822800(to, m, kind, prio);
    SENT(to)
}
#endif

/* Into the console's pack (they go together at the frame's end). */
#ifdef NON_MATCHING   /* first draft */
void func_00820A80(s32 to, u8 *m, s32 kind) {
    AqPack *p;
    s32 n;
    s32 size;
    s32 total;

    if (to == 0) {
        return;
    }
    if (func_001AF500() == 1 && to - 1 != ME) {
        return;
    }
    p = &D_00825CC0[to - 1];
    n = m[1];
    if (n == 0) {
        return;
    }
    size = (n + 3) / 4 * 4;
    if (p->to != -1 && p->to != to) {
        func_00822800(to, m, kind, 4);
        SENT(to)
        return;
    }
    total = A.bytes;
    if (p->len != 0) {
        total += p->len + 0x10;
    }
    if (total >= 0x200) {
        FAILED(D_008247A0, total)
        return;
    }
    p->to = to;
    total = p->len + size;
    if (total >= 0xAC) {
        FAILED(D_008247C0, total)
        return;
    }
    p->len = total;
    memcpy(p->at, m, n);
    p->at += size;
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_00820CC0(void) {
    u8 m[0xB0];
    AqPack *p;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (func_001AF500() == 1 && i != ME) {
            continue;
        }
        p = &D_00825CC0[i];
        if (p->to == -1 || p->len == 0) {
            continue;
        }
        if (A.room < 2) {
            FAILED(D_00824780, A.room)
            break;
        }
        m[1] = p->len + 4;
        m[0] = 0;
        m[2] = i;
        m[3] = 0;
        memcpy(&m[4], p->data, p->len);
        func_00822800(p->to, m, 0, 4);
        SENT(p->to)
    }
    for (i = 0; i < 4; i++) {
        D_00825CC0[i].at = D_00825CC0[i].data;
        D_00825CC0[i].len = 0;
        D_00825CC0[i].to = -1;
    }
}
#endif

/* A pack that has come: each of its messages. */
void func_00820E90(s32 kind, u8 *m, s32 a) {
    s32 left = m[1] - 4;
    u8 *p = &m[4];
    s32 n;

    while (left > 0) {
        n = p[1];
        func_0064D140(kind, p, 0);
        n = (n + 3) / 4 * 4;
        left -= n;
        p += n;
    }
}

s8 func_00820F20(void) {
    return A.first;
}

void func_00820F30(void) {
}

/* The first console tells the others who is in which room, where that changed (eight rooms at a time at the most). */
#ifdef NON_MATCHING   /* first draft */
void func_00820F40(void) {
    u8 m[0x30];
    u8 *p;
    s32 n;
    s32 r;
    s32 k;

    if (A.first == 0) {
        return;
    }
    n = 0;
    m[0] = 4;
    m[1] = 0;
    m[2] = ME;
    m[3] = 4;
    m[4] = 2;
    m[5] = 0;
    p = &m[6];
    for (r = 0; r < ROOMS; r++) {
        for (k = 0; k < 4; k++) {
            if (D_00825610[r][k] != D_00825410[r][k]) {
                p[0] = r;
                n++;
                p[1] = D_00825410[r][0];
                p[2] = D_00825410[r][1];
                p[3] = D_00825410[r][2];
                p[4] = D_00825410[r][3];
                p += 5;
                memcpy(D_00825610[r], D_00825410[r], 4);
                break;
            }
        }
    }
    if (n != 0) {
        if (n > 8) {
            while (1) {
            }
        }
        m[1] = n * 5 + 6;
        func_00822800(7, m, 1, 4);
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_008210B0(u8 *m) {
    u8 *p = &m[6];
    s32 n = (m[1] - 6) / 5;
    s32 i;

    for (i = 0; i < n; i++) {
        D_00825810[p[0]][0] = p[1];
        D_00825810[p[0]][1] = p[2];
        D_00825810[p[0]][2] = p[3];
        D_00825810[p[0]][3] = p[4];
        p += 5;
    }
}
#endif

/* Player who goes into a room: ours says so; set: the first console notes it. */
#ifdef NON_MATCHING   /* first draft */
void func_00821130(u8 who, u8 room, s32 set) {
    u8 m[8];
    u8 *p;
    s32 i;
    s32 k;
    s32 r;

    if (who >= 4) {
        return;
    }
    if (set == 0) {
        r = D_00476DD0[who].unk1E2;
        if (r >= ROOMS || who != ME) {
            return;
        }
        m[0] = 4;
        m[1] = 8;
        m[2] = ME;
        m[3] = 4;
        m[4] = 0;
        m[5] = ME;
        m[6] = r;
        m[7] = 0;
        func_00822800(7, m, 0, 4);
        return;
    }
    if (A.first == 0) {
        return;
    }
    p = D_00825410[room];
    for (i = 0; i < 4; i++) {
        if (p[i] == who) {
            return;
        }
    }
    for (i = 0; i < 4; i++) {
        if (p[i] == NOBODY) {
            p[i] = who;
            break;
        }
    }
    for (i = 0; i < ROOMS * 4; i++) {       /* and no longer where he was */
        r = i / 4;
        if (r == room || D_00825410[0][i] != who) {
            continue;
        }
        p = D_00825410[r];
        for (k = 0; k < 4; k++) {
            if (p[k] == who) {
                break;
            }
        }
        for (; k < 3; k++) {
            p[k] = p[k + 1];
        }
        p[k] = NOBODY;
    }
}
#endif

/* ... and out of it. */
#ifdef NON_MATCHING   /* first draft */
void func_008212F0(u8 who, u8 room, s32 set) {
    u8 m[8];
    u8 *p;
    s32 i;
    s32 k;
    s32 r;

    if (who >= 4) {
        return;
    }
    if (set == 0) {
        r = D_00476DD0[who].unk1E2;
        if (r >= ROOMS || who != ME) {
            return;
        }
        m[0] = 4;
        m[1] = 8;
        m[2] = ME;
        m[3] = 4;
        m[4] = 1;
        m[5] = ME;
        m[6] = r;
        m[7] = 0;
        func_00822800(7, m, 0, 4);
        return;
    }
    if (A.first == 0) {
        return;
    }
    p = D_00825410[room];
    for (i = 0; i < 4; i++) {
        if (p[i] == who) {
            for (k = i; k < 3; k++) {
                p[k] = p[k + 1];
            }
            p[k] = NOBODY;
        }
    }
}
#endif

void func_00821400(u8 who, u8 room, s32 set);
#ifdef NON_MATCHING   /* first draft */
void func_00821400(u8 who, u8 room, s32 set) {
    u8 m[8];
    s32 r;

    if (who >= 4 || set != 0) {
        return;
    }
    r = D_00476DD0[who].unk1E2;
    if (r >= ROOMS) {
        return;
    }
    m[0] = 4;
    m[1] = 8;
    m[2] = ME;
    m[3] = 4;
    m[4] = 1;
    m[5] = who;
    m[6] = r;
    m[7] = 0;
    func_00822800(7, m, 0, 4);
}
#endif

/* Does our room belong to player who? */
#ifdef NON_MATCHING   /* first draft */
s32 func_008214A0(u8 who) {
    if (who >= 4) {
        return 0;
    }
    if (D_00306590.unk1C >= ROOMS) {
        return 0;
    }
    return who == D_00825810[D_00306590.unk1C][0];
}
#endif

/* Is he in it? */
s32 func_008214F0(u8 who);
#ifdef NON_MATCHING   /* first draft */
s32 func_008214F0(u8 who) {
    u8 *p;
    s32 i;

    if (who >= 4) {
        return 0;
    }
    if (D_00306590.unk1C >= ROOMS) {
        return 0;
    }
    p = D_00825810[D_00306590.unk1C];
    for (i = 0; i < 4; i++) {
        if (p[i] == who) {
            return 1;
        }
    }
    return 0;
}
#endif

u8 func_00821570(s32 who) {
    return A.here[who];
}

/* Whose a room is; -1 nobody's. */
s32 func_00821590(s32 room) {
    if (room >= ROOMS) {
        return -1;
    }
    if (D_00825810[room][0] == NOBODY) {
        return -1;
    }
    return D_00825810[room][0];
}

#ifdef NON_MATCHING   /* first draft */
void func_008215D0(u8 who) {
    u8 *p;
    s32 i;
    s32 k;
    s32 r;

    if (who >= 4) {
        return;
    }
    r = D_00476DD0[who].unk1E2;
    if (r >= ROOMS) {
        return;
    }
    p = D_00825810[r];
    for (i = 0; i < 4; i++) {
        if (p[i] == who) {
            for (k = i; k < 3; k++) {
                p[k] = p[k + 1];
            }
            p[k] = NOBODY;
        }
    }
}
#endif

/* Asked about a thing: may who have item a (1), he puts it down (2), may he ... slot a (3, 4), ... (5, 6). */
#ifdef NON_MATCHING   /* first draft */
void func_00821670(AqAsk *q, u8 who, s32 check) {
    s32 kind = q->msg[0];
    u8 a = q->msg[4];
    u8 room = q->msg[5];
    u8 num = q->msg[6];
    s32 ours;
    s32 r;

    if (check != 0) {
        ours = 0;
        if (room == (u8)D_00476DD0[ME].unk1E2) {
            ours = func_008214A0(ME);
        }
    } else {
        ours = 1;
    }
    switch (kind) {
    case 1:
        r = 2;
        if (func_00581140(a, who) == 0 && ours != 0) {
            func_005810A0(a, who);
            r = 1;
        }
        func_008206C0(who, r, num);
        break;
    case 2:
        func_005810E0(a, who);
        break;
    case 3:
        r = 2;
        if (func_0067E0F0(a, q->msg[7] << 8) != 0 && ours != 0) {
            r = 1;
        }
        func_008206C0(who, r, num);
        break;
    case 4:
        func_0067E290(a);
        func_008206C0(who, 1, num);
        break;
    case 5:
        r = 2;
        if (func_0067D110(a) != 0 && ours != 0) {
            func_0067D060(a);
            r = 1;
        }
        func_008206C0(who, r, num);
        break;
    case 6:
        func_0067D0C0(a);
        break;
    }
}
#endif

/* Tells console to where our player is. */
#ifdef NON_MATCHING   /* first draft */
void func_00821850(u8 to) {
    u8 m[0x18];
    DrawObjFull *o = &D_00476DD0[ME];

    m[1] = 0x18;
    m[2] = 0;
    m[0] = 2;
    m[3] = 2;
    *(Vec3 *)&m[4] = *(Vec3 *)&FIELD(o, f32, 0x38);
    *(s16 *)&m[0x12] = to;
    *(s16 *)&m[0x10] = o->unk92;
    *(s16 *)&m[0x14] = ME;
    func_00822800(7, m, 0, 1);
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_008218F0(u8 *m) {
    if (*(s16 *)&m[0x12] != ME) {
        return;
    }
    *(Vec3 *)&FIELD(&D_00476DD0[*(s16 *)&m[0x14]], f32, 0x38) = *(Vec3 *)&m[4];
    D_00476DD0[*(s16 *)&m[0x14]].unk92 = *(s16 *)&m[0x10];
    A.asked[*(s16 *)&m[0x14]] = 0;
    FIELD(&D_00476DD0[*(s16 *)&m[0x14]], u8, 1) |= 0x80;
}
#endif

/* How many consoles have said which character they are. */
s32 func_008219A0(void) {
    s32 n = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_00825400[i][0] != NOBODY) {
            n++;
        }
    }
    return n;
}

void func_008219F0(s32 n) {
    Cast *c = &D_002F88B0;
    s32 i;

    for (i = 0; i < n; i++) {
        c->kind[i] = D_00825400[i][0];
        c->dress[i] = D_00825400[i][1];
        c->unk10[i] = D_00825400[i][2];
    }
    for (; i < 4; i++) {
        c->kind[i] = 0;
        c->dress[i] = 0;
        c->unk10[i] = 0;
    }
    c->n = n;
}

#ifdef NON_MATCHING   /* first draft */
void func_00821A80(void) {
    s32 i;

    memset(&A, 0, sizeof(A));
    memset(D_0023C278, 0, 8);
    memset(D_00825810, NOBODY, sizeof(D_00825810));
    memset(D_00825610, NOBODY, sizeof(D_00825610));
    memset(D_00825410, NOBODY, sizeof(D_00825410));
    for (i = 0; i < 4; i++) {
        D_00825CC0[i].at = D_00825A10[i];
        D_00825CC0[i].data = D_00825A10[i];
        D_00825CC0[i].len = 0;
        D_00825CC0[i].to = -1;
    }
}
#endif

/* Sets everything up for a match (server: one of the list for tests, 0 the one the lobby gave). */
void func_00821B50(s32 server);
#ifdef NON_MATCHING   /* first draft */
void func_00821B50(s32 server) {
    char name[0x20];
    s32 i;

    GAME(0xC9) = 0;
    func_001C7F60(D_0023B9B8);
    if (D_0023C270 == 0) {
        func_00822A20();
        D_0023C270 = 1;
    }
    func_00821A80();
    func_001C8770(D_0023B9B8, D_00825F50, sizeof(D_00825F50), 0xC0);
    func_001C87A0(D_0023B9B8, D_00825D50, sizeof(D_00825D50));
    if (server != 0) {
        A.ip[0] = D_0023B9B0[server][0];
        A.ip[1] = D_0023B9B0[server][1];
        A.ip[2] = D_0023B9B0[server][2];
        A.ip[3] = D_0023B9B0[server][3];
        sprintf(name, D_00824800, A.ip[0], A.ip[1], A.ip[2], A.ip[3]);
        func_001C87C0(D_0023B9B8, name);
    } else {
        func_001C87C0(D_0023B9B8, name);
    }
    func_001C87E0(D_0023B9B8, 0xFFFF);
    func_001C8390(D_0023B9B8);
    for (i = 0; i < 10; i++) {
        func_00821CB0(i);
    }
    func_001AA7C0();
    ONLINE(0x3A) = 1;
}
#endif

/* The queues of a kind of message. */
#ifdef NON_MATCHING   /* first draft */
void func_00821CB0(s32 kind) {
    AqList *l;

    if (kind == 0) {
        return;
    }
    l = &D_008B4850[kind - 1];
    l->unk0 = 0;
    l->id = kind;
    l->unk6 = 0;
    l->q[0].first = 0;
    l->q[0].last = 0;
    l->q[0].count = 0;
    l->q[0].max = 0xE6;
    l->q[0].size = D_00824610[kind];
    l->q[0].pool = D_008245B0[kind];
    l->q[1].first = 0;
    l->q[1].last = 0;
    l->q[1].count = 0;
    l->q[1].max = 0xE6;
    l->q[1].size = D_00824610[kind];
    l->q[1].pool = l->q[0].pool + D_008245E0[kind];
}
#endif

/* The counts of bytes, the match's clock, and what has come. */
#define GO_ON() { \
    A.now = func_001AB8E0(); \
    A.outSum += A.out; \
    A.inSum += A.in; \
    A.out = 0; \
    A.in = 0; \
    if ((u32)(A.now - A.since) >= 3600) { \
        A.since = A.now; \
        A.outMinute = A.outSum; \
        A.inMinute = A.inSum; \
        A.outSum = 0; \
        A.inSum = 0; \
    } \
    D_0023C274 = func_001C87F0(D_0023B9B8); \
    A.ms = (u32)D_0023C274; \
    A.tick++; \
    func_001C8430(D_0023B9B8); \
    A.room = func_001C8730(D_0023B9B8); \
    A.sent = 0; \
    A.bytes = 0; \
    func_00822430(); \
}

/* Each frame, before the game's own step. */
void func_00821D60(void);
#ifdef NON_MATCHING   /* first draft */
void func_00821D60(void) {
    s32 bits;
    s32 i;
    s32 n;

    if (func_001AF510() == 0 || ONLINE(0x3A) == 0 || ONLINE(0x12) != 0) {
        return;
    }
    if (SHOWN) {
        func_001B27B0(30, 1, D_00824818, A.outMinute, A.inMinute);
        if (D_0023C26C < A.bytes) {
            D_0023C26C = A.bytes;
        }
        if (A.bytes >= 0x200) {
            func_001B2600(15, 4, 0xFFFF0000, D_00824830, ONLINE(0x12), A.bytes);
        } else {
            func_001B2600(15, 4, -1, D_00824850, ONLINE(0x12), A.bytes, D_0023C26C);
        }
        func_001B2600(38, 3, 0xFFFF0000, D_00824868, D_00825810[D_00306590.unk1C][0], D_00825810[D_00306590.unk1C][1],
                      D_00825810[D_00306590.unk1C][2], D_00825810[D_00306590.unk1C][3]);
        if (A.first != 0) {
            func_001B2600(38, 4, 0xFFFF0000, D_00824868, D_00825610[D_00306590.unk1C][0], D_00825610[D_00306590.unk1C][1],
                          D_00825610[D_00306590.unk1C][2], D_00825610[D_00306590.unk1C][3]);
        }
        bits = A.result;
        for (i = 0, n = 1; i < 8; i++) {
            if (bits & 1) {
                break;
            }
            n++;
            bits >>= 1;
        }
        if (i == 8) {
            n = 0;
        }
        func_001B27B0(35, 5, D_00824878, D_00824580[n]);
        func_001B27B0(35, 6, D_00824880, func_001CAAE0());
    }
    switch (A.state) {
    case 0:
        break;
    case 1:
        func_001C8430(D_0023B9B8);
        break;
    case 2:
        if (A.up != 0) {
            GO_ON()
            if (A.up == 0) {
                break;
            }
        }
        if (ONLINE(0x12) == 0) {
            memcpy(D_00825410, D_00825610, sizeof(D_00825410));
            func_00822600(1);
            func_00822600(0);
            func_00820F40();
        }
        if (D_0048BF60.state != 0 && D_0048BF60.state != 7) {
            func_0064EE00();
            func_0064E9F0();
        }
        break;
    case 3:
        func_00821A80();
        D_0048BF60.unk29 = 1;
        break;
    }
}
#endif

/* ... and once more in a frame that takes longer than one picture. */
void func_00822180(void);
#ifdef NON_MATCHING   /* first draft */
void func_00822180(void) {
    s32 vb;

    if (func_001AF510() == 0 || ONLINE(0x3A) == 0) {
        return;
    }
    vb = func_001AB8E0();
    if (vb == A.vb) {
        return;
    }
    A.vb = vb;
    switch (A.state) {
    case 0:
        break;
    case 1:
        func_001C8430(D_0023B9B8);
        break;
    case 2:
        if (A.up != 0) {
            GO_ON()
        }
        break;
    }
    func_00822760();
}
#endif

void func_00822300(void) {
    func_001C83B0(D_0023B9B8);
    A.state++;
}

/* 1: the match is there: which console we are. */
s32 func_00822330(void);
#ifdef NON_MATCHING   /* first draft */
s32 func_00822330(void) {
    s32 r = 0;

    A.up = func_001C8420(D_0023B9B8);
    if (A.up != 0) {
        A.state++;
        A.me = func_001C86F0(D_0023B9B8);
        A.first = func_001C86E0(D_0023B9B8);
        r = 1;
        A.since = func_001AB8E0();
        ONLINE(0x3B) = 1;
        ME = A.me;
        GAME(0xC9) = 1;
    }
    return r;
}
#endif

/* We are the first now: what we knew is what holds. */
void func_008223D0(void) {
    memcpy(D_00825610, D_00825810, sizeof(D_00825610));
    memcpy(D_00825410, D_00825810, sizeof(D_00825410));
}

s32 func_00822420(AqList *l, u8 which, u32 time) {
    return func_001C7C30(l, which, time);
}

/* Sorts what has come into its queues. */
#ifdef NON_MATCHING   /* first draft */
void func_00822430(void) {
    NetMsg *m;
    s32 id;
    s32 who;

    if ((func_001C86E0(D_0023B9B8) & 0xFF) != 0 && A.first == 0) {
        A.first = 1;
        func_008223D0();
    }
    A.in = 0;
    A.result = func_001C8590(D_0023B9B8);
    switch (A.result) {
    case 1:
        while ((m = func_001C8650(D_0023B9B8)) != NULL) {
            A.in = m->len;
            id = m->id;
            if (id > 0 && id < 10 && func_001C8680(D_0023B9B8, &D_008B4850[id - 1], m->from) == 0) {
                func_001C8690(D_0023B9B8);
                return;
            }
        }
        break;
    case 4:             /* someone has gone */
        who = func_001C8820(D_0023B9B8);
        if (D_0048BF60.state != 7) {
            func_00637ED0(&D_00476DD0[who]);
            func_008215D0(who);
            if (A.here[who] != 0) {
                A.here[who] = 0;
                if ((u8)D_0048BF60.unk62 != 0) {
                    D_0048BF60.unk62--;
                }
            }
            break;
        }
    case 0x40:          /* it is over */
        func_008229F0();
        A.up = 0;
        GAME(0xC9) = -1;
        D_0048BF60.unkA7 = 1;
        D_0023C290 = 1;
        D_0048BF60.unkA6 = 1;
        break;
    case 0x20:
        break;
    }
}
#endif

/* One message of each kind: ask, what is asked; otherwise what happens. */
#ifdef NON_MATCHING   /* first draft */
void func_00822600(s32 ask) {
    AqList *l = D_008B4850;
    AqMsg *m;
    s32 i;
    s32 done;

    if (ask == 1) {
        for (i = 1; i < 10; i++, l++) {
            m = (AqMsg *)func_00822420(l, 0x80, -1);
            if (m != NULL) {
                done = 0;
                if (m->num > 0 && m->num < 10) {
                    func_008205E0(i, m);
                    done = 1;
                }
                if (SHOWN) {
                    func_001B27B0(15, 2, D_00824890, done);
                }
            }
        }
    } else {
        for (i = 1; i < 10; i++, l++) {
            m = (AqMsg *)func_00822420(l, 0, -1);
            if (m != NULL) {
                done = 0;
                if (m->num > 0 && m->num < 10) {
                    func_00820080(i, m->data);
                    done = 1;
                }
                if (SHOWN) {
                    func_001B27B0(15, 1, D_008248B0, done);
                }
            }
        }
    }
}
#endif

/* The frame's messages go out. */
#ifdef NON_MATCHING   /* first draft */
void func_00822760(void) {
    AqPack *p = &D_00825CC0[ME];

    if (A.up != 0 && (A.bytes != 0 || p->len != 0)) {
        func_00820CC0();
        A.out = A.bytes + p->len;
        func_001C8490(D_0023B9B8, 1);
    }
}
#endif

/* A message for the match: kind 1: a question to its first console. */
#ifdef NON_MATCHING   /* first draft */
void func_00822800(s32 to, u8 *m, s32 kind, s32 prio) {
    NetMsgRoom n;

    if (to <= 0 || to >= 10) {
        return;
    }
    if ((u32)(D_00824610[to] - 0x10) < m[1]) {
        func_001B2600(13, 5, 0xFFFF0000, D_008248C0);
        return;
    }
    n.m.prio = prio;
    n.m.len = m[1];
    n.m.time = A.tick;
    n.m.unkA = m[0];
    switch (kind) {
    case 0:
        n.m.id = to;
        n.m.num = n.m.id;
        n.m.from = 0;
        break;
    case 1:
        n.m.id = 7;
        n.m.num = ME + 1;
        n.m.from = 0x80;
        break;
    }
    memcpy(n.m.data, m, n.m.len);
    A.sent++;
    A.bytes += n.m.len + 0x10;
    func_001C7FB0(D_0023B9B8, &n.m);
}
#endif

s32 func_00822940(void);
#ifdef NON_MATCHING   /* first draft */
/* Notes who is there: how many. */
s32 func_00822940(void) {
    s32 n = func_001C8710(D_0023B9B8);
    s32 i;

    for (i = 0; i < n; i++) {
        A.here[i] = 1;
    }
    for (; i < 4; i++) {
        A.here[i] = 0;
    }
    return n;
}
#endif

void func_008229C0(void) {
    func_001C83C0(D_0023B9B8);
    ONLINE(0x3A) = 0;
    ONLINE(0x3B) = 0;
}

void func_008229F0(void) {
    func_001C83D0(D_0023B9B8);
    ONLINE(0x3A) = 0;
    ONLINE(0x3B) = 0;
}

void func_00822A20(void) {
    func_001CCB50(1, 11);
}

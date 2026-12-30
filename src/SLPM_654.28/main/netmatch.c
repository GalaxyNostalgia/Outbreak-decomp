#include "common.h"
#include "netsess.h"
#ifdef PLATFORM_PC
#include "pcport.h"
#endif

/* The online match as the game sees it (NETAQ.BIN): messages of its own go into slots, and at a frame's end into one packet (at the most
   0x200 bytes, the urgent ones first); what comes is taken apart again and kept in lists by their time. Below: which consoles take part
   (the lobby has put it at D_0031F840), and the connection's start. */

typedef struct NetNode {
    struct NetNode *prev;   /* 0x0 */
    struct NetNode *next;   /* 0x4 */
    u32 time;               /* 0x8 */
    u16 num;                /* 0xC */
    u8 unkE;
    u8 from;                /* 0xF: 0x20 in a list */
} NetNode;                  /* the message's bytes follow */

typedef struct {
    NetNode *first;     /* 0x0 */
    NetNode *last;      /* 0x4 */
    u8 count;           /* 0x8 */
    u8 max;             /* 0x9 */
    u8 size;            /* 0xA: of a message, with 8 bytes of its head */
    u8 dirty;           /* 0xB: not in order */
    u8 *pool;           /* 0xC: max of them */
} NetQueue;

typedef struct {
    u8 unk0[8];
    NetQueue q[2];      /* 0x8: the second for those with 0x80 */
} NetQueues;

#define QUEUE(l, which) (((which) & 0x80) != 0 ? &(l)->q[1] : &(l)->q[0])

/* The connection's own start and end. */
typedef struct {
    s8 state;           /* 0x0 */
    u8 on;              /* 0x1 */
    u8 unk2;
    u8 unk3[5];
    s32 unk8;
} NetStart;

extern u8 D_0030A0B0[0x2000];
extern u8 D_0030C0B0[0x2000];
extern u8 D_003183B0[0x2000];
extern u8 D_0031A3B0[0x2000];
extern u8 D_0031C3B0[0x2000];
extern u8 D_0031E3B0[];         /* a NetStart */
extern s8 D_0031E7E0[];         /* what the line does */
extern s32 D_0031E814[];        /* the connection (the lobby's: it goes on with it) */
extern s8 D_0031F840[2];        /* how many consoles, which we are */

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void *func_00107C00(void *d, const void *s, u32 n);     /* memmove */
char *strcpy(char *d, const char *s);
u8 func_001C8830(void);
void func_001C8840(void);
void func_001C8850(s32 sock, u8 me, u8 count);
s32 func_001C8A60(void);
s32 func_001C91C0(s32 len);
s32 func_001C9240(u8 *p, s32 len);
s32 func_001C9AF0(u8 **p, s32 *who);
void func_001C9B80(void);
f32 func_001CC130(void);
void func_001CC1F0(NetBuf *q, void *p, s32 size);
void func_001CC200(NetBuf *q);
s32 func_001CC210(NetBuf *q);
void func_001CC220(NetBuf *q, const void *p, s32 n);
void func_001CC290(NetBuf *q, void *p, s32 n);
void func_001CC310(NetBuf *q);
u8 func_001CC350(NetBuf *q);
s32 func_001CC380(NetBuf *q);
u16 func_001CC3E0(NetBuf *q);

s32 func_001C7A10(NetQueues *l, u8 which);
NetNode *func_001C7A50(NetQueue *q);
void func_001C7CE0(NetQueue *q);
void func_001C7D30(NetNode **a, NetQueue *q);
void func_001C7D60(NetQueue *q, NetNode **a);
void func_001C7DF0(NetNode **a, s32 n);
void func_001C7E20(NetNode **a, s32 lo, s32 hi);
void func_001C7F40(NetNode **a, NetNode **b);
s32 func_001C8140(NetSess *s);
void func_001C8390(NetSess *s);
s32 func_001C83E0(NetSess *s);
void func_001C8540(NetSess *s);
u8 func_001C86F0(NetSess *s);
void func_001CBBC0(NetMatch *m);
void func_001CBC30(NetMatch *m);
void func_001CBD00(NetMatch *m);
void func_001CBD10(NetMatch *m);
void func_001CBD20(NetMatch *m);
s32 func_001CBEA0(NetMatch *m);
s32 func_001CBF00(NetMatch *m, s32 who, NetBuf *q);
s32 func_001CBF40(NetMatch *m, u8 *who, NetBuf *q);
s32 func_001CC0D0(NetMatch *m);
s32 func_001CC0E0(NetMatch *m);
s32 func_001CC0F0(NetMatch *m);
s32 *func_001CC100(NetMatch *m);
void func_001CC110(NetMatch *m, char *name);
f32 func_001CC120(NetMatch *m);
void func_001CC520(void);
void func_001CC550(void);
s32 func_001CC590(void);
void func_001CCA10(s8 state);
s32 func_001CCA20(void);
s32 func_001CCE30(void);

/* Is there room in the list? */
#ifdef NON_MATCHING   /* first draft */
s32 func_001C7A10(NetQueues *l, u8 which) {
    NetQueue *q = QUEUE(l, which);

    return q->count < q->max;
}
#endif

#ifdef NON_MATCHING   /* first draft */
NetNode *func_001C7A50(NetQueue *q) {
    u8 *p = q->pool;
    s32 n = q->max;
    s32 i;

    for (i = 0; i < n; i++) {
        if (!(((NetNode *)p)->from & 0x20)) {
            return (NetNode *)p;
        }
        p += q->size + 8;
    }
    return NULL;
}
#endif

#define PAD4(n) \
    r = (n) % 4; \
    if (r != 0) { \
        n = (n) + (4 - r); \
    }

/* The message at b's place, at the end of its list. 0: no room. */
s32 func_001C7AA0(NetQueues *l, NetBuf *b, u8 which);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C7AA0(NetQueues *l, NetBuf *b, u8 which) {
    NetQueue *q = QUEUE(l, which);
    NetNode *n;
    NetMsgRoom o;
    s32 len;
    s32 r;

    if (func_001C7A10(l, which) == 0) {
        return 0;
    }
    n = func_001C7A50(q);
    if (n == NULL) {
        return 0;
    }
    if (q->count == 0) {
        n->prev = NULL;
        q->first = n;
    } else {
        n->prev = q->last;
        q->last->next = n;
    }
    q->last = n;
    n->next = NULL;
    o.m.id = func_001CC3E0(b);
    o.m.prio = func_001CC350(b);
    o.m.len = func_001CC350(b);
    o.m.time = func_001CC380(b);
    o.m.num = func_001CC3E0(b);
    o.m.unkA = func_001CC350(b) | 0x7F;
    o.m.from = func_001CC350(b);
    len = o.m.len;
    PAD4(len)
    func_001CC290(b, o.m.data, len - 12);
    memcpy(&n->time, &o.m.time, q->size);
    n->from |= 0x20;
    q->count++;
    q->dirty = 1;
    return 1;
}
#endif

/* Takes the earliest message out, if its time is t or before. */
void *func_001C7C30(NetQueues *l, u8 which, u32 t);
#ifdef NON_MATCHING   /* first draft */
void *func_001C7C30(NetQueues *l, u8 which, u32 t) {
    NetQueue *q = QUEUE(l, which);
    NetNode *n;

    if (q->count == 0) {
        return NULL;
    }
    if (q->dirty != 0) {
        func_001C7CE0(q);
        q->dirty = 0;
    }
    n = q->first;
    if (t < n->time) {
        return NULL;
    }
    q->first = n->next;
    n->prev = NULL;
    n->next = NULL;
    n->from &= ~0x20;
    q->count--;
    return &n->time;
}
#endif

/* Puts the list in the order of time. */
void func_001C7CE0(NetQueue *q) {
    NetNode *a[0x100];

    func_001C7D30(a, q);
    func_001C7DF0(a, q->count);
    func_001C7D60(q, a);
}

#ifdef NON_MATCHING   /* first draft */
void func_001C7D30(NetNode **a, NetQueue *q) {
    NetNode *n;
    s32 i = 0;

    for (n = q->first; n != NULL; n = n->next) {
        a[i++] = n;
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_001C7D60(NetQueue *q, NetNode **a) {
    s32 i;

    q->first = a[0];
    q->last = a[q->count - 1];
    for (i = 0; i < q->count; i++) {
        a[i]->prev = i - 1 < 0 ? NULL : a[i - 1];
        a[i]->next = i + 1 < q->count ? a[i + 1] : NULL;
    }
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_001C7DF0(NetNode **a, s32 n) {
    if (n >= 2) {
        func_001C7E20(a, 0, n - 1);
    }
}
#endif

/* Quicksort. */
#ifdef NON_MATCHING   /* first draft */
void func_001C7E20(NetNode **a, s32 lo, s32 hi) {
    s32 i = lo;
    s32 k = hi;
    u32 t = a[(lo + hi) / 2]->time;

    for (;;) {
        while (a[i]->time < t) {
            i++;
        }
        while (t < a[k]->time) {
            k--;
        }
        if (i >= k) {
            break;
        }
        func_001C7F40(&a[i], &a[k]);
        i++;
        k--;
    }
    if (lo < i - 1) {
        func_001C7E20(a, lo, i - 1);
    }
    if (k + 1 < hi) {
        func_001C7E20(a, k + 1, hi);
    }
}
#endif

void func_001C7F40(NetNode **a, NetNode **b) {
    NetNode *t = *a;

    *a = *b;
    *b = t;
}

void func_001C7F60(NetSess *s) {
    s->unk1CC = 0;
    func_001CC1F0(&s->in, D_0030C0B0, sizeof(D_0030C0B0));
    func_001CC1F0(&s->out, D_0030A0B0, sizeof(D_0030A0B0));
    func_001CBBC0(&s->m);
}

/* A message for this frame's packet. 0: no room. */
s32 func_001C7FB0(NetSess *s, NetMsg *m);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C7FB0(NetSess *s, NetMsg *m) {
    NetMsg *d = (NetMsg *)s->next;
    s32 len;
    s32 r;
    u8 me;
    u8 kind;

    if (m == NULL) {
        return 0;
    }
    if (m->id == 0 || m->len == 0 || m->num == 0) {
        return 0;
    }
    if (s->pool + s->poolSize < (u8 *)d + s->slot) {
        return 0;
    }
    if (s->slot - 12 < m->len) {
        return 0;
    }
    memcpy(d->data, m->data, m->len);
    d->id = m->id;
    d->prio = m->prio;
    d->len = m->len + 12;
    d->time = m->time;
    d->num = m->num;
    d->unkA = m->unkA;
    kind = m->from & 0xE0;
    me = func_001C86F0(s);
    d->from = kind | (me == 0xFF ? 0 : me & 0x1F);
    s->next += s->slot;
    len = d->len;
    PAD4(len)
    s->bytes += len;
    s->count++;
    return 1;
}
#endif

/* The messages into the packet: all, or as many as go in, the most urgent first; of the rest only those that must not get lost (4)
   wait for the next. */
#ifdef NON_MATCHING   /* first draft */
s32 func_001C8140(NetSess *s) {
    u8 *p;
    u8 *wait = NULL;
    s32 waiting = 0;
    s32 used = 0;
    s32 prio;
    s32 len;
    s32 r;

    memset(s->pack, 0, s->packSize);
    if (s->count == 0) {
        return 0;
    }
    if ((u32)s->bytes <= s->packSize) {
        for (p = s->pool; p < s->next; p += s->slot) {
            len = ((NetMsg *)p)->len;
            PAD4(len)
            memcpy(s->packEnd, p, len);
            s->packEnd += len;
        }
        s->bytes = 0;
        s->count = 0;
    } else {
        for (prio = 4; prio > 0; prio--) {
            for (p = s->pool; p <= s->next; p += s->slot) {
                if ((((NetMsg *)p)->prio & 0xF) != prio) {
                    continue;
                }
                len = ((NetMsg *)p)->len;
                PAD4(len)
                if ((u32)(used + len) <= s->packSize) {
                    memcpy(s->packEnd, p, len);
                    ((NetMsg *)p)->prio = 0;
                    used += len;
                    s->packEnd += len;
                    s->bytes -= len;
                    s->count--;
                } else if (prio >= 4) {
                    if (waiting == 0) {
                        wait = p;
                        waiting++;
                    }
                } else {
                    ((NetMsg *)p)->prio = 0;
                }
            }
        }
    }
    if (wait != NULL) {
        p = s->pool;
        for (; wait < s->next; wait += s->slot) {
            if ((((NetMsg *)wait)->prio & 0xF) >= 4) {
                memcpy(p, wait, s->slot);
                ((NetMsg *)wait)->prio = 0;
                p += s->slot;
            }
        }
        s->next = p;
    } else {
        s->next = NULL;
    }
    return 1;
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_001C8390(NetSess *s) {
    if (s->next == NULL) {
        s->next = s->pool;
    }
    s->packEnd = s->pack;
}
#endif

void func_001C83B0(NetSess *s) {
    func_001CBC30(&s->m);
}

void func_001C83C0(NetSess *s) {
    func_001CBD00(&s->m);
}

void func_001C83D0(NetSess *s) {
    func_001CBD10(&s->m);
}

/* Is the match there? */
#ifdef NON_MATCHING   /* first draft */
s32 func_001C83E0(NetSess *s) {
    if (func_001CC0D0(&s->m) == 3) {
        return 1;
    }
    return 0;
}
#endif

s32 func_001C8420(NetSess *s) {
    return func_001C83E0(s);
}

s32 func_001C8430(NetSess *s);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C8430(NetSess *s) {
    func_001CBD20(&s->m);
    s->ticks++;
    if (func_001CC0D0(&s->m) == 3) {
        return 1;
    }
    return 0;
}
#endif

/* The packet goes, if it can (now 0: it is only made). */
s32 func_001C8490(NetSess *s, u8 now) {
    s32 r = 0;

    if (now == 0) {
        if (func_001C8140(s) != 0) {
            func_001C8540(s);
            func_001C8390(s);
            r = 1;
        }
    } else if ((u8)func_001CBEA0(&s->m) < 2) {
        s->ticks = 0;
        if (func_001C8140(s) != 0) {
            func_001C8540(s);
            func_001CBF00(&s->m, 0, &s->out);
            func_001C8390(s);
            r = 1;
        }
    }
    return r;
}

#ifdef NON_MATCHING   /* first draft */
void func_001C8540(NetSess *s) {
    u8 *p = s->pack;

    func_001CC200(&s->out);
    func_001CC220(&s->out, p, s->packEnd - s->pack);
}
#endif

/* What there is: 1 messages, 4 someone has gone, 0x80 messages still, 0x40 it is over. */
s32 func_001C8590(NetSess *s) {
    u8 who;
    s32 r = 0;

    switch (func_001CBF40(&s->m, &who, &s->in)) {
    case 0x20:
        r = 0x40;
        break;
    case 1:
        r = 1;
        break;
    case 4:
        r = 4;
        s->left = who;
        break;
    }
    if (r == 0 && func_001CC210(&s->in) != 0) {
        r = 0x80;
    }
    if (s->ticks > s->maxTicks) {
        s->ticks = 0;
        r = 0x40;
    }
    return r;
}

/* The next message that came. */
u8 *func_001C8650(NetSess *s) {
    if (s->in.pos < s->in.len) {
        return s->in.data + s->in.pos;
    }
    return NULL;
}

s32 func_001C8680(NetSess *s, NetQueues *l, u8 which) {
    return func_001C7AA0(l, &s->in, which);
}

void func_001C8690(NetSess *s) {
    s32 n = func_001CC210(&s->in);

    func_00107C00(s->in.data, s->in.data + s->in.pos, n);
    func_001CC310(&s->in);
    s->in.len = n;
}

s32 func_001C86E0(NetSess *s) {
    return func_001CC0E0(&s->m);
}

u8 func_001C86F0(NetSess *s) {
    return func_001CC0F0(&s->m);
}

u8 func_001C8710(NetSess *s) {
    return *func_001CC100(&s->m);
}

/* How much of the slots is free, in fifths. */
u8 func_001C8730(NetSess *s) {
    return (s->pool + s->poolSize - s->next) * 5 / s->poolSize;
}

void func_001C8770(NetSess *s, u8 *p, u16 size, u8 slot) {
    s->pool = p;
    s->next = p;
    s->poolSize = size;
    s->slot = slot;
    memset(s->pool, 0, s->poolSize);
}

void func_001C87A0(NetSess *s, u8 *p, u16 size) {
    s->pack = p;
    s->packEnd = p;
    s->packSize = size;
    memset(s->pack, 0, s->packSize);
}

void func_001C87C0(NetSess *s, char *name) {
    if (name != NULL) {
        func_001CC110(&s->m, name);
    }
}

void func_001C87E0(NetSess *s, u16 max) {
    s->maxTicks = max;
    s->ticks = 0;
}

/* The match's age in ms. */
f32 func_001C87F0(NetSess *s) {
    return 1000.0f * func_001CC120(&s->m);
}

u8 func_001C8820(NetSess *s) {
    return s->left;
}

void func_001CBBC0(NetMatch *m) {
    F2_ONLY(F2_func_001CC130();)
    func_001CC1F0(&m->buf[0], D_0031C3B0, 0x2000);
    func_001CC1F0(&m->buf[1], D_0031A3B0, 0x2000);
    func_001CC1F0(&m->buf[2], D_003183B0, 0x2000);
    m->state = 0;
    m->me = -1;
    m->name[0] = 0;
    m->unk17C = 0;
}

#define BEGIN(m) { \
    m->n = D_0031F840[0]; \
    m->me = D_0031F840[1]; \
    for (i = 0; i < D_0031F840[0]; i++) { \
        m->ids[i] = i; \
    } \
    m->first = D_0031F840[1] == 0; \
    m->start = func_001CC130(); \
    m->time = 0.0f; \
    func_001C8850(D_0031E814[0], D_0031F840[1], D_0031F840[0]); \
    func_001C8840(); \
    m->state = 3; \
}

#ifdef NON_MATCHING   /* first draft */
void func_001CBC30(NetMatch *m) {
    s32 i;

    m->start = func_001CC130();
    m->time = func_001CC130();
    m->dt = func_001CC130();
    func_001CC520();
    BEGIN(m)
}
#endif

void func_001CBD00(NetMatch *m) {
}

void func_001CBD10(NetMatch *m) {
    func_001CC550();
}

F2_ONLY(void func_001CAB10(s32 n);)

/* Each frame. */
#ifdef NON_MATCHING   /* first draft */
void func_001CBD20(NetMatch *m) {
    s32 i;
    f32 t;

    t = func_001CC130() - m->start;
    m->dt = t - m->time;
    m->time = t;
    switch (func_001CC590()) {
    case 2:
        switch (m->state) {
        case 1:
            m->state = 2;
            break;
        case 2:
            switch (func_001CCE30()) {
            case 3:
                BEGIN(m)
                break;
            case 4:
                m->state = 5;
                break;
            }
            break;
        case 3:
            if (func_001C8A60() != 0) {
                m->state = 5;
                F2_ONLY(func_001CAB10(5);)
            }
            break;
        case 4:
        case 5:
            break;
        }
        break;
    case 4:
        m->state = 5;
        break;
    }
}
#endif

/* 1: a packet can go, 3 not. */
#ifdef NON_MATCHING   /* first draft */
s32 func_001CBEA0(NetMatch *m) {
    if (m->state == 3 && func_001C8830() != 1 && func_001C91C0(700) != 0) {
        return 1;
    }
    return 3;
}
#endif

s32 func_001CBF00(NetMatch *m, s32 who, NetBuf *q) {
    if (m->state != 3) {
        return 0;
    }
    func_001C9240(q->data, q->len);
    return 1;
}

/* One packet of someone's (us too): 1, its messages in q; 4 someone has gone; 0x20 the match is over. */
#ifdef NON_MATCHING   /* first draft */
s32 func_001CBF40(NetMatch *m, u8 *who, NetBuf *q) {
    u8 *p;
    s32 from;
    s32 n;
    s32 i;
    s32 k;
    s32 r = 0;

    if (m->state != 3) {
        return m->state == 5 ? 0x20 : 0;
    }
    n = func_001C9AF0(&p, &from);
    if (n != 0) {
        if (from == 0xF) {
            switch (p[0]) {
            case 1:
                *who = p[1];
                for (i = 0; i < m->n; i++) {
                    if (m->ids[i] == *who) {
                        break;
                    }
                }
                for (k = i + 1; k < m->n; k++, i++) {
                    m->ids[i] = m->ids[k];
                }
                m->n--;
                m->first = m->ids[0] == m->me;
                r = 4;
                break;
            }
        } else {
            if (q->len - q->pos == 0) {
                func_001CC200(q);
            }
            *who = from;
            func_001CC220(q, p, n);
            r = 1;
        }
        func_001C9B80();
    }
    return r;
}
#endif

s32 func_001CC0D0(NetMatch *m) {
    return m->state;
}

s32 func_001CC0E0(NetMatch *m) {
    return m->first;
}

s32 func_001CC0F0(NetMatch *m) {
    return m->me;
}

s32 *func_001CC100(NetMatch *m) {
    return &m->n;
}

void func_001CC110(NetMatch *m, char *name) {
    strcpy(m->name, name);
}

f32 func_001CC120(NetMatch *m) {
    return m->time;
}

#define START ((NetStart *)D_0031E3B0)

#ifdef NON_MATCHING   /* first draft */
void func_001CC520(void) {
    START->unk2 = 1;
    START->on = 1;
    START->unk8 = -1;
    START->state = 2;
    func_001CCA10(2);
}
#endif

#ifdef NON_MATCHING   /* first draft */
void func_001CC550(void) {
    if (START->on != 0) {
        START->on = 0;
        START->state = 5;
        func_001CCA10(5);
    }
}
#endif

/* What the line does: 2 up, 4 down. */
s32 func_001CC590(void) {
    if (START->on == 0) {
        return -1;
    }
    START->state = func_001CCA20();
    return (u8)START->state;
}

void func_001CCA10(s8 state) {
    D_0031E7E0[0] = state;
}

s32 func_001CCE30(void) {
    return 1;
}

/* The line itself. On a PS2 this starts the I/O processor's drivers, dials or asks for an address, watches the plug and shuts all down
   again; the PC's system has done that long ago. */
#ifdef PLATFORM_PC
s32 func_001CCA20(void) {
    switch (D_0031E7E0[0]) {
    case 0:             /* to be started */
    case 1:
        D_0031E7E0[0] = 2;
        break;
    case 3:             /* to be shut down */
        D_0031E7E0[0] = 5;
        break;
    }
    return D_0031E7E0[0];
}

void func_001CCB50(s32 a, s32 b) {
}

s32 func_001CB3E0(void) {
    return 0;
}
#endif

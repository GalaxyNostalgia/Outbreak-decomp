#include "common.h"

/* The line to the network, above the TCP wrapper (avetcp.c): which kind of device it goes through, whether it is up, its addresses, and
   connections by number. A device's kind: 1 a modem, 2 a modem of another make, 3 a network card. Errors are negative. The results are the wrapper's, in Capcom's own numbers. */

typedef struct {
    s32 ip;             /* 0x00 */
    s32 mask;           /* 0x04 */
    s16 state;          /* 0x08: 4 up */
    s16 unkA;
    s32 unkC;
    s16 unk10;
    s16 why;            /* 0x12 */
    s32 unk14[2];
    s32 unk1C;
    s32 unk20;
    s32 dns[2];         /* 0x24 */
} AveInfo;              /* 0x2C (avetcp.c copies it as floats) */

typedef struct {
    s32 mask;           /* 0x00 */
    s32 ip;             /* 0x04 */
    s32 unk8;
    s16 state;          /* 0x0C */
    s16 unkE;
    s16 why;            /* 0x10 */
} NetLine;

typedef struct {
    s32 mask;           /* 0x00 */
    s32 ip;
    s32 dns[2];         /* 0x08 */
    s32 unk10;
    s32 unk14;
} NetAddrs;

typedef struct {
    s32 addr;
    u16 port;
    u16 own;
} NetDest;

typedef struct {
    s16 state;          /* 0x0 */
    s16 unk2;
    u16 space;          /* 0x4 */
    u16 waiting;        /* 0x6 */
} NetConnState;

typedef struct {
    s16 kind;           /* 0x0: how it dials */
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} DialWay;

typedef struct {
    s16 unk0;
    s16 login;          /* 0x2: 1 with the string below */
    char *str;          /* 0x4 */
} DialLogin;

typedef struct {
    DialWay *way;       /* 0x00 */
    DialLogin *login;   /* 0x04 */
    s16 *proto;         /* 0x08 */
    char *str[5];       /* 0x0C */
} DialSet;

typedef struct {
    DialSet *set;       /* 0x0 */
    s16 unk4;
    s8 unk6;
    s8 unk7;
} DialUp;

typedef struct {
    u8 kind;            /* 0x00 */
    u8 unk1;
    s16 unk2;
    char *str[6];       /* 0x04 */
    s16 unk1C[5];
    u8 unk26;
    u8 unk27;
} AveDial;              /* how to connect (PPP) */

extern s8 D_00309480[];         /* 1: D_00309488 is known */
extern s32 D_00309488[];
extern s32 D_00309490[];        /* 1 the device is on, 2 dialling or connecting, 3 up, 4 ended, 5 hung up */
extern s32 D_00309498[];        /* 1: nobody asks for the line's state */
extern s32 D_003094A0[];        /* 0 all is well, 1 the device fails, 2 the line went down */
extern s8 D_003094A8[];         /* what has been started (8 to E): the device, modem, card, up, names, ..., DHCP */
extern s8 D_003094A9[];
extern s8 D_003094AA[];
extern s8 D_003094AB[];
extern s8 D_003094AC[];
extern s8 D_003094AD[];
extern s8 D_003094AE[];
extern s8 D_003094B0[];
extern char D_003094C0[0x100];  /* the modem's strings */
extern char D_003095C0[0x100];
extern char D_002184A0[];
extern char D_002185A0[];

char *strcat(char *d, const char *s);
s32 sprintf(char *d, const char *f, ...);

s32 func_001C3BD0(void);
s32 func_001C3CA0(void);
s16 func_001C3E60(void);
s16 func_001C3EB0(s32 a, s32 b);
s16 func_001C3F10(void);
s16 func_001C3F50(s32 a, s32 b, s32 c);
s16 func_001C3FC0(void);
s16 func_001C4000(s16 a, s16 b, s16 len, void *p);
s16 func_001C4090(s16 a, s16 b, s16 len, void *p);
s16 func_001C4160(s32 a, s16 b, s16 c);
s16 func_001C41D0(s16 sock);
s16 func_001C4220(s16 sock);
s16 func_001C4270(s16 sock, u16 *a, u16 *b, u16 *c);
s16 func_001C4320(s16 sock, u8 *p, s16 len);
s16 func_001C4490(s16 sock, u8 *p, s16 len);
s16 func_001C45B0(s16 sock);
s16 func_001C4600(s32 a, s32 b);
s16 func_001C4660(s32 a, s32 b);
s16 func_001C46C0(void);
s16 func_001C4700(void);
s16 func_001C4740(AveDial *c);
s16 func_001C4850(void);
s16 func_001C4890(AveInfo *p);
s16 func_001C4960(s32 *a);
s16 func_001C49E0(s16 a, s16 len, void *p);
s16 func_001C4A60(void);
s16 func_001C4AA0(void);
s16 func_001C4AE0(s16 a);
s16 func_001C4B40(void);
s16 func_001C4B80(void);
s16 func_001C4BC0(void);
s16 func_001C4C00(void);
s16 func_001C4C40(char *name, s32 *a, s32 *b);
s16 func_001C4CF0(s32 *a);
s16 func_001C4D70(s32 a, s32 b);
s16 func_001C4DD0(s32 *a, s32 *b, s32 *c);
s16 func_001C4E70(void);
s16 func_001C4EB0(s32 a, s32 b);
s16 func_001C4F10(char *name, s32 a, s32 b);
s16 func_001C4FB0(void);
s16 func_001C4FF0(char *name);
s16 func_001C5050(s16 id);
s16 func_001C50A0(s16 a, s32 *b);
s16 func_001C5120(s32 *a);
s16 func_001C5190(s32 a, s32 *x, s32 *y, s32 *z);
s16 func_001C5220(s32 a);
s16 func_001C5270(s32 a, s32 len, void *p);

s32 func_001C6220(NetLine *p);
s32 func_001C67A0(void);
s32 func_001C6890(s32 *a);
void func_001C6970(void);

s32 func_001C5320(void) {
    D_00309480[0] = 0;
    D_00309488[0] = 0;
    D_00309490[0] = 0;
    D_00309498[0] = 0;
    func_001C3BD0();
    return 0;
}

s32 func_001C5360(void) {
    D_00309480[0] = 0;
    D_00309488[0] = 0;
    D_00309490[0] = 0;
    D_00309498[0] = 0;
    func_001C3CA0();
    return 0;
}

/* (An error of the wrapper's in this layer's numbers: the same.) */
s32 func_001C53A0(s32 r) {
    return r;
}

/* 1: the wrapper has no call on its way. */
s32 func_001C53B0(void) {
    return func_001C3E60();
}

s32 func_001C53E0(void) {
    return D_00309490[0];
}

/* Whether the line's state is asked for from now on. */
void func_001C5410(s32 on);
#ifdef NON_MATCHING   /* first draft */
void func_001C5410(s32 on) {
    D_00309498[0] = on == 0;
}
#endif

/* Each frame while the line is meant to be up: is it still? 0 yes. (kind 1: a modem, is it still there) */
s32 func_001C5430(s32 kind, s32 up);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5430(s32 kind, s32 up) {
    NetLine l;
    s32 a;

    if (D_003094A0[0] != 0) {
        return D_003094A0[0];
    }
    if (D_00309498[0] != 0) {
        return D_003094A0[0];
    }
    if (func_001C53B0() == 0) {
        return D_003094A0[0];
    }
    switch (kind) {
    case 1:
        if (up != 0 && func_001C67A0() < 0) {
            D_003094A0[0] = 1;
            break;
        }
        switch (func_001C6890(&a)) {
        case 0:
            break;
        case 1:
            D_003094A0[0] = 2;
            break;
        }
        break;
    case 2:
    case 3:
        if (func_001C6220(&l) < 0) {
            D_003094A0[0] = 1;
        } else if (l.state != 4) {
            D_003094A0[0] = 2;
        }
        break;
    }
    return D_003094A0[0];
}
#endif

s32 func_001C5570(void) {
    return D_003094A0[0];
}

/* Starts the I/O processor's side for a device. */
s32 func_001C5580(s32 kind, s32 make);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5580(s32 kind, s32 make) {
    s32 r;

    switch (kind) {
    case 2:
    case 3:
        switch (make) {
        case 5:
            r = func_001C3EB0(0, 1);
            break;
        default:
            r = func_001C3EB0(0, 4);
            break;
        }
        break;
    case 1:
        switch (make) {
        case 1:
        case 6:
            r = func_001C3EB0(1, 5);
            break;
        default:
            r = func_001C3EB0(0, 2);
            break;
        }
        break;
    }
    D_003094A8[0] = 1;
    D_00309490[0] = 1;
    func_001C6970();
    return r;
}
#endif

/* Connects: the connection's number. */
s32 func_001C5680(NetDest *to);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5680(NetDest *to) {
    return func_001C53A0(func_001C4160(to->addr, to->port, to->own));
}
#endif

/* A connection's two options (0x2008, 0x2001). */
s32 func_001C56C0(s32 sock, s32 *v);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C56C0(s32 sock, s32 *v) {
    s32 r = func_001C53A0(func_001C4090(sock, 0x2008, 4, &v[0]));

    if (r < 0) {
        return r;
    }
    return func_001C53A0(func_001C4090(sock, 0x2001, 4, &v[1]));
}
#endif

s32 func_001C5750(s32 sock, s32 *v);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5750(s32 sock, s32 *v) {
    s32 r = func_001C53A0(func_001C4000(sock, 0x2008, 4, &v[0]));

    if (r < 0) {
        return r;
    }
    return func_001C53A0(func_001C4000(sock, 0x2001, 4, &v[1]));
}
#endif

/* A connection's state (4 up, 0xB gone), room to send and bytes waiting. */
s32 func_001C57E0(s32 sock, NetConnState *s);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C57E0(s32 sock, NetConnState *s) {
    s32 r = func_001C53A0(func_001C4270(sock, (u16 *)&s->state, &s->space, &s->waiting));

    if (r < 0) {
        return r;
    }
    switch (s->state) {
    case 0:
        s->state = 0;
        break;
    case 1:
        s->state = 1;
        break;
    case 2:
        s->state = 2;
        break;
    case 3:
        s->state = 3;
        break;
    case 4:
        s->state = 4;
        break;
    case 5:
        s->state = 5;
        break;
    case 6:
        s->state = 6;
        break;
    default:
        s->state = 7;
        break;
    case 8:
        s->state = 8;
        break;
    case 9:
        s->state = 9;
        break;
    case 10:
        s->state = 10;
        break;
    case -1:
        s->state = 11;
        break;
    }
    return r;
}
#endif

s32 func_001C5910(s32 sock, u8 *p, s16 len) {
    return func_001C53A0(func_001C4490(sock, p, len));
}

/* Sends: how much was. */
s32 func_001C5940(s32 sock, u8 *p, s16 len);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5940(s32 sock, u8 *p, s16 len) {
    s32 r = func_001C53A0(func_001C4320(sock, p, len));

    if (r < 0) {
        return r;
    }
    if (r == 0) {
        r = (s16)len;
    }
    return r;
}
#endif

/* Ends a connection at once. */
s32 func_001C59A0(s32 *sock);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C59A0(s32 *sock) {
    s32 r = 0;

    if (*sock >= 0) {
        r = func_001C41D0(*sock);
        *sock = -1;
        r = func_001C53A0(r);
    } else {
        *sock = -1;
    }
    return r;
}
#endif

s32 func_001C5A00(s32 sock) {
    return func_001C53A0(func_001C4220(sock));
}

s32 func_001C5A30(s32 *sock);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5A30(s32 *sock) {
    s32 r = 0;

    if (*sock >= 0) {
        r = func_001C45B0(*sock);
        *sock = -1;
        r = func_001C53A0(r);
    } else {
        *sock = -1;
    }
    return r;
}
#endif

/* Ends the I/O processor's side. */
s32 func_001C5A90(void) {
    s32 r = func_001C3F10();

    D_003094A8[0] = 0;
    D_00309490[0] = 0;
    D_003094A0[0] = 0;
    return r;
}

/* -1 (and -0x21) is an error, whatever else the wrapper says goes on. */
#define ONE_ERROR(r) \
    switch (r) { \
    case -0x21: \
    case -1: \
        r = -1; \
        break; \
    }

/* Name servers. */
s32 func_001C5AD0(char *name, s32 a, s32 b);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5AD0(char *name, s32 a, s32 b) {
    s32 r = func_001C4F10(name, a, b);

    ONE_ERROR(r)
    D_003094AC[0] = 1;
    return r;
}
#endif

s32 func_001C5B30(void);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5B30(void) {
    s32 r = func_001C4FB0();

    ONE_ERROR(r)
    D_003094AC[0] = 0;
    return r;
}
#endif

/* Looks a name up: the question's number, its end, its answer (-3: not yet). */
s32 func_001C5B90(char *name);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5B90(char *name) {
    s32 r = func_001C4FF0(name);

    ONE_ERROR(r)
    return r;
}
#endif

s32 func_001C5BE0(s32 id);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5BE0(s32 id) {
    s32 r = func_001C5050(id);

    ONE_ERROR(r)
    return r;
}
#endif

s32 func_001C5C30(s32 id, s32 *addr);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5C30(s32 id, s32 *addr) {
    s32 r = func_001C50A0(id, addr);

    switch (r) {
    case -0x21:
        r = -1;
        break;
    case -1:
        r = -1;
        break;
    case -6:
        r = -2;
        break;
    case -2:
        r = -3;
        break;
    }
    return r;
}
#endif

s32 func_001C5CB0(void) {
    s32 r = func_001C46C0();

    D_003094A9[0] = 1;
    return r;
}

s32 func_001C5CE0(void *p) {
    return func_001C49E0(1, 4, p);
}

/* The line's addresses. */
s32 func_001C5D10(NetAddrs *p);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5D10(NetAddrs *p) {
    AveInfo i;
    s32 r = func_001C4890(&i);

    if (r < 0) {
        return r;
    }
    p->mask = i.mask;
    p->ip = i.ip;
    p->dns[0] = i.dns[0];
    p->dns[1] = i.dns[1];
    p->unk10 = i.unk1C;
    p->unk14 = i.unk20;
    return r;
}
#endif

/* The strings that set a modem up, by its make. */
s32 func_001C5D90(s32 kind, s32 make, s32 a, s32 b, char **p);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5D90(s32 kind, s32 make, s32 a, s32 b, char **p) {
    switch (kind) {
    case 3:
        break;
    case 2:
        D_003095C0[0] = 0;
        switch (make) {
        case 2:
        case 5:
            strcat(D_003095C0, D_002184A0);
            break;
        case 4:
            strcat(D_003095C0, D_002185A0);
            break;
        default:
            sprintf(D_003095C0, "send \"error!\\r\"\nwait \"OK\\r\\n\",3\n");
            break;
        }
        D_003094C0[0] = 0;
        p[0] = D_003095C0;
        p[1] = D_003094C0;
        break;
    case 1:
        D_003095C0[0] = 0;
        D_003094C0[0] = 0;
        p[0] = D_003095C0;
        p[1] = D_003094C0;
        break;
    }
    return 0;
}
#endif

s32 func_001C5EC0(void) {
    s32 a;

    if (func_001C4960(&a) == 1) {
        return a;
    }
    return -1;
}

/* Dials. */
s32 func_001C5F00(DialUp *u);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C5F00(DialUp *u) {
    AveDial d;
    char none[4];
    s32 r;

    none[0] = 0;
    d.kind = 1;
    d.unk26 = u->unk6;
    d.unk1 = u->unk7;
    d.str[0] = u->set->str[0];
    d.str[1] = u->set->str[1];
    d.str[2] = u->set->str[2];
    d.str[3] = u->set->str[3];
    d.str[4] = u->set->str[4];
    d.str[5] = u->set->login->str;
    if (d.str[5] == NULL) {
        d.str[5] = none;
    }
    switch (u->set->way->kind) {
    default:
        d.unk1C[0] = 6;
        break;
    case 4:
        d.unk1C[0] = 5;
        break;
    case 3:
        d.unk1C[0] = 4;
        break;
    case 2:
        d.unk1C[0] = 3;
        break;
    case 1:
        d.unk1C[0] = 2;
        break;
    case 0:
        d.unk1C[0] = 0;
        break;
    }
    switch (u->set->way->unk2) {
    case 1:
        d.unk1C[1] = 1;
        break;
    default:
        d.unk1C[1] = 0;
        break;
    }
    switch (u->set->way->unk4) {
    case 2:
    default:
        d.unk1C[2] = 2;
        break;
    case 1:
        d.unk1C[2] = 1;
        break;
    case 0:
        d.unk1C[2] = 0;
        break;
    }
    switch (u->set->way->unk6) {
    case 1:
    default:
        d.unk1C[3] = 3;
        break;
    case 0:
        d.unk1C[3] = 2;
        break;
    }
    switch (u->set->way->unk8) {
    case 1:
    default:
        d.unk1C[4] = 1;
        break;
    case 2:
        d.unk1C[4] = 2;
        break;
    case 0:
        d.unk1C[4] = 0;
        break;
    }
    switch (u->set->login->unk0) {
    case 1:
        d.unk2 = 1;
        break;
    default:
        d.unk2 = 0;
        break;
    }
    if (u->set->login->login != 1) {
        d.str[5][0] = 0;
    }
    switch (*u->set->proto) {
    case 0:
        d.unk27 = 0;
        break;
    case 1:
        d.unk27 = 1;
        break;
    case 2:
        d.unk27 = 2;
        break;
    case 3:
        d.unk27 = 4;
        break;
    }
    r = func_001C4740(&d);
    D_00309490[0] = 2;
    return r;
}
#endif

/* The line is up. */
s32 func_001C61D0(void) {
    D_003094A0[0] = 0;
    D_00309490[0] = 3;
    D_003094AB[0] = 1;
    return 0;
}

s32 func_001C6200(void) {
    D_003094AB[0] = 0;
    D_00309490[0] = 4;
    return 0;
}

/* The line's state. */
#ifdef NON_MATCHING   /* first draft */
s32 func_001C6220(NetLine *p) {
    AveInfo i;
    s32 r = func_001C4890(&i);

    if (r < 0) {
        return r;
    }
    p->ip = i.ip;
    p->mask = i.mask;
    switch (i.state) {
    case 0:
        p->state = 0;
        break;
    case 1:
        p->state = 1;
        break;
    case 2:
        p->state = 2;
        break;
    case 3:
        p->state = 3;
        break;
    case 4:
        p->state = 4;
        break;
    case 5:
        p->state = 5;
        break;
    case 6:
        p->state = 6;
        break;
    case 7:
        p->state = 7;
        break;
    default:
        p->state = 8;
        break;
    case 9:
        p->state = 9;
        break;
    }
    p->unk8 = i.unkC;
    p->unkE = i.unk10;
    switch (i.why) {
    case 0:
        p->why = 0;
        break;
    case 1:
        p->why = 1;
        break;
    case 2:
        p->why = 2;
        break;
    case 3:
        p->why = 3;
        break;
    case 4:
        p->why = 4;
        break;
    case 5:
        p->why = 5;
        break;
    case 6:
        p->why = 6;
        break;
    case 7:
        p->why = 7;
        break;
    case 8:
        p->why = 8;
        break;
    case 9:
        p->why = 9;
        break;
    case 10:
        p->why = 10;
        break;
    default:
        p->why = 11;
        break;
    case 12:
        p->why = 12;
        break;
    case 13:
        p->why = 13;
        break;
    }
    return r;
}
#endif

s32 func_001C6430(void) {
    s32 r = func_001C4850();

    D_00309490[0] = 5;
    return r;
}

s32 func_001C6460(void) {
    s32 r = func_001C4700();

    D_003094A9[0] = 0;
    return r;
}

s32 func_001C6490(void) {
    s32 r = func_001C4A60();

    D_003094AA[0] = 1;
    return r;
}

/* Our own address and its mask, for a line without DHCP: the third is where all are reached at once. */
s32 func_001C64C0(s32 *a) {
    return func_001C3F50(a[0], a[1], a[0] | ~(a[0] & a[1])) < 0 ? -1 : 0;
}

s32 func_001C6500(s32 a) {
    s32 r = func_001C4AE0(a);

    D_00309490[0] = 2;
    return r;
}

s32 func_001C6540(void) {
    return func_001C4B40();
}

s32 func_001C6570(void) {
    D_003094A0[0] = 0;
    D_00309490[0] = 3;
    D_003094AB[0] = 1;
    return 0;
}

s32 func_001C65A0(void) {
    func_001C3FC0();
    D_003094AB[0] = 0;
    D_00309490[0] = 4;
    return 0;
}

s32 func_001C65E0(void *p) {
    return func_001C5270(8, 4, p) != 4 ? -1 : 0;
}

s32 func_001C6620(void) {
    s32 r = func_001C4B80();

    D_00309490[0] = 5;
    return r;
}

s32 func_001C6650(void) {
    s32 r = func_001C4AA0();

    D_003094AA[0] = 0;
    return r;
}

/* A route. */
s32 func_001C6680(s32 a, s32 b);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C6680(s32 a, s32 b) {
    s32 r = func_001C4600(a, b);

    if (r < 0) {
        return -1;
    }
    D_003094AD[0] = 1;
    return r;
}
#endif

s32 func_001C66D0(s32 a, s32 b);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C66D0(s32 a, s32 b) {
    s32 r = func_001C4660(a, b);

    if (r < 0) {
        return -1;
    }
    D_003094AD[0] = 0;
    return r;
}
#endif

s32 func_001C6710(void) {
    s32 r = func_001C4BC0();

    D_003094AE[0] = 1;
    return r;
}

s32 func_001C6740(void) {
    func_001C4C00();
    D_003094AE[0] = 0;
    return 0;
}

s32 func_001C6770(s32 a, s32 b) {
    return func_001C4D70(a, b);
}

s32 func_001C67A0(void) {
    return func_001C4E70();
}

s32 func_001C67D0(s32 *a) {
    s32 c;

    return func_001C4DD0(&a[0], &a[1], &c);
}

s32 func_001C6800(char *name, s32 *a) {
    return func_001C4C40(name, &a[0], &a[1]);
}

s32 func_001C6830(s32 *a) {
    return func_001C4CF0(a);
}

s32 func_001C6860(s32 *a, s32 b) {
    return func_001C4EB0(*a, b);
}

/* 1: the device has gone (kept, with its number). */
#ifdef NON_MATCHING   /* first draft */
s32 func_001C6890(s32 *a) {
    s32 r;

    if ((u8)D_00309480[0] != 0) {
        r = 1;
        *a = D_00309488[0];
    } else {
        r = func_001C5120(a);
        if (r != 0) {
            D_00309480[0] = 1;
            D_00309488[0] = *a;
        }
    }
    return r;
}
#endif

s32 func_001C6900(s32 a, s32 *b) {
    s32 y;
    s32 z;

    D_00309480[0] = 0;
    D_00309488[0] = 0;
    return func_001C5190(a, b, &y, &z);
}

s32 func_001C6940(s32 a) {
    return func_001C5220(a);
}

void func_001C6970(void) {
    D_003094B0[0] = 0;
}

#include "common.h"
#ifdef VERSION_F2
#include "options.h"
#endif
#include "netsess.h"
#ifdef PLATFORM_PC
#include "pcport.h"
#endif

/* The online match between its consoles (up to four), over one connection to the server, which hands every packet to all others.
   All play in step: a console's messages go to the others *and* into its own queue, and are taken out only when every console's queue has
   one, always in the same order. A packet: its length, its kind and who sent it, then what it says:
     4x messages (the last piece of one), 5x a piece with more to come, 2x a question for the time, 3x its answer, 7x / 8x the same as 4x / 5x,
     sent with one byte more, as a length of 0x28 means one of the lobby's; 9x a sign, Fx "still here". A message: who (4 bits) and length (12), then its bytes. */

typedef struct {
    u8 here;            /* 0x00: 1 yes, 2 is leaving */
    u8 signs;           /* 0x01: the signs he has given, a bit each */
    u8 left;            /* 0x02 */
    s32 packets;        /* 0x04 */
    f32 heard;          /* 0x08: when we heard of him last */
    s32 pieces;         /* 0x0C */
    u8 ping;            /* 0x10: the last question he answered */
    u16 rtt[8];         /* 0x12: his answers' times in ms */
    u16 min;            /* 0x22 */
    u16 max;            /* 0x24 */
    u16 mean;           /* 0x26 */
    s32 waiting;        /* 0x28: pieces in his queue */
    s32 parts;          /* 0x2C: of those, pieces of a message that isn't whole */
    s32 partBytes;      /* 0x30 */
    s32 taken;          /* 0x34: his messages, taken out */
    s32 unk38;
} NetPeer;              /* 0x3C */

typedef struct {
    s32 sock;           /* 0x000 */
    u8 me;              /* 0x004 */
    u8 count;           /* 0x005 */
    u8 state;           /* 0x006: 5 playing, 7 ended (func_001C8CB0 ...) */
    u8 step;            /* 0x007 */
    u8 unk8;
    u8 unk9;
    s16 tick;           /* 0x00A */
    u16 unkC;
    u8 first;           /* 0x00E: the first who is here */
    u8 present;         /* 0x00F */
    f32 total;          /* 0x010: seconds */
    f32 dt;             /* 0x014 */
    f32 last;           /* 0x018 */
    f32 now;            /* 0x01C */
    f32 sent;           /* 0x020: when we sent last */
    f32 quiet;          /* 0x024: since our last message */
    f32 second;         /* 0x028 */
    u8 quorum;          /* 0x02C */
    u8 ping;            /* 0x02D */
    s32 pieces;         /* 0x030: sent */
    s32 messages;       /* 0x034 */
    s32 bytesOut;       /* 0x038 */
    u16 outBefore;      /* 0x03C: bytes in the last second, in this one */
    u16 outNow;
    s32 bytesIn;        /* 0x040 */
    u16 inBefore;       /* 0x044 */
    u16 inNow;
    s32 unk48;
    NetPeer peer[4];    /* 0x04C */
    s32 unk13C[2];
    f32 busy;           /* 0x144: until when what we sent keeps the line busy */
    f32 perByte;        /* 0x148 */
    s32 unk14C;
    u8 hold;            /* 0x150 */
    u8 starting;        /* 0x151 */
    s32 why;            /* 0x154: why it ended, and more about it */
    s32 whyA;           /* 0x158 */
    s32 whyB;           /* 0x15C */
    s32 error;          /* 0x160 */
    s32 bufError;       /* 0x164 */
    u16 jam;            /* 0x168: how long the line has had no room */
} NetState;             /* 0x16C */

typedef struct {
    s16 state;          /* 0x0: 4 up */
    s16 unk2;
    u16 space;          /* 0x4 */
    u16 waiting;        /* 0x6 */
} NetConnState;

extern NetState D_003181D0;
extern NetBufX D_003181B0;      /* packets as they came */
extern u8 D_003179B0[0x800];
extern NetBufX D_00317990;      /* packets to send */
extern u8 D_00317190[0x800];
extern NetBufX D_00317170;
extern u8 D_00316D70[0x400];
extern NetBufX D_00316D50;
extern u8 D_00316950[0x400];
extern NetBufX D_00316930;      /* our messages, not sent yet */
extern u8 D_00316130[0x800];
extern NetBufX D_00316110;      /* messages in their order, for the game */
extern u8 D_00312110[0x4000];
extern NetBufX D_003120B0[4];   /* each console's pieces */
extern u8 D_0030E0B0[4][0x1000];
extern NetBufX D_0031E7C0;      /* what has come from the server */
extern u8 D_0031E3C0[0x400];
extern s32 D_0023A07C;          /* the connection */
extern s32 D_0023BBE4;          /* 1: "still here" is asked for */
extern s32 D_0023BBE8;
extern s32 D_0023BBEC;
extern u8 D_0023BBF8;
extern u32 D_0023BBFC;
extern f32 D_0023BC00;
extern void (*D_002186A0[])(void);

#define S D_003181D0
#define MOST 0xC8               /* bytes in a packet */
#define FULL 0x1E02             /* less room than this: the line is jammed */
#define ENDS(kind, a, b, code) { \
    func_001CA4F0(kind, a, b); \
    S.error = code; \
    if (S.jam >= 900) { \
        S.error = 0x10; \
    } \
}
#define BROKEN ENDS(5, 0, 0, 0x15)

void *memset(void *p, s32 c, u32 n);
void *memcpy(void *d, const void *s, u32 n);
void *func_00107C00(void *d, const void *s, u32 n);     /* memmove */

s32 func_001C57E0(s32 sock, NetConnState *s);
s32 func_001C5910(s32 sock, u8 *p, s16 len);
s32 func_001C5940(s32 sock, u8 *p, s16 len);
void func_001CAB50(NetBufX *d, NetBufX *s);
s32 func_001CAB70(NetBufX *q);
s32 func_001CAB80(NetBufX *q);
s32 func_001CAB90(NetBufX *q);
u8 *func_001CABA0(NetBufX *q);
void func_001CABB0(NetBufX *d, NetBufX *s);
s32 func_001CABC0(NetBufX *q);
void func_001CABD0(NetBufX *q, void *p, s32 size);
void func_001CAC00(NetBufX *q);
void func_001CAC30(NetBufX *q);
void func_001CAC60(NetBufX *q, const void *p, s32 n);
void func_001CAC70(NetBufX *q, void *p, s32 n);
void func_001CAC80(NetBufX *q, u16 v);
void func_001CAC90(NetBufX *q, u8 v);
void func_001CACA0(NetBufX *q, f32 v);
u16 func_001CACB0(NetBufX *q);
u8 func_001CACC0(NetBufX *q);
f32 func_001CACD0(NetBufX *q);
void func_001CACE0(NetBufX *q, s32 n);
void func_001CAD50(NetBufX *q, s32 n);
u16 func_001CAD90(NetBufX *q);
u8 func_001CADA0(NetBufX *q);
void func_001CC220(NetBuf *q, const void *p, s32 n);

s32 func_001C9240(u8 *p, s32 len);
s32 func_001C9320(void);
s32 func_001C9620(void);
void func_001C9B90(void);
void func_001C9D60(void);
void func_001CA4B0(u8 state);
void func_001CA4F0(s32 why, s32 a, s32 b);
s32 func_001CA540(NetBufX *q);
s32 func_001CA660(u8 sign);
void func_001CA760(u8 sign);
void func_001CA830(u8 n);
void func_001CA8D0(u8 *p, s32 n, u8 kind);
void func_001CAA70(u8 who, u8 first);
f32 func_001CC130(void);
s32 func_001CC640(s32 sock);
s32 func_001CC680(u8 *p, s16 max);
s32 func_001CC840(NetBufX *q, s32 *n);
s32 func_001CC930(s32 sock, s32 what);

u8 func_001C8830(void) {
    return S.starting;
}

void func_001C8840(void) {
    S.hold = 0;
}

/* The match begins: over this connection, as number me of count. */
void func_001C8850(s32 sock, u8 me, u8 count);
#ifdef NON_MATCHING   /* first draft */
void func_001C8850(s32 sock, u8 me, u8 count) {
    s32 i;

    memset(&S, 0, sizeof(S));
    S.sock = sock;
    S.me = me;
    S.count = count;
    S.present = count;
    D_0023BBEC = 0;
    D_0023BBE8 = 0;
    D_0023BBE4 = 0;
    S.starting = 1;
    S.hold = 1;
    for (i = 0; i < S.count; i++) {
        S.peer[i].here = 1;
    }
    func_001CABD0(&D_003181B0, D_003179B0, 0x800);
    func_001CABD0(&D_00317990, D_00317190, 0x800);
    func_001CABD0(&D_00317170, D_00316D70, 0x400);
    func_001CABD0(&D_00316D50, D_00316950, 0x400);
    func_001CABD0(&D_00316930, D_00316130, 0x800);
    func_001CABD0(&D_00316110, D_00312110, 0x4000);
    for (i = 0; i < S.count; i++) {
        func_001CABD0(&D_003120B0[i], D_0030E0B0[i], 0x1000);
    }
    func_001CC640(sock);
    S.last = S.now = func_001CC130();
    for (i = 0; i < S.count; i++) {
        S.peer[i].heard = S.now;
    }
    S.perByte = 1.0f / 600.0f;
}
#endif

/* Each frame: takes what came, goes on, sends. -1: it has ended. */
s32 func_001C8A60(void);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C8A60(void) {
    NetConnState c;

    S.now = func_001CC130();
    S.dt = S.now - S.last;
    S.last = S.now;
    S.total += S.dt;
    func_001C9D60();
    D_002186A0[S.state]();
    func_001C9B90();
    S.second += S.dt;
    if (S.second > 1.0f) {
        S.second -= 1.0f;
        S.outBefore = S.outNow;
        S.inBefore = S.inNow;
        S.outNow = 0;
        S.inNow = 0;
    }
    S.quiet += S.dt;
    if (S.quiet > 50.0f) {
        ENDS(4, S.state, S.step, 0x12)
    } else if (func_001C57E0(S.sock, &c) != 0) {
        func_001CA4F0(4, S.state, S.step);
        S.error = 0x13;
    } else {
        if (c.space > 0x1F38) {
            S.jam = 0;
        } else if (c.space <= 0x1ECA) {
            if (S.jam < 0xFFFF) {
                S.jam++;
            }
        } else if (S.jam != 0) {
            S.jam--;
        }
        if (S.jam >= 900) {
            func_001CA4F0(4, S.state, S.step);
            S.error = 0x10;
        }
    }
    return S.state == 7 ? -1 : 0;
}
#endif

/* The states of a match. 0: at once to 1. */
void func_001C8CB0(void) {
    func_001CA4B0(1);
}

/* 1: "I am here" twice a second until all others have said it. */
void func_001C8CC0(void) {
    switch (S.step) {
    case 0:
        S.step++;
    case 1:
        if (S.tick % 30 == 0) {
            func_001CA760(0);
        }
        S.tick++;
        if (func_001CA660(1)) {
            func_001CA4B0(2);
        }
        break;
    }
}

/* 2: asks all the others the time, eight times, and notes how long their answers take. */
void func_001C8D60(void);
#ifdef NON_MATCHING   /* first draft */
void func_001C8D60(void) {
    s32 i;
    s32 k;
    s32 all;
    u32 min;
    u32 max;
    u32 sum;

    switch (S.step) {
    case 0:
        for (i = 0; i < S.count; i++) {
            S.peer[i].ping = 0;
            memset(S.peer[i].rtt, 0, sizeof(S.peer[i].rtt));
        }
        S.ping = 0;
        S.step++;
    case 1:
        func_001CA830(S.ping);
        S.step++;
    case 2:
        all = 1;
        for (i = 0; i < S.count; i++) {
            if (S.peer[i].here != 0 && S.peer[i].ping != S.ping) {
                all = 0;
                break;
            }
        }
        if (all) {
            S.ping++;
            if (S.ping >= 8) {
                S.step++;
            } else {
                S.step = 1;
            }
        }
        break;
    case 3:
        for (i = 0; i < S.count; i++) {
            if (i == S.me || S.peer[i].here == 0) {
                continue;
            }
            min = 0xFFFF;
            max = 0;
            sum = 0;
            for (k = 0; k < 8; k++) {
                if (S.peer[i].rtt[k] < min) {
                    min = S.peer[i].rtt[k];
                }
                max = max < S.peer[i].rtt[k] ? S.peer[i].rtt[k] : max;
                sum += S.peer[i].rtt[k];
            }
            S.peer[i].min = min;
            S.peer[i].max = max;
            S.peer[i].mean = sum >> 3;
        }
        if (S.present >= 2) {
            min = 0xFFFF;
            max = 0;
            sum = 0;
            for (i = 0; i < S.count; i++) {
                if (i == S.me || S.peer[i].here == 0) {
                    continue;
                }
                min = min > S.peer[i].min ? S.peer[i].min : min;
                max = max < S.peer[i].max ? S.peer[i].max : max;
                sum += S.peer[i].mean;
            }
            S.peer[S.me].min = min;
            S.peer[S.me].max = max;
            S.peer[S.me].mean = sum / (u32)(S.present - 1);
        }
        func_001CA4B0(3);
        break;
    }
}
#endif

/* 3: "ready", until all are. */
void func_001C90D0(void) {
    switch (S.step) {
    case 0:
        if (S.hold != 0) {
            break;
        }
        S.step++;
        func_001CA760(2);
    case 1:
        if (func_001CA660(2)) {
            func_001CA4B0(4);
        }
        break;
    }
}

void func_001C9140(void) {
    S.starting = 0;
    func_001CA4B0(5);
}

/* 5: playing. A packet with our messages every fifteenth of a second at the most. */
void func_001C9150(void);
#ifdef NON_MATCHING   /* first draft */
void func_001C9150(void) {
    if (S.quiet >= 1.0f / 15.0f) {
        if (func_001C9320()) {
            S.quiet = 0.0f;
        }
    }
}
#endif

void func_001C9190(void) {
}

void func_001C91A0(void) {
}

void func_001C91B0(void) {
}

/* Is there room for a message of len bytes? */
s32 func_001C91C0(s32 len) {
    if (S.state == 5 && func_001CAB80(&D_00316930) > MOST) {
        return 0;
    }
    if (func_001CAB90(&D_00316930) > len + 2) {
        return 1;
    }
    return 0;
}

/* A message of ours. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_001C9240(u8 *p, s32 len) {
    if (func_001CAB90(&D_00316930) <= len + 2) {
        BROKEN
    } else {
        func_001CAC80(&D_00316930, (S.me << 12) | (len & 0xFFF));
        func_001CAC60(&D_00316930, p, len);
        S.messages++;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_003181D4;
extern s32 D_00318204;
extern s32 D_00318330;
extern u16 D_00318338;
extern s32 F2_D_0024955C;
extern s32 F2_D_0024AE1C;
extern s32 F2_D_00325940;

s32 func_001C9240(u8 *p, s32 len) {
    s32 temp_s0;

    s32 var_v0;

    var_v0 = func_001CAB90(&D_00316930);
    if ((len + 2) >= var_v0) {
        func_001CA4F0(5, 0, 0);
        D_00318330 = 0x15;
        if ((s32)D_00318338 >= F2_D_0024955C) {
            D_00318330 = 0x10;
            return var_v0;
        }

        return var_v0;
    }
    func_001CAC80(&D_00316930, ((D_003181D4 << 0xC) | (len & 0xFFF)) & 0xFFFF);
    func_001CAC60(&D_00316930, p, len);
    temp_s0 = F2_D_0024AE1C;
    var_v0 = func_001CAB70(&D_00316930);
    if (temp_s0 < var_v0) {
        F2_D_0024AE1C = var_v0;
        F2_D_00325940 = (FIELD(&D_00306590, u8, 0x1C) | (FIELD(&D_00306590, u8, 0x1D) << 8)) + ((FIELD(&D_00306590, u8, 0x1A) | (FIELD(&D_00306590, u8, 0x1B) << 8)) * 0x3E8);
    }
    D_00318204 += 1;
    return var_v0;
}
#endif
#endif

/* Our messages into a packet: one of our own at the most, or a piece of it. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_001C9320(void) {
    NetBufX q;
    f32 over;
    s32 me;
    s32 room;
    s32 n;
    s32 rest;
    s32 left;
    u16 h;

    if (S.total <= S.busy) {
        over = S.busy - S.total;
        S.unk14C = (u32)(600.0f * over);
        if (!(over <= 1.0f / 15.0f)) {
            return 0;
        }
    }
    me = S.me;
    room = func_001CAB90(&D_00317990);
    n = func_001CAB90(&D_003120B0[me]);
    if (S.peer[me].waiting + S.peer[me].parts < 8 && room > MOST && n > MOST) {
        n = 0;
        rest = 0;
        if (func_001CAB80(&D_00316930) != 0) {
            func_001CAB50(&q, &D_00316930);
            while (func_001CAB70(&q) != 0) {
                h = func_001CACB0(&q);
                left = h & 0xFFF;
                func_001CAD50(&q, left);
                if (left + 4 + n <= MOST) {
                    n += left + 2;
                    if (((h >> 12) & 0xF) != 0xF) {
                        break;
                    }
                } else {
                    if (n == 0) {
                        rest = left - (MOST - 4);
                        n = MOST - 2;
                    }
                    break;
                }
            }
        }
        if (n != 0) {
            if (rest != 0) {
                func_001CA8D0(D_00316930.b.data, n, 0x50);
                left = D_00316930.b.len - n;
                func_00107C00(D_00316930.b.data + 2, D_00316930.b.data + n, left);
                D_00316930.b.pos = 0;
                D_00316930.b.len = left + 2;
                h = (rest & 0xFFF) | 0xF000;
                memcpy(D_00316930.b.data, &h, 2);
            } else {
                func_001CA8D0(D_00316930.b.data, n, 0x40);
                func_001CACE0(&D_00316930, n);
            }
        }
        return 1;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern f32 D_00239C90;
extern s32 D_00316934;
extern s32 D_00316938;
extern s32 D_0031693C;
extern f32 D_003181E0;
extern s32 D_00318244[];
extern s32 D_00318248[];
extern f32 D_00318314;
extern s32 D_0031831C;

s32 func_001C9320(void) {
    u8 frame[0x70];
    f32 temp_f1;
    f32 temp_f2;
    s32 temp_a1;
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;
    s32 var_v1;
    u32 temp_s2_2;

    u8 temp_s1;

    if (D_003181E0 <= D_00318314) {
        temp_f2 = D_00318314 - D_003181E0;
        temp_f1 = 600.0f * temp_f2;
        if (!(temp_f1 >= 2.1474836e9f)) {
            var_v1 = (s32)temp_f1;
        } else {
            var_v1 = (s32)(temp_f1 - 2.1474836e9f) | 0x80000000;
        }
        D_0031831C = var_v1;
        if (!(temp_f2 <= D_00239C90)) {
            return 0;
        }
        goto block_6;
    }
block_6:
    temp_s1 = D_003181D4;
    temp_s0 = func_001CAB90(&D_00317990);
    temp_v0 = func_001CAB90(&D_003120B0[temp_s1]);
    temp_a1 = temp_s1 * 0x3C;
    if (((FIELD(((u8 *)D_00318244 + temp_a1), s32, 0) + FIELD(((u8 *)D_00318248 + temp_a1), s32, 0)) < 8) && (temp_s0 >= 0xC9) && (temp_v0 >= 0xC9)) {
        var_s1 = 0;
        var_s0 = 0;
        if (func_001CAB80(&D_00316930) != 0) {
            func_001CAB50((NetBufX *)(frame + 0x50), &D_00316930);
loop_16:
            if (func_001CAB70((NetBufX *)(frame + 0x50)) != 0) {
                temp_s2 = func_001CACB0((NetBufX *)(frame + 0x50)) & 0xFFFF;
                temp_s3 = temp_s2 & 0xFFF;
                func_001CAD50((NetBufX *)(frame + 0x50), temp_s3);
                if ((temp_s3 + 4 + var_s1) < 0xC9) {
                    var_s1 += temp_s3 + 2;
                    if (((temp_s2 >> 0xC) & 0xF) != 0xF) {
                    } else {
                        goto loop_16;
                    }
                } else if (var_s1 == 0) {
                    var_s0 = temp_s3 - 0xC4;
                    var_s1 = 0xC6;
                }
            }
        }
        if (var_s1 != 0) {
            if (var_s0 != 0) {
                func_001CA8D0((u8 *) D_00316938, var_s1, 0x50);
                temp_s2_2 = D_0031693C - var_s1;
                func_00107C00((void *)(D_00316938 + 2), (const void *)(D_00316938 + var_s1), temp_s2_2);
                D_0031693C = temp_s2_2 + 2;
                D_00316934 = 0;
                FIELD(frame, s16, 0x6E) = (var_s0 & 0xFFF) | 0xF000;
                memcpy((u8 *) D_00316938, (frame + 0x6E), 2);
            } else {
                func_001CA8D0((u8 *) D_00316938, var_s1, 0x40);
                func_001CACE0(&D_00316930, var_s1);
            }
        }
        return 1;
    }
    return 0;
}
#endif
#endif

/* Does everyone who is here have something in his queue? (one is enough to go on: the rest is looked at one by one) */
s32 func_001C95C0(void) {
    s32 i;

    for (i = 0; i < S.count; i++) {
        if (S.peer[i].here != 0 && S.peer[i].waiting != 0) {
            return 1;
        }
    }
    return 0;
}

/* The first who is here. */
s32 func_001C9620(void) {
    s32 i;

    for (i = 0; i < S.count; i++) {
        if (S.peer[i].here != 0) {
            return i;
        }
    }
    return -1;
}

/* Takes a piece from each queue; whole messages go to the game. */
s32 func_001C9680(void);
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_001C9680(void) {
    s32 i;
    s32 k;
    s32 n;
    u8 len;
    u8 kind;
    NetPeer *p;
    NetBufX *q;

    if (func_001C95C0() == 0) {
        return 0;
    }
    for (i = 0; i < S.count; i++) {
        p = &S.peer[i];
        if (p->waiting == 0) {
            continue;
        }
        q = &D_003120B0[i];
        func_001CAC00(q);
        if (p->partBytes != 0) {
            func_001CAD50(q, p->partBytes);
        }
        len = func_001CACC0(q);
        kind = func_001CACC0(q) & 0xF0;
        switch (kind) {
        case 0x40:
            if (p->here == 2 && p->waiting == 1) {      /* the last of one who has left */
                p->here = 0;
                S.present--;
                S.first = func_001C9620();
                func_001CAA70(i, S.first);
                func_001CAC30(q);
                p->taken++;
                p->waiting = 0;
                p->partBytes = 0;
                p->parts = 0;
                break;
            }
            func_001CAC00(q);
            if (p->parts != 0) {
                for (k = 0; k < p->parts; k++) {
                    len = func_001CACC0(q);
                    func_001CACC0(q);
                    if (k > 0) {
                        func_001CACB0(q);
                        len -= 2;
                    }
                    n = len - 2;
                    func_001CAC60(&D_00316110, func_001CABA0(q), n);
                    func_001CAD50(q, n);
                }
                len = func_001CACC0(q);
                func_001CACC0(q);
                func_001CACB0(q);
                if (len < 5) {
                    BROKEN
                    return 0;
                }
                n = len - 4;
                if (n > 0) {
                    func_001CAC60(&D_00316110, func_001CABA0(q), n);
                    func_001CAD50(q, n);
                }
            } else {
                len = func_001CACC0(q);
                func_001CACC0(q);
                n = len - 2;
                if (n != 0) {
                    func_001CAC60(&D_00316110, func_001CABA0(q), n);
                    func_001CAD50(q, n);
                }
            }
            func_001CACE0(q, -1);
            p->taken++;
            p->waiting--;
            p->partBytes = 0;
            p->parts = 0;
            if ((p->waiting != 0 || p->parts != 0) && q->b.len == 0) {
                BROKEN
                return 0;
            }
            break;
        case 0x50:
            p->partBytes += len;
            p->parts++;
            p->waiting--;
            if ((p->waiting != 0 || p->parts != 0) && q->b.len == 0) {
                BROKEN
                return 0;
            }
            break;
        default:
            BROKEN
            return 0;
        }
        func_001CAC00(q);
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 D_003181D5;
extern u8 D_003181DE;
extern u8 D_003181DF;

s32 func_001C9680(void) {
    NetBufX *temp_s3;
    s32 temp_a1;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_s4_3;
    s32 temp_s4_4;
    s32 temp_s4_5;
    s32 temp_s6;
    s32 temp_s6_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s4;
    s32 var_s5;
    s32 var_v0;

    u8 *temp_s0;

    var_s5 = 0;
    if (func_001C95C0() == 0) {
        return 0;
    }
loop_45:
    if (var_s5 >= (s32)D_003181D5) {
        return 1;
    }
    temp_s0 = (u8 *)&D_003181D0 + (var_s5 * 0x3C);
    if (FIELD(temp_s0, s32, 0x74) != 0) {
        temp_s3 = &D_003120B0[var_s5];
        func_001CAC00(temp_s3);
        temp_a1 = FIELD(temp_s0, s32, 0x7C);
        if (temp_a1 != 0) {
            func_001CAD50(temp_s3, temp_a1);
        }
        temp_s4 = func_001CACC0(temp_s3) & 0xFF;
        temp_v1 = func_001CACC0(temp_s3) & 0xFF & 0xF0;
        switch (temp_v1) {
        case 0x40:
            if ((FIELD(temp_s0, u8, 0x4C) == 2) && (FIELD(temp_s0, s32, 0x74) == 1)) {
                FIELD(temp_s0, u8, 0x4C) = 0;
                D_003181DF -= 1;
                D_003181DE = func_001C9620();
                func_001CAA70(var_s5 & 0xFF, D_003181DE);
                func_001CAC30(temp_s3);
                FIELD(temp_s0, s32, 0x80) += 1;
                FIELD(temp_s0, s32, 0x74) = 0;
                FIELD(temp_s0, s32, 0x7C) = 0;
                FIELD(temp_s0, s32, 0x78) = 0;
                func_001CAC00(temp_s3);
                var_s5 += 1;
                goto loop_45;
            }
            func_001CAC00(temp_s3);
            if (FIELD(temp_s0, s32, 0x78) != 0) {
                var_s4 = 0;
                while (var_s4 < FIELD(temp_s0, s32, 0x78)) {
                    temp_s6 = func_001CACC0(temp_s3) & 0xFF;
                    func_001CACC0(temp_s3);
                    var_v0 = temp_s6 & 0xFF;
                    if (var_s4 > 0) {
                        func_001CACB0(temp_s3);
                        var_v0 = (temp_s6 - 2) & 0xFF & 0xFF;
                    }
                    temp_s6_2 = var_v0 - 2;
                    func_001CAC60(&D_00316110, func_001CABA0(temp_s3), temp_s6_2);
                    func_001CAD50(temp_s3, temp_s6_2);
                    var_s4 += 1;
                }
                temp_s4_2 = func_001CACC0(temp_s3) & 0xFF;
                func_001CACC0(temp_s3);
                func_001CACB0(temp_s3);
                temp_v0 = temp_s4_2 & 0xFF;
                if (temp_v0 < 5) {
                    func_001CA4F0(5, 0, 0);
                    D_00318330 = 0x15;
                    if ((s32)D_00318338 >= F2_D_0024955C) {
                        D_00318330 = 0x10;
                    }
                    return 0;
                }
                temp_s4_3 = temp_v0 - 4;
                if (temp_s4_3 > 0) {
                    func_001CAC60(&D_00316110, func_001CABA0(temp_s3), temp_s4_3);
                    func_001CAD50(temp_s3, temp_s4_3);
                }
                goto block_27;
            }
            temp_s4_4 = func_001CACC0(temp_s3) & 0xFF;
            func_001CACC0(temp_s3);
            temp_s4_5 = (temp_s4_4 & 0xFF) - 2;
            if (temp_s4_5 != 0) {
                func_001CAC60(&D_00316110, func_001CABA0(temp_s3), temp_s4_5);
                func_001CAD50(temp_s3, temp_s4_5);
            }
block_27:
            func_001CACE0(temp_s3, -1);
            FIELD(temp_s0, s32, 0x80) += 1;
            FIELD(temp_s0, s32, 0x74) -= 1;
            FIELD(temp_s0, s32, 0x7C) = 0;
            FIELD(temp_s0, s32, 0x78) = 0;
            if ((FIELD(temp_s0, s32, 0x74) != 0) || (FIELD(temp_s0, s32, 0x78) != 0)) {
                if (temp_s3->b.len == 0) {
                    func_001CA4F0(5, 0, 0);
                    D_00318330 = 0x15;
                    if ((s32)D_00318338 >= F2_D_0024955C) {
                        D_00318330 = 0x10;
                    }
                    return 0;
                }
                func_001CAC00(temp_s3);
                var_s5 += 1;
                goto loop_45;
            }
            func_001CAC00(temp_s3);
            var_s5 += 1;
            goto loop_45;
        case 0x50:
            FIELD(temp_s0, s32, 0x7C) += (temp_s4 & 0xFF);
            FIELD(temp_s0, s32, 0x78) += 1;
            FIELD(temp_s0, s32, 0x74) -= 1;
            if (((FIELD(temp_s0, s32, 0x74) != 0) || (FIELD(temp_s0, s32, 0x78) != 0)) && (temp_s3->b.len == 0)) {
                func_001CA4F0(5, 0, 0);
                D_00318330 = 0x15;
                if ((s32)D_00318338 >= F2_D_0024955C) {
                    D_00318330 = 0x10;
                }
                return 0;
            }
            func_001CAC00(temp_s3);
            var_s5 += 1;
            goto loop_45;
        default:
            func_001CA4F0(5, 0, 0);
            D_00318330 = 0x15;
            if ((s32)D_00318338 >= F2_D_0024955C) {
                D_00318330 = 0x10;
            }
            return 0;
        }
    } else {
        var_s5 += 1;
        goto loop_45;
    }
}
#endif
#endif

/* The next message for the game: where it is, whose; its length. */
s32 func_001C9AF0(u8 **p, s32 *who);
#ifdef NON_MATCHING   /* first draft */
s32 func_001C9AF0(u8 **p, s32 *who) {
    s32 n;
    u16 h;

    if (func_001CAB70(&D_00316110) == 0) {
        return 0;
    }
    h = func_001CACB0(&D_00316110);
    n = h & 0xFFF;
    *who = (h >> 12) & 0xF;
    *p = func_001CABA0(&D_00316110);
    func_001CAD50(&D_00316110, n);
    return n;
}
#endif

void func_001C9B80(void) {
    func_001CACE0(&D_00316110, -1);
}

/* Sends what is to be sent; once a second at least something. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_001C9B90(void) {
    s32 n;
    s32 r;
    f32 t;

    if (S.state == 7) {
        return;
    }
    if ((func_001CAB80(&D_00317990) == 0 && !(S.now - S.sent <= 1.0f)) || D_0023BBE4 != 0) {
        func_001CAC90(&D_00317990, 2);
        func_001CAC90(&D_00317990, (S.me & 0xF) | 0xF0);
        D_0023BBE4 = 0;
    }
    while ((n = func_001CA540(&D_00317990)) != 0) {
        r = func_001C5940(S.sock, D_00317990.b.data, n);
        if (r < -1) {
            ENDS(2, r, 0, 4)
            return;
        }
        S.bytesOut += n;
        S.outNow += n;
        t = n * S.perByte;
        if (S.total < S.busy) {
            S.busy = S.total + t;
        } else {
            S.busy += t;
        }
        func_001CACE0(&D_00317990, n);
        S.sent = S.now;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00317998;
extern u8 D_003181D6;
extern f32 D_003181EC;
extern f32 D_003181F0;
extern s32 D_00318208;
extern u16 D_0031820E;
extern f32 D_00318318;

void func_001C9B90(void) {
    f32 temp_f1;
    f32 var_f0;
    s32 temp_v0;

    s32 temp_v0_2;

    if (D_003181D6 != 7) {
        if (((func_001CAB80(&D_00317990) == 0) && !((D_003181EC - D_003181F0) <= 1.0f)) || (D_0023BBE4 != 0)) {
            func_001CAC90(&D_00317990, 2);
            func_001CAC90(&D_00317990, ((D_003181D4 & 0xF) | 0xF0) & 0xFF);
            D_0023BBE4 = 0;
        }
loop_13:
        temp_v0 = func_001CA540(&D_00317990);
        if (temp_v0 == 0) {
        } else if (temp_v0 != 0) {
            temp_v0_2 = func_001C5940(FIELD((u8 *)&D_003181D0, s32, 0), (u8 *) D_00317998, (s16)temp_v0);
            if (temp_v0_2 < -1) {
                func_001CA4F0(2, temp_v0_2, 0);
                D_00318330 = 4;
                if ((s32)D_00318338 >= F2_D_0024955C) {
                    D_00318330 = 0x10;
                }
            } else {
                temp_f1 = (f32)temp_v0 * D_00318318;
                D_00318208 += temp_v0;
                D_0031820E += temp_v0 & 0xFFFF;
                if (!(D_003181E0 <= D_00318314)) {
                    var_f0 = D_003181E0 + temp_f1;
                } else {
                    var_f0 = D_00318314 + temp_f1;
                }
                D_00318314 = var_f0;
                func_001CACE0(&D_00317990, temp_v0);
                D_003181F0 = D_003181EC;
                goto loop_13;
            }
        } else {
            goto loop_13;
        }
    }
}
#endif
#endif

/* Takes the packets that have come. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
void func_001C9D60(void) {
    NetBufX q;
    u16 h;
    s32 n;
    s32 r;
    s32 i;
    s32 who;
    s32 kind;
    u8 len;
    u8 k;
    f32 t;
    NetPeer *p;

    if (S.state == 7) {
        return;
    }
    for (;;) {
        r = D_003181B0.b.len;
        if (r == 0) {
            r = func_001CC680(D_003181B0.b.data, D_003181B0.b.size);
            if (r > 0) {
                S.peer[S.me].heard = S.now;
            }
        }
        if (r == 0) {
            break;
        }
        if (r < 0) {
            ENDS(2, r, 0, 3)
            break;
        }
        D_003181B0.b.len = r;
        S.bytesIn += r;
        S.inNow += r;
        func_001CAC00(&D_003181B0);
        while (func_001CAB70(&D_003181B0) != 0) {
            func_001CAB50(&q, &D_003181B0);
            len = func_001CACC0(&q);
            k = func_001CACC0(&q);
            who = k & 0xF;
            kind = k & 0xF0;
            if (who < 0 || who >= S.count) {
                BROKEN
                return;
            }
            if (kind != 0x60) {
                if (who == S.me) {
                    BROKEN
                    return;
                }
                if (S.peer[who].here == 0) {
                    func_001CAD50(&D_003181B0, len);
                    continue;
                }
            }
            if (kind != 0x60) {
                S.peer[who].packets++;
                S.peer[who].heard = S.now;
            }
            switch (kind) {
            case 0xF0:
                break;
            case 0x60:          /* the lobby's: is anyone there? */
                func_001CAC70(&q, &h, 2);
                func_001CAC70(&q, &h, 2);
                switch (((h << 8) & 0xFF00) | ((h >> 8) & 0xFF)) {
                case 0x1032:
                    break;
                case 0x1021:
                    D_0023BBE4 = 1;
                    break;
                }
                break;
            case 0x90:
                k = func_001CACC0(&q);
                switch (k) {
                case 0:
                    func_001CA760(1);
                    break;
                case 4:
                    S.peer[who].left++;
                    break;
                default:
                    S.peer[who].signs |= 1 << k;
                    break;
                }
                break;
            case 0x20:          /* asked: back with it */
                func_001CAC90(&D_00317990, len + 1);
                func_001CAC90(&D_00317990, (S.me & 0xF) | 0x30);
                func_001CAC90(&D_00317990, who);
                func_001CC220(&D_00317990.b, func_001CABA0(&q), len - 2);
                break;
            case 0x30:
                if (S.me == func_001CACC0(&q)) {
                    k = func_001CACC0(&q);
                    t = func_001CACD0(&q);
                    S.peer[who].rtt[k] = (u32)(1000.0f * (S.now - t));
                    S.peer[who].ping = k;
                }
                break;
            case 0x40:
            case 0x50:
                p = &S.peer[who];
                p->pieces++;
                func_001CAC60(&D_003120B0[who], func_001CABA0(&D_003181B0), len);
                p->waiting++;
                break;
            case 0x70:
            case 0x80:
                p = &S.peer[who];
                n = len;
                p->pieces++;
                func_001CAC90(&D_003120B0[who], n - 1);
                func_001CAC90(&D_003120B0[who], (kind - 0x30) | who);
                func_001CAC60(&D_003120B0[who], func_001CABA0(&D_003181B0) + 2, n - 3);
                p->waiting++;
                break;
            }
            func_001CAD50(&D_003181B0, len);
        }
        func_001CACE0(&D_003181B0, -1);
    }
    for (i = 0; i < S.count; i++) {     /* 20 seconds without a word: he is gone */
        if (i == S.me || S.peer[i].here != 1) {
            continue;
        }
        if (!(S.now - S.peer[i].heard <= 20.0f)) {
            S.peer[i].here = 0;
            S.present--;
            S.first = func_001C9620();
            func_001CAA70(i, S.first);
        }
    }
    while (func_001C9680() != 0) {
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s32 D_00318210;
extern u16 D_00318216;
extern f32 F2_D_00249558;

void func_001C9D60(void) {
    u8 frame[0xC0];
    NetBufX *temp_s5;
    f32 temp_f0;
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    s32 temp_s6;
    s32 temp_v0;
    s32 temp_v1_3;
    s32 var_s0;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s8 temp_s0_3;
    u16 temp_v1_2;
    u8 *temp_a0_2;
    u8 *temp_a1;
    u8 *temp_v1;
    u8 *temp_v1_4;
    u8 *temp_v1_5;

    u8 *var_s0_2;

    if (D_003181D6 == 7) {
        return;
    }
loop_2:
    var_v0 = D_003181B0.b.len;
    if (var_v0 == 0) {
        var_v0 = func_001CC680(D_003181B0.b.data, FIELD(&D_003181B0, s16, 0x10));
        if (var_v0 > 0) {
            FIELD(((u8 *)&D_003181D0 + (D_003181D4 * 0x3C)), f32, 0x54) = (f32)D_003181EC;
        }
    }
    var_s0 = 0;
    if (var_v0 != 0) {
        if (var_v0 > 0) {
            D_003181B0.b.len = var_v0;
            D_00318210 += var_v0;
            D_00318216 += var_v0 & 0xFFFF;
            func_001CAC00(&D_003181B0);
loop_60:
            if (func_001CAB70(&D_003181B0) == 0) {
                func_001CACE0(&D_003181B0, -1);
                goto loop_2;
            }
            func_001CAB50((NetBufX *)(frame + 0x90), &D_003181B0);
            temp_s3 = func_001CACC0((NetBufX *)(frame + 0x90)) & 0xFF;
            temp_v0 = func_001CACC0((NetBufX *)(frame + 0x90)) & 0xFF;
            temp_s1 = temp_v0 & 0xF;
            temp_s2 = temp_v0 & 0xF0;
            if ((temp_s1 < 0) || (temp_s1 >= (s32)D_003181D5)) {
                func_001CA4F0(5, 0, 0);
                D_00318330 = 0x15;
                if ((s32)D_00318338 >= F2_D_0024955C) {
                    D_00318330 = 0x10;
                }
            } else {
                if (temp_s2 != 0x60) {
                    if (temp_s1 == D_003181D4) {
                        func_001CA4F0(5, 0, 0);
                        D_00318330 = 0x15;
                        if ((s32)D_00318338 >= F2_D_0024955C) {
                            D_00318330 = 0x10;
                            return;
                        }
                        return;
                    }
                    if (FIELD(((u8 *)&D_003181D0 + (temp_s1 * 0x3C)), u8, 0x4C) == 0) {
                        func_001CAD50(&D_003181B0, temp_s3 & 0xFF);
                    } else {
                        goto block_21;
                    }
                    goto loop_60;
                }
block_21:
                if (temp_s2 != 0x60) {
                    temp_v1 = (u8 *)&D_003181D0 + (temp_s1 * 0x3C);
                    FIELD(temp_v1, s32, 0x50) += 1;
                    FIELD(temp_v1, f32, 0x54) = (f32)D_003181EC;
                }
                var_v0_2 = temp_s1 * 0x10;
                switch (temp_s2) {
                default:
                    var_v1 = temp_s1 * 0x10;
                    switch (temp_s2) {
                    default:
                        temp_s0 = temp_s3 & 0xFF;
                        switch (temp_s2) {
                        case 0xF0:
                            break;
                        case 0x60:
                            func_001CAC70((NetBufX *)(frame + 0x90), (frame + 0xB2), 2);
                            func_001CAC70((NetBufX *)(frame + 0x90), (frame + 0xB2), 2);
                            temp_v1_2 = FIELD(frame, u16, 0xB2);
                            temp_v1_3 = ((temp_v1_2 << 8) & 0xFF00) | (((s32)temp_v1_2 >> 8) & 0xFF);
                            switch (temp_v1_3) {
                            case 0x1032:
                                break;
                            case 0x1021:
                                D_0023BBE4 = 1;
                                break;
                            }
                            break;
                        case 0x90:
                            temp_a0 = func_001CACC0((NetBufX *)(frame + 0x90)) & 0xFF;
                            switch (temp_a0) {
                            case 4:
                                temp_v1_4 = (u8 *)&D_003181D0 + (temp_s1 * 0x3C);
                                FIELD(temp_v1_4, u8, 0x4E) += 1;
                                break;
                            case 0:
                                func_001CA760(1);
                                break;
                            default:
                                temp_v1_5 = (u8 *)&D_003181D0 + (temp_s1 * 0x3C);
                                FIELD(temp_v1_5, u8, 0x4D) = (u8)(FIELD(temp_v1_5, u8, 0x4D) | ((1 << temp_a0) & 0xFF));
                                break;
                            }
                            break;
                        case 0x20:
                            func_001CAC90(&D_00317990, (temp_s0 + 1) & 0xFF);
                            func_001CAC90(&D_00317990, ((D_003181D4 & 0xF) | 0x30) & 0xFF);
                            func_001CAC90(&D_00317990, temp_s1 & 0xFF);
                            func_001CC220(&D_00317990.b, func_001CABA0((NetBufX *)(frame + 0x90)), temp_s0 - 2);
                            break;
                        }
                        break;
                    case 0x30:
                        if (D_003181D4 == (func_001CACC0((NetBufX *)(frame + 0x90)) & 0xFF)) {
                            temp_s0_3 = func_001CACC0((NetBufX *)(frame + 0x90)) & 0xFF;
                            temp_a0_2 = (u8 *)&D_003181D0 + (temp_s1 * 0x3C);
                            temp_f0 = 1000.0f * (D_003181EC - func_001CACD0((NetBufX *)(frame + 0x90)));
                            if (!(temp_f0 >= 2.1474836e9f)) {
                                var_v1_2 = (s32)temp_f0;
                            } else {
                                var_v1_2 = (s32)(temp_f0 - 2.1474836e9f) | 0x80000000;
                            }
                            FIELD(((u8 *)temp_a0_2 + (temp_s0_3 * 2)), s16, 0x5E) = (s16)var_v1_2;
                            FIELD(temp_a0_2, s8, 0x5C) = temp_s0_3;
                        }
                        break;
                    case 0x40:
                        var_v1 = temp_s1 * 0x10;
                    case 0x50:
                        var_s0_2 = (u8 *)&D_003181D0 + ((var_v1 - temp_s1) * 4);
                        FIELD(var_s0_2, s32, 0x58) += 1;
                        func_001CAC60(&D_003120B0[temp_s1], func_001CABA0(&D_003181B0), temp_s3 & 0xFF);
                        var_v0_3 = FIELD(var_s0_2, s32, 0x74) + 1;
                        goto block_58;
                    }
                    break;
                case 0x70:
                    var_v0_2 = temp_s1 * 0x10;
                    goto block_57;
                    break;
                case 0x80:
                    block_57:
                                        temp_s6 = temp_s3 & 0xFF;
                                        var_s0_2 = (u8 *)&D_003181D0 + ((var_v0_2 - temp_s1) * 4);
                                        temp_s5 = &D_003120B0[temp_s1];
                                        FIELD(var_s0_2, s32, 0x58) += 1;
                                        func_001CAC90(temp_s5, (temp_s6 - 1) & 0xFF);
                                        func_001CAC90(temp_s5, ((temp_s2 - 0x30) | temp_s1) & 0xFF);
                                        func_001CAC60(temp_s5, func_001CABA0(&D_003181B0) + 2, temp_s6 - 3);
                                        var_v0_3 = FIELD(var_s0_2, s32, 0x74) + 1;
                    block_58:
                                        FIELD(var_s0_2, s32, 0x74) = var_v0_3;
                    break;
                }
                func_001CAD50(&D_003181B0, temp_s3 & 0xFF);
                goto loop_60;
            }
        } else {
            func_001CA4F0(2, var_v0, 0);
            D_00318330 = 3;
            if ((s32)D_00318338 >= F2_D_0024955C) {
                D_00318330 = 0x10;
            }
            var_s0 = 0;
            goto block_66;
        }
    } else {
block_66:
        while (var_s0 < (s32)D_003181D5) {
            if (var_s0 != D_003181D4) {
                temp_a1 = (u8 *)&D_003181D0 + (var_s0 * 0x3C);
                if ((FIELD(temp_a1, u8, 0x4C) == 1) && !((D_003181EC - FIELD(temp_a1, f32, 0x54)) <= F2_D_00249558)) {
                    FIELD(temp_a1, u8, 0x4C) = 0;
                    D_003181DF -= 1;
                    D_003181DE = func_001C9620();
                    func_001CAA70(var_s0 & 0xFF, D_003181DE);
                }
            }
            var_s0 += 1;
        }
        do {
        } while (func_001C9680() != 0);
    }
}
#endif
#endif

void func_001CA4B0(u8 state) {
    S.state = state;
    S.unk9 = 0;
    S.unk8 = 0;
    S.step = 0;
    S.unkC = 0;
    S.tick = 0;
    S.quiet = 0.0f;
}

/* The match ends; the first reason counts. */
void func_001CA4F0(s32 why, s32 a, s32 b) {
    if (S.state != 7) {
        S.whyA = a;
        S.whyB = b;
        S.why = why;
        func_001CA4B0(7);
    }
}

/* How many bytes of q can go now: whole packets, 200 at the most, if the line has room. */
#ifdef NON_MATCHING   /* first draft */
s32 func_001CA540(NetBufX *q) {
    NetConnState c;
    u8 *data = q->b.data;
    s32 n;
    s32 to;

    if (func_001C57E0(S.sock, &c) < 0) {
        return 0;
    }
    if (q->b.len < MOST) {
        if (c.space - q->b.len < FULL) {
            return 0;
        }
        return q->b.len;
    }
    for (n = 0;; n += data[n]) {
        to = n + data[n];
        if (to > MOST) {
            return n;
        }
        if (n == MOST) {
            return n;
        }
        if (c.space - to < FULL) {
            return n;
        }
        if (data[n] == 0x28) {
            BROKEN
        }
    }
}
#endif

/* Have all given this sign? (4: enough of those who were heard of) */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s32 func_001CA660(u8 sign) {
    s32 i;
    s32 n;

    if (sign == 4) {
        n = 0;
        for (i = 0; i < S.count; i++) {
            if (S.peer[i].here != 0 && S.peer[i].left >= S.quorum && S.peer[i].packets != 0) {
                n++;
            }
        }
        if (n != S.count - S.quorum) {
            return 0;
        }
    } else {
        for (i = 0; i < S.count; i++) {
            if (S.peer[i].here != 0 && !(S.peer[i].signs & (1 << sign))) {
                return 0;
            }
        }
    }
    return 1;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern u8 F2_D_00243950[];
extern u8 F2_D_003257FC;
void func_001CCE70(s64 arg4, s64 arg5, s64 arg6, s64 arg7);

s32 func_001CA660(u8 sign) {
    s32 temp_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    u8 *temp_a0;

    u8 *temp_a1;

    temp_v1 = sign & 0xFF;
    var_s1 = 1;
    if (temp_v1 == 4) {
        var_s0 = 0;
        var_a1 = 0;
        while (var_a1 < (s32)D_003181D5) {
            temp_a0 = (u8 *)&D_003181D0 + (var_a1 * 0x3C);
            if ((FIELD(temp_a0, u8, 0x4C) != 0) && ((s32)FIELD(temp_a0, u8, 0x4E) >= (s32)F2_D_003257FC) && (FIELD(temp_a0, s32, 0x50) != 0)) {
                var_s0 += 1;
            }
            var_a1 += 1;
        }
        func_001CCE70(1, 7, 0, (s64)F2_D_00243950);
        var_v0 = 1;
        if (var_s0 != (D_003181D5 - F2_D_003257FC)) {
            var_s1 = 0;
            goto block_16;
        }
    } else {
        var_a0 = 0;
loop_15:
        if (var_a0 < (s32)D_003181D5) {
            temp_a1 = (u8 *)&D_003181D0 + (var_a0 * 0x3C);
            if ((FIELD(temp_a1, u8, 0x4C) != 0) && !(FIELD(temp_a1, u8, 0x4D) & (1 << temp_v1))) {
                var_s1 = 0;
            } else {
                var_a0 += 1;
                goto loop_15;
            }
        }
block_16:
        var_v0 = var_s1;
    }
    return var_v0;
}
#endif
#endif

/* Gives a sign. */
void func_001CA760(u8 sign) {
    func_001CAC90(&D_00317990, 3);
    func_001CAC90(&D_00317990, (S.me & 0xF) | 0x90);
    func_001CAC90(&D_00317990, sign);
    S.peer[S.me].signs |= 1 << sign;
    if (sign == 0) {
        S.peer[S.me].signs |= 2;
    }
}

/* Asks the others: number n, and our time. */
void func_001CA830(u8 n) {
    func_001CAC90(&D_00317990, 7);
    func_001CAC90(&D_00317990, (S.me & 0xF) | 0x20);
    func_001CAC90(&D_00317990, n);
    func_001CACA0(&D_00317990, S.now);
    S.peer[S.me].ping = n;
}

/* A piece of n bytes, for our own queue and for the others. */
void func_001CA8D0(u8 *p, s32 n, u8 kind) {
    S.peer[S.me].pieces++;
    func_001CAC90(&D_003120B0[S.me], n + 2);
    func_001CAC90(&D_003120B0[S.me], kind | (S.me & 0xF));
    if (n != 0) {
        func_001CAC60(&D_003120B0[S.me], p, n);
    }
    S.peer[S.me].waiting++;
    S.pieces++;
    if (n + 2 == 0x28) {
        n++;
        kind += 0x30;
    }
    func_001CAC90(&D_00317990, n + 2);
    func_001CAC90(&D_00317990, kind | (S.me & 0xF));
    if (n != 0) {
        func_001CAC60(&D_00317990, p, n);
    }
}

/* Tells the game that who has gone, and who is the first now. */
void func_001CAA70(u8 who, u8 first) {
    func_001CAC80(&D_00316110, 0xF003);
    func_001CAC90(&D_00316110, 1);
    func_001CAC90(&D_00316110, who);
    func_001CAC90(&D_00316110, first);
}

/* Why it ended, as a number for the player. */
s32 func_001CAAE0(void) {
#ifdef VERSION_F2
    if (S.bufError != 0 || S.error != 0) {
        if (S.bufError != 0) {
            return S.bufError + 100;
        }
        return S.error;
    }
    return 0;
#else
    if (S.bufError != 0) {
        return S.bufError + 100;
    }
    return S.error;
#endif
}

/* A buffer (netbuf.c) had too little room, or too little in it. */
void func_001CAB10(s32 n) {
    func_001CA4F0(6, n, 0);
    S.bufError = n;
}

/* Seconds, from the processor's count of the screen's lines. */
#ifdef PLATFORM_PC
f32 func_001CC130(void) {
    return pc_seconds();
}
#endif

/* What comes from the server: takes the packets that are whole. */
s32 func_001CC5E0(s32 sock, NetBufX *q) {
    s32 n = q->b.size - q->b.len;
    s32 r;

    if (n > 900) {
        n = 900;
    }
    r = func_001C5910(sock, q->b.data + q->b.len, n);
    if (r > 0) {
        q->b.len += r;
    }
    return r;
}

s32 func_001CC640(s32 sock) {
    D_0023A07C = sock;
    func_001CABD0(&D_0031E7C0, D_0031E3C0, 0x400);
    return 0;
}

/* Up to max bytes of them into p. The lobby's get a head as the match's packets have (kind 6x). */
#ifdef NON_MATCHING   /* first draft */
s32 func_001CC680(u8 *p, s16 max) {
    s32 r;
    s32 n;
    s32 more;
    s32 kind;

    r = func_001CC930(D_0023A07C, 2);
    if (r > 0) {
        r = func_001CC5E0(D_0023A07C, &D_0031E7C0);
    }
    if (r < 0) {
        return r;
    }
    if (func_001CAB70(&D_0031E7C0) != 0) {
        r = 0;
        more = 1;
        while (more != 0 && func_001CAB70(&D_0031E7C0) != 0) {
            n = 0;
            kind = func_001CC840(&D_0031E7C0, &n);
            if (kind < 0) {
                return -0x10;
            }
            switch (kind) {
            case 2:
                if (n < 2) {
                    return -0x10;
                }
                if (r + n < max) {
                    func_001CAC70(&D_0031E7C0, p, n);
                    r += n;
                    p += n;
                } else {
                    more = 0;
                }
                break;
            case 1:
                if (n < 12) {
                    return -0x10;
                }
                if (r + n + 2 < max) {
                    p[0] = n + 2;
                    p[1] = 0x60;
                    func_001CAC70(&D_0031E7C0, p + 2, n);
                    r += n + 2;
                    p += n + 2;
                } else {
                    more = 0;
                }
                break;
            default:
                more = 0;
                break;
            }
        }
        func_001CACE0(&D_0031E7C0, -1);
    }
    return r;
}
#endif

/* The packet at q's place: 2 one of the match's, 1 one of the lobby's (it begins with 0x28), 0 not whole yet, -1 nonsense; its length. */
#ifdef NON_MATCHING   /* first draft */
s32 func_001CC840(NetBufX *q, s32 *n) {
    NetBufX c;
    s32 left;
    u8 a;

    func_001CABB0(&c, q);
    left = func_001CABC0(&c);
    if (left < 2) {
        return 0;
    }
    a = func_001CADA0(&c);
    func_001CADA0(&c);
    if (a < 2) {
        return -1;
    }
    if (a == 0x28) {
        if (left < 6) {
            return 0;
        }
        func_001CAD90(&c);
        *n = func_001CAD90(&c) + 12;
        return left >= *n;
    }
    *n = a;
    if (left < a) {
        return 0;
    }
    return 2;
}
#endif

/* 1: the connection is up (0), has bytes for us (2), has room (3); 0 not; -6 it is gone. */
#ifdef NON_MATCHING   /* first draft */
s32 func_001CC930(s32 sock, s32 what) {
    NetConnState c;
    s32 r = func_001C57E0(sock, &c);

    if (r != 0) {
        return r;
    }
    switch (what) {
    case 0:
        if (c.state == 4) {
            r = 1;
        }
        break;
    case 1:
        break;
    case 2:
        if (c.state != 4) {
            r = -6;
        } else if (c.waiting != 0) {
            r = 1;
        }
        break;
    case 3:
        if (c.state != 4) {
            r = -6;
        } else if (c.space != 0) {
            r = 1;
        }
        break;
    }
    return r;
}
#endif

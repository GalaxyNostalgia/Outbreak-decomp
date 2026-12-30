#include "cri.h"
#include "sce.h"

/* Game options and sound start-up: the options block, master/BGM/SE volumes, the three ADX
   streams the game keeps for music and sound effects. */

#include "options.h"
#include "game.h"
#include "object.h"

extern s8 D_00306390[0x10];        /* options as saved */
extern s8 D_00231B30[0x10];        /* default saved options */

/* Keeps the options as they are now (the saved copy, D_00306390). */
void func_001AE010(void) {
    D_00306390[0] = D_00306590.sound;
    D_00306390[1] = D_00306590.bgmVol;
    D_00306390[2] = D_00306590.seVol;
    D_00306390[3] = D_00306590.unk2C;
    D_00306390[4] = D_00306590.vibration;
    D_00306390[6] = D_00306590.adjustX;
    D_00306390[7] = D_00306590.adjustY;
    D_00306390[5] = D_00306590.brightness;
}

#ifdef NON_MATCHING   /* loads the first field through the base pointer; original uses an absolute load */
void func_001AE0A0(void) {
    Options *o = &D_00306590;

    if (o->unk2C >= 6) {
        o->unk2C = 0;
    }
    o->vibration &= 1;
    o->sound &= 1;
    if (o->bgmVol >= 8) {
        o->bgmVol = 7;
    }
    if (o->seVol >= 8) {
        o->seVol = 7;
    }
    if (o->adjustX < -10 || o->adjustX > 10) {
        o->adjustX = 0;
    }
    if (o->adjustY < -10 || o->adjustY > 10) {
        o->adjustY = 0;
    }
    if (o->brightness < 0x38 || o->brightness >= 0xA5) {
        o->brightness = 0x80;
    }
}
#endif

void func_001B6970(void);

void func_001ADFC0(void) {
    memset(D_00306390, 0, sizeof(D_00306390));
    memcpy(D_00306390, D_00231B30, sizeof(D_00306390));
    func_001B6970();
}

void func_001B6970(void) {
}

void func_001B6990(s32 id) {
}

extern s32 D_0028216C[];
extern s32 D_00282170[];

void func_001983C0(s32 x, s32 y) {
    D_0028216C[0] = x;
    D_00282170[0] = y & ~1;
}

void func_001AE9D0(s32 x, s32 y) {
    func_001983C0(x, y);
}

s32 func_001A6B30(u16 vol);
s32 func_001A6BD0(u8 ch, u16 vol);
s32 func_001A7050(s32 mute);
s32 func_001A70F0(s32 on);
extern s32 D_0023BB0C;   /* everything muted */

/* Sound effect master volume (ch -1) or one channel's; volume 0 mutes everything. */
s32 func_001AC160(s32 ch, s32 vol) {
    if (vol == 0) {
        if (func_001A7050(1) < 0) {
            return -1;
        }
        D_0023BB0C = 1;
    } else if (D_0023BB0C != 0) {
        if (func_001A7050(0) < 0) {
            return -1;
        }
        D_0023BB0C = 0;
    }
    if (ch == -1) {
        return func_001A6B30(vol);
    }
    return func_001A6BD0(ch, vol);
}

void func_001AC200(s32 mono) {
    func_001A70F0(mono ^ 1);
}

void func_00133168(s32 mono);     /* ADXT_SetOutputMono */

s32 func_001AD660(s32 mono) {
    func_00133168(mono);
    return 0;
}

void func_001B6D70(s32 sound) {
    func_001AC200(sound);
    func_001AD660(sound);
}

/* The ADX streams: 0 BGM, 1 and 2 sound effects. */
typedef struct {
    s8 active;     /* 0x00 */
    s8 nch;        /* 0x01 */
    s8 wait;       /* 0x02: started paused, waiting for the go */
    s8 started;    /* 0x03 */
    s32 vol;       /* 0x04 */
    s32 target;    /* 0x08 */
    f32 speed;     /* 0x0C: volume fade per frame */
    f32 fvol;      /* 0x10 */
    s32 limit;     /* 0x14: the fade stops here */
} AdxStream;

extern s32 D_0029B050[3];
extern AdxStream D_0029B060[3];
extern void *D_0029B0A8[4];      /* work areas */
extern void *D_0029B0B8[3];      /* ADXT handles */
extern s32 D_00216570[];         /* volume (0-127) to ADX attenuation, x10 */

#ifdef NON_MATCHING   /* register allocation/order differs */
s32 func_001AD350(s32 n, s32 vol) {
    AdxStream *s;
    f32 f;

    vol &= 0x7F;
    ADXT_SetOutVol(D_0029B0B8[n], D_00216570[vol] / 10);
    s = &D_0029B060[n];
    s->target = vol;
    if (vol < s->vol) {
        s->vol = vol;
    }
    f = vol;
    if (!(s->fvol <= f)) {
        s->fvol = f;
    }
    return 0;
}
#endif

#ifdef NON_MATCHING   /* MW hoists 127*f out of the loop; the original recomputes it */
/* SE volume (0-7) */
void func_001B6DA0(s32 vol) {
#ifdef VERSION_F2       /* (the streams only; the effects' is set with the music's) */
    s32 i;

    for (i = 1; i < 3; i++) {
        func_001AD350(i, (s32)(127.0f * ((f32)vol / 7.0f)));
    }
}
#else
    f32 f = (f32)vol / 7.0f;
    s32 i;

    func_001AC160(-1, (s32)(256.0f * f));
    i = 1;
    do {
        func_001AD350(i, (s32)(127.0f * f));
        i++;
    } while (i < 3);
}
#endif
#endif

/* BGM volume (0-7) */
void func_001B6E30(s32 vol) {
#ifdef VERSION_F2
    f32 f = (f32)vol / 7.0f;

    func_001AC160(-1, (s32)(256.0f * f));
    func_001AD350(0, (s32)(127.0f * f));
#else
    func_001AD350(0, (s32)(127.0f * ((f32)vol / 7.0f)));
#endif
}

void func_001B7FE0(void);

void func_001B69C0(void) {
    func_001AC160(-1, (s32)(256.0f * (D_00306590.seVol / 7.0f)));
    func_001B7FE0();
}

extern u8 D_3938F0[0xF0];

void func_001B7FE0(void) {
    memset(D_3938F0, 0, sizeof(D_3938F0));
}

/* Start a session's options from the saved ones. */
void func_001B9240(void) {
    F1_ONLY(D_00306590.unkB5 = 0;)
    D_00306590.unk3D = 0;
    F2_ONLY(D_00306590.unk3 = 0;)
    D_00306590.unkF = 1;
    D_00306590.unkC = 1;
    GAME(D_00306590.unk3 = 0, D_00306590.unkB5 = 1);
    D_00306590.unk4 = 1;
    D_00306590.unk7 = 0;
    D_00306590.unk8 = 0;
    D_00306590.unk2 = 1;
    D_00306590.unk1 = 0;
    D_00306590.unk6 = 1;
    D_00306590.unkB = 1;
    D_00306590.sound = D_00306390[0];
    D_00306590.bgmVol = D_00306390[1];
    D_00306590.seVol = D_00306390[2];
    D_00306590.unk2C = D_00306390[3];
    D_00306590.vibration = D_00306390[4];
    D_00306590.adjustX = D_00306390[6];
    D_00306590.adjustY = D_00306390[7];
    D_00306590.brightness = D_00306390[5];
    func_001AE0A0();
    D_00306590.online = 0;
    D_00306590.unk1A = 0xFFFF;
    D_00306590.unk18 = 0;
    D_00306590.unk19 = 0;
    D_00306590.unk1C = 0;
    D_00306590.unk1E = 0;
    D_00306590.unk20 = 0;
    D_00306590.unk22 = 0;
    D_00306590.unk24 = 0;
    D_00306590.unk26 = 0;
    D_00306590.unk28 = 0;
    D_00306590.unk29 = 0;
    D_00306590.unk2A = 0;
    D_00306590.unk3A = 0;
    D_00306590.unk3B = 0;
    func_001B6990(0x1B);
    func_001B6990(0x50);
    func_001B6990(0x51);
    func_001B6990(0x54);
    func_001AE9D0(D_00306590.adjustX, D_00306590.adjustY);
    func_001B6D70(D_00306590.sound);
    func_001B6DA0(D_00306590.seVol);
    func_001B6E30(D_00306590.bgmVol);
}

/* Stop streams that are playing */
void func_001AD470(void) {
    s32 i = 0;
    void **h;

    do {
        h = &D_0029B0B8[i];
        if (*h != NULL F1_ONLY(&& ADXT_GetStat(*h) == 3)) {
            D_0029B060[i].active = 0;
            F2_ONLY(D_0029B060[i].started = 0;)
            ADXT_Pause(*h, 0);
            ADXT_Stop(*h);
        }
        i++;
    } while (i < 3);
}

extern s32 D_0023BB10;   /* streams created */
extern u32 D_0023BB18[];
extern s8 D_00239F50[3]; /* channels per stream */
void func_001AE9E0(u32 *mark);
u32 func_001AE950(u32 size);
void func_00132908(void *adxt, s32 n);

/* ADXT_CALC_WORK for one stream: input buffer for 1.2 MB (stereo) or 0.6 MB (mono) a second,
   sector aligned, plus the output buffer. */
#define ADX_WORK(nch, ibuf) ((nch) * 0x40C0 + (((ibuf) + 0x800) / 0x800) * 0x800 + 0x24 + 0x40)

#ifdef NON_MATCHING   /* work-size arithmetic schedules differently */
s32 func_001ACEA0(void) {
    s32 i;
    AdxStream *s;
    s32 size;

    i = 2;
    if (D_0023BB10 != 0) {
        func_001AD470();
        return -1;
    }
    do {
        D_0029B050[i] = 0;
        i--;
    } while (i >= 0);
    memset(D_0029B060, 0, sizeof(D_0029B060));
    func_001AE9E0(D_0023BB18);
    for (i = 0; i < 3; i++) {
        s = &D_0029B060[i];
        s->active = 0;
        if (i == 0) {
            s->target = s->vol = D_00306590.bgmVol * 127 / 100;
            s->fvol = (f32)(D_00306590.bgmVol * 127) / 100.0f;
        } else {
            s->target = s->vol = D_00306590.seVol * 127 / 100;
            s->fvol = (f32)(D_00306590.seVol * 127) / 100.0f;
        }
        s->speed = 0;
        s->nch = D_00239F50[i];
        if (s->nch == 2) {
            size = ADX_WORK(s->nch, s->nch * 1200000 / 44 * 5);
        } else {
            size = ADX_WORK(s->nch, s->nch * 600000 / 44 * 4);
        }
        D_0029B0A8[i] = (void *)func_001AE950(size);
        while ((D_0029B0B8[i] = ADXT_Create(s->nch, D_0029B0A8[i], size)) == NULL) {
        }
        if (s->nch == 2) {
            ADXT_SetReloadSct(D_0029B0B8[i], 25);
        }
        func_00132908(D_0029B0B8[i], 2);
        ADXT_SetSvrFreq(D_0029B0B8[i], 30);
    }
    D_0023BB10 = 1;
    return 0;
}
#endif

s32 func_001AA5C0(const char *name);
s32 func_001B6980(s32 slot);

/* Sets stream n's volume now (vol 0-127, scaled by its set volume), stopping any fade. */
/* Pauses stream n. */
s32 func_001AD190(s32 n) {
    D_0029B060[n].active = 1;
    ADXT_Pause(D_0029B0B8[n], 1);
    return 0;
}

/* Stops stream n. */
s32 func_001AD420(s32 n) {
    D_0029B060[n].active = 0;
    ADXT_Stop(D_0029B0B8[n]);
    return 0;
}

/* Lets go of stream n. */
void func_001ADD90(s32 n) {
    if (func_001B6980(0xE) == 0) {
        if (D_0029B0B8[n] != NULL) {
            func_0012A628(D_0029B0B8[n]);
            ADXT_Stop(D_0029B0B8[n]);
        }
    }
}

s32 func_001AD260(s32 n, s32 vol) {
    s32 v;

    v = (s32)(((f32)vol / 127.0f) * (f32)D_0029B060[n].target) & 0x7F;
    ADXT_SetOutVol(D_0029B0B8[n], D_00216570[v] / 10);
    D_0029B060[n].vol = v;
    D_0029B060[n].fvol = v;
    D_0029B060[n].speed = 0.0f;
    return 0;
}

/* The next start of stream n waits for func_001AD9D0. */
void func_001AD960(s32 n) {
    D_0029B060[n].wait = 1;
    ADXT_SetWaitPlayStart(D_0029B0B8[n], D_0029B060[n].wait);
    D_0029B060[n].started = 0;
}

/* Lets stream n play, at its set volume. */
void func_001AD9D0(s32 n) {
    D_0029B060[n].wait = 0;
    ADXT_SetWaitPlayStart(D_0029B0B8[n], D_0029B060[n].wait);
    func_001AD260(n, D_0029B060[n].target);
    D_0029B060[n].started = 0;
}

/* Starts an ADX file on stream n, paused until func_001ADC30: by name from partition 3, or
   (byId) file `file` of partition ptid (0 if negative). */
void func_001ADA60(s32 n, s32 byId, s32 file, s32 ptid) {
    s32 fid;
    ADXT *h;

    if (byId == 0) {
        fid = func_001AA5C0((const char *)file);
        if (fid < 0) {
            return;
        }
    }
    h = &D_0029B0B8[n];
    if (*h != NULL && func_001B6980(0xE) == 0) {
        func_001AD260(n, D_0029B060[n].target);
        func_001AD960(n);
        if (byId == 1) {
            if (ptid < 0) {
                ADXT_StartAfs(*h, 0, file);
            } else {
                ADXT_StartAfs(*h, ptid, file);
            }
        } else {
            ADXT_StartAfs(*h, 3, fid);
        }
        D_0029B060[n].started = 1;
        ADXT_Pause(*h, 0);
    }
}

/* Whether stream n is ready to start (1 when there's nothing to wait for). */
s32 func_001ADBA0(s32 n) {
    if (func_001B6980(0xE) != 0) {
        return 1;
    }
    if (D_0029B0B8[n] == NULL) {
        return 1;
    }
    if (D_0029B060[n].started == 0) {
        return 1;
    }
    return ADXT_IsReadyPlayStart(D_0029B0B8[n]);
}

/* Starts stream n playing. */
void func_001ADC30(s32 n) {
    if (func_001B6980(0xE) == 0 && D_0029B0B8[n] != NULL) {
        func_001AD9D0(n);
    }
}

/* One more file (of partition 3) for stream n to play after the ones before it. */
void func_001ADC80(s32 n, const char *name) {
    s32 fid;

    if (func_001B6980(0xE) == 0 && D_0029B0B8[n] != NULL) {
        fid = func_001AA5C0(name);
        if (fid >= 0) {
            func_0012A3F8(D_0029B0B8[n], 3, fid);
        }
    }
}

/* Plays them. */
void func_001ADD00(s32 n) {
    if (func_001B6980(0xE) == 0 && D_0029B0B8[n] != NULL) {
        func_0012A630(D_0029B0B8[n]);
        func_0012A570(D_0029B0B8[n], 0);
        func_0012A4C0(D_0029B0B8[n]);
        func_001AD260(n, D_0029B060[n].target);
    }
}

void func_001AD680(s32 n, s32 limit, s32 frames);
#ifdef NON_MATCHING   /* the original computes n * 0x18 once */
/* Fades stream n's volume to limit (at most its set volume) over the given frames. */
void func_001AD680(s32 n, s32 limit, s32 frames) {
    if (D_0029B060[n].target < limit) {
        limit = D_0029B060[n].target;
    }
    D_0029B060[n].speed = ((f32)limit - D_0029B060[n].fvol) / (f32)frames;
    D_0029B060[n].limit = limit;
}
#endif

/* Whether stream n is fading. */
s32 func_001AD700(s32 n) {
    if (D_0029B060[n].speed == 0.0f) {
        return 0;
    }
    return 1;
}

s32 func_001AF500(void) {
    return D_00306590.online;
}

/* 1 when Options.unk3B is 1 or 2 */
s32 func_001AF510(void) {
    s8 x = D_00306590.unk3B;

    if (x == 1 || x == 2) {
        return 1;
    }
    return 0;
}

/* 1 offline (SINGLE.BIN), 0 online */
s32 func_001AF4D0(void) {
    return func_001AF500() == 0;
}

/* Whether player o is played here: offline the first (the others are partners), online ours. */
s32 func_001AF540(DrawObjFull *o);
#ifdef NON_MATCHING   /* the compiler folds the returns into set-if-equal */
s32 func_001AF540(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (func_001AF4D0() == 1) {
        if (o->kind != 0) {
            return 0;
        }
        return 1;
    }
    if (D_0048BF60.unk1D == o->kind) {
        return 1;
    }
    return 0;
}
#endif

/* Offline: whether o is one of our partners. */
s32 func_001AF5C0(DrawObjFull *o);
#ifdef NON_MATCHING   /* returns the 1 it compared with */
s32 func_001AF5C0(DrawObjFull *o) {
    if (o->type != 0) {
        return 0;
    }
    if (func_001AF4D0() == 1) {
        if (o->kind == 0) {
            return 0;
        } else {
            return 1;
        }
    }
    return 0;
}
#endif

extern u32 D_0023BE14;          /* players */
extern u8 D_00476DC5[];         /* per player: a pending reset (D_00470090 + 0x6D35) */
extern u8 D_00470090[];
typedef struct {
    u8 unk0[GAME(0x6D35, 0x7545)];
    u8 pend;
} PendAt;
extern DrawObjFull D_00476DD0[];
void func_00540750(DrawObjFull *o);

/* The players whose reset is pending: offline all of them, online ours. */
void func_001AF620(void) {
    u32 i;
    u8 k;

    if (func_001AF4D0() == 1) {
        for (i = 0; i < D_0023BE14; i++) {
            if (((PendAt *)(D_00470090 + i))->pend != 0) {
                func_00540750(&D_00476DD0[i]);
                ((PendAt *)(D_00470090 + i))->pend = 0;
            }
        }
        return;
    }
    k = D_0048BF60.unk1D;
    if (D_00476DC5[k] != 0) {
        func_00540750(&D_00476DD0[k]);
        D_00476DC5[D_0048BF60.unk1D] = 0;
    }
}

void func_008201D0(s32 a);    /* SINGLE.BIN */
void func_00821B50(s32 a);    /* NETAQ.BIN */
void func_00820200(void);     /* SINGLE.BIN */
void func_00821D60(void);     /* NETAQ.BIN */
void func_00820820(void);     /* SINGLE.BIN */
void func_00822760(void);     /* NETAQ.BIN */
s32 func_00821750(void);      /* SINGLE.BIN */
s32 func_00820F20(void);      /* NETAQ.BIN */
s32 func_00821D00(s32 i);     /* SINGLE.BIN */
s32 func_00821570(s32 i);     /* NETAQ.BIN */

void func_00821170(s32 to, void *msg, s32 kind, s32 a3);  /* SINGLE.BIN */
void func_00820860(s32 to, void *msg, s32 kind, s32 a3);  /* NETAQ.BIN */

/* Sends a message to the others (offline: to the partners' code). */
void func_001AF000(s32 to, void *msg, s32 kind, s32 a3) {
    switch (func_001AF500()) {
    case 0:
        func_00821170(to, msg, kind, a3);
        break;
    case 1:
        func_00820860(to, msg, kind, a3);
        break;
    case 2:
    case 3:
        break;
    }
}

void func_00821B10(s32 player, s32 a, s32 b);  /* SINGLE.BIN */
void func_00821400(u8 who, u8 room, s32 set);   /* NETAQ.BIN */
void func_008212F0(s32 player, s32 a, s32 b);  /* NETAQ.BIN */

/* Player leaves the room (the others are told). */
void func_001AF240(s32 player) {
    switch (func_001AF500()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
        func_008212F0(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Player is out of the match (gone 0: he isn't in a room any more either). */
void func_001AF2C0(s32 player);
#ifdef NON_MATCHING   /* first draft */
void func_001AF2C0(s32 player) {
    switch (func_001AF500()) {
    case 0:
        func_00821B10(player, 0, 0);
        break;
    case 1:
        func_00821400(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}
#endif

/* The session is up (always, outside the network modes). */
s32 func_001AF0A0(void) {
    switch (func_001AF500()) {
    case 0:
        return func_00821750();
    case 1:
        return func_00820F20();
    case 2:
    case 3:
        break;
    }
    return 1;
}

/* Player i is in the session. */
s32 func_001AF110(s32 i) {
    switch (func_001AF500()) {
    case 0:
        return func_00821D00(i);
    case 1:
        return func_00821570(i);
    case 2:
    case 3:
        break;
    }
    return i == 0;
}

s32 func_00821C80(s32 i);      /* SINGLE.BIN */
s32 func_008214F0(s32 i);      /* NETAQ.BIN */

/* Player i is around (always, outside the network modes). */
s32 func_001AF3C0(s32 i) {
    switch (func_001AF500()) {
    case 0:
        return func_00821C80(i);
    case 1:
        return func_008214F0(i);
    case 2:
    case 3:
        break;
    }
    return 1;
}

s32 func_00821D20(s32 room);   /* SINGLE.BIN */
s32 func_00821590(s32 room);   /* NETAQ.BIN */

/* Which player is in room (-1: nobody; outside the network modes, us when it's ours). */
s32 func_001AF440(s32 room) {
    switch (func_001AF500()) {
    case 0:
        return func_00821D20(room);
    case 1:
        return func_00821590(room);
    case 2:
    case 3:
        break;
    }
    return D_00306590.unk1C == room ? 0 : -1;
}

/* Hands a call to the loaded game mode's overlay. */
void func_001AEDC0(s32 a) {
    switch (func_001AF500()) {
    case 0:
        func_008201D0(a);
        break;
    case 1:
        func_00821B50(a);
        break;
    case 2:
    case 3:
        break;
    }
}

/* Once a frame: the game mode overlay's work. */
void func_001AEEA0(void) {
    if (D_00306590.unk3A == 0) {
        return;
    }
    switch (func_001AF500()) {
    case 0:
        if (D_0048BF60.unkC4 == 0) {
            func_00820200();
        }
        break;
    case 1:
        func_00821D60();
        break;
    case 2:
    case 3:
        break;
    }
}

/* Once a frame, after the game's work: the game mode overlay's. */
void func_001AEF80(void) {
    if (D_00306590.unk3A == 0) {
        return;
    }
    switch (func_001AF500()) {
    case 0:
        if (D_0048BF60.unkC4 == 0) {
            func_00820820();
        }
        break;
    case 1:
        func_00822760();
        break;
    case 2:
    case 3:
        break;
    }
}

void func_00820F30(void);     /* NETAQ.BIN */
void func_00821950(u8 player, s32 a, s32 b);  /* SINGLE.BIN */
void func_00821130(u8 player, s32 a, s32 b);  /* NETAQ.BIN */

void func_001AF190(void) {
    if (func_001AF500() == 1) {
        func_00820F30();
    }
}

/* A player is in the room now. */
void func_001AF1C0(u8 player) {
    switch (func_001AF500()) {
    case 0:
        func_00821950(player, 0, 0);
        break;
    case 1:
        func_00821130(player, 0, 0);
        break;
    case 2:
    case 3:
        break;
    }
}

void func_00820AA0(void);     /* SINGLE.BIN */
void func_008229C0(void);     /* NETAQ.BIN */

void func_001AEE30(void) {
    switch (func_001AF500()) {
    case 0:
        func_00820AA0();
        break;
    case 1:
        func_008229C0();
        break;
    case 2:
    case 3:
        break;
    }
}

void func_0012BC38(void);    /* CRI ADX: run the server */

#ifdef NON_MATCHING   /* first draft: one instruction short, fade-end test scheduled differently */
/* Volume fades of the three ADX streams, once a frame. */
void func_001AD740(void) {
    s32 i;
    s32 j;
    void **h;
    AdxStream *s;
    f32 v;
    s32 vol;

    D_00306590.adxBusy = 0;
    i = 0;
    if (func_001B6980(0xE) == 0) {
        for (j = 0, h = D_0029B0B8; j < 3; j++, h++) {
            if (h != NULL && ((vol = ADXT_GetStat(*h)) == 1 || vol == 2)) {
                D_00306590.adxBusy = 1;
                break;
            }
        }
        i = 0;
    }
    do {
        s = &D_0029B060[i];
        if (s->active == 0 && s->speed != 0.0f) {
            v = s->fvol + s->speed;
            if (v < 0.0f) {
                v = 0.0f;
            }
            vol = (v / 127.0f) * s->target;
            if (s->target < vol) {
                vol = s->target;
                v = s->target;
            }
            if (vol != s->vol) {
                ADXT_SetOutVol(D_0029B0B8[i], D_00216570[vol & 0x7F] / 10);
            }
            s->vol = vol;
            s->fvol = v;
            if ((s->vol >= s->limit && s->speed > 0.0f) || (s->vol <= s->limit && s->speed < 0.0f)) {
                s->speed = 0.0f;
            }
        }
        i++;
    } while (i < 3);
    func_0012BC38();
}
#endif

extern u16 D_0023BBA0;      /* random seed (game) */
extern u16 D_0023BB9C;      /* random seed (sounds, effects) */
extern u8 D_0023BB28;

/* Random numbers: 0 the game seed as is, 1 and 3 the next number from each generator
   (x * 176 mod 65363), 2 a byte the game keeps. */
u16 func_001ADEF0(s32 which) {
    u32 x;

    switch (which) {
    case 0:
        return D_0023BBA0;
    case 1:
        x = D_0023BB9C;
        if (x == 0) {
            x = 1;
        }
        x = (x * 176) % 0xFF53u;
        D_0023BB9C = x;
        return x;
    case 2:
        return D_0023BB28;
    case 3:
        x = D_0023BBA0;
        if (x == 0) {
            x = 1;
        }
        x = (x * 176) % 0xFF53u;
        D_0023BBA0 = x;
        return x;
    }
    return 0;
}

extern s32 D_0048BFB4[];    /* the music on each stream */
s32 func_001ACCC0(s32 n, s32 fid, s32 ptid);
s32 func_00132430(ADXT adxt, s32 a);
s32 func_00132A30(ADXT adxt);

/* What stream n is doing: 0 its ADXT status, 1 its volume, 2 / 3 two more of its handle's,
   4 whether it's in use. */
s32 func_001AD570(s32 n, s32 what) {
    s32 r = 0;

    switch (what) {
    case 0:
        r = ADXT_GetStat(D_0029B0B8[n]);
        break;
    case 1:
        r = D_0029B060[n].vol;
        break;
    case 2:
        r = func_00132430(D_0029B0B8[n], 0);
        break;
    case 3:
        r = func_00132A30(D_0029B0B8[n]);
        break;
    case 4:
        r = D_0029B060[n].active;
        break;
    }
    return r;
}
s32 func_001AD1E0(s32 n);

s32 func_001B87F0(s32 n, s32 bgm, s32 c);
#ifdef NON_MATCHING   /* branch operand order */
/* Plays music `bgm` on stream n; if it's already playing (paused), fades it back in. */
F2_ONLY(void F2_func_001B98E0(s32 n, s32 bgm, s32 c);)

#ifdef NON_MATCHING   /* first draft */
s32 func_001B87F0(s32 n, s32 bgm, s32 c) {
    s32 r;

    if (D_0048BFB4[n] != bgm) {
        D_0048BFB4[n] = bgm;
        GAME(func_001ACCC0, F2_func_001B98E0)(n, bgm, c);
        return 0;
    }
    if (func_001AD570(n, 4) != 0) {
        r = func_001AD570(n, 0);
        if (r == 0 || r == 5) {
            GAME(func_001ACCC0, F2_func_001B98E0)(n, bgm, c);
        } else {
            func_001AD1E0(n);
            func_001AD680(n, 0x7F, 0x3C);
            return 1;
        }
    } else {
        GAME(func_001ACCC0, F2_func_001B98E0)(n, bgm, c);
    }
    return 0;
}
#endif
#endif

/* Starts file `fid` of partition ptid (0 if negative) on stream n at its set volume. */
s32 func_001ACCC0(s32 n, s32 fid, s32 ptid) {
    ADXT *h;

    if (func_001B6980(0xE) != 0) {
        return 0;
    }
    if (func_001B6980(0xA) != 0 && n == 0) {
        return 0;
    }
    func_001AD260(n, D_0029B060[n].target);
    if (ptid < 0) {
        h = &D_0029B0B8[n];
        ADXT_StartAfs(*h, 0, fid);
    } else {
        h = &D_0029B0B8[n];
        ADXT_StartAfs(*h, ptid, fid);
    }
    ADXT_Pause(*h, 0);
    D_0029B060[n].active = 0;
    return 0;
}

extern s32 *D_00217084[];   /* D_00217080[1] */
s32 func_001B7B50(f32 *pos, s32 *tbl, s32 *vol, s32 *pan);

/* Says voice clip id for o on stream 2 (its character's archive, 5 for any but players), at the
   volume its distance gives (table 1); -1 if there's none or the stream is busy. */
s32 func_001B88D0(DrawObjFull *o, s32 n, s32 id) {
    s32 vol;
    s32 pan;
    s32 c;
    s32 c2;

    if (id < 0) {
        return -1;
    }
    c = GAME(5, 4);
    if (o->type == 0) {
        c = o->kind;
    }
    if (D_0048BF60.unkA1[c] == 0) {
        return -1;
    }
    F2_ONLY(if (id >= 0xC8) id = 0;)
    c2 = func_001AD570(GAME(2, n + 1), 0);
    if (c2 == 1 || c2 == 2) {
        return -1;
    }
    if (func_001B87F0(GAME(2, n + 1), id, c + 5) == 0) {
        if (func_001B7B50(o->unk38, D_00217084[0], &vol, &pan) == 0) {
            func_001AD260(GAME(2, n + 1), 0);
            return 0;
        }
        F2_ONLY(if (o->unk1E2 != D_00476DD0[D_0048BF60.unk1D].unk1E2) vol /= 3;)     /* (in another room) */
        func_001AD260(GAME(2, n + 1), vol);
    }
    return 0;
}

extern char D_00231B18[];

/* Starts the stream for an event on the BGM stream (paused until it is ready). */
void func_001ADDF0(void) {
    s32 fid;

    if (D_0029B0B8[0] == NULL) {
        return;
    }
    func_001AD260(0, D_0029B060[0].target);
    func_001AD960(0);
    D_0029B060[0].started = 1;
    ADXT_Pause(D_0029B0B8[0], 0);
    fid = func_001AA5C0(D_00231B18);
    if (fid != -1) {
        ADXT_StartAfs(D_0029B0B8[0], 3, fid);
    }
}

/* Player p's voice archive (the name it builds is left unused). */
extern char D_00231FB0[];   /* "vo001%02d.afs" */
s32 func_001AA720(s32 player, s32 kind);

void func_001B8AC0(s32 player, s32 kind) {
    char name[0x100];

    if (player < 5) {
#ifdef VERSION_F2
        sprintf(name, D_00231FB0, 2, kind);
#else
        sprintf(name, D_00231FB0, kind);
#endif
        if (func_001AA720(player, kind) != 0) {
            D_0048BF60.unkA1[player] = kind + 1;
            return;
        }
        D_0048BF60.unkA1[player] = 0;
    }
}

/* Each character in the game is handed its pad. */
#include "object.h"

extern s8 D_0023BB90;
extern DrawObjFull D_00476DD0[];
s32 func_001A12B0(s32 pad);
extern s8 D_0023BB38[8];         /* per character: its pad */

void func_001AFB90(DrawObjFull *obj, s8 pad) {
    D_0023BB38[obj->kind] = pad;
}

void func_001AFBB0(void) {
    s8 pad;
    s8 n;
    DrawObjFull *obj;

    for (pad = 0, n = 0; pad < D_0023BB90; pad++) {
        if (func_001A12B0(pad) == 1) {
            obj = &D_00476DD0[n];
            if (obj->active != 0) {
                n++;
                func_001AFB90(obj, pad);
            }
        }
    }
}

/* A sound at a place (an SE on bank 2, or music on stream 1): its volume and pan follow the
   listener (func_001B7B50), eased over 4 frames. */
typedef struct PlacedSound {
    s8 active;          /* 0x00 */
    s8 kind;            /* 0x01: 0 an SE, else music */
    GAME_T(s8, u8) id;  /* 0x02 */
    s8 unk3;
    s8 state;           /* 0x04 */
    u8 unk5[3];
    s16 tVol;           /* 0x08: frames of easing left */
    s16 tPan;           /* 0x0A */
    s32 curVol;         /* 0x0C */
    s32 curPan;         /* 0x10 */
    s32 vol;            /* 0x14: what it eases to */
    s32 pan;            /* 0x18 */
    f32 stepVol;        /* 0x1C */
    f32 stepPan;        /* 0x20 */
    void *thing;        /* 0x24: (kind 2's) */
    void (*fn)(struct PlacedSound *s); /* 0x28 */
    f32 pos[3];         /* 0x2C */
    s16 unk38;          /* 0x38: D_00239F90 entry */
} PlacedSound;

extern s8 D_00239F90[8];
extern s32 *D_00217080[];
/* A placed sound's volume (from tbl, one entry per 300 units, eased between) and pan (from where
   pos is on screen) as the camera hears it: 0 when out of range (4800) or silent. */
extern f32 D_003062E0[16];      /* the camera's view matrix */
extern f32 D_00239CFC;
void func_00190E00(f32 *out, const f32 *m);
void func_0018F7C0(f32 *m);
void func_001AE9C0(s32 cmd, u32 arg);
void func_00191A10(f32 *out, const f32 *v);
f32 func_00191BC0(f32 x);
f32 func_00341860(f32 x);

s32 func_001B7B50(f32 *pos, s32 *tbl, s32 *vol, s32 *pan) {
    f32 d;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 p;
    s32 i;
    s32 v;
    f32 scr[4];
    Mat44 m;
    f32 inv[16];

    func_00190E00(inv, D_003062E0);
    dx = pos[0] - inv[12];
    dy = pos[1] - inv[13];
    dz = pos[2] - inv[14];
    d = func_00341860(dx * dx + dy * dy + dz * dz);
    p = 0x3F;
    *pan = p;
    *vol = 0;
    if (!(d < 4800.0f)) {
        return 0;
    }
    if (d <= 100.0f) {
        v = tbl[0];
    } else {
        func_0018F7C0((f32 *)&m);
        func_001AE9C0(0x1A, (u32)&m);
        func_00191A10(scr, pos);
        if (scr[0] < 0.0f) {
            scr[0] = 0.0f;
        }
        if (!(scr[0] <= 640.0f)) {
            scr[0] = 640.0f;
        }
        if (scr[3] < 0.0f) {
            scr[0] = 640.0f - scr[0];
        }
        p = scr[0] / D_00239CFC;
        i = func_00191BC0(d / 300.0f);
        v = tbl[i] - (s32)((d - 300.0f * i) / 300.0f * (tbl[i] - tbl[i + 1]));
        if (v == 0) {
            return 0;
        }
    }
    *vol = v;
    *pan = p;
    return 1;
}
s32 func_001ABAA0(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2, s32 flag);
s32 func_001ABE10(s32 bank, s32 id, s32 unused, u32 vol, s32 pan, s32 unused2);

void func_001B8230(PlacedSound *s) {
    s32 k = D_00239F90[s->unk38];
    s32 r;
    s32 changed;
    s32 vol;
    s32 pan;

    switch (s->state) {
    case 0:
        s->state++;
        r = func_001B7B50(s->pos, D_00217080[k], &s->vol, &s->pan);
        s->curVol = s->vol;
        s->curPan = s->pan;
        if (s->kind == 0) {
            func_001ABAA0(2, s->id, 0, s->vol, s->pan, -1, 0);
            func_001ABE10(2, s->id, 0, s->vol, s->pan, 0x2000);
        } else if (func_001B87F0(GAME(1, 0), s->id, 4) == 0) {
            if (r == 0) {
                func_001AD260(GAME(1, 0), 0);
            } else {
                func_001AD260(GAME(1, 0), s->vol);
            }
        }
        s->tVol = 4;
    case 1:
        func_001B7B50(s->pos, D_00217080[k], &vol, &pan);
        if (s->vol != vol) {
            s->stepVol = (vol - s->curVol) / 4.0f;
            s->vol = vol;
            s->tVol = 4;
        }
        if (s->pan != pan) {
            s->stepPan = (pan - s->curPan) / 4.0f;
            s->pan = pan;
            s->tPan = 4;
        }
        changed = 0;
        if (s->tVol != 0) {
            if (--s->tVol == 0) {
                s->curVol = s->vol;
            } else {
                s->curVol = s->curVol + s->stepVol;
            }
            changed = 1;
        }
        if (s->tPan != 0) {
            if (--s->tPan == 0) {
                s->curPan = s->pan;
            } else {
                s->curPan = s->curPan + s->stepPan;
            }
            changed = 1;
        }
        if (changed) {
            if (s->kind == 0) {
                func_001ABE10(2, s->id, 0, s->curVol, s->curPan, 0x2000);
            } else if (func_001AD700(GAME(1, 0)) == 0) {
                func_001AD260(GAME(1, 0), s->curVol);
            }
        }
        break;
    }
}

extern PlacedSound D_003938F0[4];
s32 func_001B6F10(s32 sound);
void func_001B7A70(s32 bank, s32 id, s32 unused, f32 *pos, s32 k, s32 once, s32 flag);

/* A sound at pos from now on (stream: from the disc), in a free one of the room's four. */
void func_001B7EA0(s32 id, s32 stream, s32 hear, f32 *pos) {
    PlacedSound *s;
    s32 i;

    for (i = 0; i < 4; i++) {
        s = &D_003938F0[i];
        if (s->active == 0) {
            s->active = 1;
            s->kind = stream;
            if ((s8)stream != 0) {
                s->unk3 = 3;
            } else {
                s->unk3 = 0;
            }
            s->id = func_001B6F10(id);
            s->fn = func_001B8230;
            *(Vec3 *)s->pos = *(Vec3 *)pos;
            s->unk38 = hear;
            s->thing = NULL;
            break;
        }
    }
}

/* Where thing d is, by its type (0: it has no place). */
s32 func_001B8000(u8 *d, f32 *pos) {
    s32 r = 1;

    switch (d[2]) {
    case 0:
        *(Vec3 *)pos = *(Vec3 *)(d + 0x38);
        break;
    case 1:
        *(Vec3 *)pos = *(Vec3 *)(d + 0x38);
        break;
    case 2:
    case 3:
        *(Vec3 *)pos = *(Vec3 *)(d + 0x38);
        break;
    case 5:
        *(Vec3 *)pos = *(Vec3 *)(d + 0x70);
        break;
    case 9:
        *(Vec3 *)pos = *(Vec3 *)(d + 0x38);
        break;
    case 4:
    case 6:
    case 7:
    case 8:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    default:
        pos[2] = 0.0f;
        pos[1] = 0.0f;
        pos[0] = 0.0f;
        r = 0;
        break;
    }
    return r;
}

void func_001B7FD0(PlacedSound *s) {
    memset(s, 0, sizeof(*s));
}

/* Kind 1: one of three, now and then. */
void func_001B8510(PlacedSound *s) {
    s32 k = D_00239F90[s->unk38];
    s32 vol;
    s32 pan;

    switch (s->state) {
    case 0:
        s->state++;
        if (s->kind == 0) {
            func_001B7A70(2, s->id, 0, s->pos, 1, 0, 0);
            s->tVol = 4;
            s->tPan = 60;
        } else {
            func_001B7FD0(s);
        }
        /* fallthrough */
    case 1:
        if (--s->tPan < 0) {
            s->tPan = 60;
            func_001B7A70(2, s->id + func_001ADEF0(1) % 3, 0, s->pos, 1, 0, 0);
        }
        if (--s->tVol < 0) {
            s->tVol = 4;
            if (s->kind == 0) {
                if (func_001B7B50(s->pos, D_00217080[k], &vol, &pan) != 0) {
                    func_001ABE10(2, s->id, 0, vol, pan, 0x2000);
                }
            } else if (func_001B7B50(s->pos, D_00217080[k], &vol, &pan) != 0) {
                func_001AD260(GAME(1, 0), vol);
            }
        }
        break;
    }
}

/* Kind 2: with a thing. */
void func_001B86D0(PlacedSound *s) {
    s32 k = D_00239F90[1];
    f32 pos[3];
    s32 vol;
    s32 pan;
    s32 r = func_001B8000(s->thing, pos);

    switch (s->state) {
    case 0:
        s->state++;
        if (r != 0) {
            func_001B7A70(2, s->id, 0, pos, 1, 0, 0);
        } else {
            func_001B7A70(2, s->id, 0, NULL, 1, 0, 0);
            s->state = 2;
        }
        s->tVol = 4;
        /* fallthrough */
    case 1:
        if (--s->tVol < 0) {
            s->tVol = 4;
            if (func_001B7B50(pos, D_00217080[k], &vol, &pan) != 0) {
                func_001ABE10(2, s->id, 0, vol, pan, 0x2000);
            }
        }
        break;
    case 2:
        break;
    }
}

s32 func_00821C30(s32 player);  /* SINGLE.BIN's */
s32 func_008214A0(s32 player);  /* (online) */

/* Whether player is the one who decides for its room (offline: by SINGLE.BIN's list). */
s32 func_001AF340(s32 player) {
    switch (func_001AF500()) {
    case 0:
        return func_00821C30(player);
    case 1:
        return func_008214A0(player);
    case 2:
    case 3:
        break;
    }
    return 1;
}

/* Stream n goes on, at its set volume. */
s32 func_001AD1E0(s32 n) {
    func_001AD260(n, D_0029B060[n].vol);
    D_0029B060[n].active = 0;
    ADXT_Pause(D_0029B0B8[n], 0);
    return 0;
}

/* Stream n plays file `name` of the current partition. */
s32 func_001ACDD0(s32 n, const char *name) {
    s32 fid = func_001AA5C0(name);

    if (fid < 0) {
        return 0;
    }
    if (func_001B6980(0xE) != 0) {
        return 0;
    }
    if (func_001B6980(0xA) != 0 && n == 0) {
        return 0;
    }
    func_001AD260(n, D_0029B060[n].target);
    ADXT_StartAfs(D_0029B0B8[n], 3, fid);
    ADXT_Pause(D_0029B0B8[n], 0);
    return 0;
}

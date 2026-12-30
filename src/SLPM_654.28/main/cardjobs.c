#include "common.h"
#include "mcjob.h"

/* What the memory card job (hddwork.c) does besides checking and reading: writing the save, making
   its directory, formatting, deleting. Each step function is called every frame: -1 not done yet,
   0 done, 1 failed. */

s32 func_001BDB80(McJob *mc);
s32 func_001BDBB0(McJob *mc);
s32 func_001BDDB0(McJob *mc);
s32 func_001BDEA0(McJob *mc);
void func_001BE770(McJob *mc);
void func_001BF710(McJob *mc);
s32 sprintf(char *s, const char *f, ...);
u32 strlen(const char *s);
char *strcpy(char *d, const char *s);
void *memcpy(void *d, const void *s, u32 n);

extern McDirEntry D_00308BF0;
extern char D_00308C40[];       /* the path being deleted */
extern char D_00232368[];       /* "%s" and "/" and "*" */
extern char D_00232370[];       /* "%s/%s" */
extern char D_00232378[];       /* "%s" */

/* Makes the save's directory (there already: fine). */
s32 func_001BDF60(McJob *mc);
#ifdef NON_MATCHING   /* first draft */
s32 func_001BDF60(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (func_001BDB80(mc) < 0) {
            break;
        }
        if (sceMc2MkdirAsync(D_0023BBD8[mc->port], mc->path) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (func_001BDB80(mc) < 0) {
            break;
        }
        if ((mc->mcResult & 0xFFFF) == 0x11) {
            mc->mcResult = 0;
        } else if (mc->mcResult < 0) {
            mc->sub = 0;
            return 1;
        } else if (mc->protect != 0) {
            if (sceMc2ChmodAsync(D_0023BBD8[mc->port], mc->path, 0xF) < 0) {
                mc->sub = 0;
                return 1;
            }
            mc->sub++;
            break;
        }
        mc->sub = 0;
        return 0;
    case 2:
        if (func_001BDB80(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}
#endif

/* One card command: `start`, then its result. */
#define CARD_COMMAND(start) \
    switch (mc->sub) { \
    case 0: \
        if (func_001BDB80(mc) < 0) { \
            break; \
        } \
        if ((start) < 0) { \
            return 1; \
        } \
        mc->sub++; \
        break; \
    case 1: \
        if (func_001BDB80(mc) < 0) { \
            break; \
        } \
        mc->sub = 0; \
        return mc->mcResult < 0; \
    } \
    return -1;

s32 func_001BE0B0(McJob *mc) {
    CARD_COMMAND(sceMc2CreateFileAsync(D_0023BBD8[mc->port], mc->path))
}

s32 func_001BE160(McJob *mc);
#ifdef NON_MATCHING   /* registers */
s32 func_001BE160(McJob *mc) {
    CARD_COMMAND(sceMc2WriteFileAsync(D_0023BBD8[mc->port], mc->path, (void *)mc->buf, 0, mc->size))
}
#endif

s32 func_001BE220(McJob *mc) {
    CARD_COMMAND(sceMc2DeleteAsync(D_0023BBD8[mc->port], mc->path))
}

s32 func_001BE2D0(McJob *mc) {
    CARD_COMMAND(sceMc2FormatAsync(D_0023BBD8[mc->port]))
}

s32 func_001BE380(McJob *mc) {
    CARD_COMMAND(sceMc2UnformatAsync(D_0023BBD8[mc->port]))
}

/* Deletes the save: a directory's files one after another, then itself. */
s32 func_001BE430(McJob *mc);
#ifdef NON_MATCHING   /* first draft */
s32 func_001BE430(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (func_001BDB80(mc) < 0) {
            break;
        }
        if (mc->isDir == 0) {
            goto itself;
        }
    next:
        sprintf(D_00308C40, D_00232368, mc->path);
        mc->sub++;
        /* fallthrough */
    case 1:
        if (sceMc2GetDirAsync(D_0023BBD8[mc->port], D_00308C40, 0, 1, &D_00308BF0, &mc->count) < 0) {
            goto failed;
        }
        mc->sub++;
        break;
    case 2:
        if (func_001BDB80(mc) < 0) {
            break;
        }
        if (mc->mcResult < 0) {
            goto failed;
        }
        if (mc->count > 0) {
            sprintf(D_00308C40, D_00232370, mc->path, D_00308BF0.name);
            mc->flags = 0;
        } else {
        itself:
            sprintf(D_00308C40, D_00232378, mc->path);
            mc->flags = 1;
        }
        if (sceMc2DeleteAsync(D_0023BBD8[mc->port], D_00308C40) < 0) {
            goto failed;
        }
        mc->sub = 3;
        break;
    case 3:
        if (func_001BDB80(mc) < 0) {
            break;
        }
        if (mc->mcResult < 0) {
            goto failed;
        }
        mc->sub = 0;
        if (mc->flags == 0) {
            goto next;
        }
        return 0;
    }
    return -1;
failed:
    mc->sub = 0;
    return 1;
}
#endif

/* Lists the save's directory into mc->buf. */
s32 func_001BE600(McJob *mc) {
    switch (mc->sub) {
    case 0:
        if (func_001BDB80(mc) < 0) {
            break;
        }
        mc->count = 0;
        if (sceMc2GetDirAsync(D_0023BBD8[mc->port], mc->path, 0, 0x100, (McDirEntry *)mc->buf, &mc->count) < 0) {
            return 1;
        }
        mc->sub++;
        break;
    case 1:
        if (func_001BDB80(mc) < 0) {
            break;
        }
        mc->sub = 0;
        return mc->mcResult < 0;
    }
    return -1;
}

/* Starts job 1: which cards are there, over and over. */
void func_001BE7A0(void) {
    D_00308D80.step = 0;
    D_00308D80.sub = 0;
    D_00308D80.job = 1;
    D_00308D80.result = -1;
    D_00308D80.port = 0;
}

void func_001BE7E0(McJob *mc) {
    if (func_001BDBB0(mc) >= 0) {
        if (++mc->port >= mc->ports) {
            mc->port = 0;
        }
    }
}

/* The first step of most jobs: is there a card? */
#define CHECK_CARD() \
    switch (func_001BDBB0(mc)) { \
    case 0: \
        mc->result = MC_NO_CARD; \
        break; \
    case 3: \
        mc->result = MC_UNFORMATTED; \
        break; \
    case 1: \
    case 2: \
        mc->step++; \
        break; \
    }

/* Job 2: reads the save. */
void func_001BE8D0(McJob *mc) {
    switch (mc->step) {
    case 0:
        CHECK_CARD()
        break;
    case 1:
        switch (func_001BDDB0(mc)) {
        case 0:
            if (D_00308BF0.size != mc->size) {
                mc->step = 0;
                mc->result = MC_BAD_SAVE;
            } else {
                mc->step++;
            }
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_NO_SAVE;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        switch (func_001BDEA0(mc)) {
        case 0:
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    func_001BE770(mc);
}

/* Starts job 4: writes the save, buf its main file. */
#ifndef VERSION_F2
void func_001BED20(s32 port, s32 buf) {
    SaveDesc *d = D_00217560[D_00308D80.layout];

    D_00308D80.job = 4;
    D_00308D80.result = -1;
    D_00308D80.step = 0;
    D_00308D80.sub = 0;
    D_00308D80.file = 0;
    D_00308D80.port = port;
    D_00308D80.buf = buf;
    sprintf(D_00308D80.path, D_00232370, d->files[0].name, d->files[0].name);
    D_00308D80.size = d->files[0].size;
    D_00308D80.unkA8 = 1;
}
#else
/* (File 2's save has three files of its own, one behind the other in buf; only the first is written unless F2_func_001BFCB0 says otherwise.) */
void func_001BED20(s32 port, s32 buf) {
    s32 i;
    SaveFile *f;

    D_00308D80.job = 4;
    D_00308D80.result = -1;
    D_00308D80.step = 0;
    D_00308D80.sub = 0;
    D_00308D80.port = port;
    D_00308D80.file = 0;
    D_00308D80.skip = 0;
    for (i = MAIN_FILE; i < 7; i++) {
        f = &D_00217560[D_00308D80.layout]->files[i];
        f->data = buf;
        buf += f->size;
        if (i != MAIN_FILE) {
            D_00308D80.skip |= 1 << i;
        }
    }
    D_00308D80.unkA8 = 1;
}
#endif

/* Job 4: the directory, then each file: looked for, (another size: deleted,) made and written; the
   icons (used 1) only when they aren't there. */
void func_001BEDD0(McJob *mc);
#ifdef NON_MATCHING   /* first draft */
void func_001BEDD0(McJob *mc) {
    SaveDesc *d = D_00217560[mc->layout];

    switch (mc->step) {
    case 0:
        switch (func_001BDBB0(mc)) {
        case 0:
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->result = MC_UNFORMATTED;
            break;
        case 1:
        case 2:
            mc->step++;
            func_001BF710(mc);
            sprintf(mc->path, D_00232378, GAME(d->files[0].name, mc->dir));
            mc->protect = d->protect;
            break;
        }
        break;
    case 1:
        switch (func_001BDF60(mc)) {
        case 0:
            mc->step++;
            mc->file = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
    file:
        mc->used = d->files[mc->file].used;
        if (mc->used == 0) {
            goto next;
        }
        sprintf(mc->path, D_00232370, GAME(d->files[0].name, mc->dir), d->files[mc->file].name);
        if (GAME(mc->file > 0, 1)) {
            mc->buf = d->files[mc->file].data;
        }
        mc->size = d->files[mc->file].size;
        mc->step++;
        /* fallthrough */
    case 3:
        switch (func_001BDDB0(mc)) {
        case 0:
            F2_ONLY(if (mc->skip & (1 << mc->file)) goto next;)
            if (D_00308BF0.size != mc->size) {
                mc->step++;
            } else if (mc->used == 1) {
                goto next;
            } else {
                mc->step += 3;
            }
            break;
        case 1:
            mc->step += 2;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 4:
        switch (func_001BE220(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 5:
        switch (func_001BE0B0(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 6:
        switch (func_001BE160(mc)) {
        case 0:
        next:
            if (++mc->file < GAME(5, 7)) {
                mc->step = 2;
                goto file;
            }
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    func_001BE770(mc);
}
#endif

/* Starts job 5: formats the card. */
void func_001BF110(s32 port) {
    D_00308D80.port = port;
    D_00308D80.step = 0;
    D_00308D80.job = 5;
    D_00308D80.result = -1;
    D_00308D80.unkA8 = 1;
    D_00308D80.sub = 0;
}

/* The jobs that are one command. */
#define ONE_STEP(f) \
    switch (mc->step) { \
    case 0: \
        switch (f(mc)) { \
        case 0: \
            mc->result = 0; \
            break; \
        case 1: \
            mc->result = MC_BROKEN; \
            break; \
        } \
        break; \
    } \
    func_001BE770(mc);

void func_001BF150(McJob *mc) {
    ONE_STEP(func_001BE2D0)
}

void func_001BF1C0(McJob *mc) {
    ONE_STEP(func_001BE380)
}

/* Job 7: deletes the save if it is there. */
void func_001BF230(McJob *mc) {
    switch (mc->step) {
    case 0:
        CHECK_CARD()
        break;
    case 1:
        switch (func_001BDDB0(mc)) {
        case 0:
            mc->step++;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_NO_SAVE;
            break;
        case 2:
            mc->step = 0;
            mc->result = MC_NO_CARD;
            break;
        case 3:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    case 2:
        switch (func_001BE430(mc)) {
        case 0:
            mc->step = 0;
            mc->result = 0;
            break;
        case 1:
            mc->step = 0;
            mc->result = MC_BROKEN;
            break;
        }
        break;
    }
    func_001BE770(mc);
}

void func_001BF3A0(McJob *mc) {
    ONE_STEP(func_001BE430)
}

/* Job 9: lists the save's files (the result: how many). */
void func_001BF480(McJob *mc);
#ifdef NON_MATCHING   /* first draft */
void func_001BF480(McJob *mc) {
    switch (mc->step) {
    case 0:
        CHECK_CARD()
        break;
    case 1:
        switch (func_001BE600(mc)) {
        case 0:
            mc->step = 0;
            mc->result = mc->count;
            break;
        case 1:
            mc->step = 0;
            switch (mc->mcResult & 0xFFFF) {
            case 0x9002:
                mc->result = MC_BAD_SAVE;
                break;
            case 2:
                mc->result = MC_NO_SAVE;
                break;
            case 0x13:
                mc->result = MC_NO_CARD;
                break;
            default:
                mc->result = MC_BROKEN;
                break;
            }
            break;
        }
        break;
    }
    func_001BE770(mc);
}
#endif

/* The card in the port: 0 none, 1, 2 there, 3 unformatted. */
s32 func_001BF5C0(s32 port) {
    return D_00308D80.card[port];
}

/* Whether the port's card was changed. */
s32 func_001BF5F0(s32 port) {
    return D_00308D80.newCards & (1 << port);
}

/* icon.sys: how the save looks in the console's browser. */
typedef struct {
    char magic[4];      /* "PS2D" */
    u16 unk4;
    u16 lineBreak;      /* 0x06 */
    u8 unk8[4];
    s32 opacity;        /* 0x0C */
    s32 bg[4][4];       /* 0x10 */
    f32 lightDir[3][4]; /* 0x50 */
    f32 light[3][4];    /* 0x80 */
    f32 ambient[4];     /* 0xB0 */
    char title[0x44];   /* 0xC0 */
    char icon[0x40];    /* 0x104 */
    char copyIcon[0x40]; /* 0x144 */
    char deleteIcon[0x40]; /* 0x184 */
} IconSys;

extern char D_002323A0[];       /* "%s%s" */
extern u8 D_002175A0[0x30];
extern u8 D_002175D0[0x30];
extern u8 D_00217600[0x10];
extern u8 D_00217610[0x40];
extern u8 D_00217650[0x30];
extern u8 D_00217680[0x30];
extern u8 D_002176B0[0x10];

/* Fills in the save's icon.sys. */
void func_001BF710(McJob *mc);
#ifdef NON_MATCHING   /* first draft */
void func_001BF710(McJob *mc) {
    SaveDesc *d = D_00217560[mc->layout];
    IconSys *ic;

    if (d->files[4].used == 0) {
        return;
    }
    ic = (IconSys *)d->files[GAME(4, 0)].data;
    ic->lineBreak = strlen(d->title);
    sprintf(ic->title, D_002323A0, d->title, d->unk4);
    strcpy(ic->icon, d->files[1].name);
    strcpy(ic->copyIcon, d->files[2].name);
    strcpy(ic->deleteIcon, d->files[3].name);
    switch (mc->layout) {
    case 0:
        memcpy(ic->lightDir, D_002175A0, 0x30);
        memcpy(ic->light, D_002175D0, 0x30);
        memcpy(ic->ambient, D_00217600, 0x10);
        break;
    case 1:
        ic->opacity = 0x40;
        memcpy(ic->bg, D_00217610, 0x40);
        memcpy(ic->lightDir, D_00217650, 0x30);
        memcpy(ic->light, D_00217680, 0x30);
        memcpy(ic->ambient, D_002176B0, 0x10);
        break;
    }
}
#endif

#include "common.h"
#ifdef VERSION_F2
/* First drafts, made by tools/dev/f2auto.py and run beside File 2's original; still to be read and named. */
#include "options.h"
#include "object.h"
#include "game.h"

char *func_001D05C0(s32 kind, s32 n, const char *prefix);
char *func_001D0660(s32 kind, s32 n, s32 sub, const char *prefix);
char *func_001D0780(s32 kind);
char *func_001D0800(s32 room, u32 n, s32 kind);
char *func_001D0880(s32 n, s32 kind);
char *func_001D08F0(s32 n, s32 kind);
extern char *D_002187F0[];
extern char *D_00218A30[];
extern char *D_00218AB0[];
extern char *D_00218D20[];
extern char *D_0023A084[1];
extern char *D_0023A08C[1];
extern char *D_0023A090[1];
extern char *D_0023A094[1];
extern char *D_0023A098[1];
extern char *D_0023A09C[1];
extern char *D_0023A0A0[1];
extern char *D_0023A0A8[1];
extern char *D_0023A0B0[1];
extern char *D_0023A0B4[1];
extern char *D_0023A0B8[1];
extern char *D_0023A0BC[1];
extern char *D_0023A0C0[1];
extern char D_00238008[];
extern char D_00238018[];
extern char D_00238020[];
extern char D_00238030[];
extern char D_00238038[];
extern char D_00238040[];
extern char D_00238050[];
extern char D_00238058[];
extern char D_00238068[];
extern char D_00320B50[][0x40];
extern char D_00320F50[][0x40];
extern s32 F2_D_00249570[];
extern s32 F2_D_00249574[];
extern s32 F2_D_00249578[];
extern s32 F2_D_0024957C[];
extern s32 F2_D_00249580[];
extern s32 F2_D_00249584[];
extern s32 F2_D_00249588[];
extern s32 F2_D_0024958C[];
extern s32 F2_D_00249590[];
extern s32 F2_D_00249594[];
extern s32 F2_D_00249598[];
extern s32 F2_D_0024959C[];
extern s32 F2_D_002495A4[];
extern s32 F2_D_002495C0[];
extern s32 F2_D_002495C4[];
extern s32 F2_D_002495C8[];
extern s32 F2_D_002495CC[];
extern s32 F2_D_002495D0[];
extern s32 F2_D_002495D4[];
extern s32 F2_D_002495D8[];
extern s32 F2_D_002495DC[];
extern s32 F2_D_002495E0[];
extern s32 F2_D_002495E4[];
extern s32 F2_D_002495E8[];
extern s32 F2_D_002495EC[];
extern s32 F2_D_002495F4[];
extern u8 D_003181D0[];
extern u8 D_003181D5;
extern u8 F2_D_00243950[];
extern u8 F2_D_003257FC;
s32 func_001CA660(u8 sign);
s8 *func_001D0960(s32 id, u32 arg, s32 kind, s32 alt);
void func_001CCE70(s64 arg4, s64 arg5, s64 arg6, s64 arg7);

s8 *func_001D0960(s32 id, u32 arg, s32 kind, s32 alt) {
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s32 var_v1_6;
    s32 var_v1_7;

    s8 (*var_v0)[0x40];
    s8 **var_v0_4;
    s8 **var_v0_5;
    s8 **var_v0_9;
    s8 *var_v0_2;
    s8 *var_v0_3;
    s8 *var_v0_6;
    s8 *var_v0_7;
    s8 *var_v0_8;
    u32 temp_v0;

    temp_v0 = (u32)(arg & 0xFFFF0000) >> 0x10;
    if (id >= 0x100) {
        var_v1_2 = id < 0x1000;
        if (id < 0xFF0) {
            if (kind == 0) {
                var_v0_9 = (s8 **)&D_0023A09C[arg & 0xFFFF];
            } else {
                var_v0_9 = (s8 **)&D_0023A0C0[arg & 0xFFFF];
            }
            return *var_v0_9;
        }
        goto block_7;
    }
    var_v1_2 = id < 0x1000;
block_7:
    if ((var_v1_2 == 0) && (id < 0x1100)) {
        if (arg & 0x8000) {
            if (kind == 0) {
                var_v0_8 = (s8 *)(func_001D0660(kind, arg & 0xFFFF, (s32)temp_v0, D_00238008));
            } else {
                var_v0_8 = (s8 *)(func_001D0660(kind, arg & 0xFFFF, (s32)temp_v0, D_00238018));
            }
            return var_v0_8;
        }
        if (kind == 0) {
            return (s8 *)(func_001D0660(kind, arg & 0xFFFF, (s32)temp_v0, D_00238020));
        }
        if (alt == 0) {
            var_v0_7 = (s8 *)(func_001D0660(kind, arg & 0xFFFF, (s32)temp_v0, D_00238030));
        } else {
            var_v0_7 = (s8 *)(func_001D0660(kind, arg & 0xFFFF, (s32)temp_v0, D_00238038));
        }
        return var_v0_7;
    }
    if (id >= 0x1100) {
        var_v1_3 = id < 0x1200;
        if (id < 0x1200) {
            if (kind == 0) {
                var_v0_6 = (s8 *)func_001D05C0(kind, arg & 0xFFFF, D_00238040);
            } else {
                var_v0_6 = (s8 *)func_001D05C0(kind, arg & 0xFFFF, D_00238050);
            }
            return var_v0_6;
        }
        goto block_27;
    }
    var_v1_3 = id < 0x1200;
block_27:
    if ((var_v1_3 == 0) && (id < 0x1300)) {
        if (kind == 0) {
            var_v0_5 = (s8 **)&D_002187F0[arg & 0xFFFF];
        } else {
            var_v0_5 = (s8 **)&D_00218AB0[arg & 0xFFFF];
        }
        return *var_v0_5;
    }
    if (id >= 0x1300) {
        var_v1_4 = id < 0x1400;
        if (id < 0x1400) {
            if (kind == 0) {
                var_v0_4 = (s8 **)&D_00218A30[arg & 0xFFFF];
            } else {
                var_v0_4 = (s8 **)&D_00218D20[arg & 0xFFFF];
            }
            return *var_v0_4;
        }
        goto block_40;
    }
    var_v1_4 = id < 0x1400;
block_40:
    if ((var_v1_4 == 0) && (id < 0x1600)) {
        if (kind == 0) {
            var_v0_3 = (s8 *)func_001D05C0(kind, arg & 0xFFFF, D_00238008);
        } else {
            var_v0_3 = (s8 *)func_001D05C0(kind, arg & 0xFFFF, D_00238018);
        }
        return var_v0_3;
    }
    if (id >= 0x1600) {
        var_v1_5 = id < 0x1800;
        if (id < 0x1800) {
            if (kind == 0) {
                var_v0_2 = (s8 *)func_001D05C0(kind, arg & 0xFFFF, D_00238058);
            } else {
                var_v0_2 = (s8 *)func_001D05C0(kind, arg & 0xFFFF, D_00238068);
            }
            return var_v0_2;
        }
        goto block_53;
    }
    var_v1_5 = id < 0x1800;
block_53:
    if ((var_v1_5 == 0) && (id < 0x2000)) {
        return (s8 *)func_001D0780(kind);
    }
    if (id >= 0x2100) {
        var_v1_6 = id < 0x2000;
        if (id < 0x2400) {
            return (s8 *)(func_001D0800((s32)temp_v0, arg & 0xFFFF, kind));
        }
        goto block_60;
    }
    var_v1_6 = id < 0x2000;
block_60:
    if ((var_v1_6 == 0) && (id < 0x2100)) {
        return (s8 *)func_001D0880(arg & 0xFFFF, kind);
    }
    if (id >= 0x2400) {
        var_v1_7 = id < 0x2A00;
        if (id < 0x2500) {
            return (s8 *)func_001D08F0(arg & 0xFFFF, kind);
        }
        goto block_67;
    }
    var_v1_7 = id < 0x2A00;
block_67:
    if ((var_v1_7 == 0) && (id < 0x3000)) {
        if (kind == 0) {
            switch (temp_v0) {
            case 0:
                return (s8 *)D_0023A094[arg & 0xFFFF];
            case 1:
                return (s8 *) F2_D_00249570[arg & 0xFFFF];
            case 2:
                return (s8 *) F2_D_00249574[arg & 0xFFFF];
            case 6:
                return (s8 *) F2_D_00249578[arg & 0xFFFF];
            case 0xA:
                return (s8 *) F2_D_0024957C[arg & 0xFFFF];
            case 0xF:
                return (s8 *) F2_D_00249580[arg & 0xFFFF];
            case 0x14:
                return (s8 *) F2_D_00249584[arg & 0xFFFF];
            case 0x15:
                return (s8 *) F2_D_00249588[arg & 0xFFFF];
            case 0x16:
                return (s8 *) F2_D_0024958C[arg & 0xFFFF];
            case 0x17:
                return (s8 *) F2_D_00249590[arg & 0xFFFF];
            case 0x18:
                return (s8 *) F2_D_00249594[arg & 0xFFFF];
            case 0x1A:
                return (s8 *) F2_D_00249598[arg & 0xFFFF];
            case 0x1B:
                return (s8 *) F2_D_0024959C[arg & 0xFFFF];
            case 0x1C:
                return (s8 *)D_0023A084[arg & 0xFFFF];
            case 0x1D:
                return (s8 *) F2_D_002495A4[arg & 0xFFFF];
            case 0x1E:
                return (s8 *)D_0023A08C[arg & 0xFFFF];
            case 0x23:
                return (s8 *)D_0023A090[arg & 0xFFFF];
            case 0x28:
                return (s8 *)D_0023A094[arg & 0xFFFF];
            case 0x29:
                return (s8 *)D_0023A098[arg & 0xFFFF];
            default:
                return (s8 *) F2_D_00249594[arg & 0xFFFF];
            }
        } else {
            switch (temp_v0) {
            case 0:
                return (s8 *)D_0023A0B8[arg & 0xFFFF];
            case 1:
                return (s8 *) F2_D_002495C0[arg & 0xFFFF];
            case 2:
                return (s8 *) F2_D_002495C4[arg & 0xFFFF];
            case 6:
                return (s8 *) F2_D_002495C8[arg & 0xFFFF];
            case 0xA:
                return (s8 *) F2_D_002495CC[arg & 0xFFFF];
            case 0xF:
                return (s8 *) F2_D_002495D0[arg & 0xFFFF];
            case 0x14:
                return (s8 *) F2_D_002495D4[arg & 0xFFFF];
            case 0x15:
                return (s8 *) F2_D_002495D8[arg & 0xFFFF];
            case 0x16:
                return (s8 *) F2_D_002495DC[arg & 0xFFFF];
            case 0x17:
                return (s8 *) F2_D_002495E0[arg & 0xFFFF];
            case 0x18:
                return (s8 *) F2_D_002495E4[arg & 0xFFFF];
            case 0x1A:
                return (s8 *) F2_D_002495E8[arg & 0xFFFF];
            case 0x1B:
                return (s8 *) F2_D_002495EC[arg & 0xFFFF];
            case 0x1C:
                return (s8 *)D_0023A0A8[arg & 0xFFFF];
            case 0x1D:
                return (s8 *) F2_D_002495F4[arg & 0xFFFF];
            case 0x1E:
                return (s8 *)D_0023A0B0[arg & 0xFFFF];
            case 0x23:
                return (s8 *)D_0023A0B4[arg & 0xFFFF];
            case 0x28:
                return (s8 *)D_0023A0B8[arg & 0xFFFF];
            case 0x29:
                return (s8 *)D_0023A0BC[arg & 0xFFFF];
            default:
                return (s8 *) F2_D_002495E4[arg & 0xFFFF];
            }
        }
    } else {
        if ((id >= 0x3000) && (id < 0x3100)) {
            if (kind == 0) {
                var_v0 = (void *)D_00320F50;
                var_v1 = (arg & 0xFFFF) << 6;
            } else {
                var_v0 = (void *)D_00320B50;
                var_v1 = (arg & 0xFFFF) << 6;
            }
            return &(*var_v0)[var_v1];
        }
        if (id >= 0x2500) {
            if (id < 0x2510) {
                return (s8 *)D_0023A0A0[arg & 0xFFFF];
            }

            return NULL;
        }
        return NULL;
    }
}

#endif

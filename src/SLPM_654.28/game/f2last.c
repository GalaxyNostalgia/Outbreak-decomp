#include "common.h"
#ifdef VERSION_F2
/* What was left of File 2's game part, by hand from the asm for the PC. */
#include "options.h"
#include "object.h"
#include "game.h"
#include "enemykind.h"
#include "thanatos.h"
#include "thing.h"

extern f32 D_00239D14;
extern f32 F2_D_0024928C;
extern f32 F2_D_002492A4;
extern u8 F2_D_0071CD40[];
extern u8 F2_D_0071CD80[];
extern u8 F2_D_0071CD81[];
extern u8 F2_D_0071CDD0[];
extern u8 F2_D_0071CDDC[];
s32 func_00551550(u8 n, Thing *t, f32 *pos, void *out, s32 x);
s32 F2_func_00615C30(u8 *arg0, u8 *arg1, f32 fparg0);
void F2_func_005E90D0(u8 *arg0, u8 arg1, u8 arg2);
void F2_func_005E94F0(DrawObjFull *arg0, s32 arg1, s32 arg2);
void func_00679ED0(Thing *t, f32 *to, s16 turn);
u8 func_00679E60(Thing *t, s16 d, s16 turn);

/* One row of a scale's curve: from frame `at` on it goes from `from` to the next row's; at -1 ends it. */
typedef struct { f32 from; s32 at; } ScaleKey;
extern ScaleKey *F2_D_00717378[3];

/* An effect's update: object 0x104 grows (or shrinks) by three curves, one for each direction, twice as fast
   at 30 frames, and is seen through more the bigger it is. */
void F2_func_0054D2E0(u8 *e) {
    DrawObjFull *o = FIELD(e, DrawObjFull *, 0x28);
    f32 *scale;
    f32 s[3];
    f32 v;
    s32 i;
    s32 n;
    s8 done;
    u8 a;

    if (o == NULL || FIELD(o, u16, 0x1F2) != 0x104) {
        FIELD(e, u8, 8) = 0xFF;
    }
    switch (FIELD(e, u8, 8)) {
    case 0:
        FIELD(e, s16, 0xC) = 0;
        FIELD(e, s16, 0xE) = 0;
        FIELD(e, s16, 0x10) = 0;
        FIELD(e, u8, 8)++;
        FIELD(o, u8, 0xCE6) = 0xFF;
        FIELD(o, u8, 0xCE5) = 0xFF;
        FIELD(o, u8, 0xCE4) = 0xFF;
        FIELD(o, f32, 0xBC) = D_00239D14;
        FIELD(o, f32, 0xB8) = D_00239D14;
        FIELD(o, f32, 0xB4) = D_00239D14;
        /* fall through */
    case 1:
        scale = &FIELD(o, f32, 0xB4);
        v = scale[0];           /* (the original's register holds what was there before) */
        for (n = 0; n < (D_00306590.unkC != 0 ? 2 : 1); n++) {
            done = 0;
            for (i = 0; i < 3; i++) {
                ScaleKey *k = F2_D_00717378[i];

                while (k[1].at != -1 && FIELD(e, s16, 0xC) >= k[1].at) {
                    k++;
                }
                if (k[1].at == -1) {
                    done++;
                } else {
                    v = (k[1].from - k[0].from) * (f32)(FIELD(e, s16, 0xC) - k[0].at) / (f32)(k[1].at - k[0].at)
                        + k[0].from;
                }
                s[i] = v;
            }
            FIELD(e, s16, 0xC)++;
            scale[0] = s[0];
            scale[1] = s[1];
            scale[2] = s[2];
            a = 0xFF;
            if (!(s[2] <= D_00239D14)) {
                a = (u8)(s32)(255.0f - 63.0f * ((s[2] - D_00239D14) / F2_D_002492A4));
            }
            FIELD(o, u8, 0xCE5) = a;
            FIELD(o, u8, 0xCE6) = a;
            if (done >= 3) {
                FIELD(e, u8, 8) = 0xFF;
            }
        }
        break;
    default:
        if (o != NULL) {        /* (the PS2 can write there, a PC can't) */
            if (FIELD(o, u8, 0xBBB) >= FIELD(o, u8, 0xBC4) + 1) {
                FIELD(o, f32, 0xBC) = 1.0f;
                FIELD(o, f32, 0xB8) = 1.0f;
                FIELD(o, f32, 0xB4) = 1.0f;
                FIELD(o, u8, 0xCE6) = 0xC0;
                FIELD(o, u8, 0xCE5) = 0xC0;
            }
            FIELD(o, u8, 0xBC5) = 0;
        }
        func_005436F0(e);
        break;
    }
}

/* An enemy goes to a place of its set's and does what it does there. */
void F2_func_005E68C0(Thing *arg0) {
    u8 frame[0x50];
    Vec3 v2;
    Vec3 v;
    s16 temp_v0;
    s32 temp_a0_3;
    u8 temp_a0;
    u8 var_v1;

    u8 *temp_v1;

    arg0->unk54A = 0xE;
    arg0->unk32 = 0xFF;
    arg0->unkC94 |= 0x200;
    arg0->unkBA5 = 0;
    arg0->visible = 1;
    switch (arg0->act[2]) {
    case 0:
        arg0->act[2]++;
        arg0->unkC = (s16)FIELD((F2_D_0071CD80 + (arg0->scenario * 2)), u8, 0);
        temp_v0 = arg0->unkC;
        temp_a0 = FIELD((F2_D_0071CD81 + (arg0->scenario * 2)), u8, 0);
        switch (temp_v0) {
        case 0:
            arg0->unkAD0 = temp_a0;
            if (func_00551550(temp_a0, arg0, arg0->unkABC, &arg0->unkAC8, 0) == 0) {
                F2_func_005E90D0((u8 *) arg0, 4, 5);
                return;
            }
            *(Vec3 *)(frame + 0x20) = *(Vec3 *)F2_D_0071CD40;
            func_00191590((f32 *)(frame + 0x20), (F2_D_0024928C * (f32)FIELD(arg0, u16, 0xAC8)) / 65536.0f);
            func_003404F0(arg0->unkABC, arg0->unkABC, (f32 *)(frame + 0x20));
        default:
            F2_func_005E94F0((DrawObjFull *) arg0, 2, 0);
            func_0055C4E0(arg0);
            break;
        case 1:
            temp_a0_3 = (temp_a0 & 0xFF) * 0x10;
            temp_v1 = F2_D_0071CDD0 + temp_a0_3;
            arg0->unkABC[0] = FIELD(temp_v1, f32, 0);
            arg0->unkABC[1] = FIELD(temp_v1, f32, 4);
            arg0->unkABC[2] = FIELD(temp_v1, f32, 8);
            arg0->unkAC8 = (s32)FIELD((F2_D_0071CDDC + temp_a0_3), s16, 0);
            F2_func_005E94F0((DrawObjFull *) arg0, 2, 0);
            func_0055C4E0(arg0);
            break;
        }
        break;
    case 1:
        arg0->unkC82 = 1;
    case 3:
        arg0->act[2] += 1;
        FIELD(&v2.x, f32, 0) = arg0->pos[0];
        FIELD(&v2.x, f32, 4) = (f32)arg0->pos[1];
        FIELD(&v2.x, f32, 8) = (f32)arg0->pos[2];
        FIELD(&v.x, f32, 0) = arg0->unkABC[0];
        FIELD(&v.x, f32, 4) = (f32)arg0->unkABC[1];
        FIELD(&v.x, f32, 8) = (f32)arg0->unkABC[2];
        v2.y += 20.0f;
        v.y += 20.0f;
        if (func_00549860(&v2.x, &v.x, 0x20FFFF, 0, (s32 *)(frame + 0x4C)) == 1) {
            arg0->unkC9B = func_00602A20(arg0->unkC44, arg0->unkABC, arg0->pos);
            arg0->unk10 = 0;
        } else {
            arg0->unkC44[0] = arg0->unkABC[0];
            arg0->unkC44[1] = arg0->unkABC[1];
            arg0->unkC44[2] = arg0->unkABC[2];
            arg0->unk10 = 1;
        }
        func_0055C030(arg0, 1.0f);
        break;
    case 2:
        arg0->unkC82 = 1;
        func_0055C030(arg0, 1.0f);
        var_v1 = 4;
        if (func_00679E60(arg0, (s16)func_00346C50(arg0->pos, arg0->unkC44) - arg0->rot[1], 0xA00) != 0) {
block_30:
            arg0->act[2] = var_v1;
        }
        break;
    case 4:
        func_0055C030(arg0, 1.0f);
        func_00679ED0(arg0, arg0->unkC44, 0x600);
        if (F2_func_00615C30((u8 *) arg0->unkC44, (u8 *) arg0->pos, 80.0f) != 0) {
            var_v1 = 3;
            if (arg0->unk10 != 0) {
                switch (arg0->unkC) {
                case 0:
                    if ((s32)arg0->unkAD0 >= 0x10) {
                        F2_func_005E90D0((u8 *) arg0, 4, 2);
                        return;
                    }
                    F2_func_005E90D0((u8 *) arg0, 4, 1);
                    return;
                case 1:
                    F2_func_005E90D0((u8 *) arg0, 4, 3);
                    return;
                }
            } else {
                goto block_30;
            }
        }
        break;
    }
}
#endif

#include "common.h"
#include "options.h"
#include "game.h"
#include "object.h"
#include "item.h"
#include "actions.h"
#include "thing.h"
#include "enemy.h"

/* GAME.BIN: what comes after a held one's step (grabbed.c): the shaking off counted (func_00631060), the
   next step once it breaks loose, and the way out when the stick asks for it. By the kind of hold; each
   returns 1 when the action is over. */

u16 func_001ADEF0(s32 n);
void func_00581560(u8 i);
s8 func_00583720(u8 slot);
s8 func_00631060(DrawObjFull *o);
void func_00639D30(DrawObjFull *o);
void func_0064C620(DrawObjFull *o, u8 kind);
s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot);

s32 func_00563260(DrawObjFull *o);
s32 func_00563870(DrawObjFull *o);
s32 func_00563910(DrawObjFull *o);
s32 func_00563920(DrawObjFull *o);
s32 func_00563960(DrawObjFull *o);
s32 func_00563AE0(DrawObjFull *o);
s32 func_00563E70(DrawObjFull *o);
s32 func_00563F60(DrawObjFull *o);
s32 func_00564110(DrawObjFull *o);
s32 func_00564290(DrawObjFull *o);
s32 func_00564410(DrawObjFull *o);
s32 func_00564490(DrawObjFull *o);
s32 func_00564510(DrawObjFull *o);
s32 func_005646C0(DrawObjFull *o);
s32 func_00564850(DrawObjFull *o);
s32 func_005649E0(DrawObjFull *o);
s32 func_00564B00(DrawObjFull *o);
s32 func_00564B80(DrawObjFull *o);
s32 func_00564CA0(DrawObjFull *o);
s32 func_00564DC0(DrawObjFull *o);
s32 func_00564DD0(DrawObjFull *o);
s32 func_00564F80(DrawObjFull *o);
s32 func_00565100(DrawObjFull *o);
s32 func_005652A0(DrawObjFull *o);
s32 func_005653C0(DrawObjFull *o);
s32 func_0061D9A0(DrawObjFull *o);
s32 func_001AF540(DrawObjFull *o);
void func_0058EB40(void);
void func_006311C0(DrawObjFull *o);

extern s8 D_006E7840[];
extern s8 D_006E7858[];
extern s8 D_006E7860[];
extern s8 D_006E7868[];
extern s8 D_006E7870[];
extern s8 D_006E7878[];
extern s8 D_006E7880[];
extern s8 D_006E7888[];
extern s8 D_006E7890[];
extern s8 D_006E7898[];
extern s8 D_006E78A0[];
extern s8 D_006E78A8[];
extern s8 D_006E78B0[];
extern s8 D_006E78B8[];
extern s8 D_006E78C0[];
extern s8 D_006E78C8[];
extern s8 D_006E78D0[];
extern s8 D_006E78D8[];
extern s8 D_006E78E0[];

/* Action a, step b. */
#define NEW_ACT(o, a, b, c, d) \
    (o)->act[0] = a; \
    (o)->act[1] = b; \
    (o)->act[2] = c; \
    (o)->act[3] = d; \
    func_00635920(o)

s32 func_00563870(DrawObjFull *o) {
    switch (o->act[2]) {
    case 2:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(120);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00563910(DrawObjFull *o) {
    return 0;
}

s32 func_00563920(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        func_005C5D10(o, 0, o->unkC7C);
        break;
    }
    return 0;
}

s32 func_00563960(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7840[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0) && (o->unk544 > 1)) {
            o->act[2] = 5;
            func_0064C620(o, 1);
            return 1;
        }
        break;
    case 7:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00563AE0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
s32 func_00563AE0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkCDD = (u8) D_006E7840[((o->act[1] != 1) ? 2 : 1) * 8 + o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
        func_00631060(o);
        break;
    case 3:
        if (o->unkF4[0x4F] & 1) {
            o->act[2] = 0xA;
            func_0064C620(o, 1);
        } else {
        case 4:
        case 5:
        case 6:
            if (func_00631060(o) <= 0) {
                switch (o->act[1]) {
                case 1:
                    if ((s8)o->unkCDD & 0x80) {
                        o->act[2] = 0x14;
                        func_0064C620(o, 1);
                    } else {
                        if ((o->act[2] != 6) && (o->act[2] != 5)) {
                        } else if (o->unk544 > 1) {
                            o->act[2] = 0xA;
                            func_0064C620(o, 1);
                        }
                    }
                    break;
                case 2:
                    if (o->act[2] == 5) {
                        o->act[2] = 0xA;
                        func_0064C620(o, 1);
                    }
                    break;
                }
            }
        }
        break;
    case 0x1E:
        o->unkCDD = (u8) D_006E7840[((o->act[1] != 1) ? 2 : 1) * 8 + o->unkB98];
        break;
    case 0x1F:
    case 0x20:
        func_00631060(o);
        break;
    case 0x21:
    case 0x22:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0) && (o->act[2] >= 0x20)) {
            if ((s8)o->unkCDD & 0x80) {
                o->act[2] = 0x25;
                func_0064C620(o, 1);
            } else if (o->unk544 > 0) {
                o->act[2] = 0x23;
                func_0064C620(o, 1);
            }
        }
        break;
    case 0x34:
        o->unk544 = 0;
        break;
    case 0xB:
    case 0x15:
    case 0x24:
    case 0x26:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}
#endif

s32 func_00563E70(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
s32 func_00563E70(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7858[o->unkB98];
        break;
    case 2:
        func_00631060(o);
        break;
    case 3:
        if (func_00631060(o) <= 0) {
            if (o->act[2] != 3) {
            } else if (o->unk544 > 1) {
                o->act[2] = 0xA;
                func_0064C620(o, 1);
            }
        }
        break;
    }
    return 0;
}
#endif

s32 func_00563F60(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E7860[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0)) {
            if ((s8)o->unkCDD & 0x80) {
                o->act[2] = 0xA;
                func_0064C620(o, 1);
                return 1;
            }
            if (o->unk544 > 1) {
                o->act[2] = 5;
                func_0064C620(o, 1);
                return 1;
            }
            break;
        }
        break;
    case 6:
    case 0xA:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00564110(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7868[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0) && (o->unk544 > 1)) {
            o->act[2] = 5;
            func_0064C620(o, 1);
            return 1;
        }
        break;
    case 8:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00564290(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7870[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0) && (o->unk544 > 1)) {
            o->act[2] = 5;
            func_0064C620(o, 1);
            return 1;
        }
        break;
    case 7:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00564410(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
s32 func_00564410(DrawObjFull *o) {
    s32 var_v0;
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7878[o->unkB98];
        if (o->unk544 == 1) {
            var_v0 = o->unkBA4 | 0x200;
        } else {
            var_v0 = o->unkBA4 & ~0x200;
        }
        o->unkBA4 = var_v0;
        break;
    }
    return 0;
}
#endif

s32 func_00564490(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
s32 func_00564490(DrawObjFull *o) {
    s32 var_v0;
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E7880[o->unkB98];
        if (o->unk544 == 1) {
            var_v0 = o->unkBA4 | 0x200;
        } else {
            var_v0 = o->unkBA4 & ~0x200;
        }
        o->unkBA4 = var_v0;
        break;
    }
    return 0;
}
#endif

#ifndef VERSION_F2
s32 func_00564510(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E7888[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0)) {
            if ((s8)o->unkCDD & 0x80) {
                o->act[2] = 7;
                func_0064C620(o, 1);
            } else if (o->unk544 > 1) {
                o->act[2] = 5;
                func_0064C620(o, 1);
            }
        }
        break;
    case 6:
    case 8:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    case 9:
        o->unk544 = 0;
        break;
    }
    return 0;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
extern s8 F2_D_00729010[];

s32 func_00564510(DrawObjFull *o) {
    s32 temp_v1;

    temp_v1 = o->act[2];
    if (temp_v1 != 4) {
        if (temp_v1 != 3) {
            if (temp_v1 != 0) {

            } else {
                o->unkBA4 &= 0xFF7FFFFF;
                o->unkCDD = (u8) F2_D_00729010[o->unkB98];
                if (o->unk544 == 1) {
                    o->unkBA4 |= 0x200;
                } else {
                    o->unkBA4 &= ~0x200;
                }
            }
        } else {
            func_00631060(o);
        }
    } else if (!(o->unkBA4 & 0x200) && (((s8)(func_00631060(o))) <= 0) && (o->unk544 >= 2)) {
        o->act[2] = 5;
        func_0064C620(o, 1U);
    }
    return 0;
}
#endif

s32 func_005646C0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E7890[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
        func_00631060(o);
        break;
    case 3:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0)) {
            if ((s8)o->unkCDD & 0x80) {
                o->act[2] = 6;
                func_0064C620(o, 1);
            } else if (o->unk544 > 1) {
                o->act[2] = 4;
                func_0064C620(o, 1);
            }
        }
        break;
    case 5:
    case 7:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    case 8:
        o->unk544 = 0;
        break;
    }
    return 0;
}

s32 func_00564850(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E7898[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0)) {
            if ((s8)o->unkCDD & 0x80) {
                o->act[2] = 5;
                func_0064C620(o, 1);
            } else if (o->unk544 > 1) {
                o->act[2] = 3;
                func_0064C620(o, 1);
            }
        }
        break;
    case 4:
    case 6:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    case 7:
        o->unk544 = 0;
        break;
    }
    return 0;
}

s32 func_005649E0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78A0[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0) && (o->unk544 > 1)) {
            o->act[2] = 5;
            func_0064C620(o, 1);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00564B00(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
s32 func_00564B00(DrawObjFull *o) {
    s32 var_v0;
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78A8[o->unkB98];
        if (o->unk544 == 1) {
            var_v0 = o->unkBA4 | 0x200;
        } else {
            var_v0 = o->unkBA4 & ~0x200;
        }
        o->unkBA4 = var_v0;
        break;
    }
    return 0;
}
#endif

s32 func_00564B80(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78B0[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0) && (o->unk544 > 1)) {
            o->act[2] = 5;
            func_0064C620(o, 1);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00564CA0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78B8[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0) && (o->unk544 > 1)) {
            o->act[2] = 5;
            func_0064C620(o, 1);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00564DC0(DrawObjFull *o) {
    return 0;
}

s32 func_00564DD0(DrawObjFull *o);
#ifdef NON_MATCHING   /* first draft */
s32 func_00564DD0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78C0[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
        func_00631060(o);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        if (func_00631060(o) <= 0) {
            if ((o->act[2] != 6) && (o->act[2] != 5)) {
            } else if (o->unk544 > 1) {
                o->act[2] = 0xA;
                func_0064C620(o, 1);
            }
        }
        break;
    case 0xA:
        if ((o->unk544 == 1) && (o->unkBA4 & 0x200)) {
            o->unk544 = 0;
        }
        break;
    case 0xB:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}
#endif

s32 func_00564F80(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78C8[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0) && (o->unk544 > 1)) {
            o->act[2] = 5;
            func_0064C620(o, 1);
            return 1;
        }
        break;
    case 6:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_00565100(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkCDD = D_006E78D0[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0)) {
            if ((s8)o->unkCDD & 0x80) {
                o->act[2] = 7;
                func_0064C620(o, 1);
            } else if (o->unk544 > 1) {
                o->act[2] = 5;
                func_0064C620(o, 1);
            }
        }
        break;
    case 6:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_005652A0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78D8[o->unkB98];
        if (o->unk544 == 1) {
            o->unkBA4 |= 0x200;
        } else {
            o->unkBA4 &= ~0x200;
        }
        break;
    case 2:
    case 3:
        func_00631060(o);
        break;
    case 4:
        if (!(o->unkBA4 & 0x200) && (func_00631060(o) <= 0) && (o->unk544 > 1)) {
            o->act[2] = 5;
            func_0064C620(o, 1);
            return 1;
        }
        break;
    }
    return 0;
}

s32 func_005653C0(DrawObjFull *o) {
    switch (o->act[2]) {
    case 0:
        o->unkBA4 &= ~0x800000;
        o->unkCDD = D_006E78E0[o->unkB98];
        break;
    case 2:
        if (func_00631060(o) <= 0) {
            o->act[2] = 0xA;
            func_0064C620(o, 1);
        }
        break;
    case 0xB:
        if ((o->unkCE2 & 0x80) && (o->unkCE2 & 0x40)) {
            o->unk31[1] = FRAMES(60);
            o->unkCE2 |= 0x20;
            GO_ON(o, 0);
            func_00639D30(o);
            return 1;
        }
        break;
    }
    return 0;
}

/* Item slot of o goes (func_00583720), out of its hand too; how 0 by us, 1 told by another console. */
#ifdef NON_MATCHING   /* first draft */
#ifndef VERSION_F2
s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot) {
    s8 r;

    if (o->type != 1) {
        switch (how) {
        case 0:
            if (o->kind != D_0048BF60.unk1D) {
                return -1;
            }
            break;
        case 1:
            if (o->kind == D_0048BF60.unk1D) {
                return -1;
            }
            break;
        }
    }
    r = func_00583720(slot);
    if (r == 1 && o->unkC7C == slot) {
        func_00581560(o->unkC7C);
        o->unkC7C = 0;
        o->unkCA8 = 0;
    }
    if (how == 1) {
        return r;
    }
    FIELD(o, u16, 0xD92) |= 0x8000;
    FIELD(o, u8, 0xDA2) = slot;
    return r;
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
u8 func_005C14C0(DrawObjFull *o, u16 id);

s8 func_005C5D10(DrawObjFull *o, u8 how, u8 slot) {
    s32 temp_v0;
    s32 var_v1_2;
    s64 var_s0;
    s64 var_v1;
    s32 temp_a0;

    var_s0 = 0;
    if (o->type != 1) {
        temp_v0 = how & 0xFF;
        if (temp_v0 != 1) {
            if (temp_v0 != 0) {
                goto block_8;
            }
            if (o->kind != D_0048BF60.unk1D) {
                return -1;
            }
            goto block_8;
        }
        if (o->kind == D_0048BF60.unk1D) {
            return -1;
        }
        goto block_8;
    }
block_8:
    var_v1 = (s64)0 << 0x38;
    if (!(func_005C14C0(o, 0x1A3U) & 0xFF)) {
        var_s0 = (s8)(func_00583720(slot));
        var_v1 = (s64)var_s0 << 0x38;
    }
    if ((var_v1 >> 0x38) != 1) {
        return 0;
    }
    temp_a0 = o->unkC7C;
    var_v1_2 = how & 0xFF;
    if (temp_a0 == (slot & 0xFF)) {
        func_00581560(temp_a0);
        o->unkC7C = 0;
        o->unkCA8 = 0;
        var_v1_2 = how & 0xFF;
    }
    if (var_v1_2 == 1) {
        return (s8) var_s0;
    }
    o->unkD92 |= 0x8000;
    o->unkDA2 = slot;
    return (s8) var_s0;
}
#endif
#endif

/* Nothing to do. */
s32 func_00563260(DrawObjFull *o) {
    return 0;
}

/* What comes after action 3's step (hit), by act[1]. */
#ifndef VERSION_F2
void func_00563270(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        o->unkBA4 |= 4;
        return;
    }
    if (func_0061D9A0(o) == 0) {
        switch (o->act[1]) {
        case 0:
            func_00563260(o);
            break;
        case 1:
            func_00563260(o);
            break;
        case 2:
            func_00563260(o);
            break;
        case 3:
            func_00563260(o);
            break;
        case 4:
            func_00563260(o);
            break;
        case 5:
            func_00563260(o);
            break;
        case 6:
            func_00563260(o);
            break;
        case 7:
            func_00563260(o);
            break;
        case 8:
            func_00563260(o);
            break;
        case 9:
            func_00563260(o);
            break;
        case 0xA:
            func_00563260(o);
            break;
        case 0xB:
            func_00563260(o);
            break;
        case 0xC:
            func_00563260(o);
            break;
        case 0xD:
            func_00563260(o);
            break;
        case 0xE:
            func_00563260(o);
            break;
        case 0xF:
            func_00563260(o);
            break;
        case 0x10:
            func_00563870(o);
            break;
        case 0x11:
            func_00563870(o);
            break;
        case 0x12:
            func_00563260(o);
            break;
        case 0x13:
            func_00563260(o);
            break;
        case 0x14:
            func_00563910(o);
            break;
        case 0x15:
            func_00563260(o);
            break;
        case 0x40:
            func_00563260(o);
            break;
        case 0x41:
            func_00563260(o);
            break;
        case 0x42:
            func_00563260(o);
            break;
        case 0x43:
            func_00563260(o);
            break;
        case 0x44:
            func_00563260(o);
            break;
        case 0x45:
            func_00563260(o);
            break;
        case 0x46:
            func_00563920(o);
            break;
        case 0x47:
            func_00563260(o);
            break;
        case 0x48:
            func_00563260(o);
            break;
        case 0x49:
            func_00563260(o);
            break;
        case 0x4A:
            func_00563260(o);
            break;
        default:
            func_00563260(o);
            break;
        }
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
void F2_func_00631CE0(DrawObjFull *arg0);

void func_00563270(DrawObjFull *o) {
    s32 temp_v0;

    if (func_00635970(o) != 0) {
        o->unkBA4 |= 4;
        return;
    }
    F2_func_00631CE0(o);
    if (func_0061D9A0(o) == 0) {
        temp_v0 = o->act[1];
        if (temp_v0 != 0x55) {
            if (temp_v0 != 0x54) {
                if (temp_v0 != 0x53) {
                    if (temp_v0 != 0x52) {
                        if (temp_v0 != 0x51) {
                            if (temp_v0 != 0x50) {
                                if (temp_v0 != 0x4F) {
                                    if (temp_v0 != 0x4E) {
                                        if (temp_v0 != 0x4D) {
                                            if (temp_v0 != 0x4C) {
                                                if (temp_v0 != 0x4B) {
                                                    if (temp_v0 != 0x4A) {
                                                        if (temp_v0 != 0x49) {
                                                            if (temp_v0 != 0x48) {
                                                                if (temp_v0 != 0x47) {
                                                                    if (temp_v0 != 0x46) {
                                                                        if (temp_v0 != 0x45) {
                                                                            if (temp_v0 != 0x44) {
                                                                                if (temp_v0 != 0x43) {
                                                                                    if (temp_v0 != 0x42) {
                                                                                        if (temp_v0 != 0x41) {
                                                                                            if (temp_v0 != 0x40) {
                                                                                                if (temp_v0 != 0x16) {
                                                                                                    if (temp_v0 != 0x15) {
                                                                                                        if (temp_v0 != 0x14) {
                                                                                                            if (temp_v0 != 0x13) {
                                                                                                                if (temp_v0 != 0x12) {
                                                                                                                    if (temp_v0 != 0x11) {
                                                                                                                        if (temp_v0 != 0x10) {
                                                                                                                            if (temp_v0 != 0xF) {
                                                                                                                                if (temp_v0 != 0xE) {
                                                                                                                                    if (temp_v0 != 0xD) {
                                                                                                                                        if (temp_v0 != 0xC) {
                                                                                                                                            if (temp_v0 != 0xB) {
                                                                                                                                                if (temp_v0 != 0xA) {
                                                                                                                                                    if (temp_v0 != 9) {
                                                                                                                                                        if (temp_v0 != 8) {
                                                                                                                                                            if (temp_v0 != 7) {
                                                                                                                                                                if (temp_v0 != 6) {
                                                                                                                                                                    if (temp_v0 != 5) {
                                                                                                                                                                        if (temp_v0 != 4) {
                                                                                                                                                                            if (temp_v0 != 3) {
                                                                                                                                                                                if (temp_v0 != 2) {
                                                                                                                                                                                    if (temp_v0 != 1) {
                                                                                                                                                                                        if (temp_v0 != 0) {
                                                                                                                                                                                            func_00563260(o);
                                                                                                                                                                                        } else {
                                                                                                                                                                                            func_00563260(o);
                                                                                                                                                                                        }
                                                                                                                                                                                    } else {
                                                                                                                                                                                        func_00563260(o);
                                                                                                                                                                                    }
                                                                                                                                                                                } else {
                                                                                                                                                                                    func_00563260(o);
                                                                                                                                                                                }
                                                                                                                                                                            } else {
                                                                                                                                                                                func_00563260(o);
                                                                                                                                                                            }
                                                                                                                                                                        } else {
                                                                                                                                                                            func_00563260(o);
                                                                                                                                                                        }
                                                                                                                                                                    } else {
                                                                                                                                                                        func_00563260(o);
                                                                                                                                                                    }
                                                                                                                                                                } else {
                                                                                                                                                                    func_00563260(o);
                                                                                                                                                                }
                                                                                                                                                            } else {
                                                                                                                                                                func_00563260(o);
                                                                                                                                                            }
                                                                                                                                                        } else {
                                                                                                                                                            func_00563260(o);
                                                                                                                                                        }
                                                                                                                                                    } else {
                                                                                                                                                        func_00563260(o);
                                                                                                                                                    }
                                                                                                                                                } else {
                                                                                                                                                    func_00563260(o);
                                                                                                                                                }
                                                                                                                                            } else {
                                                                                                                                                func_00563260(o);
                                                                                                                                            }
                                                                                                                                        } else {
                                                                                                                                            func_00563260(o);
                                                                                                                                        }
                                                                                                                                    } else {
                                                                                                                                        func_00563260(o);
                                                                                                                                    }
                                                                                                                                } else {
                                                                                                                                    func_00563260(o);
                                                                                                                                }
                                                                                                                            } else {
                                                                                                                                func_00563260(o);
                                                                                                                            }
                                                                                                                        } else {
                                                                                                                            func_00563870(o);
                                                                                                                        }
                                                                                                                    } else {
                                                                                                                        func_00563870(o);
                                                                                                                    }
                                                                                                                } else {
                                                                                                                    func_00563260(o);
                                                                                                                }
                                                                                                            } else {
                                                                                                                func_00563260(o);
                                                                                                            }
                                                                                                        } else {
                                                                                                            func_00563910(o);
                                                                                                        }
                                                                                                    } else {
                                                                                                        func_00563260(o);
                                                                                                    }
                                                                                                } else {
                                                                                                    func_00563260(o);
                                                                                                }
                                                                                            } else {
                                                                                                func_00563260(o);
                                                                                            }
                                                                                        } else {
                                                                                            func_00563260(o);
                                                                                        }
                                                                                    } else {
                                                                                        func_00563260(o);
                                                                                    }
                                                                                } else {
                                                                                    func_00563260(o);
                                                                                }
                                                                            } else {
                                                                                func_00563260(o);
                                                                            }
                                                                        } else {
                                                                            func_00563260(o);
                                                                        }
                                                                    } else {
                                                                        func_00563920(o);
                                                                    }
                                                                } else {
                                                                    func_00563260(o);
                                                                }
                                                            } else {
                                                                func_00563260(o);
                                                            }
                                                        } else {
                                                            func_00563260(o);
                                                        }
                                                    } else {
                                                        func_00563260(o);
                                                    }
                                                } else {
                                                    func_00563260(o);
                                                }
                                            } else {
                                                func_00563260(o);
                                            }
                                        } else {
                                            func_00563260(o);
                                        }
                                    } else {
                                        func_00563260(o);
                                    }
                                } else {
                                    func_00563260(o);
                                }
                            } else {
                                func_00563260(o);
                            }
                        } else {
                            func_00563260(o);
                        }
                    } else {
                        func_00563260(o);
                    }
                } else {
                    func_00563260(o);
                }
            } else {
                func_00563260(o);
            }
        } else {
            func_00563260(o);
        }
    }
}
#endif

/* What comes after action 5's step (held), by the kind of hold. */
#ifndef VERSION_F2
void func_00563670(DrawObjFull *o) {
    if (func_00635970(o) != 0) {
        o->unkBA4 |= 4;
        return;
    }
    if (func_001AF540(o) == 1) {
        func_0058EB40();
    }
    if (o->act[2] == 0) {
        func_006311C0(o);
    }
    switch (o->act[1]) {
    case 0:
        func_00563960(o);
        break;
    case 1:
        func_00563AE0(o);
        break;
    case 2:
        func_00563AE0(o);
        break;
    case 3:
        func_00564510(o);
        break;
    case 4:
        func_00564290(o);
        break;
    case 5:
        func_00564F80(o);
        break;
    case 6:
        func_00564110(o);
        break;
    case 7:
        func_00563F60(o);
        break;
    case 8:
        func_00565100(o);
        break;
    case 9:
        func_005646C0(o);
        break;
    case 0xA:
        func_00564850(o);
        break;
    case 0xB:
        func_00563E70(o);
        break;
    case 0xC:
        func_005653C0(o);
        break;
    case 0xD:
        func_00564410(o);
        break;
    case 0xE:
        func_00564490(o);
        break;
    case 0xF:
        func_005649E0(o);
        break;
    case 0x10:
        func_00564DD0(o);
        break;
    case 0x11:
        func_005652A0(o);
        break;
    case 0x12:
        func_00564B00(o);
        break;
    case 0x13:
        func_00564B80(o);
        break;
    case 0x14:
        func_00564CA0(o);
        break;
    case 0x15:
        func_00564DC0(o);
        break;
    default:
        func_00563260(o);
        break;
    }
}
#else       /* (File 2: a first draft, made and tested by tools/dev/f2auto.py) */
s32 F2_func_00568B30(DrawObjFull *arg0);
s32 F2_func_00569450(DrawObjFull *arg0);

void func_00563670(DrawObjFull *o) {
    s32 temp_v0;

    if (func_00635970(o) != 0) {
        o->unkBA4 |= 4;
        return;
    }
    if (func_001AF540(o) == 1) {
        func_0058EB40();
    }
    F2_func_00631CE0(o);
    if (o->act[2] == 0) {
        func_006311C0(o);
    }
    temp_v0 = o->act[1];
    switch (temp_v0) {
    case 0:
        func_00563960(o);
        return;
    case 1:
        func_00563AE0(o);
        return;
    case 2:
        func_00563AE0(o);
        return;
    case 3:
        func_00563260(o);
        return;
    case 4:
        func_00564290(o);
        return;
    case 5:
        func_00564F80(o);
        return;
    case 6:
        func_00564110(o);
        return;
    case 7:
        func_00563F60(o);
        return;
    case 8:
        func_00565100(o);
        return;
    case 9:
        func_00563260(o);
        return;
    case 10:
        func_00563260(o);
        return;
    case 11:
        func_00563E70(o);
        return;
    case 12:
        func_00563260(o);
        return;
    case 13:
        F2_func_00568B30(o);
        return;
    case 14:
        func_00564510(o);
        return;
    case 15:
        func_005649E0(o);
        return;
    case 17:
        func_005652A0(o);
        return;
    case 18:
        func_00564B00(o);
        return;
    case 19:
        func_00564B80(o);
        return;
    case 20:
        func_00564CA0(o);
        return;
    case 22:
        F2_func_00569450(o);
        return;
    default:
        func_00563260(o);
        return;
    }
}
#endif

/* (D_003AEF75: 0 none, else what is asked) back to none from 1, else 3. */
void func_0058EB40(void) {
    extern u8 D_003AEF75[];

    if (D_003AEF75[0] == 1) {
        D_003AEF75[0] = 0;
    } else {
        D_003AEF75[0] = 3;
    }
}

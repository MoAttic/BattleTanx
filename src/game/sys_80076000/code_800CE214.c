#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/cart_boot.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_8007963C.h"
#include "span_1000/code_800ABFD0.h"
s32 func_800CE214(void)
{
    s32 buttons;
    s32 result;
    s32 delta;
    s32 value;
    buttons = func_80096920(0, 0);
    D_80327614 ^= buttons & 0x80;
    if (D_80327614 != 0) {
        return 0;
    }
    result = 0;
    delta = 0;
    if (buttons & 1) {
        delta = -1;
        func_800ABF40();
    }
    if (buttons & 8) {
        delta++;
        func_800ABF40();
    }
    D_80134E60 += delta;
    if (D_80134E60 < 0) {
        D_80134E60 = 7;
    }
    if (D_80134E60 >= 8) {
        D_80134E60 = 0;
    }
    delta = 0;
    if (buttons & 2) {
        delta = -1;
        func_800ABF70();
    }
    if (buttons & 4) {
        delta++;
        func_800ABF70();
    }
    switch (D_80134E60) {
    case 0:
        D_80125790 += delta;
        D_80125790 = (D_80125790 < 0) ? 0 : D_80125790;
        D_80125790 = (D_80125790 >= 8) ? 7 : D_80125790;
        func_800799C0((D_80125790 << 12) & 0xF000);
        break;
    case 1:
        D_80125794 += delta;
        D_80125794 = (D_80125794 < 0) ? 0 : D_80125794;
        D_80125794 = (D_80125794 >= 8) ? 7 : D_80125794;
        func_80079BF4((D_80125794 << 28) >> 16);
        break;
    case 2:
        D_80134E64 += delta;
        if (D_80134E64 == 0xFF) {
            D_80134E64 = 2;
        }
        if (D_80134E64 >= 3) {
            D_80134E64 = 0;
        }
        break;
    case 3:
        D_80134E65 = (D_80134E65 + delta) & 1;
        break;
    case 4:
        D_80134E66 = (D_80134E66 + delta) & 1;
        break;
    case 5:
        D_80134E67 = (D_80134E67 + delta) & 1;
        break;
    case 6:
        D_80134E69 = (D_80134E69 + delta) & 1;
        break;
    case 7:
        if (buttons & 0x54) {
            result = 2;
        }
        break;
    }
    if (buttons & 0x20) {
        result = 1;
    }
    return result;
}

INCLUDE_DATA("span_1000", D_800738E8);
void func_800CE4B0(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B04B3280 - &D_auto_B04B1300;
    cartDmaRead(&D_auto_B04B1300, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    func_801053B0(1U);
    D_80328150 = 0;
    D_80328158 = 0;
    D_80328159 = 0;
    D_auto_8032815A = 0;
    D_auto_80328154 = 0;
    D_auto_80328170 = 0;
}
INCLUDE_ASM("span_1000", func_800CE554);
INCLUDE_ASM("span_1000", func_800CEE2C);
#include "game/sys_80076000.h"
s32 func_800CF374(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    temp_v0 = func_800A942C();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = func_800A9484(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = func_800A95C0(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = func_800A9B70(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    return D_80328160;
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_8007A470.h"

#include "game/sys_80076000.h"
s32 func_800CF454(void) {
    s32 var_a0;
    s32 var_a2;
    s32 var_v0;
    u8 *var_a1;

    var_a2 = 0;
    var_v0 = 0 << 5;
loop_1:
    var_a1 = &D_80327F5E[var_v0];
    var_a0 = 0;
loop_2:
    var_a1 += 1;
    if (*var_a1 == D_80126718[var_a0]) {
        var_a0 += 1;
        if (var_a0 < 0x10) {
            goto loop_2;
        }
    }
    if (var_a0 != 0x10) {
        var_a2 += 1;
        var_v0 = var_a2 << 5;
        if (var_a2 >= 0xF) {
            return -1;
        }
        goto loop_1;
    }
    return var_a2;
}
#else
INCLUDE_ASM("span_1000", func_800CF454);
#endif
INCLUDE_ASM("span_1000", func_800CF4C0);
INCLUDE_ASM("span_1000", func_800CFEB0);

#ifdef NON_MATCHING
typedef struct Record800D05DCA {
    s32 value00;
    s32 value04;
    s8 value08;
    u8 reserved09[0x3];
    s32 value0C;
    s32 value10;
    s16 value14;
    s8 value16;
    u8 reserved17[0x2];
    s8 value19;
} Record800D05DCA;

typedef struct Record800D05DCB {
    s32 value00;
    s32 value04;
    s32 value08;
    s32 value0C;
} Record800D05DCB;

void func_800D05DC(void) {
    s32 *var_a2;
    s32 *var_s0;
    void *temp_a3;
    void *temp_s0;

    ((Record800D05DCA *)D_80134E78)->value08 = 1;
    ((Record800D05DCA *)D_80134E78)->value00 = 0x42A;
    ((Record800D05DCA *)D_80134E78)->value04 = 0x42A;
    ((Record800D05DCA *)D_80134E78)->value16 = 0;
    ((Record800D05DCA *)D_80134E78)->value0C = 0;
    ((Record800D05DCA *)D_80134E78)->value14 = 0;
    ((Record800D05DCA *)D_80134E78)->value19 = 0;
    temp_s0 = D_80134E78;
    ((Record800D05DCA *)D_80134E78)->value10 = 9;
    var_a2 = controllerGetPreset(0);
    temp_a3 = var_a2 + 0x40;
    var_s0 = temp_s0 + 0x24;
    do {
        ((Record800D05DCB *)var_s0)->value00 = ((Record800D05DCB *)var_a2)->value00;
        ((Record800D05DCB *)var_s0)->value04 = (s32) ((Record800D05DCB *)var_a2)->value04;
        ((Record800D05DCB *)var_s0)->value08 = (s32) ((Record800D05DCB *)var_a2)->value08;
        ((Record800D05DCB *)var_s0)->value0C = (s32) ((Record800D05DCB *)var_a2)->value0C;
        var_a2 += 4;
        var_s0 += 4;
    } while (var_a2 != temp_a3);
    *var_s0 = *var_a2;
}
#else
INCLUDE_ASM("span_1000", func_800D05DC);
#endif

#ifdef NON_MATCHING
s32 func_800D0690(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_a0;
    s32 var_a1;
    s32 var_v0;
    s32 var_v0_2;
    u8 *var_a2;

    temp_v0 = func_800A942C();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = func_800A9484(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = func_800A95C0(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = func_800A9B70(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    var_v0 = -1;
    if (D_8032815C > 0) {
        var_v0 = -1;
        if (D_80328160 == 0) {
            var_a1 = 0;
            var_v0_2 = 0 << 5;
loop_10:
            var_a2 = &D_80327F5E[var_v0_2];
            var_a0 = 0;
loop_11:
            var_a2 += 1;
            if (*var_a2 == D_80126718[var_a0]) {
                var_a0 += 1;
                if (var_a0 < 0x10) {
                    goto loop_11;
                }
            }
            if (var_a0 != 0x10) {
                var_a1 += 1;
                var_v0_2 = var_a1 << 5;
                if (var_a1 >= 0xF) {
                    var_a1 = -1;
                } else {
                    goto loop_10;
                }
            }
            D_8032816C = var_a1;
            var_v0 = -1;
            if (var_a1 != -1) {
                temp_v0_4 = func_800A9920(D_8032815C, var_a1, &D_auto_80328180);
                D_80328160 = temp_v0_4;
                var_v0 = -1;
                if (temp_v0_4 == 0) {
                    var_v0 = 0;
                }
            }
        }
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800D0690);
#endif

#ifdef NON_MATCHING
typedef struct Record800D0828A {
    u8 reserved00[0x8];
    s8 value08;
    u8 reserved09[0x3];
    s32 value0C;
    s32 value10;
    s16 value14;
    u8 value16;
    u8 value17;
    u8 value18;
    u8 value19;
    u8 value1A;
    u8 value1B;
    s32 value1C;
    s32 value20;
} Record800D0828A;

typedef struct Record800D0828B {
    s32 value00;
    s32 value04;
    s32 value08;
    s32 value0C;
} Record800D0828B;

s32 func_800D0828(s8 arg0, s32 arg1, s32 arg2, s16 arg3, u8 arg4, s32 *arg5) {
    s32 *var_a2;
    s32 *var_t3;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a3;

    var_t3 = arg5;
    ((Record800D0828A *)D_80134E78)->value08 = arg0;
    ((Record800D0828A *)D_80134E78)->value16 = (u8) D_80134E64;
    ((Record800D0828A *)D_80134E78)->value0C = arg1;
    ((Record800D0828A *)D_80134E78)->value10 = arg2;
    ((Record800D0828A *)D_80134E78)->value14 = arg3;
    ((Record800D0828A *)D_80134E78)->value17 = (u8) D_80134E65;
    ((Record800D0828A *)D_80134E78)->value1C = (s32) D_80125790;
    ((Record800D0828A *)D_80134E78)->value20 = (s32) D_80125794;
    ((Record800D0828A *)D_80134E78)->value18 = (u8) D_80134E66;
    ((Record800D0828A *)D_80134E78)->value1A = (u8) D_80134E67;
    ((Record800D0828A *)D_80134E78)->value1B = (u8) D_80134E69;
    ((Record800D0828A *)D_80134E78)->value19 = arg4;
    temp_a3 = var_t3 + 0x40;
    var_a2 = D_80134E78 + 0x24;
    do {
        temp_a0 = ((Record800D0828B *)var_t3)->value08;
        temp_a1 = ((Record800D0828B *)var_t3)->value0C;
        ((Record800D0828B *)var_a2)->value00 = ((Record800D0828B *)var_t3)->value00;
        ((Record800D0828B *)var_a2)->value04 = (s32) ((Record800D0828B *)var_t3)->value04;
        ((Record800D0828B *)var_a2)->value08 = temp_a0;
        ((Record800D0828B *)var_a2)->value0C = temp_a1;
        var_t3 += 4;
        var_a2 += 4;
    } while (var_t3 != temp_a3);
    *var_a2 = *var_t3;
    if (func_800D0690() != 0) {
        func_800D0940();
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_800D0828);
#endif

#include "game/sys_80076000.h"


void func_800D0940(void) {
    func_80079064();
    func_800AB690();
    D_80134E75 = 3;
    do {

    } while ((func_800CEE2C() & 0xFFFF) == 0xA);
    func_80079064();
}

s32 func_800D0994(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a3;

    temp_v0 = func_800A942C();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = func_800A9484(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = func_800A95C0(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = func_800A9B70(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    var_a3 = D_80328160;
    if ((D_8032815C > 0) & (var_a3 == 0)) {
        s32 i;
        s32 j;
        s32 found;
        u8 *p;
        for (i = 0; i < 15; i++) {
            p = D_80327F5E + i * 32;
            for (j = 0; j < 16; j++) {
                if (*p++ != D_80126718[j]) {
                    break;
                }
            }
            if (j == 16) {
                found = i;
                goto done;
            }
        }
        found = -1;
done:
        D_8032816C = found;
        if (found != -1) {
            var_a3 = func_800D0B0C();
        }
    }
    return var_a3;
}

#ifdef NON_MATCHING
typedef struct Record800D0B0CA {
    u8 reserved00[0x16];
    u8 value16;
    u8 value17;
    u8 value18;
    u8 reserved19[0x1];
    u8 value1A;
    u8 value1B;
    s32 value1C;
    s32 value20;
} Record800D0B0CA;

s32 func_800D0B0C(void) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = func_800A9850(D_8032815C, D_8032816C, &D_auto_80328180);
    D_80328160 = temp_v0;
    var_v0 = -1;
    if (temp_v0 == 0) {
        D_80134E64 = ((Record800D0B0CA *)D_80134E78)->value16;
        D_80125790 = ((Record800D0B0CA *)D_80134E78)->value1C;
        D_80125794 = ((Record800D0B0CA *)D_80134E78)->value20;
        D_80134E65 = ((Record800D0B0CA *)D_80134E78)->value17;
        D_80134E66 = ((Record800D0B0CA *)D_80134E78)->value18;
        D_80134E67 = ((Record800D0B0CA *)D_80134E78)->value1A;
        D_80134E5C = 0;
        D_80134E58 = 1;
        D_80134E69 = ((Record800D0B0CA *)D_80134E78)->value1B;
        var_v0 = 0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800D0B0C);
#endif

#include "game/sys_80076000.h"
s32 func_800D0BD4(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    temp_v0 = func_800A942C();
    D_8032815C = temp_v0;
    if (temp_v0 != 0) {
        temp_v0_2 = func_800A9484(temp_v0);
        D_80328160 = temp_v0_2;
        if (((temp_v0_2 == 2) | (temp_v0_2 == 0)) != 0) {
            temp_v0_3 = func_800A95C0(D_8032815C, &D_80327F50, &D_80328168);
            D_80328160 = temp_v0_3;
            if (temp_v0_3 == 0) {
                D_80328160 = func_800A9B70(D_8032815C, &D_80328164);
                goto block_5;
            }
        } else {
            goto block_5;
        }
    } else {
        D_80328160 = 0;
block_5:
        if (D_80328160 == 0) {
            D_80328160 = D_80126710;
        }
    }
    return D_8032815C > 0;
}

#include "game/sys_80076000.h"


void func_800D0CB4(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a0;
    s32 var_v1;

    var_v1 = 0;
    if (arg0 & 1) {
        var_v1 = -1;
        D_80328158 = 8;
    }
    if (arg0 & 8) {
        var_v1 += 1;
        D_80328159 = 8;
    }
    temp_v0 = D_80328150 + var_v1;
    temp_v1 = temp_v0 & ((s32) ~temp_v0 >> 0x1F);
    D_80328150 = temp_v1;
    var_a0 = 0xF;
    if (temp_v1 < 0xF) {
        var_a0 = temp_v1;
    }
    D_80328150 = var_a0;
}

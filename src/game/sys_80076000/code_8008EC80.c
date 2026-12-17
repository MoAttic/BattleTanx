#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "span_1000/code_8008F4EC.h"

typedef struct Record8008EC80A {
    u8 reserved00[0xC];
    f32 value0C;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    u16 value24;
    u8 reserved26[0x2];
    u16 value28;
    u8 reserved2A[0x2];
    f32 value2C;
    u8 reserved30[0x4];
    u8 value34;
} Record8008EC80A;

void func_8008EC80(void *arg0, s32 *arg1) {
    Record8008EC80A *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 var_v1;
    s32 var_v1_2;

    arg0Record->value1C = (f32) (arg0Record->value1C - (arg0Record->value2C * D_80071BE0));
    arg0Record->value14 = (f32) (arg0Record->value14 + arg0Record->value20);
    arg0Record->value0C = (f32) (arg0Record->value0C + arg0Record->value18);
    arg0Record->value10 = (f32) (arg0Record->value10 + arg0Record->value1C);
    if ((arg0Record->value34 & 1) && ((f64) arg0Record->value1C < D_80071BE8)) {
        func_800ED8C0(arg0 + 0xC, 5);
        goto block_14;
    }
    temp_f0 = arg0Record->value10 - 1.0f;
    arg0Record->value10 = temp_f0;
    if (temp_f0 > 0.0f) {
        temp_f2 = arg0Record->value2C * 1.28e+03f;
        if (2.1474836e+09f <= temp_f2) {
            var_v1 = (s32) (temp_f2 - 2.1474836e+09f) | 0x80000000;
        } else {
            var_v1 = (s32) temp_f2;
        }
        temp_f2_2 = arg0Record->value2C * 2048.0f;
        arg0Record->value28 = (u16) (arg0Record->value28 + var_v1);
        if (!(2.1474836e+09f <= temp_f2_2)) {
            var_v1_2 = (s32) temp_f2_2;
        } else {
            var_v1_2 = (s32) (temp_f2_2 - 2.1474836e+09f) | 0x80000000;
        }
        arg0Record->value24 = (u16) (arg0Record->value24 + var_v1_2);
        return;
    }
block_14:
    *arg1 = 2;
}
#else
INCLUDE_ASM("span_1000", func_8008EC80);
#endif

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_externs.h"
#include "game/mapped_calls.h"

void func_8008EE04(void *arg0) {
    f32 point[2];
    s32 transform[17];
    s32 i;
    f32 temp_f4;
    s32 temp_s2;

    for (i = 0; i < 17; i++) {
        transform[i] = D_80071C04.value00[i];
    }
    temp_s2 = (s32)func_800821C0();
    func_800A7800((f32 (*)[4])transform, (*(u16 *)((u8 *)(arg0) + 0x28)), (*(u16 *)((u8 *)(arg0) + 0x26)), (*(u16 *)((u8 *)(arg0) + 0x24)));
    func_800A76A0(transform, arg0 + 0xC);
    temp_f4 = (*(f32 *)((u8 *)(arg0) + 0x3C));
    if ((f64) temp_f4 != D_80071C48) {
        func_800A823C((f32 (*)[4])transform, temp_f4, temp_f4, temp_f4);
    }
    point[1] = (*(f32 *)((u8 *)(arg0) + 0xC));
    point[0] = (*(f32 *)((u8 *)(arg0) + 0x14));
    func_80084A74(temp_s2, D_auto_802D5A30[(*(s32 *)((u8 *)(arg0) + 0x30))], transform, 3, (*(s32 *)((u8 *)(arg0) + 0x38)), point);
}
#else
INCLUDE_ASM("span_1000", func_8008EE04);
#endif


#ifdef NON_MATCHING
typedef struct Record8008EF1CA {
    u8 reserved00[0xC];
    s32 value0C;
    s32 value10;
    s32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    s16 value24;
    s16 value26;
    u16 value28;
    u8 reserved2A[0x2];
    f32 value2C;
    s32 value30;
    u8 value34;
    u8 reserved35[0x3];
    s32 value38;
    f32 value3C;
} Record8008EF1CA;

typedef struct Record8008EF1CB {
    s32 value00;
    s32 value04;
    s32 value08;
} Record8008EF1CB;

typedef struct Record8008EF1CC {
    f32 value00;
    f32 value04;
    f32 value08;
} Record8008EF1CC;

s32 func_8008EF1C(void *arg0, void *arg1, s16 arg2, s16 arg3, u16 arg4, f32 arg5, s32 arg6, u8 arg7, f32 arg8, s32 arg9) {
    Record8008EF1CB *arg0Record = arg0;
    Record8008EF1CC *arg1Record = arg1;
    s32 var_v0;
    Record8008EF1CA *temp_v0;

    temp_v0 = func_8008AD10(1U, 8, 0x40);
    var_v0 = -1;
    if (temp_v0 != NULL) {
        temp_v0->value0C = (s32) arg0Record->value00;
        temp_v0->value10 = (s32) arg0Record->value04;
        temp_v0->value14 = (s32) arg0Record->value08;
        temp_v0->value18 = (f32) arg1Record->value00;
        temp_v0->value1C = (f32) arg1Record->value04;
        temp_v0->value20 = (f32) arg1Record->value08;
        var_v0 = 0;
        temp_v0->value2C = arg5;
        temp_v0->value24 = arg2;
        temp_v0->value26 = arg3;
        temp_v0->value28 = arg4;
        temp_v0->value30 = arg6;
        temp_v0->value34 = arg7;
        temp_v0->value38 = arg9;
        temp_v0->value3C = arg8;
        temp_v0->value18 = (f32) (temp_v0->value18 * arg5);
        temp_v0->value1C = (f32) (temp_v0->value1C * arg5);
        temp_v0->value20 = (f32) (temp_v0->value20 * arg5);
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_8008EF1C);
#endif

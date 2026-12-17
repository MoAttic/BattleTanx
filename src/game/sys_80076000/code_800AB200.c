#include "include_asm.h"

#include "shared/bt_span_1000_code_800A9FC4.h"
#include "game/sys_80076000.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_8007EBA0.h"
/* Does nothing and returns; the body is a bare jr $ra with no frame, so it
   takes no arguments it uses and leaves no value. */
void func_800AB200(void) {
}

void func_800AB208(s32 value) {
    FrameState *frame;
    Gfx *command;

    frame = func_8007F060();
    command = frame->overlay;
    frame->overlay = command + 1;
    gSPSetOtherMode(command, G_SETOTHERMODE_H, G_MDSFT_ALPHADITHER, 2, value);
}

#ifdef NON_MATCHING
#include "game/mapped_data.h"

typedef struct Record800AB24CA {
    u8 value00;
    u8 value01;
    u8 value02;
    u8 value03;
} Record800AB24CA;

typedef struct Record800AB24CB {
    s8 value00;
    s8 value01;
    s8 value02;
    s8 value03;
} Record800AB24CB;

void func_800AB24C(void *arg0, void *arg1, void *arg2, f32 arg3) {
    Record800AB24CA *arg1Record = arg1;
    Record800AB24CA *arg2Record = arg2;
    Record800AB24CB *arg0Record = arg0;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    s32 var_a3;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;

    temp_f2 = arg3 * (f32) (arg2Record->value00 - arg1Record->value00);
    if (D_800730FC <= temp_f2) {
        var_v1 = (s32) (temp_f2 - D_800730FC) | 0x80000000;
    } else {
        var_v1 = (s32) temp_f2;
    }
    arg0Record->value00 = (s8) (arg1Record->value00 + var_v1);
    temp_f2_2 = arg3 * (f32) (arg2Record->value01 - arg1Record->value01);
    if (2.1474836e+09f <= temp_f2_2) {
        var_v1_2 = (s32) (temp_f2_2 - 2.1474836e+09f) | 0x80000000;
    } else {
        var_v1_2 = (s32) temp_f2_2;
    }
    arg0Record->value01 = (s8) (arg1Record->value01 + var_v1_2);
    temp_f2_3 = arg3 * (f32) (arg2Record->value02 - arg1Record->value02);
    if (2.1474836e+09f <= temp_f2_3) {
        var_v1_3 = (s32) (temp_f2_3 - 2.1474836e+09f) | 0x80000000;
    } else {
        var_v1_3 = (s32) temp_f2_3;
    }
    arg0Record->value02 = (s8) (arg1Record->value02 + var_v1_3);
    temp_f2_4 = arg3 * (f32) (arg2Record->value03 - arg1Record->value03);
    if (2.1474836e+09f <= temp_f2_4) {
        var_a3 = (s32) (temp_f2_4 - 2.1474836e+09f) | 0x80000000;
    } else {
        var_a3 = (s32) temp_f2_4;
    }
    arg0Record->value03 = (s8) (arg1Record->value03 + var_a3);
}
#else
INCLUDE_ASM("span_1000", func_800AB24C);
#endif

#ifdef NON_MATCHING
typedef struct Record800AB3C4A {
    u8 reserved00[0x4];
    void *value04;
} Record800AB3C4A;

typedef struct Record800AB3C4B {
    s32 value00;
    s32 value04;
} Record800AB3C4B;

void func_800AB3C4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    Record800AB3C4A *temp_v0;

    temp_v0 = func_8007F060();
    temp_a0 = temp_v0->value04;
    temp_v0->value04 = (void *) (temp_a0 + 8);
    ((Record800AB3C4B *)temp_a0)->value00 = 0xFA000101;
    ((Record800AB3C4B *)temp_a0)->value04 = (s32) (arg7 | ((arg4 << 0x18) | (arg5 << 0x10) | (arg6 << 8)));
    temp_a0_2 = temp_v0->value04;
    temp_v0->value04 = (void *) (temp_a0_2 + 8);
    ((Record800AB3C4B *)temp_a0_2)->value00 = (s32) (((((arg0 + arg2) * 4) & 0xFFF) << 0xC) | ((((arg1 + arg3) * 4) & 0xFFF) | 0xE4000000));
    ((Record800AB3C4B *)temp_a0_2)->value04 = (s32) ((((arg0 * 4) & 0xFFF) << 0xC) | ((arg1 * 4) & 0xFFF));
    temp_a0_3 = temp_v0->value04;
    temp_v0->value04 = (void *) (temp_a0_3 + 8);
    ((Record800AB3C4B *)temp_a0_3)->value00 = 0xB4000000;
    ((Record800AB3C4B *)temp_a0_3)->value04 = 0;
    temp_a0_4 = temp_v0->value04;
    temp_v0->value04 = (void *) (temp_a0_4 + 8);
    ((Record800AB3C4B *)temp_a0_4)->value00 = 0xB3000000;
    ((Record800AB3C4B *)temp_a0_4)->value04 = 0x04000400;
}
#else
INCLUDE_ASM("span_1000", func_800AB3C4);
#endif

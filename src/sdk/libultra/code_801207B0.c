#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct Record801207B0A {
    u8 reserved00[0x10];
    f32 value10;
    f32 value14;
    u8 reserved18[0x4];
    f32 value1C;
} Record801207B0A;

f32 func_801207B0(void *arg0, s32 arg1) {
    Record801207B0A *arg0Record = arg0;
    f32 var_f2;
    f64 temp_f0;

    arg0Record->value14 = (f32) (arg0Record->value14 + (arg0Record->value10 * (f32) arg1));
    temp_f0 = (f64) arg0Record->value14;
    if (temp_f0 > 2.0) {
        arg0Record->value14 = (f32) (temp_f0 - 4.0);
    } else {
        arg0Record->value14 = (f32) temp_f0;
    }
    var_f2 = arg0Record->value14;
    if (var_f2 < 0.0f) {
        var_f2 = -var_f2;
    }
    return arg0Record->value1C * (f32) ((f64) var_f2 - 1.0);
}
#else
INCLUDE_ASM("span_1000", func_801207B0);
#endif

#ifdef NON_MATCHING
typedef struct Record80120858A {
    s32 value00;
    s32 value04;
    s32 value08;
    s32 value0C;
    s32 value10;
} Record80120858A;

typedef struct Record80120858B {
    u8 reserved00[0x2];
    s16 value02;
    u8 reserved04[0x24];
    s32 value28;
    s32 value2C;
} Record80120858B;

typedef struct Record80120858C {
    u8 reserved00[0x4];
    s32 value04;
} Record80120858C;

void *func_80120858(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    Record80120858A *arg3Record = arg3;
    Record80120858B *arg0Record = arg0;
    Record80120858C *sp18;
    void *sp24;
    s32 temp_v0;
    void *temp_v1;

    temp_v0 = arg1 & 0xFFFF;
    arg3Record->value04 = (s32) ((temp_v0 << 0x10) | ((arg2 * 2) & 0xFFFF));
    arg3Record->value00 = (s32) (temp_v0 | 0x08000000);
    arg3Record->value08 = 0x0B000020;
    temp_v1 = arg3 + 0x10;
    arg3Record->value0C = osVirtualToPhysical(arg0 + 8);
    sp24 = temp_v1 + 8;
    arg3Record->value10 = (s32) (((arg0Record->value2C & 0xFF) << 0x10) | 0x0E000000 | (arg0Record->value02 & 0xFFFF));
    sp18 = temp_v1;
    sp18->value04 = osVirtualToPhysical(arg0Record->value28);
    arg0Record->value2C = 0;
    return sp24;
}
#else
INCLUDE_ASM("span_1000", func_80120858);
#endif

INCLUDE_ASM("span_1000", func_80120910);
INCLUDE_ASM("span_1000", func_80120A98);
INCLUDE_ASM("span_1000", func_80120C24);
INCLUDE_ASM("span_1000", func_80120E48);
#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s32 func_801210A4(FilterState *filter, s32 parameter, void *value) {
    if (parameter == 1) {
        filter->input = value;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_801210A4);
#endif
INCLUDE_ASM("span_1000", func_801210BC);

#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_calls.h"

typedef struct Record80119C34A {
    u8 reserved00[0xC];
    s32 value0C;
} Record80119C34A;

typedef struct Record80119C34B {
    u8 reserved00[0x34];
    u8 value34;
} Record80119C34B;

typedef struct Record80119C34C {
    u8 reserved00[0x8];
    s32 value08;
} Record80119C34C;

void func_80119C34(void *arg0, void *arg1) {
    Record80119C34B *arg0Record = arg0;
    Record80119C34C *arg1Record = arg1;
    s32 temp_s1;
    s32 var_s0;
    void *var_v0;

    var_v0 = arg1;
    do {
        temp_s1 = ((Record80119C34A *)var_v0)->value0C;
        var_v0 += 4;
    } while (temp_s1 == 0);
    var_s0 = 0;
    if ((s32) arg0Record->value34 > 0) {
        do {
            func_80119BB4(arg0, var_s0);
            func_80119B60(arg0, temp_s1, var_s0);
            var_s0 += 1;
        } while (var_s0 < (s32) arg0Record->value34);
    }
    if (arg1Record->value08 != 0) {
        func_80119BB4(arg0, var_s0);
        func_80119B60(arg0, arg1Record->value08, 9);
    }
}
#else
INCLUDE_ASM("span_1000", func_80119C34);
#endif

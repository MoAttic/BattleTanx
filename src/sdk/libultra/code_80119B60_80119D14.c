#include "include_asm.h"

INCLUDE_ASM("span_1000", func_80119D14);
INCLUDE_ASM("span_1000", func_80119D9C);

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "sdk/libultra.h"

typedef struct Record80119EC8A {
    u8 reserved00[0x50];
    void *value50;
} Record80119EC8A;

typedef struct Record80119EC8B {
    void *value00;
    u8 reserved04[0x4];
    s32 value08;
    s16 value0C;
    u8 reserved0E[0x2];
    s32 value10;
} Record80119EC8B;

typedef struct Record80119EC8C {
    u8 reserved00[0x8];
    s32 value08;
} Record80119EC8C;

u8 func_80119EC8(void *arg0, s32 arg1, s32 arg2) {
    Record80119EC8A *arg0Record = arg0;
    u8 sp1F;
    void *sp2C;
    s32 temp_v1;
    s32 var_t0;
    u8 var_t1;
    Record80119EC8C *temp_v0;
    Record80119EC8B *var_a3;

    var_a3 = arg0Record->value50;
    var_t0 = 0;
    var_t1 = 1;
    if (var_a3 != NULL) {
loop_2:
        temp_v1 = var_a3->value08;
        temp_v0 = var_a3->value00;
        var_t0 += temp_v1;
        if ((var_a3->value0C == 5) && (arg1 == var_a3->value10)) {
            if (arg2 < var_t0) {
                if (temp_v0 != NULL) {
                    temp_v0->value08 = (s32) (temp_v0->value08 + temp_v1);
                }
                sp2C = var_a3;
                sp1F = 1;
                func_8011C150(var_a3);
                func_8011C180(sp2C, arg0 + 0x48);
                var_t1 = 1;
            } else {
                var_t1 = 0;
            }
        } else {
            var_a3 = temp_v0;
            if (temp_v0 != NULL) {
                goto loop_2;
            }
        }
    }
    return var_t1;
}
#else
INCLUDE_ASM("span_1000", func_80119EC8);
#endif

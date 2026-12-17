#include "include_asm.h"
#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "sdk/libultra.h"

typedef struct Record8011B60CA {
    u8 reserved00[0x8];
    s32 value08;
} Record8011B60CA;

void func_8011B60C(void **arg0, s32 arg1, s32 arg2) {
    s32 sp1C;
    s32 sp20;
    void *sp2C;
    s32 *temp_v0_2;
    s32 *var_a1;
    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a3;
    void *temp_t0;

    sp20 = 0;
    temp_v0 = osSetIntMask(1);
    temp_a1 = temp_v0;
    temp_t0 = *arg0;
    if (temp_t0 == NULL) {
        osSetIntMask(temp_v0);
        return;
    }
    sp1C = temp_a1;
    sp2C = temp_t0;
    func_8011C150(temp_t0);
    func_8011B830(arg1, temp_t0 + 0xC, 0x10);
    var_a3 = arg2;
    if (var_a3 == 0x7FFFFFFF) {
        sp20 = -1;
    }
    var_a1 = arg0 + 8;
    if (arg0 != (void **)-8) {
loop_5:
        temp_v0_2 = *var_a1;
        if (temp_v0_2 == NULL) {
            if (sp20 != 0) {
                ((Record8011B60CA *)temp_t0)->value08 = 0;
            } else {
                ((Record8011B60CA *)temp_t0)->value08 = var_a3;
            }
            func_8011C180(temp_t0, var_a1);
        } else {
            temp_v1 = ((Record8011B60CA *)temp_v0_2)->value08;
            if (var_a3 < temp_v1) {
                ((Record8011B60CA *)temp_t0)->value08 = var_a3;
                ((Record8011B60CA *)temp_v0_2)->value08 = (s32) (((Record8011B60CA *)temp_v0_2)->value08 - var_a3);
                func_8011C180(temp_t0, var_a1);
            } else {
                var_a1 = temp_v0_2;
                var_a3 -= temp_v1;
                if (temp_v0_2 != NULL) {
                    goto loop_5;
                }
            }
        }
    }
    osSetIntMask(sp1C);
}
#else
INCLUDE_ASM("span_1000", func_8011B60C);
#endif

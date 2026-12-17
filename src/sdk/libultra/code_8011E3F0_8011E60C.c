#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "sdk/libultra.h"
#include "span_1000/code_8007963C.h"

typedef struct Record8011E60CA {
    u8 reserved00[0x14];
    s32 value14;
    s16 value18;
    s16 value1A;
    s16 value1C;
    s16 value1E;
    s16 value20;
    s16 value22;
    s16 value24;
    s16 value26;
    s16 value28;
    u8 reserved2A[0x4];
    s16 value2E;
    s32 value30;
    s32 value34;
    s32 value38;
    s32 value3C;
    s32 value40;
    s32 value44;
    s32 value48;
} Record8011E60CA;

void func_8011E60C(void *arg0, s32 arg1) {
    Record8011E60CA *arg0Record = arg0;
    func_8011F7F0((struct CallbackRecord *)arg0, &func_8011F29C, &func_8011ECA4, 4);
    arg0Record->value14 = audioHeapAllocate(0, 0, arg1, 1, 0x50);
    arg0Record->value38 = 1;
    arg0Record->value48 = 0;
    arg0Record->value1A = 1;
    arg0Record->value28 = 1;
    arg0Record->value2E = 1;
    arg0Record->value1C = 1;
    arg0Record->value1E = 1;
    arg0Record->value20 = 0;
    arg0Record->value22 = 0;
    arg0Record->value26 = 1;
    arg0Record->value24 = 0;
    arg0Record->value30 = 0;
    arg0Record->value34 = 0;
    arg0Record->value18 = 0;
    arg0Record->value3C = 0;
    arg0Record->value40 = 0;
    arg0Record->value44 = 0;
}
#else
INCLUDE_ASM("span_1000", func_8011E60C);
#endif

#ifdef NON_MATCHING
void func_8011E6B0(void *arg0) {
    f64 temp_f2;
    f64 var_f0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    void *var_a2;
    void *var_a2_2;

    temp_v1 = (s32) ((*(s16 *)((u8 *)(arg0) + 0)) << 0xE) >> 0xF;
    (*(s16 *)((u8 *)(arg0) + 2)) = (s16) (0x4000 - (s16) temp_v1);
    (*(s32 *)((u8 *)(arg0) + 0x2C)) = 1;
    var_a1 = 0;
    var_a2 = arg0;
    do {
        var_a1 += 1;
        var_a2 += 2;
        (*(s16 *)((u8 *)(var_a2) + 6)) = 0;
    } while (var_a1 < 8);
    var_a1_2 = var_a1 + 1;
    (*(s16 *)((u8 *)(var_a2) + 8)) = (s16) temp_v1;
    temp_f2 = (f64) (s16) temp_v1 / 16384.0;
    var_a2_2 = var_a2 + 2;
    var_f0 = temp_f2;
    if (var_a1_2 < 0x10) {
        do {
            var_f0 *= temp_f2;
            var_a1_2 += 1;
            var_a2_2 += 2;
            (*(s16 *)((u8 *)(var_a2_2) + 6)) = (s16) (s32) (var_f0 * 16384.0);
        } while (var_a1_2 < 0x10);
    }
}
#else
INCLUDE_ASM("span_1000", func_8011E6B0);
#endif
INCLUDE_ASM("span_1000", func_8011E750);

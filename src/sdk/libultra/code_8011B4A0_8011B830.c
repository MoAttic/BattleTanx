#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
void func_8011B830(u8 *arg0, void *arg1, s32 arg2) {
    s32 temp_a1;
    s32 var_a3;
    u8 *var_v0;
    u8 temp_t6;
    u8 temp_t8;
    void *var_v1;

    var_v0 = arg0;
    var_v1 = arg1;
    var_a3 = 0;
    if (arg2 > 0) {
        temp_a1 = arg2 & 3;
        if (temp_a1 != 0) {
            do {
                temp_t6 = *var_v0;
                var_a3 += 1;
                var_v1 += 1;
                var_v0 += 1;
                (*(u8 *)((u8 *)(var_v1) + -1)) = temp_t6;
            } while (temp_a1 != var_a3);
            if (var_a3 != arg2) {
                goto loop_4;
            }
        } else {
            do {
loop_4:
                var_a3 += 4;
                var_v1 += 4;
                (*(u8 *)((u8 *)(var_v1) + -4)) = (u8) (*(u8 *)((u8 *)(var_v0) + 0));
                temp_t8 = (*(u8 *)((u8 *)(var_v0) + 1));
                var_v0 += 4;
                (*(u8 *)((u8 *)(var_v1) + -3)) = temp_t8;
                (*(u8 *)((u8 *)(var_v1) + -2)) = (u8) (*(u8 *)((u8 *)(var_v0) + -2));
                (*(u8 *)((u8 *)(var_v1) + -1)) = (u8) (*(u8 *)((u8 *)(var_v0) + -1));
            } while (var_a3 != arg2);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8011B830);
#endif

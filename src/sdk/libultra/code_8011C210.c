#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
s16 func_8011C210(void *arg0, void *arg1) {
    s16 var_v1;
    s32 temp_a2;
    void *temp_a0;

    temp_a2 = (*(s32 *)((u8 *)(arg0) + 0x44));
    var_v1 = 0;
    if (temp_a2 > 0) {
loop_1:
        temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x40)) + (var_v1 * 0x30);
        if ((*(void **)((u8 *)(temp_a0) + 0x1C)) == NULL) {
            (*(void **)((u8 *)(temp_a0) + 0x1C)) = arg1;
            (*(s16 *)((u8 *)(temp_a0) + 0x20)) = 5;
            (*(s32 *)((u8 *)(temp_a0) + 0x28)) = 0;
            (*(s8 *)((u8 *)(temp_a0) + 0x2E)) = 0x40;
            (*(s8 *)((u8 *)(temp_a0) + 0x2F)) = 0;
            (*(f32 *)((u8 *)(temp_a0) + 0x24)) = 1.0f;
            (*(s16 *)((u8 *)(temp_a0) + 0x2C)) = (s16) ((s32) ((*(u8 *)((u8 *)(arg1) + 0xD)) * 0x7FFF) / 127);
            return var_v1;
        }
        var_v1 += 1;
        if (var_v1 >= temp_a2) {

            return -1;
        }
        goto loop_1;
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", func_8011C210);
#endif

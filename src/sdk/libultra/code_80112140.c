#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
s32 audioHeapAllocate(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4) {
    s32 temp_a0;
    s32 temp_t7;
    s32 var_v1;

    temp_a0 = (*(s32 *)((u8 *)(arg2) + 4));
    var_v1 = 0;
    temp_t7 = ((arg3 * arg4) + 0xF) & ~0xF;
    if ((u32) ((*(s32 *)((u8 *)(arg2) + 0)) + (*(s32 *)((u8 *)(arg2) + 8))) >= (u32) (temp_a0 + temp_t7)) {
        var_v1 = temp_a0;
        (*(s32 *)((u8 *)(arg2) + 4)) = (s32) (temp_a0 + temp_t7);
    }
    return var_v1;
}
#else
INCLUDE_ASM("span_1000", audioHeapAllocate);
#endif

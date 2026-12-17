#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

INCLUDE_ASM("span_1000", func_80114C00);
INCLUDE_ASM("span_1000", func_80115084);
#ifdef NON_MATCHING
s32 func_801152E8(Ctx *arg0, s32 arg1, void *arg2, u8 arg3) {
    s32 sp20;
    s32 sp24;
    s32 temp_t5;
    s32 temp_v0;

    sp20 = 0;
    arg0->unk_65 = arg3;
    sp20 = func_8011609C(arg0);
    if (sp20 != 0) {
        return sp20;
    }
    sp24 = 0;
loop_3:
    sp20 = __osContRamRead(arg0->unk_4, arg0->unk_8, (arg1 * 8) + sp24, arg2, 0);
    if (sp20 == 0) {
        temp_t5 = sp24 + 1;
        sp24 = temp_t5;
        if (temp_t5 < 8) {
            goto loop_3;
        }
    }
    arg0->unk_65 = 0;
    temp_v0 = func_8011609C(arg0);
    sp20 = temp_v0;
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", func_801152E8);
#endif

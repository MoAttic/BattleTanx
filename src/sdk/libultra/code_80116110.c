#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

INCLUDE_ASM("span_1000", func_80116110);
INCLUDE_ASM("span_1000", func_801163F0);
#ifdef NON_MATCHING
s32 func_80116628(Ctx *arg0, u8 arg1, u16 *arg2, u8 arg3) {
    u8 sp18;
    s32 sp38;
    s32 sp3C;
    s32 temp_t9;

    sp38 = 0;
    arg0->unk_65 = arg3;
    sp38 = func_8011609C(arg0);
    if (sp38 != 0) {
        return sp38;
    }
    sp3C = 0;
loop_3:
    sp38 = __osContRamWrite(arg0->unk_4, arg0->unk_8, (arg1 * 8) + sp3C, &sp18);
    if (sp38 != 0) {
        arg0->unk_65 = 0;
        func_8011609C(arg0);
    } else {
        *arg2 += func_801153B0(&sp18, 0x20);
        temp_t9 = sp3C + 1;
        sp3C = temp_t9;
        if (temp_t9 >= 8) {
            arg0->unk_65 = 0;
            sp38 = func_8011609C(arg0);
        } else {
            goto loop_3;
        }
    }
    return sp38;
}
#else
INCLUDE_ASM("span_1000", func_80116628);
#endif

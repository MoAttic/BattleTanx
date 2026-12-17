#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

INCLUDE_ASM("span_1000", func_800A5FF0);
#include "game/ai_commands.h"

PlayerRecord *playerGetRecord(u16 index) {
    return &D_auto_802DE620[index];
}
#include "game/sys_80076000.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_800A5050.h"
#include <ultra64.h>
#include "span_1000/code_800A51E8.h"

              /* size 0x0 */


s32 func_800A66B0(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    return (s32) D_802DF34A;
}

/* func_800A66C0 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void func_800A66C0(void) {
}

#ifdef NON_MATCHING
void func_800A66C8(void) {
    s32 temp_v0;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_v0;
    s32 var_v1;
    u8 temp_a0;
    void *temp_v1;

    var_a1 = 0;
    var_v0 = 0 & 0xFFFF;
    do {
        D_802DF344[var_v0] = 0;
        var_a1 += 1;
        var_v0 = var_a1 & 0xFFFF;
    } while ((u32) (var_a1 & 0xFFFF) < 4U);
    D_auto_802DF340 = 0;
    temp_v0 = playerGetCount();
    var_a1_2 = 0;
    if (temp_v0 > 0) {
        var_v1 = 0 & 0xFFFF;
        do {
            temp_v1 = (var_v1 * 0x348) + (u8 *)D_auto_802DE620;
            D_auto_802DF340 += (*(u8 *)((u8 *)(temp_v1) + 0x1AF));
            temp_a0 = (*(u8 *)((u8 *)(temp_v1) + 0x1AE));
            var_a1_2 += 1;
            D_802DF344[temp_a0] = D_802DF344[temp_a0] + (*(u8 *)((u8 *)(temp_v1) + 0x1AF));
            var_v1 = var_a1_2 & 0xFFFF;
        } while ((var_a1_2 & 0xFFFF) < temp_v0);
    }
}
#else
INCLUDE_ASM("span_1000", func_800A66C8);
#endif

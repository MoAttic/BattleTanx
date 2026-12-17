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
s32 pakSumPage(OSPfs *pak, u8 page, u16 *sum, u8 bank) {
    u8 block[32];
    s32 result;
    s32 i;

    pak->activebank = bank;
    result = pakSelectBank(pak);
    if (result) {
        return result;
    }
    for (i = 0; i < 8; i++) {
        result = pakReadPage(pak->queue, pak->channel, page * 8 + i, block);
        if (result) {
            pak->activebank = 0;
            pakSelectBank(pak);
            return result;
        }
        *sum += pakSumBytes(block, sizeof(block));
    }
    pak->activebank = 0;
    return pakSelectBank(pak);
}
#else
INCLUDE_ASM("span_1000", pakSumPage);
#endif

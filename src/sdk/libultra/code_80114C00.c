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
s32 pakFillPage(OSPfs *pak, s32 page, void *pattern, u8 bank) {
    s32 result;
    s32 i;

    pak->activebank = bank;
    result = pakSelectBank(pak);
    if (result) {
        return result;
    }
    for (i = 0; i < 8; i++) {
        if (pakWritePage(pak->queue, pak->channel, page * 8 + i, pattern, 0)) {
            break;
        }
    }
    pak->activebank = 0;
    return pakSelectBank(pak);
}
#else
INCLUDE_ASM("span_1000", pakFillPage);
#endif

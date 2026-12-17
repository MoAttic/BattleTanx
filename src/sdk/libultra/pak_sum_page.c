#include "sdk/pak_directory.h"
s32 pakSumPage(OSPfs *pak, u8 page, u16 *sum, u8 bank) {
    s32 i;
    s32 result = 0;
    u8 block[32];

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
        *sum = *sum + pakSumBytes(block, sizeof(block));
    }
    pak->activebank = 0;
    result = pakSelectBank(pak);
    return result;
}

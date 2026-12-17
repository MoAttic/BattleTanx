#include "sdk/pak_directory.h"
s32 pakFillPage(OSPfs *pak, s32 page, void *pattern, u8 bank) {
    s32 i;
    s32 result = 0;

    pak->activebank = bank;
    result = pakSelectBank(pak);
    if (result) {
        return result;
    }
    for (i = 0; i < 8; i++) {
        result = pakWritePage(pak->queue, pak->channel, page * 8 + i, pattern, 0);
        if (result) {
            break;
        }
    }
    pak->activebank = 0;
    result = pakSelectBank(pak);
    return result;
}

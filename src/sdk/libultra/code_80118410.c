#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/pak_directory.h"

s32 func_80118410(OSPfs *pak, u16 company, u32 game, u8 *name, u8 *extension, s32 *index) {
    PakEntry entry;
    s32 i, j, result;

    if (pakVerifyId(pak) == 2) {
        return 2;
    }
    for (i = 0; i < pak->dir_size; i++) {
        result = pakReadPage(pak->queue, pak->channel, pak->dir_table + i, &entry);
        if (result) {
            return result;
        }
        if (entry.company != company || entry.game != game) {
            continue;
        }
        if (name) {
            for (j = 0; j < 16 && name[j] == entry.name[j]; j++) {
            }
            if (j != 16) {
                continue;
            }
        }
        if (extension) {
            for (j = 0; j < 4 && extension[j] == entry.extension[j]; j++) {
            }
            if (j != 4) {
                continue;
            }
        }
        *index = i;
        return 0;
    }
    *index = -1;
    return 5;
}
#else
INCLUDE_ASM("span_1000", func_80118410);
#endif

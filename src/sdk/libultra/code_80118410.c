#include "sdk/pak_directory.h"

s32 func_80118410(OSPfs *pak, u16 company, u32 game, u8 *name, u8 *extension, s32 *index) {
    s32 i, j;
    PakEntry entry;
    s32 result = 0;
    s32 mismatch;

    if (pakVerifyId(pak) == 2) {
        return 2;
    }
    for (i = 0; i < pak->dir_size; i++) {
        result = pakReadPage(pak->queue, pak->channel, pak->dir_table + i, &entry);
        if (result) {
            return result;
        }
        if (entry.company == company && entry.game == game) {
            mismatch = 0;
            if (name) {
                for (j = 0; j < 16; j++) {
                    if (entry.name[j] != name[j]) {
                        mismatch = 1;
                        break;
                    }
                }
            }
            if (extension && !mismatch) {
                for (j = 0; j < 4; j++) {
                    if (entry.extension[j] != extension[j]) {
                        mismatch = 1;
                        break;
                    }
                }
            }
            if (!mismatch) {
                *index = i;
                return result;
            }
        }
    }
    *index = -1;
    return PFS_ERR_INVALID;
}

#include <ultra64.h>
#include "sdk/libultra.h"

s32 pakRestoreId(OSPfs *, Header *);
s32 func_80115474(OSPfs *, Header *, Header *);

s32 func_801181B0(OSPfs *pak) {
    s32 i;
    u16 sum, inverse;
    Header original, repaired;
    s32 result;
    Header *id;

    if (pak->activebank) {
        pak->activebank = 0;
        result = pakSelectBank(pak);
        if (result) {
            return result;
        }
    }
    result = pakReadPage(pak->queue, pak->channel, 1, &original);
    if (result) {
        return result;
    }
    pakChecksumId(&original, &sum, &inverse);
    id = &original;
    if (id->unk_1C != sum || id->unk_1E != inverse) {
        result = pakRestoreId(pak, id);
        if (result == 10) {
            result = func_80115474(pak, id, &repaired);
            if (result) {
                return result;
            }
            id = &repaired;
        } else if (result) {
            return result;
        }
    }
    if (!(id->unk_18 & 1)) {
        result = func_80115474(pak, id, &repaired);
        if (result) {
            return result;
        }
        id = &repaired;
        if (!(id->unk_18 & 1)) {
            return 11;
        }
    }
    for (i = 0; i < 32; i++) {
        pak->id[i] = ((u8 *)id)[i];
    }
    pak->version = id->unk_1B;
    pak->banks = id->unk_1A;
    pak->inode_start_page = pak->banks * 2 + 3;
    pak->dir_size = 16;
    pak->inode_table = 8;
    pak->minode_table = 8 + pak->banks * 8;
    pak->dir_table = pak->minode_table + pak->banks * 8;
    result = pakReadPage(pak->queue, pak->channel, 7, pak->label);
    if (result) {
        return result;
    }
    return 0;
}

#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/pak_directory.h"

s32 func_80116720(OSPfs *pak, s32 index, OSPfsState *state) {
    PakEntry entry;
    u16 inode[128], link;
    s32 result, i, pages = 0;
    u8 bank;

    if (index < 0 || index >= pak->dir_size || !(pak->status & 1)) {
        return 5;
    }
    if (pakVerifyId(pak) == 2) {
        return 2;
    }
    if (pak->activebank) {
        pak->activebank = 0;
        result = pakSelectBank(pak);
        if (result) {
            return result;
        }
    }
    result = pakReadPage(pak->queue, pak->channel, pak->dir_table + index, &entry);
    if (result) {
        return result;
    }
    if (!entry.company || !entry.game) {
        return 5;
    }
    link = entry.first;
    if (link < pak->inode_start_page) {
        return 3;
    }
    while (link >= pak->inode_start_page) {
        bank = link >> 8;
        if (bank >= pak->banks) {
            return 3;
        }
        result = pakTransferInode(pak, inode, OS_READ, bank);
        if (result) {
            return result;
        }
        do {
            link = inode[(u8)link];
            pages++;
        } while (link >= pak->inode_start_page && (link >> 8) == bank);
    }
    if (link != 1) {
        return 3;
    }
    state->file_size = pages << 8;
    state->company_code = entry.company;
    state->game_code = entry.game;
    for (i = 0; i < 16; i++) {
        state->game_name[i] = entry.name[i];
    }
    for (i = 0; i < 4; i++) {
        state->ext_name[i] = entry.extension[i];
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80116720);
#endif
#ifdef NON_MATCHING
#include "sdk/controller_io.h"
#include "shared/bt_records.h"

s32 func_80116A10(Unknown800A979CPart1 *storage, s32 *freeBytes) {
    OSPfs *pak = (OSPfs *)storage;
    u16 inode[128];
    s32 i, result, pages = 0;
    u8 bank;

    if (!(pak->status & 1)) {
        return 5;
    }
    if (pakVerifyId(pak) == 2) {
        return 2;
    }
    for (bank = 0; bank < pak->banks; bank++) {
        result = pakTransferInode(pak, inode, 0, bank);
        if (result != 0) {
            return result;
        }
        for (i = bank ? 1 : pak->inode_start_page; i < 128; i++) {
            if (inode[i] == 3) {
                pages++;
            }
        }
    }
    *freeBytes = pages * 256;
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80116A10);
#endif

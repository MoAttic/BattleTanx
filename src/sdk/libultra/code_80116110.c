#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/pak_directory.h"

s32 func_80116110(OSPfs *pak, u16 company, u32 game, u8 *name, u8 *extension) {
    PakEntry entry;
    u16 inode[128], link, sum = 0;
    s32 result, i, index;
    u8 bank;

    if (!company || !game || !(pak->status & 1)) {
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
    result = func_80118410(pak, company, game, name, extension, &index);
    if (result || index == -1) {
        return result ? result : 5;
    }
    result = pakReadPage(pak->queue, pak->channel, pak->dir_table + index, &entry);
    if (result) {
        return result;
    }
    link = entry.first;
    for (;;) {
        bank = link >> 8;
        if (bank >= pak->banks) {
            return 3;
        }
        result = pakTransferInode(pak, inode, 0, bank);
        if (result) {
            return result;
        }
        result = func_801163F0(pak, inode, (u8)link, &sum, bank, &link, 1);
        if (result) {
            return result;
        }
        result = pakTransferInode(pak, inode, 1, bank);
        if (result || link == 1) {
            break;
        }
    }
    if (result) {
        return result;
    }
    entry.game = entry.company = entry.first = entry.checksum = entry.status = 0;
    for (i = 0; i < 16; i++) {
        entry.name[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        entry.extension[i] = 0;
    }
    return pakWritePage(pak->queue, pak->channel, pak->dir_table + index, &entry, 0);
}
#else
INCLUDE_ASM("span_1000", func_80116110);
#endif
#ifdef NON_MATCHING
#include "sdk/pak_directory.h"

s32 func_801163F0(OSPfs *pak, u16 *inode, u8 page, u16 *sum, u8 bank, u16 *next, s32 release) {
    u16 link = inode[page];
    s32 start = (link == 1 ? bank : link >> 8) ? 1 : pak->inode_start_page;
    s32 result;

    if (link != 1 && (u8)link < start) {
        return 3;
    }
    *next = link;
    if (release == 1) {
        inode[page] = 3;
    }
    result = pakSumPage(pak, page, sum, bank);
    if (result || link == 1) {
        return result;
    }
    while (link >= pak->inode_start_page) {
        page = (u8)link;
        link = inode[page];
        inode[page] = 3;
        result = pakSumPage(pak, page, sum, bank);
        if (result) {
            return result;
        }
        if ((link >> 8) != bank) {
            break;
        }
    }
    if (link >= pak->inode_start_page) {
        inode[(u8)link] = 3;
    }
    *next = link;
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_801163F0);
#endif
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

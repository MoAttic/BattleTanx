#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/pak_directory.h"

s32 pakRepairDirectory(OSPfs *pak) {
    PakReferenceMap refs;
    PakEntry entry;
    u16 heads[16], inode[128], rebuilt[128];
    PakPage link;
    u8 i, j;
    s32 result, first, expected, invalid, repairs = 0;
    s32 bank;
    u8 page;

    result = pakVerifyId(pak);
    if (result == 2) {
        result = pakCheckIdPageA(pak);
    }
    if (result) {
        return result;
    }
    result = pakMapInodeReferences(pak, &refs);
    if (result) {
        return result;
    }
    for (i = 0; i < pak->dir_size; i++) {
        result = pakReadPage(pak->queue, pak->channel, pak->dir_table + i, &entry);
        if (result) {
            return result;
        }
        if (!entry.company && !entry.game) {
            continue;
        }
        if (entry.company && entry.game) {
            link.value = entry.first.value;
            bank = 0xFF;
            expected = invalid = 0;
            while (link.value >= pak->inode_start_page && link.parts.bank < pak->banks &&
                   link.parts.index > 0 && link.parts.index < 128) {
                if (bank != link.parts.bank) {
                    bank = link.parts.bank;
                    result = pakTransferInode(pak, inode, 0, bank);
                    if (result && result != 3) {
                        return result;
                    }
                }
                invalid = pakCountInodeReferences(pak, link, &refs) - expected;
                if (invalid) {
                    break;
                }
                expected = 1;
                link.value = inode[link.parts.index];
            }
            if (!invalid && link.value == 1) {
                continue;
            }
        }
        entry.company = entry.game = entry.first.value = entry.status = entry.checksum = 0;
        if (pak->activebank) {
            pak->activebank = 0;
            result = pakSelectBank(pak);
            if (result) {
                return result;
            }
        }
        result = pakWritePage(pak->queue, pak->channel, pak->dir_table + i, &entry, 0);
        if (result) {
            return result;
        }
        repairs++;
    }
    for (i = 0; i < pak->dir_size; i++) {
        result = pakReadPage(pak->queue, pak->channel, pak->dir_table + i, &entry);
        if (result) {
            return result;
        }
        heads[i] = entry.company && entry.game && entry.first.value >= pak->inode_start_page ? entry.first.value : 0;
    }
    for (bank = 0; bank < pak->banks; bank++) {
        result = pakTransferInode(pak, inode, 0, bank);
        if (result && result != 3) {
            return result;
        }
        first = bank ? 1 : pak->inode_start_page;
        for (j = 0; j < 128; j++) {
            rebuilt[j] = j < first ? inode[j] : 3;
        }
        for (i = 0; i < pak->dir_size; i++) {
            while ((heads[i] >> 8) == bank && heads[i] >= pak->inode_start_page) {
                page = heads[i];
                heads[i] = rebuilt[page] = inode[page];
            }
        }
        result = pakTransferInode(pak, rebuilt, 1, bank);
        if (result) {
            return result;
        }
    }
    pak->status = repairs ? pak->status | 2 : pak->status & ~2;
    return 0;
}
#else
INCLUDE_ASM("span_1000", pakRepairDirectory);
#endif

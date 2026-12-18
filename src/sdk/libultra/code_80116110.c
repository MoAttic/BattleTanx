#include "sdk/pak_directory.h"

s32 pakDeleteFile(OSPfs *pak, u16 company, u32 game, u8 *name, u8 *extension) {
    s32 index, i, result;
    u16 inode[128];
    PakEntry entry;
    u16 sum = 0;
    PakPage link;
    u8 page, bank;

    if (!company || !game) {
        return PFS_ERR_INVALID;
    }
    if (!(pak->status & 1)) {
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
    result = pakFindEntry(pak, company, game, name, extension, &index);
    if (result) {
        return result;
    }
    if (index == -1) {
        return PFS_ERR_INVALID;
    }
    result = pakReadPage(pak->queue, pak->channel, pak->dir_table + index, &entry);
    if (result) {
        return result;
    }
    page = entry.first.parts.index;
    bank = entry.first.parts.bank;
    while (bank < pak->banks) {
        result = pakTransferInode(pak, inode, OS_READ, bank);
        if (result) {
            return result;
        }
        result = pakReleaseInodeChain(pak, inode, page, &sum, bank, &link.value, 1);
        if (result) {
            return result;
        }
        result = pakTransferInode(pak, inode, OS_WRITE, bank);
        if (result) {
            return result;
        }
        if (link.value == 1) {
            break;
        }
        bank = link.parts.bank;
        page = link.parts.index;
    }
    if (bank >= pak->banks) {
        return PFS_ERR_INCONSISTENT;
    }
    entry.game = 0;
    entry.company = 0;
    entry.first.value = 0;
    entry.checksum = 0;
    for (i = 0; i < 16; i++) {
        entry.name[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        entry.extension[i] = 0;
    }
    entry.status = 0;
    result = pakWritePage(pak->queue, pak->channel, pak->dir_table + index, &entry, 0);
    return result;
}

s32 pakReleaseInodeChain(OSPfs *pak, u16 *inode, u8 page, u16 *sum, u8 bank, u16 *next, s32 release) {
    PakPage link;
    PakPage previous;
    s32 result = 0;
    s32 start;

    link = ((PakPage *)inode)[page];
    if (link.value != 1) {
        if (link.parts.bank > 0) {
            start = 1;
        } else {
            start = pak->inode_start_page;
        }
    } else {
        if (bank > 0) {
            start = 1;
        } else {
            start = pak->inode_start_page;
        }
    }
    if (link.parts.index < start && link.value != 1) {
        return PFS_ERR_INCONSISTENT;
    }
    *(PakPage *)next = link;
    if (release == 1) {
        inode[page] = 3;
    }
    result = pakSumPage(pak, page, sum, bank);
    if (result) {
        return result;
    }
    if (link.value == 1) {
        return 0;
    }
    while (link.value >= pak->inode_start_page) {
        previous = link;
        link = ((PakPage *)inode)[link.parts.index];
        inode[previous.parts.index] = 3;
        result = pakSumPage(pak, previous.parts.index, sum, bank);
        if (result) {
            return result;
        }
        if (link.parts.bank != bank) {
            break;
        }
    }
    if (link.value >= pak->inode_start_page) {
        inode[link.parts.index] = 3;
    }
    *(PakPage *)next = link;
    return 0;
}

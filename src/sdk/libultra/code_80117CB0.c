#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/controller_io.h"

s32 pakFollowPage(OSPfs *pak, u8 *bank, u16 *inode, u16 *page) {
    s32 result;
    u8 nextBank = *page >> 8;
    u8 index;

    if (*bank != nextBank) {
        *bank = nextBank;
        result = pakTransferInode(pak, inode, OS_READ, *bank);
        if (result) {
            return result;
        }
    }
    *page = inode[*page & 0xFF];
    index = *page & 0xFF;
    if (*page < pak->inode_start_page || (*page >> 8) >= pak->banks || !index || index >= 128) {
        return *page == 1 ? PFS_ERR_INVALID : PFS_ERR_INCONSISTENT;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", pakFollowPage);
#endif
#ifdef NON_MATCHING
#include "sdk/pak_directory.h"

s32 func_80117DAC(OSPfs *pak, s32 index, u8 direction, s32 offset, s32 length, u8 *buffer) {
    u16 block, link, inode[128];
    u8 bank = 0xFF;
    PakEntry entry;
    s32 result, pos;

    if (index < 0 || index >= pak->dir_size || length <= 0 || (length & 31) ||
        offset < 0 || (offset & 31) || !(pak->status & 1)) {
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
    link = entry.first;
    if (link < pak->inode_start_page || (link >> 8) >= pak->banks || !(u8)link || (u8)link >= 128) {
        return link == 1 ? 5 : 3;
    }
    if (direction == OS_READ && !(entry.status & 2)) {
        return 6;
    }
    for (pos = offset / 32; pos >= 8; pos -= 8) {
        result = pakFollowPage(pak, &bank, inode, &link);
        if (result) {
            return result;
        }
    }
    for (; length > 0; length -= 32, buffer += 32, pos++) {
        if (pos == 8) {
            result = pakFollowPage(pak, &bank, inode, &link);
            if (result) {
                return result;
            }
            pos = 0;
        }
        if (pak->activebank != (link >> 8)) {
            pak->activebank = link >> 8;
            result = pakSelectBank(pak);
            if (result) {
                return result;
            }
        }
        block = (u8)link * 8 + pos;
        if (direction == OS_READ) {
            result = pakReadPage(pak->queue, pak->channel, block, buffer);
        } else {
            result = pakWritePage(pak->queue, pak->channel, block, buffer, 0);
        }
        if (result) {
            return result;
        }
    }
    if (direction == OS_WRITE && !(entry.status & 2)) {
        entry.status |= 2;
        pak->activebank = 0;
        result = pakSelectBank(pak);
        if (result) {
            return result;
        }
        return pakWritePage(pak->queue, pak->channel, pak->dir_table + index, &entry, 0);
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80117DAC);
#endif

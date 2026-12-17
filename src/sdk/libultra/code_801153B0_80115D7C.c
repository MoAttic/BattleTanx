#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/libultra.h"

s32 pakTransferInode(OSPfs *pak, u16 *inode, u8 direction, u8 bank) {
    u8 *data = (u8 *)inode;
    s32 primary = pak->inode_table + bank * 8;
    s32 mirror = pak->minode_table + bank * 8;
    s32 start = bank ? 1 : pak->inode_start_page;
    s32 result;
    s32 i;
    u8 checksum;

    if (pak->activebank) {
        pak->activebank = 0;
        result = pakSelectBank(pak);
        if (result) {
            return result;
        }
    }
    if (direction == OS_WRITE) {
        data[1] = pakSumBytes(data + start * 2, 256 - start * 2);
    }
    for (i = 0; i < 8; i++) {
        if (direction == OS_WRITE) {
            pakWritePage(pak->queue, pak->channel, primary + i, data + i * 32, 0);
            result = pakWritePage(pak->queue, pak->channel, mirror + i, data + i * 32, 0);
        } else {
            result = pakReadPage(pak->queue, pak->channel, primary + i, data + i * 32);
        }
        if (result) {
            return result;
        }
    }
    if (direction == OS_READ) {
        checksum = pakSumBytes(data + start * 2, 256 - start * 2);
        if (data[1] != checksum) {
            for (i = 0; i < 8; i++) {
                pakReadPage(pak->queue, pak->channel, mirror + i, data + i * 32);
            }
            /* The cartridge compares the mirror byte with the original sum. */
            if (data[1] != checksum) {
                return PFS_ERR_INCONSISTENT;
            }
        } else {
            primary = mirror;
        }
        for (i = 0; i < 8; i++) {
            pakWritePage(pak->queue, pak->channel, primary + i, data + i * 32, 0);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", pakTransferInode);
#endif

#ifdef NON_MATCHING
#include "sdk/libultra.h"

int pakSelectBank(OSPfs *ctx) {
    unsigned char block[32];
    int i;

    for (i = 0; i < 32; i++) {
        block[i] = ctx->activebank;
    }
    return pakWritePage(ctx->queue, ctx->channel, 1024, block, 0);
}
#else
INCLUDE_ASM("span_1000", pakSelectBank);
#endif

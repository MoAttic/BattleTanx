#include "include_asm.h"

INCLUDE_ASM("span_1000", func_80116720);
#ifdef NON_MATCHING
#include "sdk/controller_io.h"
#include "shared/bt_records.h"

s32 func_80116A10(Unknown800A979C_1 *storage, s32 *freeBytes) {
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

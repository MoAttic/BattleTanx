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
INCLUDE_ASM("span_1000", func_80117DAC);

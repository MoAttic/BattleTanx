#include "sdk/pak_directory.h"

s32 pakFollowPage(OSPfs *pak, u8 *bank, u16 *inode, u16 *page) {
    s32 result;

    if (*bank != ((PakPage *)page)->parts.bank) {
        *bank = ((PakPage *)page)->parts.bank;
        result = pakTransferInode(pak, inode, OS_READ, *bank);
        if (result) {
            return result;
        }
    }
    *(PakPage *)page = ((PakPage *)inode)[((PakPage *)page)->parts.index];
    if (*page < pak->inode_start_page || ((PakPage *)page)->parts.bank >= pak->banks ||
        ((PakPage *)page)->parts.index <= 0 || ((PakPage *)page)->parts.index >= 128) {
        if (*page == 1) {
            return PFS_ERR_INVALID;
        }
        return PFS_ERR_INCONSISTENT;
    }
    return 0;
}

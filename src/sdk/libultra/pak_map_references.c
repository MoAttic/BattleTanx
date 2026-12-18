#include "sdk/pak_directory.h"

s32 pakMapInodeReferences(OSPfs *pak, PakReferenceMap *refs) {
    s32 i, index, first;
    u8 bank;
    PakPage link;
    PakPage inode[128];
    s32 result;

    for (i = 0; i < 256; i++) {
        refs->sources[i] = 0;
    }
    refs->bank = 0xFF;
    for (bank = 0; bank < pak->banks; bank++) {
        if (bank > 0) {
            first = 1;
        } else {
            first = pak->inode_start_page;
        }
        result = pakTransferInode(pak, (u16 *)inode, OS_READ, bank);
        if (result && result != PFS_ERR_INCONSISTENT) {
            return result;
        }
        for (i = first; i < 128; i++) {
            link = inode[i];
            if (link.value >= pak->inode_start_page && link.parts.bank != bank) {
                index = link.parts.index / 4 + (link.parts.bank % 8) * 32;
                refs->sources[index] |= 1 << (bank % 8);
            }
        }
    }
    return 0;
}

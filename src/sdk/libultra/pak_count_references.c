#include "sdk/pak_directory.h"

s32 pakCountInodeReferences(OSPfs *pak, PakPage link, PakReferenceMap *refs) {
    s32 i, index, count = 0;
    u8 bank;
    s32 first, result = 0;

    index = link.parts.index / 4 + (link.parts.bank % 8) * 32;
    for (bank = 0; bank < pak->banks; bank++) {
        if (bank > 0) {
            first = 1;
        } else {
            first = pak->inode_start_page;
        }
        if (bank == link.parts.bank || (refs->sources[index] & (1 << (bank % 8)))) {
            if (bank != refs->bank) {
                result = pakTransferInode(pak, refs->inode, OS_READ, bank);
                if (result && result != PFS_ERR_INCONSISTENT) {
                    return result;
                }
                refs->bank = bank;
            }
            for (i = first; count < 2 && i < 128; i++) {
                if (refs->inode[i] == link.value) {
                    count++;
                }
            }
            if (count >= 2) {
                return 2;
            }
        }
    }
    return count;
}

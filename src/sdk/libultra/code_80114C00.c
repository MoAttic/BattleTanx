#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/pak_directory.h"
#include "shared/bt_records.h"

s32 func_80116A10(Unknown800A979CPart1 *, s32 *);

s32 func_80114C00(OSPfs *pak, u16 company, u32 game, u8 *name, u8 *extension, s32 size, s32 *index) {
    u16 inode[128], previous[128];
    PakEntry entry;
    s32 freeBytes, count, first = -1, tail, last = 0, i, result;
    s32 needed = (size + 255) / 256;
    u8 bank, prevBank = 0;
    s32 started = 0;

    if (!company || !game || !(pak->status & 1)) {
        return 5;
    }
    if (pakVerifyId(pak) == 2) {
        return 2;
    }
    result = func_80118410(pak, company, game, name, extension, index);
    if (result && result != 5) {
        return result;
    }
    if (*index != -1) {
        return 9;
    }
    func_80116A10((Unknown800A979CPart1 *)pak, &freeBytes);
    if (freeBytes < size) {
        return 7;
    }
    if (!needed) {
        return 5;
    }
    result = func_80118410(pak, 0, 0, NULL, NULL, index);
    if (result && result != 5) {
        return result;
    }
    if (*index == -1) {
        return 8;
    }
    for (bank = 0; bank < pak->banks; bank++) {
        result = pakTransferInode(pak, inode, OS_READ, bank);
        if (result) {
            return result;
        }
        result = func_80115084(pak, inode, needed, &first, bank, &count, &tail);
        if (result) {
            return result;
        }
        if (first == -1) {
            continue;
        }
        if (!started) {
            entry.first = (bank << 8) | first;
        } else {
            previous[last] = (bank << 8) | first;
            result = pakTransferInode(pak, previous, OS_WRITE, prevBank);
            if (result) {
                return result;
            }
        }
        for (i = 0; i < 128; i++) {
            previous[i] = inode[i];
        }
        started++;
        last = tail;
        prevBank = bank;
        needed -= count;
        if (needed <= 0) {
            break;
        }
    }
    if (needed > 0 || first == -1) {
        return 3;
    }
    previous[last] = (bank << 8) | first;
    result = pakTransferInode(pak, previous, OS_WRITE, prevBank);
    if (result) {
        return result;
    }
    entry.checksum = 0;
    entry.company = company;
    entry.game = game;
    entry.status = entry.reserved = 0;
    for (i = 0; i < 16; i++) {
        entry.name[i] = name[i];
    }
    for (i = 0; i < 4; i++) {
        entry.extension[i] = extension[i];
    }
    return pakWritePage(pak->queue, pak->channel, pak->dir_table + *index, &entry, 0);
}
#else
INCLUDE_ASM("span_1000", func_80114C00);
#endif
#ifdef NON_MATCHING
#include "sdk/pak_directory.h"

s32 func_80115084(OSPfs *pak, u16 *inode, s32 wanted, s32 *first, u8 bank, s32 *count, s32 *tail) {
    u8 zero[32];
    s32 i, last, result = 0;

    for (i = bank ? 1 : pak->inode_start_page; i < 128 && inode[i] != 3; i++) {
    }
    if (i == 128) {
        *first = -1;
        return 0;
    }
    last = i;
    *first = i;
    *count = 1;
    for (i = 0; i < 32; i++) {
        zero[i] = 0;
    }
    for (i = last + 1; i < 128 && *count < wanted; i++) {
        if (inode[i] == 3) {
            inode[last] = (bank << 8) | i;
            result = pakFillPage(pak, last, zero, bank);
            if (result) {
                return result;
            }
            last = i;
            (*count)++;
        }
    }
    if (*count < wanted) {
        *tail = last;
    } else {
        inode[last] = 1;
        result = pakFillPage(pak, last, zero, bank);
        *tail = 0;
    }
    return result;
}
#else
INCLUDE_ASM("span_1000", func_80115084);
#endif
#ifdef NON_MATCHING
s32 pakFillPage(OSPfs *pak, s32 page, void *pattern, u8 bank) {
    s32 result;
    s32 i;

    pak->activebank = bank;
    result = pakSelectBank(pak);
    if (result) {
        return result;
    }
    for (i = 0; i < 8; i++) {
        if (pakWritePage(pak->queue, pak->channel, page * 8 + i, pattern, 0)) {
            break;
        }
    }
    pak->activebank = 0;
    return pakSelectBank(pak);
}
#else
INCLUDE_ASM("span_1000", pakFillPage);
#endif

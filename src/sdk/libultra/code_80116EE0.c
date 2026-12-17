#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/controller_io.h"

typedef struct PakReferenceMap {
    u16 inode[128];
    u8 bank;
    u8 sources[256];
} PakReferenceMap;

typedef struct PakDirectoryRecord {
    u32 game;
    u16 company, first;
    u8 status, reserved;
    u16 checksum;
    u8 name[20];
} PakDirectoryRecord;

s32 pakSelectBank(OSPfs *);
s32 func_80115A24(OSPfs *);
s32 func_801175A4(OSPfs *, PakReferenceMap *);
s32 func_80117758(OSPfs *, u32, PakReferenceMap *);

s32 func_80116EE0(OSPfs *pak) {
    PakReferenceMap refs;
    PakDirectoryRecord entry;
    u16 heads[16], inode[128], rebuilt[128], link;
    s32 i, j, result, first, expected, invalid, repairs = 0;
    u8 bank, page;

    result = pakVerifyId(pak);
    if (result == 2) {
        result = func_80115A24(pak);
    }
    if (result) {
        return result;
    }
    result = func_801175A4(pak, &refs);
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
            link = entry.first;
            bank = 0xFF;
            expected = invalid = 0;
            while (link >= pak->inode_start_page && (link >> 8) < pak->banks &&
                   (u8)link > 0 && (u8)link < 128) {
                if (bank != link >> 8) {
                    bank = link >> 8;
                    result = pakTransferInode(pak, inode, 0, bank);
                    if (result && result != 3) {
                        return result;
                    }
                }
                invalid = func_80117758(pak, (u32)link << 16, &refs) - expected;
                if (invalid) {
                    break;
                }
                expected = 1;
                link = inode[(u8)link];
            }
            if (!invalid && link == 1) {
                continue;
            }
        }
        entry.company = entry.game = entry.first = entry.status = entry.checksum = 0;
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
        heads[i] = entry.company && entry.game && entry.first >= pak->inode_start_page ? entry.first : 0;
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
INCLUDE_ASM("span_1000", func_80116EE0);
#endif
#ifdef NON_MATCHING
s32 func_801175A4(OSPfs *pak, PakReferenceMap *refs) {
    u16 inode[128], link;
    s32 i, result, index;
    u8 bank;

    for (i = 0; i < 256; i++) {
        refs->sources[i] = 0;
    }
    refs->bank = 0xFF;
    for (bank = 0; bank < pak->banks; bank++) {
        result = pakTransferInode(pak, inode, 0, bank);
        if (result && result != 3) {
            return result;
        }
        for (i = bank ? 1 : pak->inode_start_page; i < 128; i++) {
            link = inode[i];
            if (link >= pak->inode_start_page && (link >> 8) != bank) {
                index = (u8)link / 4 + ((link >> 8) % 8) * 32;
                refs->sources[index] |= 1U << (bank % 8);
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_801175A4);
#endif
#ifdef NON_MATCHING
s32 func_80117758(OSPfs *pak, u32 packed, PakReferenceMap *refs) {
    u16 link = packed >> 16;
    s32 index = (u8)link / 4 + ((link >> 8) % 8) * 32;
    s32 i, result, count = 0;
    u8 bank;

    for (bank = 0; bank < pak->banks; bank++) {
        if (bank != link >> 8 && !(refs->sources[index] & (1U << (bank % 8)))) {
            continue;
        }
        if (refs->bank != bank) {
            result = pakTransferInode(pak, refs->inode, 0, bank);
            if (result && result != 3) {
                return result;
            }
            refs->bank = bank;
        }
        for (i = bank ? 1 : pak->inode_start_page; i < 128; i++) {
            if (refs->inode[i] == link && ++count == 2) {
                return count;
            }
        }
    }
    return count;
}
#else
INCLUDE_ASM("span_1000", func_80117758);
#endif
#ifdef NON_MATCHING
s32 func_80117940(OSMesgQueue *queue, u8 *pattern) {
    OSContStatus status[4];
    OSMesg message;
    u8 connected, mask = 0;
    s32 result, i, retries = 3;

    __osSiGetAccess();
    do {
        pakPackStatusRequest(0);
        __osSiRawStartDma(1, D_auto_803C6290);
        osRecvMesg(queue, &message, 1);
        result = __osSiRawStartDma(0, D_auto_803C6290);
        osRecvMesg(queue, &message, 1);
        pakDecodeStatus(&connected, status);
        for (i = 0; i < D_auto_803C4DC1; i++) {
            if (!(status[i].status & 4)) {
                break;
            }
        }
    } while (i != D_auto_803C4DC1 && --retries);
    for (i = 0; i < D_auto_803C4DC1; i++) {
        if (!status[i].errno && (status[i].status & 1)) {
            mask |= 1U << i;
        }
    }
    __osSiRelAccess();
    *pattern = mask;
    return result;
}
#else
INCLUDE_ASM("span_1000", func_80117940);
#endif
#ifdef NON_MATCHING
#include "sdk/controller_io.h"

void pakPackStatusRequest(u8 command) {
    u8 *packet = (u8 *)D_auto_803C6290;
    int i;

    D_803C4DC0 = command;
    for (i = 0; i < 16; i++) {
        D_auto_803C6290[i] = 0;
    }
    D_auto_803C6290[15] = 1;
    for (i = 0; i < D_auto_803C4DC1; i++, packet += 8) {
        packet[0] = 0xFF;
        packet[1] = 1;
        packet[2] = 3;
        packet[3] = command;
        packet[4] = packet[5] = packet[6] = packet[7] = 0xFF;
    }
    *packet = 0xFE;
}
#else
INCLUDE_ASM("span_1000", pakPackStatusRequest);
#endif
#ifdef NON_MATCHING
void pakDecodeStatus(u8 *pattern, OSContStatus *status) {
    u8 *packet = (u8 *)D_auto_803C6290;
    u8 connected = 0;
    int i;

    for (i = 0; i < D_auto_803C4DC1; i++, packet += 8, status++) {
        status->errno = (packet[2] & 0xC0) >> 4;
        if (!status->errno) {
            status->type = (packet[5] << 8) | packet[4];
            status->status = packet[6];
            connected |= 1 << i;
        }
    }
    *pattern = connected;
}
#else
INCLUDE_ASM("span_1000", pakDecodeStatus);
#endif

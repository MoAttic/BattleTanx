#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/controller_io.h"
#include "shared/bt_span_1000_code_80114520.h"

/* Command 3 sends a page to the controller pak. */
s32 pakWritePage(OSMesgQueue *queue, s32 channel, u16 page, void *buffer, s32 force) {
    u8 *packet = (u8 *)D_auto_803C6290 + channel;
    s32 retries = 2;
    s32 result;

    if (force != 1 && page > 0 && page < 7) {
        return 0;
    }
    __osSiGetAccess();
    D_803C4DC0 = 3;
    pakPackWrite(channel, page, buffer);
    __osSiRawStartDma(OS_WRITE, D_auto_803C6290);
    osRecvMesg(queue, NULL, OS_MESG_BLOCK);
    do {
        __osSiRawStartDma(OS_READ, D_auto_803C6290);
        osRecvMesg(queue, NULL, OS_MESG_BLOCK);
        if (packet[2] & 0xC0) {
            result = PFS_ERR_NOPACK;
        } else if (__osContDataCrc(buffer) != packet[38]) {
            result = pakCheckStatus(queue, channel);
            if (result) {
                break;
            }
            result = PFS_ERR_CONTRFAIL;
        } else {
            result = 0;
        }
    } while (result == PFS_ERR_CONTRFAIL && retries-- >= 0);
    __osSiRelAccess();
    return result;
}
#else
INCLUDE_ASM("span_1000", pakWritePage);
#endif
#ifdef NON_MATCHING
void pakPackWrite(s32 channel, u16 page, const u8 *source) {
    u8 *packet = (u8 *)D_auto_803C6290 + channel;
    u16 address;
    int i;

    for (i = 0; i < 16; i++) {
        D_auto_803C6290[i] = 0;
    }
    D_auto_803C6290[15] = 1;
    packet[0] = 0xFF;
    packet[1] = 35;
    packet[2] = 1;
    packet[3] = 3;
    address = (page << 5) | __osContAddressCrc(page);
    packet[4] = address >> 8;
    packet[5] = address;
    for (i = 0; i < 32; i++) {
        packet[6 + i] = source[i];
    }
    packet[38] = 0xFF;
    packet[40] = 0xFE;
}
#else
INCLUDE_ASM("span_1000", pakPackWrite);
#endif
#ifdef NON_MATCHING
/* Command 2 requests a page from the controller pak. */
s32 pakReadPage(OSMesgQueue *queue, s32 channel, s32 page, void *buffer) {
    u8 *destination = buffer;
    u8 *packet = (u8 *)D_auto_803C6290 + channel;
    s32 retries = 2;
    s32 result;
    int i;

    __osSiGetAccess();
    D_803C4DC0 = 2;
    pakPackRead(channel, page);
    __osSiRawStartDma(OS_WRITE, D_auto_803C6290);
    osRecvMesg(queue, NULL, OS_MESG_BLOCK);
    do {
        __osSiRawStartDma(OS_READ, D_auto_803C6290);
        osRecvMesg(queue, NULL, OS_MESG_BLOCK);
        if (packet[2] & 0xC0) {
            result = PFS_ERR_NOPACK;
        } else if (__osContDataCrc(packet + 6) != packet[38]) {
            result = pakCheckStatus(queue, channel);
            if (result) {
                break;
            }
            result = PFS_ERR_CONTRFAIL;
        } else {
            for (i = 0; i < 32; i++) {
                destination[i] = packet[6 + i];
            }
            result = 0;
        }
    } while (result == PFS_ERR_CONTRFAIL && retries-- >= 0);
    __osSiRelAccess();
    return result;
}
#else
INCLUDE_ASM("span_1000", pakReadPage);
#endif
#ifdef NON_MATCHING
void pakPackRead(s32 channel, u16 page) {
    u8 *packet = (u8 *)D_auto_803C6290 + channel;
    u16 address;
    int i;

    for (i = 0; i < 16; i++) {
        D_auto_803C6290[i] = 0;
    }
    D_auto_803C6290[15] = 1;
    packet[0] = 0xFF;
    packet[1] = 3;
    packet[2] = 33;
    packet[3] = 2;
    address = (page << 5) | __osContAddressCrc(page);
    packet[4] = address >> 8;
    packet[5] = address;
    for (i = 0; i < 32; i++) {
        packet[6 + i] = 0xFF;
    }
    packet[38] = 0xFF;
    packet[40] = 0xFE;
}
#else
INCLUDE_ASM("span_1000", pakPackRead);
#endif

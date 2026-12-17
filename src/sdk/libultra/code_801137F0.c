#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/controller_io.h"

static s32 motorSendPacket(OSPfs *pak, s32 packets[][16], u8 expected) {
    u8 *reply = (u8 *)D_auto_803C6290 + pak->channel;
    s32 result;

    __osSiGetAccess();
    D_803C4DC0 = 3;
    __osSiRawStartDma(1, packets[pak->channel]);
    osRecvMesg(pak->queue, NULL, 1);
    __osSiRawStartDma(0, D_auto_803C6290);
    osRecvMesg(pak->queue, NULL, 1);
    result = (reply[2] & 0xC0) >> 4;
    if (!result && reply[38] != expected) {
        result = 4;
    }
    __osSiRelAccess();
    return result;
}

s32 func_801137F0(OSPfs *pak) {
    return motorSendPacket(pak, D_auto_803C6050, 0);
}
#else
INCLUDE_ASM("span_1000", func_801137F0);
#endif
#ifdef NON_MATCHING
s32 func_80113958(OSPfs *pak) {
    return motorSendPacket(pak, D_auto_803C6150, 0xEB);
}
#else
INCLUDE_ASM("span_1000", func_80113958);
#endif
#ifdef NON_MATCHING
void func_80113AC4(s32 channel, u16 page, const u8 *data, s32 *buffer) {
    u8 *packet = (u8 *)buffer + channel;
    u32 address;
    s32 i;

    for (i = 0; i < 15; i++) {
        buffer[i] = 0;
    }
    buffer[15] = 1;
    packet[0] = 0xFF;
    packet[1] = 0x23;
    packet[2] = 1;
    packet[3] = 3;
    address = ((u32)page << 5) | __osContAddressCrc(page);
    packet[4] = address >> 8;
    packet[5] = address;
    for (i = 0; i < 32; i++) {
        packet[6 + i] = data[i];
    }
    packet[38] = 0xFF;
    packet[40] = 0xFE;
}
#else
INCLUDE_ASM("span_1000", func_80113AC4);
#endif
#ifdef NON_MATCHING
s32 func_80113C40(OSMesgQueue *queue, OSPfs *pak, s32 channel) {
    u8 page[32];
    s32 result, i;

    pak->queue = queue;
    pak->channel = channel;
    pak->status = 0;
    pak->activebank = 0x80;
    for (i = 0; i < 32; i++) {
        page[i] = 0x80;
    }
    result = pakWritePage(queue, channel, 0x400, page, 0);
    if (result == 2) {
        result = pakWritePage(queue, channel, 0x400, page, 0);
    }
    if (result) {
        return result;
    }
    result = pakReadPage(queue, channel, 0x400, page);
    if (result) {
        return result == 2 ? 4 : result;
    }
    if (page[31] != 0x80) {
        return 11;
    }
    for (i = 0; i < 32; i++) {
        D_auto_803C6270[i] = 1;
        D_auto_803C6250[i] = 0;
    }
    func_80113AC4(channel, 0x600, D_auto_803C6270, D_auto_803C6150[channel]);
    func_80113AC4(channel, 0x600, D_auto_803C6250, D_auto_803C6050[channel]);
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80113C40);
#endif

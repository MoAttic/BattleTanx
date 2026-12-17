#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/controller_io.h"
#include "sdk/device_state.h"
#include "game/sys_80076000.h"

s32 osContInit(OSMesgQueue *queue, u8 *pattern, OSContStatus *status) {
    OSMesg message;
    s32 result;
    OSTime now;
    OSTimer timer;
    OSMesgQueue delay;

    if (D_auto_80145D70) {
        return 0;
    }
    D_auto_80145D70 = 1;
    now = osGetTime();
    if (now < 500000ULL * D_80145DA0 / 1000000) {
        osCreateMesgQueue(&delay, &message, 1);
        osSetTimer(&timer, 500000ULL * D_80145DA0 / 1000000 - now, 0, &delay, &message);
        osRecvMesg(&delay, NULL, OS_MESG_BLOCK);
    }
    D_auto_803C4DC1 = 4;
    __osPackRequestData(0);
    __osSiRawStartDma(OS_WRITE, D_803C4D80);
    osRecvMesg(queue, &message, OS_MESG_BLOCK);
    result = __osSiRawStartDma(OS_READ, D_803C4D80);
    osRecvMesg(queue, &message, OS_MESG_BLOCK);
    __osContGetInitData(pattern, status);
    D_803C4DC0 = 0;
    __osSiCreateAccessQueue();
    osCreateMesgQueue(&D_auto_803C4DE8, &D_auto_803C4E00, 1);
    return result;
}
#else
INCLUDE_ASM("span_1000", osContInit);
#endif
#ifdef NON_MATCHING
void __osContGetInitData(u8 *pattern, OSContStatus *status) {
    u8 *packet = (u8 *)D_803C4D80;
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
INCLUDE_ASM("span_1000", __osContGetInitData);
#endif
#ifdef NON_MATCHING
void __osPackRequestData(u8 command) {
    u8 *packet = (u8 *)D_803C4D80;
    int i;

    for (i = 0; i < 16; i++) {
        D_803C4D80[i] = 0;
    }
    D_803C4D80[15] = 1;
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
INCLUDE_ASM("span_1000", __osPackRequestData);
#endif

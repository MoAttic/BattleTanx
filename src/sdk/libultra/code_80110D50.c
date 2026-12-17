#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 __osAiDeviceBusy(void) {
    return (IO_READ(AI_STATUS_REG) & 0x80000000U) != 0;
}
#else
INCLUDE_ASM("span_1000", __osAiDeviceBusy);
#endif
#ifdef NON_MATCHING
#include "sdk/controller_io.h"

s32 osContStartReadData(OSMesgQueue *queue) {
    s32 result;
    int i;

    __osSiGetAccess();
    if (D_803C4DC0 != 1) {
        __osPackReadData();
        __osSiRawStartDma(OS_WRITE, D_803C4D80);
        osRecvMesg(queue, NULL, OS_MESG_BLOCK);
    }
    for (i = 0; i < 16; i++) {
        D_803C4D80[i] = 0xFF;
    }
    D_803C4D80[15] = 0;
    result = __osSiRawStartDma(OS_READ, D_803C4D80);
    D_803C4DC0 = 1;
    __osSiRelAccess();
    return result;
}
#else
INCLUDE_ASM("span_1000", osContStartReadData);
#endif
#ifdef NON_MATCHING
void osContGetReadData(OSContPad *pad) {
    u8 *packet = (u8 *)D_803C4D80;
    int i;

    for (i = 0; i < D_auto_803C4DC1; i++, packet += 8, pad++) {
        pad->errno = (packet[2] & 0xC0) >> 4;
        if (!pad->errno) {
            pad->button = (packet[4] << 8) | packet[5];
            pad->stick_x = (s8)packet[6];
            pad->stick_y = (s8)packet[7];
        }
    }
}
#else
INCLUDE_ASM("span_1000", osContGetReadData);
#endif
#ifdef NON_MATCHING
void __osPackReadData(void) {
    u8 *packet = (u8 *)D_803C4D80;
    int i;

    for (i = 0; i < 16; i++) {
        D_803C4D80[i] = 0;
    }
    D_803C4D80[15] = 1;
    for (i = 0; i < D_auto_803C4DC1; i++, packet += 8) {
        packet[0] = 0xFF;
        packet[1] = 1;
        packet[2] = 4;
        packet[3] = 1;
        packet[4] = packet[5] = packet[6] = packet[7] = 0xFF;
    }
    *packet = 0xFE;
}
#else
INCLUDE_ASM("span_1000", __osPackReadData);
#endif

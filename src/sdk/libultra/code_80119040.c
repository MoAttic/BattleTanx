#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osPiCreateAccessQueue(void) {
    D_80145DF0 = 1;
    osCreateMesgQueue(&D_803C7528, &D_auto_803C7520, 1);
    osSendMesg(&D_803C7528, NULL, OS_MESG_NOBLOCK);
}
#else
INCLUDE_ASM("span_1000", __osPiCreateAccessQueue);
#endif
#ifdef NON_MATCHING
void __osPiGetAccess(void) {
    OSMesg token;

    if (!D_80145DF0) {
        __osPiCreateAccessQueue();
    }
    osRecvMesg(&D_803C7528, &token, OS_MESG_BLOCK);
}
#else
INCLUDE_ASM("span_1000", __osPiGetAccess);
#endif
#ifdef NON_MATCHING
void __osPiRelAccess(void) {
    osSendMesg(&D_803C7528, NULL, OS_MESG_NOBLOCK);
}
#else
INCLUDE_ASM("span_1000", __osPiRelAccess);
#endif

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osPiRawStartDma(s32 direction, u32 offset, void *buffer, u32 size) {
    while (IO_READ(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    IO_WRITE(PI_DRAM_ADDR_REG, osVirtualToPhysical(buffer));
    IO_WRITE(PI_CART_ADDR_REG, (D_80000308 | offset) & 0x1FFFFFFF);
    switch (direction) {
    case OS_READ:
        IO_WRITE(PI_WR_LEN_REG, size - 1);
        break;
    case OS_WRITE:
        IO_WRITE(PI_RD_LEN_REG, size - 1);
        break;
    default:
        return -1;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", osPiRawStartDma);
#endif

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osPiRawReadIo(u32 offset, u32 *value) {
    while (IO_READ(PI_STATUS_REG) & (PI_STATUS_DMA_BUSY | PI_STATUS_IO_BUSY)) {
    }
    *value = IO_READ(D_80000308 | offset);
    return 0;
}
#else
INCLUDE_ASM("span_1000", osPiRawReadIo);
#endif

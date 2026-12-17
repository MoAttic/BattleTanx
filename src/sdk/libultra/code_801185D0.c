#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osPiStartDma(OSIoMesg *message, s32 priority, s32 direction, u32 address,
                 void *buffer, u32 length, OSMesgQueue *queue) {
    if (!D_auto_80145DC0.active) {
        return -1;
    }
    message->hdr.type = direction == OS_READ ? OS_MESG_TYPE_DMAREAD : OS_MESG_TYPE_DMAWRITE;
    message->hdr.pri = priority;
    message->hdr.retQueue = queue;
    message->dramAddr = buffer;
    message->devAddr = address;
    message->size = length;
    message->piHandle = NULL;
    if (priority == OS_MESG_PRI_HIGH) {
        return osJamMesg(osPiGetCmdQueue(), message, OS_MESG_NOBLOCK);
    }
    return osSendMesg(osPiGetCmdQueue(), message, OS_MESG_NOBLOCK);
}
#else
INCLUDE_ASM("span_1000", osPiStartDma);
#endif

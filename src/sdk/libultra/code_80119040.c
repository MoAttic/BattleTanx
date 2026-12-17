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
INCLUDE_ASM("span_1000", osPiRawStartDma);
INCLUDE_ASM("span_1000", osPiRawReadIo);

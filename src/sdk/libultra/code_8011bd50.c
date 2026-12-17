#include "sdk/device_state.h"

void __osSiCreateAccessQueue(void) {
    D_auto_80145E00 = 1;
    osCreateMesgQueue(&D_803C75C8, &D_auto_803C75C0, 1);
    osSendMesg(&D_803C75C8, NULL, OS_MESG_NOBLOCK);
}

void __osSiGetAccess(void) {
    OSMesg token;

    if (!D_auto_80145E00) {
        __osSiCreateAccessQueue();
    }
    osRecvMesg(&D_803C75C8, &token, OS_MESG_BLOCK);
}

#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void viMgrMain(void *argument) {
    OSDevMgr *manager = argument;
    VideoContext *current = __osViGetCurrentContext();
    OSMesg message = NULL;
    u32 previous;

    D_auto_803C8870 = current->retraceCount;
    if (!D_auto_803C8870) {
        D_auto_803C8870 = 1;
    }
    for (;;) {
        osRecvMesg(manager->evtQueue, &message, OS_MESG_BLOCK);
        switch (((OSIoMesg *)message)->hdr.type) {
        case OS_MESG_TYPE_VRETRACE:
            __osViSwapContext();
            if (--D_auto_803C8870 == 0) {
                current = __osViGetCurrentContext();
                if (current->queue) {
                    osSendMesg(current->queue, current->message, OS_MESG_NOBLOCK);
                }
                D_auto_803C8870 = current->retraceCount;
            }
            D_auto_803C764C++;
            previous = D_auto_803C7648;
            D_auto_803C7648 = osGetCount();
            D_auto_803C7640 += D_auto_803C7648 - previous;
            break;
        case OS_MESG_TYPE_COUNTER:
            __osTimerInterrupt();
            break;
        }
    }
}
#else
INCLUDE_ASM("span_1000", viMgrMain);
#endif

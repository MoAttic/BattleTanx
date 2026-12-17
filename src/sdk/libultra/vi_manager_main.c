#include "sdk/vi_manager_main.h"
#include "sdk/device_state.h"
#include "include_asm.h"

#ifdef NON_MATCHING
void viMgrMain(void *argument) {
    VideoContext *current;
    OSDevMgr *manager;
    OSMesg message = NULL;
    s32 resetClock = 0;
    u32 count;

    current = __osViGetCurrentContext();
    D_auto_803C8870 = current->retraceCount;
    if (!D_auto_803C8870) {
        D_auto_803C8870 = 1;
    }
    manager = argument;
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
            if (resetClock) {
                count = osGetCount();
                D_auto_803C7640 = count;
                resetClock = 0;
            }
            count = D_auto_803C7648;
            D_auto_803C7648 = osGetCount();
            count = D_auto_803C7648 - count;
            D_auto_803C7640 += count;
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

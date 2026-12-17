#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osCreatePiManager(OSPri priority, OSMesgQueue *queue, OSMesg *messages, s32 count) {
    OSDevMgr *manager = &D_auto_80145DC0;
    OSPri previous;
    u32 mask;

    if (manager->active) {
        return;
    }
    osCreateMesgQueue(queue, messages, count);
    osCreateMesgQueue(&D_auto_803C7480, &D_auto_803C7498, 1);
    if (!D_80145DF0) {
        __osPiCreateAccessQueue();
    }
    osSetEventMesg(OS_EVENT_PI, &D_auto_803C7480, (OSMesg)0x22222222);
    previous = osGetThreadPri(NULL);
    if (previous < priority) {
        osSetThreadPri(NULL, priority);
    }
    mask = __osDisableInt();
    manager->active = 1;
    manager->thread = &D_auto_803C62D0;
    manager->evtQueue = &D_auto_803C7480;
    manager->cmdQueue = queue;
    manager->acsQueue = &D_803C7528;
    manager->dma = osPiRawStartDma;
    manager->edma = osEPiRawStartDma;
    osCreateThread(manager->thread, 0, __osDevMgrMain, manager,
                   D_auto_803C6480 + OS_PIM_STACKSIZE, priority);
    osStartThread(manager->thread);
    __osRestoreInt(mask);
    if (previous < priority) {
        osSetThreadPri(NULL, previous);
    }
}
#else
INCLUDE_ASM("span_1000", osCreatePiManager);
#endif

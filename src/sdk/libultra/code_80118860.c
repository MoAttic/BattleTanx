#include "sdk/device_state.h"

OSDevMgr D_auto_80145DC0 = { 0 };
OSPiHandle *D_auto_80145DDC = NULL;

void osCreatePiManager(OSPri priority, OSMesgQueue *queue, OSMesg *messages, s32 count) {
    u32 mask;
    OSPri previous;
    OSPri current;

    if (D_auto_80145DC0.active) {
        return;
    }
    osCreateMesgQueue(queue, messages, count);
    osCreateMesgQueue(&D_auto_803C7480, &D_auto_803C7498, 1);
    if (!D_80145DF0) {
        __osPiCreateAccessQueue();
    }
    osSetEventMesg(OS_EVENT_PI, &D_auto_803C7480, (OSMesg)0x22222222);
    previous = -1;
    current = osGetThreadPri(NULL);
    if (current < priority) {
        previous = current;
        osSetThreadPri(NULL, priority);
    }
    mask = __osDisableInt();
    D_auto_80145DC0.active = 1;
    D_auto_80145DC0.thread = &D_auto_803C62D0;
    D_auto_80145DC0.cmdQueue = queue;
    D_auto_80145DC0.evtQueue = &D_auto_803C7480;
    D_auto_80145DC0.acsQueue = &D_803C7528;
    D_auto_80145DC0.dma = osPiRawStartDma;
    D_auto_80145DC0.edma = osEPiRawStartDma;
    osCreateThread(&D_auto_803C62D0, 0, __osDevMgrMain, &D_auto_80145DC0,
                   D_auto_803C6480 + OS_PIM_STACKSIZE, priority);
    osStartThread(&D_auto_803C62D0);
    __osRestoreInt(mask);
    if (previous != -1) {
        osSetThreadPri(NULL, previous);
    }
}

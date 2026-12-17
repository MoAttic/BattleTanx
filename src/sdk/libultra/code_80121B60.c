#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void *osViGetCurrentFramebuffer(void) {
    u32 mask = __osDisableInt();
    void *buffer = D_auto_80146180->framebuffer;

    __osRestoreInt(mask);
    return buffer;
}
#else
INCLUDE_ASM("span_1000", osViGetCurrentFramebuffer);
#endif
#ifdef NON_MATCHING
void osCreateViManager(OSPri priority) {
    OSDevMgr *manager = &D_auto_80146190;
    OSPri previous;
    u32 mask;

    if (manager->active) {
        return;
    }
    __osTimerServicesInit();
    osCreateMesgQueue(&D_auto_803C8810, D_auto_803C8828, 5);
    D_auto_803C8840.hdr.type = OS_MESG_TYPE_VRETRACE;
    D_auto_803C8840.hdr.pri = OS_MESG_PRI_NORMAL;
    D_auto_803C8840.hdr.retQueue = NULL;
    D_auto_803C8858.hdr.type = OS_MESG_TYPE_COUNTER;
    D_auto_803C8858.hdr.pri = OS_MESG_PRI_NORMAL;
    D_auto_803C8858.hdr.retQueue = NULL;
    osSetEventMesg(OS_EVENT_VI, &D_auto_803C8810, &D_auto_803C8840);
    osSetEventMesg(OS_EVENT_COUNTER, &D_auto_803C8810, &D_auto_803C8858);

    previous = osGetThreadPri(NULL);
    if (previous < priority) {
        osSetThreadPri(NULL, priority);
    }
    mask = __osDisableInt();
    manager->active = 1;
    manager->thread = &D_auto_803C7660;
    manager->cmdQueue = &D_auto_803C8810;
    manager->evtQueue = &D_auto_803C8810;
    manager->acsQueue = NULL;
    manager->dma = NULL;
    manager->edma = NULL;
    osCreateThread(manager->thread, 0, viMgrMain, manager,
                   D_auto_803C7810 + OS_VIM_STACKSIZE, priority);
    __osViInit();
    osStartThread(manager->thread);
    __osRestoreInt(mask);
    if (previous < priority) {
        osSetThreadPri(NULL, previous);
    }
}
#else
INCLUDE_ASM("span_1000", osCreateViManager);
#endif
#ifdef NON_MATCHING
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

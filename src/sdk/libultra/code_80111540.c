#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osCreateThread(OSThread *thread, OSId id, void (*entry)(void *),
                    void *argument, void *stack, OSPri priority) {
    u32 mask;

    thread->id = id;
    thread->priority = priority;
    thread->next = NULL;
    thread->queue = NULL;
    thread->context.pc = (u32)entry;
    thread->context.a0 = (s32)argument;
    thread->context.sp = (s64)(s32)stack - 16;
    thread->context.ra = (s32)__osCleanupThread;
    thread->context.sr = 0xFF03;
    thread->context.rcp = 0x3F;
    thread->context.fpcsr = 0x01000800;
    thread->fp = 0;
    thread->state = OS_STATE_STOPPED;
    thread->flags = 0;

    mask = __osDisableInt();
    thread->tlnext = D_auto_801460FC;
    D_auto_801460FC = thread;
    __osRestoreInt(mask);
}
#else
INCLUDE_ASM("span_1000", osCreateThread);
#endif

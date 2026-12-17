#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

OSTask *_VirtualToPhysicalTask(OSTask *source);

void osSpTaskLoad(OSTask *source) {
    OSTask *task = _VirtualToPhysicalTask(source);

    if (task->t.flags & OS_TASK_YIELDED) {
        task->t.ucode_data = task->t.yield_data_ptr;
        task->t.ucode_data_size = task->t.yield_data_size;
        source->t.flags &= ~OS_TASK_YIELDED;
        if (task->t.flags & OS_TASK_LOADABLE) {
            u32 *words = (u32 *)source->t.yield_data_ptr;

            task->t.ucode = (u64 *)IO_READ(&words[OS_YIELD_DATA_SIZE / sizeof(u32) - 1]);
        }
    }
    osWritebackDCache(task, sizeof(*task));
    __osSpSetStatus(SP_SET_INTR_BREAK | SP_CLR_YIELD | SP_CLR_YIELDED | SP_CLR_TASKDONE);
    while (__osSpSetPc(SP_IMEM_START) == -1) {
    }
    while (__osSpRawStartDma(OS_WRITE, SP_DMEM_END + 1 - sizeof(*task), task, sizeof(*task)) == -1) {
    }
    while (__osSpDeviceBusy()) {
    }
    while (__osSpRawStartDma(OS_WRITE, SP_IMEM_START, task->t.ucode_boot, task->t.ucode_boot_size) == -1) {
    }
}
#else
INCLUDE_ASM("span_1000", osSpTaskLoad);
#endif

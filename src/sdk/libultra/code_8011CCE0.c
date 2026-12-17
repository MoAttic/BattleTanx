#include "include_asm.h"


#ifdef NON_MATCHING
#include "sdk/device_state.h"

OSTask *_VirtualToPhysicalTask(OSTask *source) {
    OSTask *task = &D_auto_803C75E0;

    bcopy(source, task, sizeof(*task));
    if (task->t.ucode) {
        task->t.ucode = (u64 *)osVirtualToPhysical(task->t.ucode);
    }
    if (task->t.ucode_data) {
        task->t.ucode_data = (u64 *)osVirtualToPhysical(task->t.ucode_data);
    }
    if (task->t.dram_stack) {
        task->t.dram_stack = (u64 *)osVirtualToPhysical(task->t.dram_stack);
    }
    if (task->t.output_buff) {
        task->t.output_buff = (u64 *)osVirtualToPhysical(task->t.output_buff);
    }
    if (task->t.output_buff_size) {
        task->t.output_buff_size = (u64 *)osVirtualToPhysical(task->t.output_buff_size);
    }
    if (task->t.data_ptr) {
        task->t.data_ptr = (u64 *)osVirtualToPhysical(task->t.data_ptr);
    }
    if (task->t.yield_data_ptr) {
        task->t.yield_data_ptr = (u64 *)osVirtualToPhysical(task->t.yield_data_ptr);
    }
    return task;
}
#else
INCLUDE_ASM("span_1000", _VirtualToPhysicalTask);
#endif

#ifdef NON_MATCHING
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
#ifdef NON_MATCHING
#include "sdk/device_state.h"

void osSpTaskStartGo(OSTask *task) {
    while (__osSpDeviceBusy()) {
    }
    __osSpSetStatus(SP_CLR_HALT | SP_CLR_BROKE | SP_CLR_SSTEP | SP_SET_INTR_BREAK);
}
#else
INCLUDE_ASM("span_1000", osSpTaskStartGo);
#endif

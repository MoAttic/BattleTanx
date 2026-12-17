#include "sdk/os_calls.h"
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

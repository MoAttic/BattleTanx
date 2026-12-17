#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "sdk/io_registers.h"

s32 osAiSetFrequency(u32 arg0) {
    s32 var_a2;
    u32 temp_a1;

    temp_a1 = (u32) (((f32) D_80145DA8 / (f32) arg0) + 0.5f);
    if (temp_a1 < 0x84U) {
        return -1;
    }
    var_a2 = (temp_a1 / 66U) & 0xFF;
    if (var_a2 >= 0x11) {
        var_a2 = 0x10;
    }
    D_A4500010 = temp_a1 - 1;
    D_A4500014 = var_a2 - 1;
    D_A4500008 = 1;
    return (s32) D_80145DA8 / (s32) temp_a1;
}
#else
INCLUDE_ASM("span_1000", osAiSetFrequency);
#endif
#ifdef NON_MATCHING
#include "sdk/device_state.h"

s32 osAiSetNextBuffer(void *buffer, u32 length) {
    u8 *start = buffer;

    if (D_80145D60) {
        start -= 0x2000;
    }
    D_80145D60 = (((u32)buffer + length) & 0x3FFF) == 0x2000;
    if (__osAiDeviceBusy()) {
        return -1;
    }
    IO_WRITE(AI_DRAM_ADDR_REG, osVirtualToPhysical(start));
    IO_WRITE(AI_LEN_REG, length);
    return 0;
}
#else
INCLUDE_ASM("span_1000", osAiSetNextBuffer);
#endif

#include <ultra64.h>
#include "sdk/io_registers.h"

s32 osAiSetFrequency(u32 frequency) {
    register f32 rate;
    register u32 divisor;
    register u8 bitRate;

    rate = (f32)(s32)D_80145DA8 / (f32)frequency + 0.5f;
    divisor = (u32)rate;
    if (divisor < 0x84U) {
        return -1;
    }
    bitRate = divisor / 66U;
    if (bitRate >= 0x11) {
        bitRate = 0x10;
    }
    IO_WRITE(AI_DACRATE_REG, divisor - 1);
    IO_WRITE(AI_BITRATE_REG, bitRate - 1);
    IO_WRITE(AI_CONTROL_REG, 1);
    return (s32) D_80145DA8 / (s32) divisor;
}

#include "include_asm.h"
#ifdef NON_MATCHING
#include "sdk/delay_line.h"

static u32 *delayMix(u32 *cmd, s16 gain, u32 source, u32 destination) {
    *cmd++ = 0x0C000000 | (u16)gain;
    *cmd++ = (source << 16) | destination;
    return cmd;
}

void *delayLinePull(DelayLine *line, s32 buffer, s32 count, s32 offset, Acmd *commands) {
    u32 *cmd;
    u32 input, output, previous = 0;
    u32 source = 0, destination = 0x140, swap;
    s32 i;
    DelayTap *tap;

    cmd = (u32 *)line->input->pull(line->input, buffer, count, offset, commands);
    *cmd++ = 0x08000000;
    *cmd++ = (u16)(count * 2);
    cmd = delayMix(cmd, -9597, 0x6C0, 0x6C0);
    cmd = delayMix(cmd, 0x5A82, 0x800, 0x6C0);
    cmd = delayLineSaveRing(line, line->cursor, 0x6C0, count, cmd);
    *cmd++ = 0x02000800;
    *cmd++ = count * 2;
    for (i = 0; i < line->count; i++) {
        tap = &line->taps[i];
        input = line->cursor - tap->input * 2;
        output = line->cursor - tap->output * 2;
        if (input == previous) {
            swap = source;
            source = destination;
            destination = swap;
        } else {
            cmd = delayLineLoadRing(line, input, source, count, cmd);
        }
        cmd = delayLineReadTap(line, tap, destination, count, cmd);
        if (tap->feedForward) {
            cmd = delayMix(cmd, tap->feedForward, source, destination);
            if (!tap->resampler && !tap->filter) {
                cmd = delayLineSaveRing(line, output, destination, count, cmd);
            }
        }
        if (tap->feedback) {
            cmd = delayMix(cmd, tap->feedback, destination, source);
            cmd = delayLineSaveRing(line, input, source, count, cmd);
        }
        if (tap->filter) cmd = audioLowPassBuildCommands(tap->filter, destination, count, cmd);
        if (!tap->resampler) cmd = delayLineSaveRing(line, output, destination, count, cmd);
        if (tap->gain) cmd = delayMix(cmd, tap->gain, destination, 0x800);
        previous = line->cursor + tap->output * 2;
    }
    line->cursor += count * 2;
    if (line->cursor > line->start + line->length * 2) {
        line->cursor -= line->length * 2;
    }
    *cmd++ = 0x0A000800;
    *cmd++ = 0x06C00000 | (u16)(count * 2);
    return cmd;
}
#else
INCLUDE_ASM("span_1000", delayLinePull);
#endif

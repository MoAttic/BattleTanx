#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/resampler.h"
#include "sdk/audio_data.h"

Acmd *func_8012059C(Resampler *state, s16 *output, s32 count, s32 time, Acmd *cmd) {
    AudioSource *source = state->input;
    s16 input = 0x140;
    s32 samples;
    f32 total;

    if (!count) {
        return cmd;
    }
    if (state->unity) {
        cmd = source->pull(source, (s32)&input, count, time, cmd);
        aDMEMMove(cmd++, input, *output, count * 2);
    } else {
        if (state->ratio > D_80075E58) {
            state->ratio = D_80075E60;
        }
        state->ratio = (s32)(state->ratio * 32768.0f) / 32768.0f;
        total = state->phase + state->ratio * count;
        samples = (s32)total;
        state->phase = total - samples;
        cmd = source->pull(source, (s32)&input, samples, time, cmd);
        aSetBuffer(cmd++, 0, input, *output, count * 2);
        aResample(cmd++, state->first, (s32)(state->ratio * 32768.0f), osVirtualToPhysical(state->history));
        state->first = 0;
    }
    return cmd;
}
#else
INCLUDE_ASM("span_1000", func_8012059C);
#endif

#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s32 func_80120360(AudioBufferList *list, s32 parameter, void *buffer) {
    if (parameter == 2) {
        list->buffers[list->count++] = buffer;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80120360);
#endif

#ifdef NON_MATCHING
Acmd *audioMixSources(AudioBufferList *list, s32 offset, s32 samples, s32 time, Acmd *commands) {
    void **buffers = list->buffers;
    s32 i;

    aClearBuffer(commands++, MIX_LEFT, samples * 2);
    aClearBuffer(commands++, MIX_RIGHT, samples * 2);
    for (i = 0; i < list->count; i++) {
        AudioSource *source = buffers[i];

        commands = source->pull(source, offset, samples, time, commands);
        aSetBuffer(commands++, 0, 0, 0, samples * 2);
        aMix(commands++, 0, 0x7FFF, AUX_LEFT, MIX_LEFT);
        aMix(commands++, 0, 0x7FFF, AUX_RIGHT, MIX_RIGHT);
    }
    return commands;
}
#else
INCLUDE_ASM("span_1000", audioMixSources);
#endif
#ifdef NON_MATCHING
typedef struct {
    AudioSource *input;
    u8 reserved04[16];
    void *history;
    f32 ratio;
    s32 unity;
    f32 phase;
    s32 first;
    u8 reserved28[8];
    s32 stopped;
} Resampler;

s32 resamplerSetParameter(Resampler *state, s32 parameter, void *value) {
    union {
        void *pointer;
        f32 ratio;
    } argument;

    switch (parameter) {
    case 1:
        state->input = value;
        break;
    case 4:
        state->first = 1;
        state->stopped = state->unity = 0;
        state->phase = 0.0f;
        if (state->input) {
            state->input->setParameter(state->input, 4, NULL);
        }
        break;
    case 9:
        state->stopped = 1;
        if (state->input) {
            state->input->setParameter(state->input, 9, NULL);
        }
        break;
    case 7:
        argument.pointer = value;
        state->ratio = argument.ratio;
        break;
    case 8:
        state->unity = 1;
        break;
    default:
        if (state->input) {
            state->input->setParameter(state->input, parameter, value);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", resamplerSetParameter);
#endif
#ifdef NON_MATCHING
extern f64 D_80075E58;
extern f32 D_80075E60;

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

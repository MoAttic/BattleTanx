#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s32 func_80121400(FilterState *filter, s32 parameter, void *value) {
    if (parameter == 1) {
        filter->input = value;
        filter->output = value;
    } else if (parameter == 6) {
        filter->output = value;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80121400);
#endif

#ifdef NON_MATCHING
Acmd *audioSaveStereo(FilterState *filter, s32 offset, s32 samples, s32 time, Acmd *commands) {
    AudioSource *source = filter->input;

    commands = source->pull(source, offset, samples, time, commands);
    aSetBuffer(commands++, 0, 0, 0, samples * 2);
    aInterleave(commands++, MIX_LEFT, MIX_RIGHT);
    aSetBuffer(commands++, 0, 0, 0, samples * 4);
    aSaveBuffer(commands++, filter->output);
    return commands;
}
#else
INCLUDE_ASM("span_1000", audioSaveStereo);
#endif
INCLUDE_ASM("span_1000", func_801214C0);

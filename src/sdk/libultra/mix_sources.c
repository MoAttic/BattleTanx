#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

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

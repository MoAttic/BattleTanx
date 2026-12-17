#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

Acmd *audioAuxPull(AudioBufferList *list, s32 offset, s32 samples, s32 time, Acmd *commands) {
    void **buffers = list->buffers;
    s32 i;

    aClearBuffer(commands++, AUX_LEFT, samples * 2);
    aClearBuffer(commands++, AUX_RIGHT, samples * 2);
    for (i = 0; i < list->count; i++) {
        AudioSource *source = buffers[i];

        commands = source->pull(source, offset, samples, time, commands);
    }
    return commands;
}
#else
INCLUDE_ASM("span_1000", audioAuxPull);
#endif

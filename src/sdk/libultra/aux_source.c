#include "sdk/audio_filters.h"

s32 audioAuxAddSource(AudioBufferList *list, s32 parameter, void *buffer) {
    void **buffers = list->buffers;

    if (parameter == 2) {
        buffers[list->count] = buffer;
        list->count++;
    }
    return 0;
}

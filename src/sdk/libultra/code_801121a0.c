#include "sdk/audio_filters.h"

void audioHeapInit(AudioHeap *heap, u8 *memory, s32 size) {
    u32 offset = 16 - ((u32)memory & 15);

    if (offset != 16) {
        heap->base = memory + offset;
    } else {
        heap->base = memory;
    }
    heap->cursor = heap->base;
    heap->size = size;
    heap->count = 0;
}

#ifndef SDK_AUDIO_HEAP_ALLOCATE_H
#define SDK_AUDIO_HEAP_ALLOCATE_H

#include <ultra64.h>

void *audioHeapAllocate(const char *file, s32 line, AlHeap *heap, s32 count, s32 size);

#endif

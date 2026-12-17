#ifndef SDK_AUDIO_FILTERS_H
#define SDK_AUDIO_FILTERS_H

#include <ultra64.h>

typedef struct AudioParameter {
    u8 reserved[22];
    s16 value;
} AudioParameter;

typedef struct FilterState {
    void *input;
    u8 reserved[16];
    void *output;
} FilterState;

typedef struct AudioBufferList {
    u8 reserved[20];
    s32 count;
    u32 capacity;
    void **buffers;
} AudioBufferList;

typedef struct SequenceCursor {
    u8 reserved00[8];
    u8 *cursor;
    s32 ticks;
    u8 reserved10[10];
    s16 status;
    u8 reserved1C[22];
    s16 division;
} SequenceCursor;

typedef struct SequenceMark {
    u8 *cursor;
    s32 ticks;
    u32 reserved;
    s16 status;
} SequenceMark;

typedef struct AudioHeap {
    u8 *base;
    u8 *cursor;
    s32 size;
    s32 count;
} AudioHeap;

#endif

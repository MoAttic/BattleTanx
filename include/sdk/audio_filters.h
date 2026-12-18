#ifndef SDK_AUDIO_FILTERS_H
#define SDK_AUDIO_FILTERS_H

#include <ultra64.h>
#include <PR/abi.h>

typedef struct AudioSource {
    void *input;
    Acmd *(*pull)(struct AudioSource *, s32, s32, s32, Acmd *);
    s32 (*setParameter)(struct AudioSource *, s32, void *);
} AudioSource;

typedef struct AudioVoice {
    AlLink node;
    AlVoice *owner;
    AudioSource *filter;
    u8 reserved10[0xC8];
    s32 offset;
} AudioVoice;

typedef struct AudioUpdate {
    struct AudioUpdate *next;
    s32 time;
    s16 type;
    s16 parameter;
    union {
        s32 value;
        f32 pitch;
    } data;
    s32 duration;
} AudioUpdate;

typedef struct AudioClock {
    u8 reserved00[0x1C];
    s32 time;
} AudioClock;

enum {
    MIX_LEFT = 0x440,
    MIX_RIGHT = 0x580,
    AUX_LEFT = 0x6C0,
    AUX_RIGHT = 0x800
};

typedef struct AudioParameter {
    u8 reserved[8];
    AudioVoice *voice;
    u8 reserved0C[10];
    s16 value;
    u8 reserved18[2];
    s16 parameter;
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
    u8 *start;
    u8 *track;
    u8 *cursor;
    s32 ticks;
    u32 length;
    f32 quartersPerTick;
    s16 ticksPerQuarter;
    s16 status;
    u8 reserved1C[22];
    s16 division;
} SequenceCursor;

typedef struct SequenceMark {
    u8 *cursor;
    s32 ticks;
    u32 nextTicks;
    s16 status;
} SequenceMark;

typedef struct AudioHeap {
    u8 *base;
    u8 *cursor;
    s32 size;
    s32 count;
} AudioHeap;

void filterDelayLineInit(FilterState *filter, void *config, void *heap);
s32 audioBufferListAppend(AudioBufferList *list, s32 parameter, void *buffer);
s32 filterSetInput(FilterState *filter, s32 parameter, void *value);

extern f64 D_auto_80075E90;

typedef struct {
    s16 type;
    u32 delta;
    u8 data[6];
} SequenceEvent;

void sequenceReadEvent(SequenceCursor *sequence, SequenceEvent *event);
void sequenceInitMidi(SequenceCursor *sequence, u8 *data, u32 length);
void sequenceMarkAtTick(SequenceCursor *sequence, SequenceMark *mark, u32 target);

#endif

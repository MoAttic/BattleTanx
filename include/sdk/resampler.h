#ifndef SDK_RESAMPLER_H
#define SDK_RESAMPLER_H

#include "sdk/audio_filters.h"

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

#endif

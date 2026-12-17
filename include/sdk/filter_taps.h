#ifndef SDK_FILTER_TAPS_H
#define SDK_FILTER_TAPS_H

#include "sdk/audio_filters.h"

typedef struct DelayFilter {
    s16 cutoff;
    s16 gain;
    s16 reserved04[2];
    s16 coefficients[16];
    void *state;
    s32 flags;
} DelayFilter;

void audioSetFilterTaps(DelayFilter *filter);

#endif

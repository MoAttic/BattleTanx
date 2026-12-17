#ifndef SDK_AUDIO_BUS_H
#define SDK_AUDIO_BUS_H

#include "sdk/audio_filters.h"

typedef struct AudioBus {
    u8 reserved00[0x20];
    FilterState filter;
    u8 reserved38[0x14];
} AudioBus;

typedef struct AudioBusOwner {
    u8 reserved00[0x30];
    AudioBufferList *list;
    AudioBus *buses;
} AudioBusOwner;

#endif

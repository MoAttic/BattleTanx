#ifndef SDK_VOICE_VOLUME_H
#define SDK_VOICE_VOLUME_H

#include "sdk/audio_filters.h"

void audioSetPriority(void *context, AudioParameter *parameter, u16 value);
void audioScheduleVolume(AudioClock *clock, AudioParameter *parameter, s16 value, s32 duration);

#endif

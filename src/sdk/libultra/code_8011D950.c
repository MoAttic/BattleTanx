#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

void func_8011D950(void *context, AudioParameter *parameter, s16 value) {
    parameter->value = value;
}
#else
INCLUDE_ASM("span_1000", func_8011D950);
#endif

#ifdef NON_MATCHING
#include "game/mapped_calls.h"

void audioScheduleVolume(AudioClock *clock, AudioParameter *parameter, s16 value, s32 duration) {
    AudioUpdate *update;
    AudioSource *filter;

    if (!parameter->voice) {
        return;
    }
    update = (AudioUpdate *)func_8011DD10();
    if (update) {
        update->time = clock->time + parameter->voice->offset;
        update->type = 11;
        update->value = value;
        update->duration = audioDurationToSamples(clock, duration);
        update->next = NULL;
        filter = parameter->voice->filter;
        filter->setParameter(filter, 3, update);
    }
}
#else
INCLUDE_ASM("span_1000", audioScheduleVolume);
#endif

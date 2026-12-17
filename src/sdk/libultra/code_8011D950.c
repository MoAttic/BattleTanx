#include "sdk/audio_filters.h"
#include "sdk/voice_lists.h"

void func_8011D950(void *context, AudioParameter *parameter, u16 value) {
    parameter->value = value;
}

s32 audioDurationToSamples(void *clock, s32 duration);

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
        update->data.value = value;
        update->duration = audioDurationToSamples(clock, duration);
        update->next = NULL;
        filter = parameter->voice->filter;
        filter->setParameter(filter, 3, update);
    }
}

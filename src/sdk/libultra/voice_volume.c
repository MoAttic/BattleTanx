#include "sdk/voice_volume.h"
#include "sdk/voice_lists.h"
#include "game/mapped_calls.h"

void audioSetPriority(void *context, AudioParameter *parameter, u16 value) {
    parameter->value = value;
}

void audioScheduleVolume(AudioClock *clock, AudioParameter *parameter, s16 value, s32 duration) {
    AudioUpdate *update;
    AudioSource *filter;

    if (!parameter->voice) {
        return;
    }
    update = (AudioUpdate *)audioAllocateUpdate();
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

#include "sdk/voice_commands.h"
#include "sdk/audio_filters.h"
#include "sdk/voice_lists.h"

void func_8011DA00(AudioClock *clock, AudioParameter *parameter, s32 value) {
    AudioUpdate *update;
    AudioSource *filter;

    if (!parameter->voice) {
        return;
    }
    update = (AudioUpdate *)audioAllocateUpdate();
    if (update) {
        update->time = clock->time + parameter->voice->offset;
        update->type = 14;
        update->data.value = value;
        update->next = NULL;
        update->parameter = parameter->parameter;
        filter = parameter->voice->filter;
        filter->setParameter(filter, 3, update);
    }
}

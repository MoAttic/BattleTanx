#include "sdk/voice_commands.h"
#include "sdk/audio_filters.h"
#include "sdk/voice_lists.h"

void audioVoicePostType12(AudioClock *clock, AudioParameter *parameter, u8 value) {
    AudioUpdate *update;
    AudioSource *filter;

    if (!parameter->voice) {
        return;
    }
    update = (AudioUpdate *)audioAllocateUpdate();
    if (update) {
        update->time = clock->time + parameter->voice->offset;
        update->type = 12;
        update->data.value = value;
        update->next = NULL;
        filter = parameter->voice->filter;
        filter->setParameter(filter, 3, update);
    }
}

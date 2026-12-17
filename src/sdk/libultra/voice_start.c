#include "sdk/voice_start.h"
#include "sdk/voice_lists.h"
#include "game/mapped_calls.h"

void audioStartVoice(AudioClock *clock, AudioParameter *parameter, ALWaveTable *wave,
                   f32 pitch, s16 volume, u8 pan, u8 mix, s32 duration) {
    VoiceStart *update;
    AudioSource *filter;

    if (!parameter->voice) {
        return;
    }
    update = (VoiceStart *)audioAllocateUpdate();
    if (update) {
        if ((s32)mix < 0) {
            mix = (u8)-mix;
        }
        update->time = clock->time + parameter->voice->offset;
        update->next = NULL;
        update->type = 13;
        update->parameter = parameter->parameter;
        update->pan = pan;
        update->volume = volume;
        update->mix = mix;
        update->pitch = pitch;
        update->duration = audioDurationToSamples(clock, duration);
        update->wave = wave;
        filter = parameter->voice->filter;
        filter->setParameter(filter, 3, update);
    }
}

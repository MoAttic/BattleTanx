#include "sdk/sequence_events.h"

ALVoiceState *func_8011A17C(ALSeqPlayer *player, u8 key, u8 channel) {
    ALVoiceState *voice;

    for (voice = player->vAllocHead; voice; voice = voice->next) {
        if (voice->key == key && voice->channel == channel) {
            if (voice->phase != 3 && voice->phase != 4) {
                return voice;
            }
        }
    }
    return NULL;
}

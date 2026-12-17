#include "sdk/sequence_events.h"

ALVoiceState *func_8011A1F0(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel) {
    ALVoiceState *voice = player->vFreeList;

    if (voice) {
        player->vFreeList = voice->next;
        voice->next = NULL;
        if (player->vAllocHead == NULL) {
            player->vAllocHead = voice;
        } else {
            player->vAllocTail->next = voice;
        }
        player->vAllocTail = voice;
        voice->channel = channel;
        voice->key = key;
        voice->velocity = velocity;
        voice->voice.clientPrivate = voice;
    }
    return voice;
}

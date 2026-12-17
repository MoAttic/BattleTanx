#include <ultra64.h>

typedef struct {
    ALVoice voice;
    ALSound *sound;
    s16 state;
    f32 pitch;
    s32 active;
    s16 volume;
    u8 pan, mix;
} SoundSlot;

s16 func_8011C210(ALSndPlayer *player, ALSound *sound) {
    SoundSlot *slots = player->sndState;
    s16 i;

    for (i = 0; i < player->maxSounds; i++) {
        if (slots[i].sound == NULL) {
            slots[i].sound = sound;
            slots[i].state = 5;
            slots[i].active = 0;
            slots[i].pan = 64;
            slots[i].mix = 0;
            slots[i].pitch = 1.0f;
            slots[i].volume = sound->sampleVolume * 32767 / 127;
            return i;
        }
    }
    return -1;
}

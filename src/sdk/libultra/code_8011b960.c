#include "sdk/audio_calls.h"
#include "game/sys_8011c210.h"

void audioPostEventType0D(u8 *arg0, s32 arg1) {
    AudioQueueEvent event;

    event.type = 0xD;
    event.payload.words[0] = arg1;
    audioPostEvent(arg0 + 0x48, &event.type, 0);
}

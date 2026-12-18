#include "sdk/audio_calls.h"
#include "game/sys_8011c210.h"

void audioPostEventType0B(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    AudioQueueEvent event;

    event.type = 0xB;
    event.payload.words[0] = arg1;
    event.payload.words[1] = arg2;
    event.payload.words[2] = arg3;
    audioPostEvent(arg0 + 0x48, &event.type, 0);
}

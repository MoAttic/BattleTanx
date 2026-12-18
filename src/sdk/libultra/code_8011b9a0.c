#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/sys_8011c210.h"
#include "include_asm.h"

void sequenceSetVolume(void *seqp, s16 volume) {
    AudioQueueEvent event;

    event.type = 0xA;
    event.payload.volume = volume;
    audioPostEvent((u8 *)seqp + 0x48, &event.type, 0);
}

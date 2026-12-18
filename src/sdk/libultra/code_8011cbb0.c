#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "game/sys_8011c210.h"

void soundPostVolume(void *sound, s16 volume) {
    AudioQueueEvent event;
    u8 reserved[4];
    s32 slots = (s32)((SlotTable *)sound)->slots;

    event.type = 3;
    event.payload.sound.slot = ((*(s32 *)((u8 *)(sound) + 0x3C)) * 0x30) + (s32)slots;
    event.payload.sound.value.volume = volume;
    audioPostEvent((u8 *)sound + 0x14, &event.type, 0);
}

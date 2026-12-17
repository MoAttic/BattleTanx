#include "game/sys_8011C210.h"

void soundPlayerSetPitch(SlotTable *player, f32 arg1) {
    AudioQueueEvent event;
    Slot *slots = player->slots;

    event.type = 4;
    event.payload.sound.slot = (s32)&slots[player->current];
    event.payload.sound.value.pitch = arg1;
    func_8011B60C((u8 *)player + 0x14, &event.type, 0);
}

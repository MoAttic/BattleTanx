#include "game/sys_8011C210.h"

void func_8011CAA0(SlotTable *player, u8 arg1) {
    AudioQueueEvent event;
    Slot *slots = player->slots;

    event.type = 8;
    event.payload.sound.slot = (s32)&slots[player->current];
    event.payload.sound.value.pan = arg1;
    func_8011B60C((u8 *)player + 0x14, &event.type, 0);
}

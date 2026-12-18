#include "game/sys_8011c210.h"

void soundPostType01(SlotTable *player) {
    AudioQueueEvent event;
    Slot *slots = player->slots;

    event.type = 1;
    event.payload.sound.slot = (s32)&slots[player->current];
    audioPostEvent((u8 *)player + 0x14, &event.type, 0);
}

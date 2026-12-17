#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/sys_8011C210.h"

void func_8011CAA0(SlotTable *player, u8 value) {
    AudioQueueEvent event;

    event.type = 8;
    event.payload.sound.slot = (s32)&player->slots[player->current];
    event.payload.sound.value.pan = value;
    func_8011B60C((u8 *)player + 0x14, &event.type, 0);
}
#else
INCLUDE_ASM("span_1000", func_8011CAA0);
#endif

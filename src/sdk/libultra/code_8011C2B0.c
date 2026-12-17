#include "include_asm.h"

#ifdef NON_MATCHING
#include "game/sys_8011C210.h"

void func_8011C2B0(SlotTable *bank, s16 index) {
    Slot *channel = &bank->slots[index];

    if (!channel->unk28) {
        channel->sound = NULL;
        if (bank->current == index) {
            bank->current = -1;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8011C2B0);
#endif

#include "game/sys_8011C210.h"

void func_8011C2B0(SlotTable *bank, s16 index) {
    Slot *channels = bank->slots;

    if (!(channels + index)->unk28) {
        channels[index].sound = NULL;
        if (bank->current == index) {
            bank->current = -1;
        }
    }
}

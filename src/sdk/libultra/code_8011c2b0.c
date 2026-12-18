#include "game/sys_8011c210.h"

void slotReleaseIfIdle(SlotTable *bank, s16 index) {
    Slot *channels = bank->slots;

    if (!(channels + index)->unk28) {
        channels[index].sound = NULL;
        if (bank->current == index) {
            bank->current = -1;
        }
    }
}

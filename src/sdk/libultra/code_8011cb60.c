#include "game/sys_8011c210.h"

void slotTableSetValue(SlotTable *bank, s16 index, u8 value) {
    Slot *slots = bank->slots;

    slots[index].value = value;
}
void soundPlayerSelectSlot(SlotTable *bank, s16 value) {
    bank->current = value;
}

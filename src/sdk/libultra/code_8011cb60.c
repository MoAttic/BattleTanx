#include "game/sys_8011C210.h"

void func_8011CB60(SlotTable *bank, s16 index, u8 value) {
    Slot *slots = bank->slots;

    slots[index].value = value;
}
void soundPlayerSelectSlot(SlotTable *bank, s16 value) {
    bank->current = value;
}

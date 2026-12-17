#include "include_asm.h"

#ifdef NON_MATCHING
#include "game/sys_8011C210.h"

void func_8011CB60(SlotTable *bank, s16 index, u8 value) {
    bank->slots[index].value = value;
}
#else
INCLUDE_ASM("span_1000", func_8011CB60);
#endif
#ifdef NON_MATCHING
void soundPlayerSelectSlot(SlotTable *bank, s16 value) {
    bank->current = value;
}
#else
INCLUDE_ASM("span_1000", soundPlayerSelectSlot);
#endif

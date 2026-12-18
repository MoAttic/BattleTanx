#include "include_asm.h"

#include "shared/bt_span_1000_code_8011c2b0.h"
#include <ultra64.h>
#include "game/sys_8011c210.h"

int slotTableCurrentValue28(SlotTable *owner) {
    Slot *slots;

    slots = owner->slots;
    return (owner->current + slots)->unk28;
}


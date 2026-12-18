#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/sys_8011c210.h"
#include "shared/bt_menu_render.h"
#include "span_1000/code_8007963c.h"
s32 soundStopSlot(s32 id)
{
    if (id != -1) {
        soundPlayerSelectSlot(D_80150380, id);
        if (D_801B4A58[id] == 0 || slotTableCurrentValue28(D_80150380) == 1) {
            soundPostType01(D_80150380);
        }
    }
    return -1;
}

void soundStopAllSlots(void)
{
    s32 id;
    for (id = 0; id < 32; id++) {
        soundPlayerSelectSlot(D_80150380, id);
        if (slotTableCurrentValue28(D_80150380) == 1) {
            soundPostType01(D_80150380);
        }
    }
}


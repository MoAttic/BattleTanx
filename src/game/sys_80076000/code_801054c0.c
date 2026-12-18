#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800dad5c.h"
#include "shared/bt_menu_render.h"


void value803B75ACSet(s32 arg0) {
    D_803B75AC = arg0;
}

void value803B75A9Set(u8 arg0) {
    D_803B75A9 = arg0;
}

void tableSelectIndex(s32 index)
{
    if (index >= D_803AAD80) {
        index = 0;
    }
    D_803AAD84 = index;
    D_803AAD98 = D_803AAD9C->offsets[index] + D_803AADA0;
}


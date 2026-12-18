#include "game/render_calls.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void value801416F0SetFA(void) {
    D_801416F0 = 0xFA;
}

#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void creditsDrawScroll(void **gfxp)
{
    void *gfx;
    s32 i;

    gfx = *gfxp;
    gfxSetTextRenderState(&gfx);
    for (i = 0; i < 48; i++) {
        if ((u32)(D_801416F0 + i * 14 + 9) < 0x149) {
            textSetColor(D_80142904[i].value04[0], D_80142904[i].value04[1],
                                   D_80142904[i].value04[2], D_80142904[i].value04[3]);
            textSetPosition(50, D_801416F0 + i * 14);
            tableSelectIndex(D_80142904[i].value00);
            textDrawStringCentered(&gfx, D_80142904[i].value08, 0, 320);
        }
    }
    D_801416F0--;
    *gfxp = gfx;
}

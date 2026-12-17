#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_menu_render.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void func_800BD1F0(void) {
    D_80327C30 = 0xFF;
    D_80327D2C = 0;
}

INCLUDE_ASM("span_1000", func_800BD20C);
INCLUDE_ASM("span_1000", func_800BD994);
INCLUDE_ASM("span_1000", func_800BDEF8);
INCLUDE_ASM("span_1000", func_800BE45C);
INCLUDE_ASM("span_1000", func_800BE99C);
#ifdef NON_MATCHING
s32 func_800BFDB4(void) {
    Gfx *temp_v1;
    s32 temp_v1_2;
    s32 var_v0;

    func_800BD20C();
    if (D_80327D2C == 0) {
        do {
            func_800A8ECC();
            func_800A8EE0();
            D_80327D2C = func_800BFF68();
            func_8007D850();
            D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
            if (D_80327D2C == 0) {
                func_800BE99C(D_800734D0, D_80327D2C);
            }
            temp_v1 = D_803276D4;
            D_803276D4 = temp_v1 + 8;
            temp_v1->words.w0 = 0xB8000000;
            temp_v1->words.w1 = 0;
            func_8007EEF8(D_803276D0 + (D_803276D8 * 0x11000));
            temp_v1_2 = D_803276D8 + 1;
            D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
            func_8007968C();
            func_8007D998();
        } while (D_80327D2C == 0);
    }
    if (D_auto_80327D38 != -1) {
        func_800798C0(D_auto_80327D38);
        D_auto_80327D38 = -1;
    }
    func_80079BD4();
    func_80079064();
    D_80132EF0 = 0;
    if (D_80327C30 == 1) {
        D_80132EF0 = 1;
        D_80327B4C = 0x11;
        func_800EC380(7);
        return 0xD;
    }
    var_v0 = 0xB;
    if (D_80135770 != 0) {
        func_800C0880();
        var_v0 = 0x12;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800BFDB4);
#endif

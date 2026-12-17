#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_800abfd0.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_800abfd0.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
s32 func_800B850C(void) {
    Gfx *temp_v1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_v0;

    func_800AC2E0();
    if (D_80327B20 == 0) {
        do {
            func_800A8ECC();
            func_800A8EE0();
            D_80327B20 = func_800B8750();
            func_8007D850();
            D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
            if (D_80327B20 == 0) {
                func_800B1520();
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
        } while (D_80327B20 == 0);
    }
    if (D_80327B34 != -1) {
        func_800798C0(D_80327B34);
        D_80327B34 = -1;
    }
    if (D_80327B38 != -1) {
        func_800798C0(D_80327B38);
        D_80327B38 = -1;
    }
    func_80079064();
    D_80132EF0 = 0;
    if ((((D_803276E0 == 4) | (D_803276E0 == 9)) != 0) || (D_803276E0 == 0xE)) {
        D_80132EF0 = 1;
        D_80327B4C = 0xF;
        D_80327B44 = 0;
        if (D_803276E0 != 9) {
            if ((s32) D_803276E0 < 0xA) {
                var_a0 = 1;
                if (D_803276E0 != 4) {
                    return 0xD;
                }
                goto block_17;
            }
            var_a0 = 3;
            if (D_803276E0 != 0xE) {
                return 0xD;
            }
            goto block_17;
        }
        var_a0 = 2;
block_17:
        func_800EC380(var_a0);
        return 0xD;
    }
    if (D_80135770 != 0) {
        func_800B9C80();
        return 0x10;
    }
    var_v0 = 0x14;
    if (D_80327B20 != 2) {
        var_v0 = 0xB;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800B850C);
#endif

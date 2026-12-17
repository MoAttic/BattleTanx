#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/cart_boot.h"
#include "include_asm.h"

void func_800D0D30(void) {
    u32 temp_s0;

    func_801053B0(1U);
    temp_s0 = &D_auto_B04B39B0 - &D_auto_B04B3280;
    cartDmaRead(&D_auto_B04B3280, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    D_auto_80328280 = 0;
}
INCLUDE_ASM("span_1000", func_800D0DAC);
INCLUDE_ASM("span_1000", func_800D11B0);
INCLUDE_DATA("span_1000", D_800D1404);

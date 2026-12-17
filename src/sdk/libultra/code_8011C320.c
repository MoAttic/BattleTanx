#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "span_1000/code_8007963C.h"
#include "game/sys_8011C210.h"
#endif
#include "include_asm.h"

INCLUDE_ASM("span_1000", func_8011C320);
#include "shared/bt_span_1000_code_8011C2B0.h"

              /* size 0x0 */

void func_8011C39C(void) {

}

              /* size 0x0 */

void func_8011C3A4(void) {

}

INCLUDE_ASM("span_1000", func_8011C3AC);
#ifdef NON_MATCHING
void soundPlayerInit(void *arg0, void *arg1) {
    struct {
        void *sp28;
        u8 reserved2C[0x8];
        s16 sp34;
        u8 reserved36[0x12];
    } local;
    u32 var_v1;
    void *temp_a0;
    void *temp_a1;
    void *temp_v0;
    void *var_a0;

    (*(s32 *)((u8 *)(arg0) + 0x3C)) = -1;
    (*(s32 *)((u8 *)(arg0) + 0x48)) = 0x3E80;
    (*(u32 *)((u8 *)(arg0) + 0x44)) = (u32) (*(u32 *)((u8 *)(arg1) + 0));
    temp_v0 = audioHeapAllocate(0, 0, (*(s32 *)((u8 *)(arg1) + 8)), 1, (*(u32 *)((u8 *)(arg1) + 0)) * 0x30);
    (*(void **)((u8 *)(arg0) + 0x40)) = temp_v0;
    var_v1 = 0;
    var_a0 = temp_v0;
    if ((*(u32 *)((u8 *)(arg1) + 0)) != 0) {
        do {
            (*(s32 *)((u8 *)(var_a0) + 0x1C)) = 0;
            var_v1 += 1;
            var_a0 += 0x30;
        } while (var_v1 < (u32) (*(u32 *)((u8 *)(arg1) + 0)));
    }
    temp_a0 = arg0 + 0x14;
    temp_a1 = audioHeapAllocate(0, 0, (*(s32 *)((u8 *)(arg1) + 8)), 1, (*(s32 *)((u8 *)(arg1) + 4)) * 0x1C);
    local.sp28 = temp_a0;
    func_8011B7BC(temp_a0, temp_a1, (*(s32 *)((u8 *)(arg1) + 4)));
    (*(s32 *)((u8 *)(arg0) + 0)) = 0;
    (*(s32 **)((u8 *)(arg0) + 8)) = &func_8011C3AC;
    (*(void **)((u8 *)(arg0) + 4)) = arg0;
    (*(s32 *)((u8 *)(arg0) + 0x38)) = (s32) D_80145E10;
    func_8011D450(D_80145E10, arg0);
    local.sp34 = 5;
    func_8011B60C(temp_a0, &local.sp34, (*(s32 *)((u8 *)(arg0) + 0x48)));
    (*(s32 *)((u8 *)(arg0) + 0x4C)) = func_8011B730(local.sp28, arg0 + 0x28);
}
#else
INCLUDE_ASM("span_1000", soundPlayerInit);
#endif

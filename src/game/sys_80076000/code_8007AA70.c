#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include <ultra64.h>
#include "span_1000/code_8007a470.h"

struct S;

void func_8007AA70(s32 mode) {
    func_8007AB04();
    func_8007AC20(0);
    func_8007C298();
}

                 /* size 0x0 */

s32 func_8007AAA0(void) {
    return (*((s32 *)&(D_801B4AB4)));
}

s32 playerGetCount(void) {
    return D_801B4AB8;
}

/* func_8007AAC0 -- returns the field at 0x204 of the object D_801B4ABC points to, or 0 when there is none. */


int func_8007AAC0(void) {
    if (D_801B4ABC) {
        return D_801B4ABC->unk204;
    }
    return 0;
}

s32 func_8007AAE4(void) {
    return D_80134E5C;
}

S *func_8007AAF4(void) {
    return D_801B4ABC;
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_span_1000_code_80094704.h"

typedef struct Record8007AB04A {
    u8 reserved00[0x8];
    s32 value08;
} Record8007AB04A;

s32 func_8007AB04(void) {
    s32 var_a2;
    s32 var_v0;
    Record8007AB04A *temp_v0;

    D_auto_801B4AA4 = &D_801C9190;
    func_8007961C();
    func_8007963C(5);
    func_8007D4E8();
    func_800A8940();
    if (D_auto_80000300 == 2) {
        var_a2 = 0x1E;
    } else {
        var_a2 = 2;
    }
    func_80078E30(3, 0x1E, var_a2, 1);
    func_800865E0();
    controllerInitBindings();
    func_800D05DC();
    func_800F3A14((s32) (u32) osGetTime());
    func_800A8ECC();
    func_800A8EE0();
    temp_v0 = controllerReadMirrored(0);
    if (D_80126714 == 0) {
        var_v0 = 0xE;
        D_801B4AE0 = 0xE;
    } else {
        var_v0 = 0xA;
        if (temp_v0->value08 & 0x1000) {
            D_801B4AE0 = 0xA;
            D_80134E75 = 0;
        } else {
            D_801B4AE0 = 0;
        }
    }
    D_8012579D = 0;
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_8007AB04);
#endif

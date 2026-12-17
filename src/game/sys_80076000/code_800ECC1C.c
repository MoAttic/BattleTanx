#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#endif
#include "include_asm.h"
#include "shared/bt_span_1000_code_8008B1F0.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800ECC1C(s32 arg0, s32 x, s32 z, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, u8 arg8)
{
    Unknown800ECC1C *effect;

    effect = func_8008AD10(0, 0x10, 0x2C);
    if (effect != 0) {
        effect->value0C = x;
        effect->value18 = arg0;
        effect->value14 = z;
        effect->value10 = D_800749F0;
        effect->value1A = func_800EC644() == 0 ? 5 : 0;
        effect->value1C = 0;
        effect->value24 = arg8;
        effect->value20 = func_80106D18(effect, x, z, arg3, arg4, arg5, arg6, 0xF85F, (u16)arg7);
    }
}
#ifdef NON_MATCHING
void func_800ECD30(Unknown800ECC1C *effect) {
    Unknown80108E74_1 corners[4];
    Unknown800F1DC4 center, point;
    s32 i;

    func_80108E74(effect->value20, corners);
    center.value00 = (corners[0].value04 + corners[2].value04) / D_800749F4;
    center.value04 = D_auto_800749F8;
    center.value08 = (corners[0].value00 + corners[2].value00) / D_800749F4;
    if (effect->value24) {
        func_800F2E50((s8)0x84, -1, 0, 12, -1);
        for (i = 0; i < 4; i++) {
            point.value00 = center.value00 + func_800F3880(D_auto_800749FC) - D_auto_80074A00;
            point.value04 = center.value04;
            point.value08 = center.value08 + func_800F3880(D_auto_800749FC) - D_auto_80074A00;
            func_800F1E74(&point);
        }
        func_800ED8C0((Unknown800ED8C0 *)&center, 27);
    } else {
        func_800ED8C0((Unknown800ED8C0 *)&center, 7);
    }
}
#else
INCLUDE_ASM("span_1000", func_800ECD30);
#endif
INCLUDE_ASM("span_1000", func_800ECE4C);
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800ED358(Unknown800ED358 *effect, s32 arg1, s32 arg2, Unknown800ED358_1 *report)
{
    if (effect->value1C == 0) {
        report->value00 = 1;
        report->value08 = effect->value0C;
        report->value04 = effect->value14;
    }
}
#ifdef NON_MATCHING
void func_800ED380(void *arg0, s32 unused1, void *arg2, s32 unused3) {
    struct {
        f32 sp20;
        f32 sp24;
        f32 sp28;
        u8 reserved2C[0x4];
        s32 sp30;
        u8 reserved34[0x1C];
    } local;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    s32 var_s0;
    s32 var_s2;
    s32 var_v0;
    s32 var_v1;
    void *temp_a1;

    if ((*(u8 *)((u8 *)(arg0) + 0x1C)) == 0) {
        (*(u8 *)((u8 *)(arg0) + 0x1C)) = 1U;
        temp_a1 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x18)) * 0x58);
        (*(s8 *)((u8 *)(temp_a1) + 1)) = 1;
        (*(s32 *)((u8 *)(temp_a1) + 4)) = 0x1C;
        (*(u16 *)((u8 *)(temp_a1) + 0x54)) = (u16) ((*(u16 *)((u8 *)(temp_a1) + 0x54)) + 1);
        func_80106CCC((*(s32 *)((u8 *)(arg0) + 0x20)), 0x5D);
        temp_f4 = (*(f32 *)((u8 *)(arg2) + 4)) - (*(f32 *)((u8 *)(arg0) + 0xC));
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(arg2) + 0)) - (*(f32 *)((u8 *)(arg0) + 0x14));
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        var_s2 = 0;
        if ((var_v0 | var_v1) != 0) {
            temp_f2 = temp_f4 * temp_f4;
            if (-temp_f4 < 0.0f) {
                temp_f2_2 = temp_f2 + (temp_f12 * temp_f12);
                var_f0 = sqrtf(temp_f2_2);
                if (var_f0 != var_f0) {
                    var_f0 = sqrtf(temp_f2_2);
                }
                var_s2 = -func_800F3BE4(-temp_f12 / var_f0);
            } else {
                temp_f2_3 = temp_f2 + (temp_f12 * temp_f12);
                var_f0_2 = sqrtf(temp_f2_3);
                if (var_f0_2 != var_f0_2) {
                    var_f0_2 = sqrtf(temp_f2_3);
                }
                var_s2 = func_800F3BE4(-temp_f12 / var_f0_2);
            }
        }
        if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
            func_800F2E50(0x84, 0xFF, 0, 0xC, -1);
            var_s0 = 0;
            temp_f22 = D_80074B04;
            temp_f20 = D_auto_80074B08;
            do {
                local.sp20 = ((*(f32 *)((u8 *)(arg0) + 0xC)) + func_800F3880(temp_f22)) - temp_f20;
                local.sp24 = (*(f32 *)((u8 *)(arg0) + 0x10));
                var_s0 += 1;
                local.sp28 = ((*(f32 *)((u8 *)(arg0) + 0x14)) + func_800F3880(temp_f22)) - temp_f20;
                func_800F1E74(&local.sp20);
            } while (var_s0 < 4);
            func_800ED8C0(arg0 + 0xC, 0x1B);
            return;
        }
        func_80108E74((*(s32 *)((u8 *)(arg0) + 0x20)), &local.sp30);
        func_8008F248(&local.sp30, 6, var_s2 & 0xFFFF, 0x41700000, D_auto_80074B0C, D_auto_80074B10, 0xF);
    }
}
#else
INCLUDE_ASM("span_1000", func_800ED380);
#endif
#ifdef NON_MATCHING
void func_800ED5C8(void *arg0, s32 unused1, void *arg2) {
    struct {
        f32 sp20;
        f32 sp24;
        f32 sp28;
        u8 reserved2C[0x4];
        s32 sp30;
        u8 reserved34[0x1C];
    } local;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    s32 var_s0;
    s32 var_s2;
    s32 var_v0;
    s32 var_v1;
    void *temp_a1;

    if ((*(u8 *)((u8 *)(arg0) + 0x1C)) == 0) {
        (*(u8 *)((u8 *)(arg0) + 0x1C)) = 1U;
        temp_a1 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x18)) * 0x58);
        (*(s8 *)((u8 *)(temp_a1) + 1)) = 1;
        (*(s32 *)((u8 *)(temp_a1) + 4)) = 0x1C;
        (*(u16 *)((u8 *)(temp_a1) + 0x54)) = (u16) ((*(u16 *)((u8 *)(temp_a1) + 0x54)) + 1);
        func_80106CCC((*(s32 *)((u8 *)(arg0) + 0x20)), 0x5D);
        temp_f4 = (*(f32 *)((u8 *)(arg2) + 4)) - (*(f32 *)((u8 *)(arg0) + 0xC));
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(arg2) + 0)) - (*(f32 *)((u8 *)(arg0) + 0x14));
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        var_s2 = 0;
        if ((var_v0 | var_v1) != 0) {
            temp_f2 = temp_f4 * temp_f4;
            if (-temp_f4 < 0.0f) {
                temp_f2_2 = temp_f2 + (temp_f12 * temp_f12);
                var_f0 = sqrtf(temp_f2_2);
                if (var_f0 != var_f0) {
                    var_f0 = sqrtf(temp_f2_2);
                }
                var_s2 = -func_800F3BE4(-temp_f12 / var_f0);
            } else {
                temp_f2_3 = temp_f2 + (temp_f12 * temp_f12);
                var_f0_2 = sqrtf(temp_f2_3);
                if (var_f0_2 != var_f0_2) {
                    var_f0_2 = sqrtf(temp_f2_3);
                }
                var_s2 = func_800F3BE4(-temp_f12 / var_f0_2);
            }
        }
        if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
            func_800F2E50(0x84, 0xFF, 0, 0xC, -1);
            var_s0 = 0;
            temp_f22 = D_80074B14;
            temp_f20 = D_auto_80074B18;
            do {
                local.sp20 = ((*(f32 *)((u8 *)(arg0) + 0xC)) + func_800F3880(temp_f22)) - temp_f20;
                local.sp24 = (*(f32 *)((u8 *)(arg0) + 0x10));
                var_s0 += 1;
                local.sp28 = ((*(f32 *)((u8 *)(arg0) + 0x14)) + func_800F3880(temp_f22)) - temp_f20;
                func_800F1E74(&local.sp20);
            } while (var_s0 < 4);
            func_800ED8C0(arg0 + 0xC, 0x1B);
            return;
        }
        func_80108E74((*(s32 *)((u8 *)(arg0) + 0x20)), &local.sp30);
        func_8008F248(&local.sp30, 6, var_s2 & 0xFFFF, 0x41700000, D_auto_80074B1C, D_auto_80074B20, 0xF);
    }
}
#else
INCLUDE_ASM("span_1000", func_800ED5C8);
#endif
#include "shared/bt_span_1000_code_800A27D0.h"
#include "shared/bt_span_1000_code_800EC380.h"














#include "span_1000/code_800EC410.h"


             /* extern */
   /* extern */





/* extern */

void func_800ED810(EffectKind10 *arg0, s32 arg1, u32 arg2, s32 arg3, PositionReport *arg4) {
    switch (arg2) {                                 /* irregular */
    case 0:
        func_800ECE4C(arg0, arg1, arg3, arg4);
        return;
    case 2:
        if (arg0->hidden == 0) {
            arg4->valid = 1;
            arg4->x = arg0->position.x;
            arg4->z = arg0->position.z;
            return;
        }
        return;
    case 3:
        func_800ED380(arg0, 0, arg3, 0);
        return;
    case 7:
        func_800ED5C8(arg0, arg1, arg3);
        break;
    }
}

INCLUDE_ASM("span_1000", func_800ED8BC);
void func_800ED8C0(Unknown800ED8C0 *position, s32 variant) {
    Unknown800ED8C0_1 *effect;
    u32 r;

    if (variant == 0x1C) {
        variant = D_80138FBC;
        D_80138FBC = (variant + 1) % 13;
    }
    effect = func_8008AD10(1, 0x26, 0x24);
    if (effect != 0) {
        effect->value0C = variant;
        effect->value14 = 0;
        r = (u32)func_8007B268() >> 16;
        effect->value0E = r;
        effect->value10 = r;
        effect->value12 = 0;
        effect->value18 = *position;
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8008B1F0.h"







static inline s32 script_has_step(EffectScriptStep *script, s32 step) {
    EffectScriptStep *entry = &script[step];

    return entry->handler != 0;
}

void func_800ED994(ScriptedEffect *effect, s32 *status) {
    EffectScriptStep *script = D_80138F3C[effect->script];
    s32 step;
    s32 next;
    u32 now;
    EffectScriptStep *cur;

    now = (u32)func_8007B268() >> 16;
    step = effect->step;
    effect->now = now;
    effect->elapsed = now - effect->startTime;
    if (script_has_step(script, step)) {
        do {
            cur = &script[(u8)step];
            if (cur->handler(effect, cur->a, cur->b) == 0) {
                break;
            }
            next = effect->step + 1;
            effect->step = next;
            step = next;
        } while (script_has_step(script, (u8)next));
        if (script_has_step(script, effect->step)) {
            return;
        }
    }
    *status = 2;
}

#include "game/sys_80076000.h"
s32 func_800EDA98(Obj80137A3C *arg0, u32 arg1) {
    return (u16) arg0->unk12 >= (u32) (arg1 >> 0x10);
}

#include "game/sys_80076000.h"


s32 func_800EDAAC(s32 arg0, s32 arg1) {
    func_80079AB4(func_800796F0(arg1, 0), 0x64);
    return 1;
}

#ifdef NON_MATCHING
void func_800EDADC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 sp4;
    s32 var_v0;

    sp4 = D_80074B30;
    var_v0 = 2;
    do {
        var_v0 -= 1;
    } while (var_v0 >= 0);
}
#else
INCLUDE_ASM("span_1000", func_800EDADC);
#endif

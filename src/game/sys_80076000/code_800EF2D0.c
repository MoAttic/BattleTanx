#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
void func_800EF2D0(void *arg0) {
    f32 sp10[16];
    s16 temp_a0;
    s16 var_v0;
    u16 temp_v0_2;
    void *temp_s1;
    void *temp_v0;

    temp_v0 = func_800821C0();
    temp_s1 = (*(s32 *)((u8 *)(temp_v0) + 0x568)) + ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58);
    temp_a0 = (*(s16 *)((u8 *)(temp_s1) + 0x52));
    if (temp_a0 != -1) {
        temp_v0_2 = (*(u16 *)((u8 *)(((*(s32 *)((u8 *)(temp_v0) + 0x56C)) + (temp_a0 * 4))) + 2));
        if (!((*(u8 *)((u8 *)(arg0) + 0x2D)) & 1)) {
            var_v0 = temp_v0_2 + 1;
        } else {
            var_v0 = temp_v0_2 + 3;
        }
        (*(s16 *)((u8 *)(temp_s1) + 0x54)) = var_v0;
        func_800A7650((f32 (*)[4]) &sp10[0]);
        func_800A76BC(&sp10[0], (*(s32 *)((u8 *)(arg0) + 0x10)), (*(s32 *)((u8 *)(arg0) + 0xC)), (*(u16 *)((u8 *)(arg0) + 0x16)));
        matrixPackFixed(&sp10[0], temp_s1 + 8);
    }
}
#else
INCLUDE_ASM("span_1000", func_800EF2D0);
#endif
#ifdef NON_MATCHING
void func_800EF380(void *arg0) {
    f32 sp18[16];
    f32 sp58[16];
    f32 sp98[16];
    s32 spD8;
    s32 var_v0;
    u16 temp_a0;
    u16 temp_v1;

    if ((*(u16 *)((u8 *)(arg0) + 0x18)) != 0) {
        spD8 = 0;
        func_800A7650((f32 (*)[4]) &sp18[0]);
        temp_a0 = (*(u16 *)((u8 *)(arg0) + 0x14));
        temp_v1 = (*(u16 *)((u8 *)(arg0) + 0x16));
        var_v0 = temp_a0 - temp_v1;
        if (var_v0 < 0) {
            var_v0 = temp_v1 - temp_a0;
        }
        func_800A7744(&sp18[0], (*(s32 *)((u8 *)(arg0) + 0x10)), 0, (*(s32 *)((u8 *)(arg0) + 0xC)), var_v0 & 0xFFFF);
        func_800A8580(&sp18[0], (f32 (*)[4]) &sp58[0], (*(u16 *)((u8 *)(arg0) + 0x18)));
        func_800A841C((f32 (*)[4]) &sp58[0], (f32 (*)[4]) &sp98[0], (*(u16 *)((u8 *)(arg0) + 0x16)));
        func_80084A74(func_800821C0(), (*(s16 *)((u8 *)(arg0) + 0x24)), (f32 (*)[4]) &sp98[0], 3, 0, arg0 + 0xC);
    }
}
#else
INCLUDE_ASM("span_1000", func_800EF380);
#endif
INCLUDE_ASM("span_1000", func_800EF440);
#ifdef NON_MATCHING
s32 func_800EF984(f32 arg0, f32 arg1, s32 arg2, s16 arg3, u16 arg4, s32 arg5) {
    s32 temp_a0;
    s32 temp_v1;
    void *temp_a1;
    void *temp_v0;

    temp_v0 = func_8008AD10(0, 6, 0x30);
    if (temp_v0 == NULL) {
        return -1;
    }
    temp_a1 = func_800821C0();
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = arg2;
    temp_a0 = arg2 * 0x58;
    temp_v1 = arg5 & 1;
    (*(s16 *)((u8 *)(temp_v0) + 0x24)) = (s16) ((*(u16 *)((u8 *)((temp_a0 + (*(s32 *)((u8 *)(temp_a1) + 0x568)))) + 0x54)) + temp_v1);
    if (temp_v1 & 0xFF) {
        (*(s16 *)((u8 *)(temp_v0) + 0x26)) = (s16) ((*(u16 *)((u8 *)((temp_a0 + (*(s32 *)((u8 *)(temp_a1) + 0x568)))) + 0x54)) + 2);
    }
    (*(s16 *)((u8 *)(temp_v0) + 0x2A)) = 0xA;
    (*(f32 *)((u8 *)(temp_v0) + 0x10)) = arg0;
    (*(f32 *)((u8 *)(temp_v0) + 0xC)) = arg1;
    (*(s16 *)((u8 *)(temp_v0) + 0x18)) = 0;
    (*(s16 *)((u8 *)(temp_v0) + 0x16)) = 0;
    (*(s16 *)((u8 *)(temp_v0) + 0x14)) = arg3;
    (*(u16 *)((u8 *)(temp_v0) + 0x28)) = arg4;
    (*(s8 *)((u8 *)(temp_v0) + 0x2D)) = (s8) arg5;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = func_80106D18(temp_v0, (s32) arg0, (s32) arg1, 0xA, -0xA, 0xA, -0xA, 0x52, 0);
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_800EF984);
#endif
#ifdef NON_MATCHING
void func_800EFAD8(void *arg0, void *arg1, void *arg2, s32 *arg3) {
    struct {
        f32 sp20;
        s32 sp24;
        f32 sp28;
    } local;
    f32 temp_f2;
    s16 temp_a0;
    s16 temp_v0;
    s16 var_v1;
    s32 temp_a0_2;
    s32 var_v0;
    u8 *temp_v0_2;
    void *temp_s3;

    if ((*(s32 *)((u8 *)(arg1) + 8)) == 0) {
        temp_a0 = (*(s16 *)((u8 *)(arg0) + 0x2A));
        if (temp_a0 != 0) {
            temp_f2 = (*(f32 *)((u8 *)((*(void **)((u8 *)(arg1) + 0xC))) + 0x3B4)) * D_80074C20;
            var_v1 = temp_a0 - 1;
            if (D_auto_80074C24 < temp_f2) {
                var_v1 = temp_a0 - (s16) (s32) temp_f2;
            }
            temp_v0 = var_v1 & ((s32) ~var_v1 >> 0x1F);
            (*(s16 *)((u8 *)(arg0) + 0x2A)) = temp_v0;
            if ((temp_v0 << 0x10) != 0) {
                *arg3 = 0;
                return;
            }
            func_80106CCC((*(s32 *)((u8 *)(arg0) + 0x1C)), 0x10);
            *arg3 = 0;
            return;
        }
        temp_s3 = func_800821C0();
        func_80085B4C(7, (*(f32 *)((u8 *)(arg0) + 0x10)), (*(f32 *)((u8 *)(arg0) + 0xC)));
        func_8008B89C(arg0);
        if ((*(u8 *)((u8 *)(arg0) + 0x2D)) & 1) {
            local.sp24 = 0;
            local.sp20 = (*(f32 *)((u8 *)(arg0) + 0x10));
            local.sp28 = (*(f32 *)((u8 *)(arg0) + 0xC));
            func_800905D8((s32) (*(s16 *)((u8 *)(arg0) + 0x26)), &local.sp20, 0, (s32) (*(u16 *)((u8 *)(arg0) + 0x14)), 0, 0, 8);
            func_800905D8((s32) (*(s16 *)((u8 *)(arg0) + 0x26)), &local.sp20, 0, ((*(u16 *)((u8 *)(arg0) + 0x14)) + 0x2000) & 0xFFFF, 0, 0, 8);
        }
        (*(s16 *)((u8 *)(arg0) + 0x18)) = 1;
        (*(u16 *)((u8 *)(arg0) + 0x16)) = (u16) (*(u16 *)((u8 *)(arg2) + 0xC));
        temp_v0_2 = ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58) + (*(s32 *)((u8 *)(temp_s3) + 0x568));
        *temp_v0_2 &= 0xF;
        temp_a0_2 = (*(s32 *)((u8 *)(arg0) + 0x1C));
        if (temp_a0_2 < 0) {
            var_v0 = 4;
        } else {
            func_80107170(temp_a0_2);
            (*(s32 *)((u8 *)(arg0) + 0x1C)) = -1;
            var_v0 = 4;
        }
        goto block_15;
    }
    var_v0 = 1;
block_15:
    *arg3 = var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800EFAD8);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800EFCA8(Unknown800EFCA8 *effect, s32 arg1, s32 arg2, Unknown800EFCA8_1 *report)
{
    if (effect->value18 == 0) {
        report->value00 = 1;
        report->value08 = effect->value10;
        report->value04 = effect->value0C;
    }
}
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "shared/bt_span_1000_code_8008011C.h"

void func_800EFCD0(Unknown800EFCD0 *effect, s32 arg1, Unknown800EFCD0_3 *pos) {
    Unknown800EFCD0_2 *session;
    f32 dz;
    f32 dx;

    if (effect->value18 != 0) {
        return;
    }
    session = func_800821C0();
    func_8008B89C(effect);
    effect->value18 = 1;
    dz = pos->value04 - effect->value10;
    dx = pos->value00 - effect->value0C;
    if ((dz != 0.0f) | (dx != 0.0f)) {
        if (-dz < 0.0f) {
            effect->value16 = -func_800F3BE4(-dx / sqrtf(dz * dz + dx * dx));
        } else {
            effect->value16 = func_800F3BE4(-dx / sqrtf(dz * dz + dx * dx));
        }
    } else {
        effect->value16 = 0;
    }
    session->value568[effect->value20].value00 &= 0xF;
    if (effect->value1C >= 0) {
        func_80107170(effect->value1C);
        effect->value1C = -1;
    }
}
#ifdef NON_MATCHING
void func_800EFE4C(void *arg0, s32 unused1, void *arg2) {
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    s32 temp_a0;
    s32 var_v0;
    s32 var_v1;
    u8 *temp_v0;
    void *temp_s2;

    if ((*(u16 *)((u8 *)(arg0) + 0x18)) == 0) {
        temp_s2 = func_800821C0();
        func_8008B89C(arg0);
        (*(u16 *)((u8 *)(arg0) + 0x18)) = 1U;
        temp_f4 = (*(f32 *)((u8 *)(arg2) + 4)) - (*(f32 *)((u8 *)(arg0) + 0x10));
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(arg2) + 0)) - (*(f32 *)((u8 *)(arg0) + 0xC));
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        if ((var_v0 | var_v1) == 0) {
            (*(s16 *)((u8 *)(arg0) + 0x16)) = 0;
        } else {
            temp_f2 = temp_f4 * temp_f4;
            if (-temp_f4 < 0.0f) {
                temp_f2_2 = temp_f2 + (temp_f12 * temp_f12);
                var_f0 = sqrtf(temp_f2_2);
                if (var_f0 != var_f0) {
                    var_f0 = sqrtf(temp_f2_2);
                }
                (*(s16 *)((u8 *)(arg0) + 0x16)) = (s16) -func_800F3BE4(-temp_f12 / var_f0);
            } else {
                temp_f2_3 = temp_f2 + (temp_f12 * temp_f12);
                var_f0_2 = sqrtf(temp_f2_3);
                if (var_f0_2 != var_f0_2) {
                    var_f0_2 = sqrtf(temp_f2_3);
                }
                (*(s16 *)((u8 *)(arg0) + 0x16)) = func_800F3BE4(-temp_f12 / var_f0_2);
            }
        }
        temp_v0 = ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58) + (*(s32 *)((u8 *)(temp_s2) + 0x568));
        *temp_v0 &= 0xF;
        temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x1C));
        if (temp_a0 >= 0) {
            func_80107170(temp_a0);
            (*(s32 *)((u8 *)(arg0) + 0x1C)) = -1;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800EFE4C);
#endif
#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_800824E4.h"

typedef struct SceneMarker {
    u8 prefix[12];
    f32 z, x;
    s16 reserved, angle;
    u16 active;
    s32 handle, object;
} SceneMarker;

void func_800EFFC8(SceneMarker *marker, s32 sender, u32 event, f32 *point, s32 *reply) {
    Scene *scene;
    f32 dx, dz;
    s16 angle;

    switch (event) {
    case 0:
        func_800EFAD8(marker, (void *)sender, point, reply);
        break;
    case 2:
        if (!marker->active) {
            *(u8 *)reply = 1;
            ((f32 *)reply)[2] = marker->x;
            ((f32 *)reply)[1] = marker->z;
        }
        break;
    case 3:
        if (!marker->active) {
            scene = func_800821C0();
            func_8008B89C(marker);
            marker->active = 1;
            dx = point[1] - marker->x;
            dz = point[0] - marker->z;
            if (dx == 0.0f && dz == 0.0f) {
                marker->angle = 0;
            } else {
                angle = func_800F3BE4(-dz / sqrtf(dx * dx + dz * dz));
                marker->angle = dx > 0.0f ? -angle : angle;
            }
            scene->objects[marker->object].flags &= 15;
            if (marker->handle >= 0) {
                func_80107170(marker->handle);
                marker->handle = -1;
            }
        }
        break;
    case 7:
        func_800EFE4C(marker, sender, point);
        break;
    }
}
#else
INCLUDE_ASM("span_1000", func_800EFFC8);
#endif

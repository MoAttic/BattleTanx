#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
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
#ifdef NON_MATCHING
u16 func_800F3BA8(f32);
s32 func_80107A14(AreaBox *, s32, s32 *, s32 *);
#include "game/contact_data.h"

void func_800EF440(QueryObject *arg0, s32 *arg1) {
    struct {
        f32 sp38;
        f32 sp3C;
        u8 reserved40[24];
        s32 sp58;
        u8 reserved5C[4];
        s32 sp60;
        s32 sp64;
        s32 sp68;
        s32 sp6C;
        s32 sp70;
        u8 reserved74[28];
        s32 sp90;
        s32 sp94;
        s32 sp98;
        s32 sp9C;
        f32 spA0;
        f32 spA4;
        s32 spA8;
        s32 spAC;
        s32 spB0;
        u8 reservedB4[4];
        s32 spB8;
        u8 tail[32];
    } local;
    f32 spC0[4][4];
    struct { u32 object; f32 z, y, x, angle, facing; } hit;
    AreaBox sp40;
    Scene *temp_v0_3;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    s16 temp_a0_2;
    s16 var_v0_4;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_v0;
    u16 temp_a0;
    u16 temp_v0;
    u16 temp_v0_4;
    u16 var_v0_3;
    u32 *var_s0_2;
    u32 temp_v1_4;
    u8 *temp_v0_5;
    u8 var_v0_2;
    void *temp_s0;

    temp_v0 = (*(u16 *)((u8 *)(arg0) + 0x18)) + 0x800;
    (*(u16 *)((u8 *)(arg0) + 0x18)) = temp_v0;
    temp_f20 = func_800F3AE0(temp_v0 & 0xFFFF) * (f32) (*(s16 *)((u8 *)(arg0) + 0x28));
    local.sp3C = (*(f32 *)((u8 *)(arg0) + 0x10)) + (temp_f20 * func_800F3AE0((u32) (*(u16 *)((u8 *)(arg0) + 0x16))));
    var_s0 = 0;
    var_s1 = 0;
    local.sp38 = (*(f32 *)((u8 *)(arg0) + 0xC)) + (temp_f20 * func_800F3B40((u32) (*(u16 *)((u8 *)(arg0) + 0x16))));
    if (func_8010874C(arg0 + 0xC, &local.sp38, 8, &hit.object, -1) != 0) {
        if (hit.object >= 4U) {
            local.sp60 = (*(s32 *)((u8 *)(&D_auto_80074C10) + 0));
            local.sp64 = (*(s32 *)((u8 *)(&D_auto_80074C10) + 4));
            local.sp68 = (*(s32 *)((u8 *)(&D_auto_80074C10) + 8));
            local.sp6C = (*(s32 *)((u8 *)(&D_auto_80074C10) + 0xC));
            temp_v1 = (*(s32 *)((u8 *)(hit.object) + 8));
            if (D_802C3804[temp_v1].callback != NULL) {
                D_802C3804[temp_v1].callback((QueryResult *) hit.object, arg0, 0, &sp40, &local.sp60);
            }
            if (local.sp60 == 0) {
                goto block_5;
            }
        } else {
block_5:
            var_s0 = 1;
        }
        if (var_s0 != 0) {
            if ((*(u8 *)((u8 *)(arg0) + 0x2C)) == 0) {
                if (hit.facing < 0.0f) {
                    var_a0 = -func_800F3BE4(hit.angle);
                } else {
                    var_a0 = func_800F3BE4(hit.angle);
                }
                temp_v1_2 = (*(u16 *)((u8 *)(arg0) + 0x16)) - (var_a0 | 0xFFFF0000);
                var_v0 = temp_v1_2;
                if (temp_v1_2 < 0) {
                    var_v0 = temp_v1_2 + 0xFFFF;
                }
                var_v0_2 = 1;
                if ((u32) ((temp_v1_2 - ((var_v0 >> 0x10) << 0x10)) & 0xFFFF) <= 0x8000U) {
                    var_v0_2 = 2;
                }
                (*(u8 *)((u8 *)(arg0) + 0x2C)) = var_v0_2;
            }
            temp_a0 = (*(u16 *)((u8 *)(arg0) + 0x16));
            var_v0_3 = temp_a0 - 0x400;
            if ((*(u8 *)((u8 *)(arg0) + 0x2C)) == 1) {
                var_v0_3 = temp_a0 + 0x400;
            }
            (*(u16 *)((u8 *)(arg0) + 0x16)) = var_v0_3;
            local.sp3C = (*(f32 *)((u8 *)(arg0) + 0x10)) + (temp_f20 * func_800F3AE0(var_v0_3 & 0xFFFF));
            local.sp38 = (*(f32 *)((u8 *)(arg0) + 0xC)) + (temp_f20 * func_800F3B40((u32) (*(u16 *)((u8 *)(arg0) + 0x16))));
            if (func_8010874C(&arg0->prefix[0xC], &local.sp38, 8, &hit.object, -1) != 0) {
                if (hit.object >= 4U) {
                    local.sp90 = (*(s32 *)((u8 *)(&D_auto_80074C10) + 0));
                    local.sp94 = (*(s32 *)((u8 *)(&D_auto_80074C10) + 4));
                    local.sp98 = (*(s32 *)((u8 *)(&D_auto_80074C10) + 8));
                    local.sp9C = (*(s32 *)((u8 *)(&D_auto_80074C10) + 0xC));
                    temp_v1_3 = (*(s32 *)((u8 *)(hit.object) + 8));
                    if (D_802C3804[temp_v1_3].callback != NULL) {
                        D_802C3804[temp_v1_3].callback((QueryResult *) hit.object, arg0, 0, &local.sp70, &local.sp90);
                    }
                    if (local.sp90 == 0) {
                        goto block_23;
                    }
                } else {
block_23:
                    var_s1 = 1;
                }
                if (var_s1 != 0) {
                    temp_f2 = hit.z - (*(f32 *)((u8 *)(arg0) + 0x10));
                    temp_f0 = hit.x - (*(f32 *)((u8 *)(arg0) + 0xC));
                    (*(u16 *)((u8 *)(arg0) + 0x18)) = func_800F3BA8(sqrtf((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) / (f32) (*(s16 *)((u8 *)(arg0) + 0x28)));
                }
            }
        }
    }
    if ((u16) (*(u16 *)((u8 *)(arg0) + 0x18)) >= 0x4000U) {
        func_80109268(&sp40, (s32) (*(f32 *)((u8 *)(arg0) + 0x10)), (s32) (*(f32 *)((u8 *)(arg0) + 0xC)), -0x14, 0x14, 0, (s32) (*(s16 *)((u8 *)(arg0) + 0x28)), (u16) (s32) (*(u16 *)((u8 *)(arg0) + 0x16)));
        func_80107A14(&sp40, 0x200, &local.sp58, &local.spB8);
        local.spA8 = 1;
        local.spAC = -1;
        local.spA4 = (*(f32 *)((u8 *)(arg0) + 0x10));
        local.spA0 = (*(f32 *)((u8 *)(arg0) + 0xC));
        var_s1_2 = 0;
        local.spB0 = (s32) (*(s16 *)((u8 *)(arg0) + 0x28));
        if (local.spB8 > 0) {
            var_s0_2 = &hit.object;
            do {
                temp_v1_4 = (*(u32 *)((u8 *)(var_s0_2) + 0x38));
                if (temp_v1_4 >= 4U) {
                    temp_v0_2 = (*(s32 *)((u8 *)(temp_v1_4) + 8));
                    if (D_802C3804[temp_v0_2].callback != NULL) {
                        D_802C3804[temp_v0_2].callback((QueryResult *) (*(u32 *)((u8 *)(var_s0_2) + 0x38)), arg0, 7, &local.spA0, NULL);
                    }
                }
                var_s1_2 += 1;
                var_s0_2 += 4;
            } while (var_s1_2 < local.spB8);
        }
        var_a0_2 = 8;
        if ((*(u8 *)((u8 *)(arg0) + 0x2D)) & 1) {
            var_a0_2 = 0x25;
        }
        func_80085B4C(var_a0_2, (*(f32 *)((u8 *)(arg0) + 0x10)), (*(f32 *)((u8 *)(arg0) + 0xC)));
        temp_v0_3 = func_800821C0();
        temp_s0 = temp_v0_3->objects + ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58);
        temp_a0_2 = (*(s16 *)((u8 *)(temp_s0) + 0x52));
        if (temp_a0_2 != -1) {
            temp_v0_4 = (*(u16 *)((u8 *)((temp_v0_3->reserved56C + (temp_a0_2 * 4))) + 2));
            if (!((*(u8 *)((u8 *)(arg0) + 0x2D)) & 1)) {
                var_v0_4 = temp_v0_4 + 1;
            } else {
                var_v0_4 = temp_v0_4 + 3;
            }
            (*(s16 *)((u8 *)(temp_s0) + 0x54)) = var_v0_4;
            func_800A7650((f32 (*)[4]) spC0);
            func_800A76BC(spC0, (*(s32 *)((u8 *)(arg0) + 0x10)), (*(s32 *)((u8 *)(arg0) + 0xC)), (s32) (*(u16 *)((u8 *)(arg0) + 0x16)));
            matrixPackFixed(spC0, temp_s0 + 8);
        }
        *arg1 = 2;
        temp_v0_5 = ((*(s32 *)((u8 *)(arg0) + 0x20)) * 0x58) + func_800821C0()->objects;
        *temp_v0_5 |= 0xF0;
    }
}
#else
INCLUDE_ASM("span_1000", func_800EF440);
#endif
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

void func_800EFCA8(Unknown800EFCA8 *effect, s32 arg1, s32 arg2, Unknown800EFCA8Part1 *report)
{
    if (effect->value18 == 0) {
        report->value00 = 1;
        report->value08 = effect->value10;
        report->value04 = effect->value0C;
    }
}
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_span_1000_code_8008011c.h"

void func_800EFCD0(Unknown800EFCD0 *effect, s32 arg1, Unknown800EFCD0Part3 *pos) {
    Unknown800EFCD0Part2 *session;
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
#include "shared/bt_span_1000_code_800824e4.h"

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

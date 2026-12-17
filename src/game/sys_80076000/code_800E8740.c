#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/ai_commands.h"
#include "shared/bt_span_1000_code_800A6864.h"
#endif
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "span_1000/code_800E9538.h"
f32 func_800E8740(struct ResetState *context)
{
    return 1.0f - aiEvaluateScore(context, 0x2001);
}

INCLUDE_RODATA("span_1000", D_800747C4);
INCLUDE_RODATA("span_1000", D_800747C8);
INCLUDE_RODATA("span_1000", D_800747D0);
INCLUDE_RODATA("span_1000", D_800747D4);
INCLUDE_RODATA("span_1000", D_800747D8);
INCLUDE_RODATA("span_1000", D_800747E0);
INCLUDE_RODATA("span_1000", D_800747E8);
INCLUDE_RODATA("span_1000", D_800747F4);
INCLUDE_RODATA("span_1000", D_800747FC);
INCLUDE_RODATA("span_1000", D_80074808);
INCLUDE_RODATA("span_1000", D_8007480C);
INCLUDE_RODATA("span_1000", D_80074810);
INCLUDE_RODATA("span_1000", D_80074814);
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include <ultra64.h>

void func_800E8768(DmaRegion *arg0) {
    func_8007B208(arg0->flags + 0x198, func_8007B1DC());
}

#ifdef NON_MATCHING
#include "game/mapped_data.h"
#include "shared/bt_player.h"
#include "span_1000/code_80097038.h"

f32 func_800E87A0(AiUnitContext *context) {
    PlayerRecord *player;
    u16 index = context->playerId;
    CombatUnit *unit;
    u16 i;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return D_800747C4;
            }
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E87A0);
#endif

#ifdef NON_MATCHING
f32 func_800E885C(AiUnitContext *context) {
    PlayerRecord *player;
    u16 index = context->playerId;
    CombatUnit *unit;
    u16 i;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        for (i = 0; i < 5; i++) {
            unit = unitGetRecord(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return 0.0f;
            }
        }
    }
    return 1.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E885C);
#endif

#ifdef NON_MATCHING
f32 func_800E8934(void *arg0) {
    f32 var_f0;
    f32 var_f20;
    void *temp_v1;
    void *var_a0;

    var_a0 = func_800A68F0();
    var_f20 = 0.0f;
    var_f0 = 0.0f;
    if (var_a0 != NULL) {
        do {
            temp_v1 = (*(void **)((u8 *)(var_a0) + 0x28));
            if ((temp_v1 != NULL) && ((*(s32 *)((u8 *)(temp_v1) + 8)) == 0) && ((*(u8 *)((u8 *)((*(void **)((u8 *)(temp_v1) + 0xC))) + 4)) != (*(u16 *)((u8 *)(arg0) + 0x1A)))) {
                var_f20 += D_800747D0;
            }
            var_a0 = (*(void **)((u8 *)(var_a0) + 0x30));
        } while (var_a0 != NULL);
        var_f0 = var_f20;
    }
    return var_f0;
}
#else
INCLUDE_ASM("span_1000", func_800E8934);
#endif
#ifdef NON_MATCHING
f32 func_800E89B8(void *arg0) {
    PlayerRecord *temp_v0;
    f32 var_f0;
    f32 var_f20;
    s32 temp_v0_2;
    u16 temp_s0;
    void *var_v0;

    temp_s0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    var_f20 = 0.0f;
    var_f0 = 0.0f;
    if ((s32) temp_s0 < playerGetCount()) {
        temp_v0 = playerGetRecord(temp_s0);
        var_f0 = 0.0f;
        if (temp_v0->pointCount != 0) {
            temp_v0_2 = temp_v0->pointId;
            if (temp_v0_2 != 0) {
                var_v0 = (*(void **)((u8 *)(temp_v0_2) + 0x10));
                if (var_v0 != NULL) {
                    do {
                        var_v0 = (*(void **)((u8 *)(var_v0) + 0x2C));
                        var_f20 += D_800747D4;
                    } while (var_v0 != NULL);
                    var_f0 = var_f20;
                }
            }
        }
    }
    return var_f0;
}
#else
INCLUDE_ASM("span_1000", func_800E89B8);
#endif
#ifdef NON_MATCHING
f32 func_800E8A48(void *arg0) {
    PlayerRecord *temp_v0;
    f32 var_f20;
    f32 var_f2;
    s32 temp_v0_2;
    u16 temp_s0;
    void *var_v0;

    temp_s0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    var_f20 = 0.0f;
    var_f2 = 0.0f;
    if ((s32) temp_s0 < playerGetCount()) {
        temp_v0 = playerGetRecord(temp_s0);
        var_f2 = 0.0f;
        if (temp_v0->pointCount != 0) {
            temp_v0_2 = temp_v0->pointId;
            if (temp_v0_2 != 0) {
                var_v0 = (*(void **)((u8 *)(temp_v0_2) + 0x10));
                if (var_v0 != NULL) {
                    do {
                        var_v0 = (*(void **)((u8 *)(var_v0) + 0x2C));
                        var_f20 += D_800747D8;
                    } while (var_v0 != NULL);
                    var_f2 = var_f20;
                }
            }
        }
    }
    return D_auto_800747DC - var_f2;
}
#else
INCLUDE_ASM("span_1000", func_800E8A48);
#endif
#ifdef NON_MATCHING
f32 func_800E8AE4(void *arg0) {
    PlayerRecord *temp_v0;
    s32 temp_v1;
    u16 temp_a0;

    temp_a0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    if ((temp_a0 != 0xFF) && (temp_v0 = playerGetRecord(temp_a0), (temp_v0->pointCount != 0))) {
        temp_v1 = (*(s32 *)((u8 *)(temp_v0->pointId) + 0x18));
        switch (temp_v1) {
        case 0:
            return D_800747E0;
        case 1:
            return D_auto_800747E4;
        }
    } else {
        return 0.0f;
    }
}
#else
INCLUDE_ASM("span_1000", func_800E8AE4);
#endif
#ifdef NON_MATCHING
f32 func_800E8B6C(void *arg0) {
    PlayerRecord *temp_v0;
    f32 var_f2;
    s32 temp_v1;
    u16 temp_a0;

    temp_a0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    if ((temp_a0 != 0xFF) && (temp_v0 = playerGetRecord(temp_a0), (temp_v0->pointCount != 0))) {
        temp_v1 = (*(s32 *)((u8 *)(temp_v0->pointId) + 0x18));
        switch (temp_v1) {
        case 0:
            var_f2 = D_800747E8;
            break;
        case 1:
            var_f2 = D_auto_800747EC;
            break;
        }
    } else {
        var_f2 = 0.0f;
    }
    return D_auto_800747F0 - var_f2;
}
#else
INCLUDE_ASM("span_1000", func_800E8B6C);
#endif
#ifdef NON_MATCHING
f32 func_800E8BFC(void *arg0) {
    PlayerRecord *temp_v0;
    s32 temp_v1;
    u16 temp_a0;

    temp_a0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    if ((temp_a0 != 0xFF) && (temp_v0 = playerGetRecord(temp_a0), (temp_v0->pointCount != 0))) {
        temp_v1 = (*(s32 *)((u8 *)(temp_v0->pointId) + 0x18));
        switch (temp_v1) {
        case 0:
            return D_800747F4;
        case 1:
            return D_auto_800747F8;
        }
    } else {
        return 0.0f;
    }
}
#else
INCLUDE_ASM("span_1000", func_800E8BFC);
#endif
#ifdef NON_MATCHING
f32 func_800E8C84(void *arg0) {
    PlayerRecord *temp_v0;
    f32 var_f2;
    s32 temp_v1;
    u16 temp_a0;

    temp_a0 = (*(u16 *)((u8 *)((*(void **)((u8 *)(arg0) + 4))) + 0x1A8));
    if ((temp_a0 != 0xFF) && (temp_v0 = playerGetRecord(temp_a0), (temp_v0->pointCount != 0))) {
        temp_v1 = (*(s32 *)((u8 *)(temp_v0->pointId) + 0x18));
        switch (temp_v1) {
        case 0:
            var_f2 = D_800747FC;
            break;
        case 1:
            var_f2 = D_auto_80074800;
            break;
        }
    } else {
        var_f2 = 0.0f;
    }
    return D_auto_80074804 - var_f2;
}
#else
INCLUDE_ASM("span_1000", func_800E8C84);
#endif
#include "game/ai_commands.h"

f32 func_800E8D14(AiUnitContext *context) {
    return context->unit->kind != 2 ? D_80074808 : 0.0f;
}
f32 func_800E8D3C(AiUnitContext *context) {
    f32 score = D_8007480C;

    if (!(context->unit->flags & 4)) {
        score = 0.0f;
    }
    return score;
}
#ifdef NON_MATCHING
f32 aiRailProgress(AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    f32 progress = unit->railPos / unit->railLength;

    return context->player->value1A5 ? 1.0f - progress : progress;
}
#else
INCLUDE_ASM("span_1000", aiRailProgress);
#endif
#ifdef NON_MATCHING
#include "shared/bt_ai_team.h"

f32 func_800E8DAC(AiUnitContext *context) {
    CombatUnit *unit = context->unit;
    f32 progress = unit->railPos / unit->railLength;

    if (context->player->value1A5) {
        progress = 1.0f - progress;
    }
    return 1.0f - progress;
}
#else
INCLUDE_ASM("span_1000", func_800E8DAC);
#endif

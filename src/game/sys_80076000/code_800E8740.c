#include "include_asm.h"

#include "game/sys_80076000.h"
#include "span_1000/code_800E9538.h"
f32 func_800E8740(struct ResetState *context)
{
    return 1.0f - func_800E9720(context, 0x2001);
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
            unit = func_800A03B8(player->unitIds[i]);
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
            unit = func_800A03B8(player->unitIds[i]);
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

INCLUDE_ASM("span_1000", func_800E8934);
INCLUDE_ASM("span_1000", func_800E89B8);
INCLUDE_ASM("span_1000", func_800E8A48);
INCLUDE_ASM("span_1000", func_800E8AE4);
INCLUDE_ASM("span_1000", func_800E8B6C);
INCLUDE_ASM("span_1000", func_800E8BFC);
INCLUDE_ASM("span_1000", func_800E8C84);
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

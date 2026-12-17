#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/ai_commands.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include "shared/bt_unit.h"
f32 func_800E95A8(s32 startTime)
{
    s32 elapsed = func_8007B1DC() - startTime;
    if (elapsed >= 9000) {
        return D_80074890;
    }
    return (f32)elapsed / D_8007488C;
}

f32 func_800E9600(struct ResetState *context) {
    CombatUnit *unit = context->unit;
    s32 start = unit->startTick;
    s32 elapsed = func_8007B1DC() - start;
    if (elapsed >= 9000) return D_80074898;
    return (f32)elapsed / D_80074894;
}

#ifdef NON_MATCHING
f32 aiScoreElapsedTicks(struct ResetState *context) {
    CombatUnit *unit = context->unit;
    s32 start = unit->reserved368;
    s32 elapsed = func_8007B1DC() - start;

    if (elapsed >= 9000) {
        return D_auto_800748A0;
    }
    return (f32)elapsed / D_8007489C;
}
#else
INCLUDE_ASM("span_1000", aiScoreElapsedTicks);
#endif
#ifdef NON_MATCHING
f32 aiScoreDeadline(struct ResetState *context) {
    CombatUnit *unit = context->unit;
    s32 deadline = unit->deadline;

    if (!deadline) {
        return 0.0f;
    }
    return func_8007B1DC() < deadline ? D_800748A4 : D_auto_800748A8;
}
#else
INCLUDE_ASM("span_1000", aiScoreDeadline);
#endif
#ifdef NON_MATCHING
f32 aiEvaluateScore(struct ResetState *context, s32 key) {
    s32 index = key & 0xFF;
    CombatUnit *unit;
    PlayerRecord *player;
    AiScoreFunction score;

    if (key & 0x1000) {
        if (!(key & 0x100)) {
            unit = context->unit;
            return unit->aiParams[index];
        }
        score = D_auto_80135980[index];
    } else if (key & 0x2000) {
        if (!(key & 0x100)) {
            player = context->owner;
            return (&player->aggressiveness)[index];
        }
        score = D_auto_80135920[index];
    } else if (key & 0x8000) {
        score = D_801358C0[index];
    } else {
        return 0.0f;
    }
    return score(context);
}
#else
INCLUDE_ASM("span_1000", aiEvaluateScore);
#endif

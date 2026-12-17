#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "span_1000/code_800E9538.h"
f32 func_800E867C(struct ResetState *context) {
    PlayerRecord *owner = context->owner;
    return owner->objectiveId == 0 ? 1.0f : 0.0f;
}

#include "game/ai_commands.h"

f32 func_800E86A0(AiUnitContext *context) {
    return context->player->objectiveId == 1 ? 1.0f : 0.0f;
}

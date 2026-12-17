#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
#include "shared/bt_player.h"
#include "game/ai_commands.h"
#include "span_1000/code_800E9538.h"



s32 func_800E8DFC(void *entity, s16 unitId)
{
    CombatUnit *unit = func_800A03B8(unitId);
    f32 point[2];
    s32 result;

    point[1] = unit->position[0];
    point[0] = unit->position[2];
    func_800E28DC(entity, point, 0, &result, 0);
    return (u32)result >> 31;
}

f32 func_800E8E5C(struct ResetState *context) {
    PlayerRecord *owner = context->owner;
    return owner->linkedId != 0xFF ? 1.0f : 0.0f;
}

INCLUDE_RODATA("span_1000", D_80074820);
INCLUDE_RODATA("span_1000", D_80074828);
INCLUDE_RODATA("span_1000", D_8007482C);
INCLUDE_RODATA("span_1000", D_80074830);
INCLUDE_RODATA("span_1000", D_80074834);
INCLUDE_RODATA("span_1000", D_80074838);
INCLUDE_RODATA("span_1000", D_8007483C);
INCLUDE_RODATA("span_1000", D_80074840);
INCLUDE_RODATA("span_1000", D_80074844);
INCLUDE_RODATA("span_1000", D_80074848);
INCLUDE_DATA("span_1000", D_8007484C);
INCLUDE_RODATA("span_1000", D_80074850);
INCLUDE_RODATA("span_1000", D_80074854);
INCLUDE_RODATA("span_1000", D_80074858);
#ifdef NON_MATCHING
f32 func_800E8E84(AiUnitContext *context) {
    return context->player->linkedId == 255 ? 1.0f : 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E8E84);
#endif
INCLUDE_ASM("span_1000", func_800E8EB4);
INCLUDE_ASM("span_1000", func_800E8F1C);
INCLUDE_ASM("span_1000", func_800E8F84);
INCLUDE_ASM("span_1000", func_800E9008);
#include "game/sys_80076000.h"

f32 func_800E9098(struct ResetState *context) {
    return D_80074838 - func_800E9720(context, 4096);
}
f32 func_800E90C0(struct ResetState *context) {
    return D_8007483C - func_800E9720(context, 4097);
}
INCLUDE_ASM("span_1000", func_800E90E8);
INCLUDE_ASM("span_1000", func_800E9148);
INCLUDE_ASM("span_1000", func_800E91AC);
#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
#include "span_1000/code_800E9538.h"
f32 func_800E9200(struct ResetState *context)
{
    f32 weight;
    CombatUnit *unit = context->unk8;
    if (unit->secondaryState == 1 && func_800E3470(unit->secondaryTarget)) {
        weight = D_80074848;
    } else {
        weight = 0.0f;
    }
    return D_8007484C - weight;
}

f32 func_800E925C(CombatUnit *unit) {
    ScoreLink *link = unit->value98;
    f32 score = 0.0f;

    while (link) {
        score += D_80074850;
        link = link->next;
    }
    return score;
}
f32 func_800E9288(AiUnitContext *context) {
    ScoreLink *link = context->unit->value98;
    f32 score = 0.0f;

    while (link) {
        score += D_80074854;
        link = link->next;
    }
    return score;
}
f32 func_800E92B8(AiUnitContext *context) {
    ScoreLink *link = context->unit->value98;
    f32 score = 0.0f;

    while (link) {
        score += D_80074858;
        link = link->next;
    }
    return D_auto_8007485C - score;
}

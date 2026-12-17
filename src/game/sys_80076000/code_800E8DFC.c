#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/ai_commands.h"
#endif
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
#include "shared/bt_player.h"
#include "game/ai_commands.h"
#include "span_1000/code_800E9538.h"



s32 func_800E8DFC(void *entity, s16 unitId)
{
    CombatUnit *unit = unitGetRecord(unitId);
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
#include <ultra64.h>
#include "game/mapped_data.h"

f32 func_800E8E84(AiUnitContext *context) {
    return context->player->linkedId == 255 ? 1.0f : 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E8E84);
#endif
#ifdef NON_MATCHING
f32 aiScoreLinkedAlly(struct ResetState *context) {
    PlayerRecord *player = context->owner;
    CombatUnit *linked;
    s16 id = player->linkedId;

    if (id != 0xFF) {
        linked = unitGetRecord(id);
        if (playerGetRecord(linked->player)->team == context->teamIndex) {
            return D_80074828;
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", aiScoreLinkedAlly);
#endif
#ifdef NON_MATCHING
f32 aiScoreLinkedOpponent(struct ResetState *context) {
    PlayerRecord *player = context->owner;
    CombatUnit *linked;
    s16 id = player->linkedId;

    if (id != 0xFF) {
        linked = unitGetRecord(id);
        if (playerGetRecord(linked->player)->team != context->teamIndex) {
            return D_8007482C;
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", aiScoreLinkedOpponent);
#endif
#ifdef NON_MATCHING
f32 aiScoreLinkedHeading(struct ResetState *context) {
    PlayerRecord *player = context->owner;
    CombatUnit *linked;
    f32 point[2];
    s32 delta;

    if (player->linkedId != 0xFF) {
        linked = unitGetRecord(player->linkedId);
        point[1] = linked->position[0];
        point[0] = linked->position[2];
        func_800E28DC(context->unit, point, NULL, &delta, 0);
        if (delta < 0) {
            return D_80074830;
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", aiScoreLinkedHeading);
#endif
#ifdef NON_MATCHING
f32 func_800E9008(struct ResetState *context) {
    PlayerRecord *player = context->owner;
    CombatUnit *linked;
    f32 point[2];
    s32 delta;

    if (player->linkedId != 0xFF) {
        linked = unitGetRecord(player->linkedId);
        point[1] = linked->position[0];
        point[0] = linked->position[2];
        func_800E28DC(context->unit, point, NULL, &delta, 0);
        if (delta >= 0) {
            return D_80074834;
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E9008);
#endif
#include "game/sys_80076000.h"

f32 func_800E9098(struct ResetState *context) {
    return D_80074838 - aiEvaluateScore(context, 4096);
}
f32 func_800E90C0(struct ResetState *context) {
    return D_8007483C - aiEvaluateScore(context, 4097);
}

#ifdef NON_MATCHING
typedef struct Record800E90E8A {
    u8 reserved00[0x8];
    void *value08;
} Record800E90E8A;

typedef struct Record800E90E8B {
    u8 reserved00[0x1C];
    s32 value1C;
    s32 value20;
    u8 reserved24[0x338];
    u16 value35C;
} Record800E90E8B;

typedef struct Record800E90E8C {
    u8 reserved00[0x20];
    s32 value20;
    u8 reserved24[0x338];
    u16 value35C;
} Record800E90E8C;

f32 func_800E90E8(void *arg0) {
    Record800E90E8A *arg0Record = arg0;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v0_2;
    Record800E90E8B *temp_a1;
    Record800E90E8C *temp_v0;

    temp_a1 = arg0Record->value08;
    temp_v0_2 = temp_a1->value1C;
    temp_a2 = temp_a1->value20;
    temp_a3 = temp_v0_2 - temp_a1->value35C;
    if (temp_a2 < temp_v0_2) {
        temp_a1->value1C = temp_a2;
    }
    if (temp_a3 <= 0) {
        return 0.0f;
    }
    temp_v0 = arg0Record->value08;
    return (f32) temp_a3 / (f32) (temp_v0->value20 - temp_v0->value35C);
}
#else
INCLUDE_ASM("span_1000", func_800E90E8);
#endif

#ifdef NON_MATCHING
typedef struct Record800E9148A {
    u8 reserved00[0x8];
    void *value08;
} Record800E9148A;

typedef struct Record800E9148B {
    u8 reserved00[0x1C];
    s32 value1C;
    s32 value20;
    u8 reserved24[0x338];
    u16 value35C;
} Record800E9148B;

typedef struct Record800E9148C {
    u8 reserved00[0x20];
    s32 value20;
    u8 reserved24[0x338];
    u16 value35C;
} Record800E9148C;

f32 func_800E9148(void *arg0) {
    Record800E9148A *arg0Record = arg0;
    f32 var_f2;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_v0;
    Record800E9148B *temp_a1;
    Record800E9148C *temp_v0_2;

    temp_a1 = arg0Record->value08;
    temp_v0 = temp_a1->value1C;
    temp_a2 = temp_a1->value20;
    temp_a3 = temp_v0 - temp_a1->value35C;
    if (temp_a2 < temp_v0) {
        temp_a1->value1C = temp_a2;
    }
    if (temp_a3 > 0) {
        temp_v0_2 = arg0Record->value08;
        var_f2 = (f32) temp_a3 / (f32) (temp_v0_2->value20 - temp_v0_2->value35C);
    } else {
        var_f2 = 0.0f;
    }
    return D_80074840 - var_f2;
}
#else
INCLUDE_ASM("span_1000", func_800E9148);
#endif

#ifdef NON_MATCHING
typedef struct Record800E91ACA {
    u8 reserved00[0x8];
    void *value08;
} Record800E91ACA;

typedef struct Record800E91ACB {
    u8 reserved00[0xB4];
    s32 valueB4;
    u8 reservedB8[0xC];
    s32 valueC4;
} Record800E91ACB;

f32 func_800E91AC(void *arg0) {
    Record800E91ACA *arg0Record = arg0;
    Record800E91ACB *temp_a0;

    temp_a0 = arg0Record->value08;
    if ((temp_a0->valueB4 == 1) && (func_800E3470(temp_a0->valueC4) != 0)) {
        return D_80074844;
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E91AC);
#endif

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
#include "span_1000/code_800E9538.h"
f32 func_800E9200(struct ResetState *context)
{
    f32 weight;
    CombatUnit *unit = context->unit;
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

#include <ultra64.h>
#include "game/ai_commands.h"
#include "game/mapped_data.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include "span_1000/code_80097038.h"

#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
s32 func_800E76D0(struct ResetState *context) {
    CombatUnit *unit = context->unit;
    unit->status = (u32)context->params[0];
    return -1;
}

INCLUDE_RODATA("span_1000", D_8007471C);
INCLUDE_RODATA("span_1000", D_80074720);
INCLUDE_RODATA("span_1000", D_80074724);
INCLUDE_RODATA("span_1000", D_80074728);
INCLUDE_RODATA("span_1000", D_8007472C);
INCLUDE_RODATA("span_1000", D_80074734);
INCLUDE_RODATA("span_1000", D_8007473C);
INCLUDE_RODATA("span_1000", D_80074744);
INCLUDE_RODATA("span_1000", D_8007474C);
INCLUDE_RODATA("span_1000", D_80074750);
INCLUDE_RODATA("span_1000", D_80074754);
INCLUDE_RODATA("span_1000", D_80074758);
INCLUDE_RODATA("span_1000", D_8007475C);
INCLUDE_RODATA("span_1000", D_80074760);
INCLUDE_RODATA("span_1000", D_80074764);
INCLUDE_RODATA("span_1000", D_80074768);
INCLUDE_RODATA("span_1000", D_8007476C);
INCLUDE_RODATA("span_1000", D_80074770);
INCLUDE_RODATA("span_1000", D_80074778);
INCLUDE_RODATA("span_1000", D_8007477C);
INCLUDE_RODATA("span_1000", D_80074780);
INCLUDE_RODATA("span_1000", D_80074784);
INCLUDE_RODATA("span_1000", D_80074788);
INCLUDE_RODATA("span_1000", D_8007478C);
INCLUDE_RODATA("span_1000", D_80074794);
INCLUDE_RODATA("span_1000", D_8007479C);
INCLUDE_RODATA("span_1000", D_800747A4);
#include "shared/bt_span_1000_code_800E6FB0.h"
#include "shared/audio_callbacks.h"
#include <ultra64.h>
#include "game/sys_80076000.h"



              /* size 0x0 */

f32 func_800E7718(void) {
    return 0.0f;
}

f32 func_800E7724(void) {
    return D_8007471C;
}

void func_800E7734(void) {
    func_800F3880(D_80074720);
}

#include "game/sys_80076000.h"


void func_800E775C(void) {
    func_800E95A8(0);
}


f32 aiScorePlayerLinks(u16 index) {
    PlayerRecord *player;
    PlayerLinks *links;
    ScoreLink *node;
    f32 score = 0.0f;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        if (player->pointCount != 0) {
            links = (PlayerLinks *)player->pointId;
            if (links != NULL) {
                for (node = links->first; node != NULL; node = node->next) {
                    score += D_80074724;
                }
            }
        }
    }
    return score;
}

#ifdef NON_MATCHING
f32 aiScoreVisibleUnit(u16 index) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;

    if (index < playerGetCount()) {
        player = playerGetRecord(index);
        for (i = 0; i < 5; i++) {
            unit = func_800A03B8(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return D_80074728;
            }
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", aiScoreVisibleUnit);
#endif

#include "shared/bt_span_1000_code_800E6FB0.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_800E78C8.h"



              /* size 0x0 */

f32 func_800E78BC(void) {
    return 0.0f;
}

f32 func_800E78C8(void) {
    return 0.0f;
}

f32 func_800E78D4(void) {
    return 0.0f;
}

f32 func_800E78E0(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 func_800E78EC(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 func_800E78F8(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 func_800E7904(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 func_800E7910(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 func_800E791C(void) {
    return 0.0f;
}

              /* size 0x0 */

f32 func_800E7928(void) {
    return 0.0f;
}

#ifdef NON_MATCHING
f32 func_800E7934(void) {
    PlayerRecord *player;
    PlayerLinks *links;
    ScoreLink *node;
    f32 score = 0.0f;
    CombatUnit *unit;
    u16 i;

    if (0 < playerGetCount()) {
        player = playerGetRecord(0);
        if (player->pointCount != 0) {
            links = (PlayerLinks *)player->pointId;
            if (links != NULL) {
                for (node = links->first; node != NULL; node = node->next) {
                    score += D_8007472C;
                }
            }
        }
    }

    if (0 < playerGetCount()) {
        player = playerGetRecord(0);
        for (i = 0; i < 5; i++) {
            unit = func_800A03B8(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return score + 1.0f;
            }
        }
    }
    return score;
}
#else
INCLUDE_ASM("span_1000", func_800E7934);
#endif

#ifdef NON_MATCHING
f32 func_800E7A50(void) {
    PlayerRecord *player;
    PlayerLinks *links;
    ScoreLink *node;
    f32 score = 0.0f;
    CombatUnit *unit;
    u16 i;

    if (1 < playerGetCount()) {
        player = playerGetRecord(1);
        if (player->pointCount != 0) {
            links = (PlayerLinks *)player->pointId;
            if (links != NULL) {
                for (node = links->first; node != NULL; node = node->next) {
                    score += D_80074734;
                }
            }
        }
    }

    if (1 < playerGetCount()) {
        player = playerGetRecord(1);
        for (i = 0; i < 5; i++) {
            unit = func_800A03B8(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return score + 1.0f;
            }
        }
    }
    return score;
}
#else
INCLUDE_ASM("span_1000", func_800E7A50);
#endif

#ifdef NON_MATCHING
f32 func_800E7B7C(void) {
    PlayerRecord *player;
    PlayerLinks *links;
    ScoreLink *node;
    f32 score = 0.0f;
    CombatUnit *unit;
    u16 i;

    if (2 < playerGetCount()) {
        player = playerGetRecord(2);
        if (player->pointCount != 0) {
            links = (PlayerLinks *)player->pointId;
            if (links != NULL) {
                for (node = links->first; node != NULL; node = node->next) {
                    score += D_8007473C;
                }
            }
        }
    }

    if (2 < playerGetCount()) {
        player = playerGetRecord(2);
        for (i = 0; i < 5; i++) {
            unit = func_800A03B8(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return score + 1.0f;
            }
        }
    }
    return score;
}
#else
INCLUDE_ASM("span_1000", func_800E7B7C);
#endif

#ifdef NON_MATCHING
f32 func_800E7CA8(void) {
    PlayerRecord *player;
    PlayerLinks *links;
    ScoreLink *node;
    f32 score = 0.0f;
    CombatUnit *unit;
    u16 i;

    if (3 < playerGetCount()) {
        player = playerGetRecord(3);
        if (player->pointCount != 0) {
            links = (PlayerLinks *)player->pointId;
            if (links != NULL) {
                for (node = links->first; node != NULL; node = node->next) {
                    score += D_80074744;
                }
            }
        }
    }

    if (3 < playerGetCount()) {
        player = playerGetRecord(3);
        for (i = 0; i < 5; i++) {
            unit = func_800A03B8(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return score + 1.0f;
            }
        }
    }
    return score;
}
#else
INCLUDE_ASM("span_1000", func_800E7CA8);
#endif

f32 func_800E7DD4(void) {
    PlayerRecord *player;
    PlayerLinks *links;
    ScoreLink *node;
    f32 score = 0.0f;

    if (0 < playerGetCount()) {
        player = playerGetRecord(0);
        if (player->pointCount != 0) {
            links = (PlayerLinks *)player->pointId;
            if (links != NULL) {
                for (node = links->first; node != NULL; node = node->next) {
                    score += D_8007474C;
                }
            }
        }
    }
    return score;
}

#ifdef NON_MATCHING
f32 func_800E7E50(void) {
    PlayerRecord *player;
    PlayerLinks *links;
    ScoreLink *node;
    f32 score = 0.0f;

    if (1 < playerGetCount()) {
        player = playerGetRecord(1);
        if (player->pointCount != 0) {
            links = (PlayerLinks *)player->pointId;
            if (links != NULL) {
                for (node = links->first; node != NULL; node = node->next) {
                    score += D_80074750;
                }
            }
        }
    }
    return score;
}
#else
INCLUDE_ASM("span_1000", func_800E7E50);
#endif

#ifdef NON_MATCHING
f32 func_800E7ED4(void) {
    PlayerRecord *player;
    PlayerLinks *links;
    ScoreLink *node;
    f32 score = 0.0f;

    if (2 < playerGetCount()) {
        player = playerGetRecord(2);
        if (player->pointCount != 0) {
            links = (PlayerLinks *)player->pointId;
            if (links != NULL) {
                for (node = links->first; node != NULL; node = node->next) {
                    score += D_80074754;
                }
            }
        }
    }
    return score;
}
#else
INCLUDE_ASM("span_1000", func_800E7ED4);
#endif

#ifdef NON_MATCHING
f32 func_800E7F58(void) {
    PlayerRecord *player;
    PlayerLinks *links;
    ScoreLink *node;
    f32 score = 0.0f;

    if (3 < playerGetCount()) {
        player = playerGetRecord(3);
        if (player->pointCount != 0) {
            links = (PlayerLinks *)player->pointId;
            if (links != NULL) {
                for (node = links->first; node != NULL; node = node->next) {
                    score += D_80074758;
                }
            }
        }
    }
    return score;
}
#else
INCLUDE_ASM("span_1000", func_800E7F58);
#endif

#ifdef NON_MATCHING
f32 func_800E7FDC(void) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;

    if (0 < playerGetCount()) {
        player = playerGetRecord(0);
        for (i = 0; i < 5; i++) {
            unit = func_800A03B8(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return D_8007475C;
            }
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E7FDC);
#endif

#ifdef NON_MATCHING
f32 func_800E808C(void) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;

    if (1 < playerGetCount()) {
        player = playerGetRecord(1);
        for (i = 0; i < 5; i++) {
            unit = func_800A03B8(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return D_80074760;
            }
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E808C);
#endif

#ifdef NON_MATCHING
f32 func_800E8148(void) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;

    if (2 < playerGetCount()) {
        player = playerGetRecord(2);
        for (i = 0; i < 5; i++) {
            unit = func_800A03B8(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return D_80074764;
            }
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E8148);
#endif

#ifdef NON_MATCHING
f32 func_800E8204(void) {
    PlayerRecord *player;
    CombatUnit *unit;
    u16 i;

    if (3 < playerGetCount()) {
        player = playerGetRecord(3);
        for (i = 0; i < 5; i++) {
            unit = func_800A03B8(player->unitIds[i]);
            if (unit->visible && unit->value98 != NULL) {
                return D_80074768;
            }
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E8204);
#endif

#ifdef NON_MATCHING
f32 aiScoreTeamMember(AiUnitContext *context, s32 arg1) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == (u16)arg1) {
            return D_8007476C;
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", aiScoreTeamMember);
#endif

#ifdef NON_MATCHING
f32 aiScoreMissingTeamMember(AiUnitContext *context, s32 arg1) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == (u16)arg1) {
            return 1.0f - D_80074770;
        }
    }
    return 1.0f;
}
#else
INCLUDE_ASM("span_1000", aiScoreMissingTeamMember);
#endif

#include "game/ai_commands.h"

f32 func_800E837C(AiUnitContext *context, u16 id) {
    f32 score = D_80074778;

    if (context->player->objectiveId != id) {
        score = 0.0f;
    }
    return score;
}

#ifdef NON_MATCHING
f32 func_800E83A4(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == 0) {
            return D_8007477C;
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E83A4);
#endif

#ifdef NON_MATCHING
f32 func_800E83F8(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == 1) {
            return D_80074780;
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E83F8);
#endif

#ifdef NON_MATCHING
f32 func_800E8450(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == 2) {
            return D_80074784;
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E8450);
#endif

#ifdef NON_MATCHING
f32 func_800E84A8(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == 3) {
            return D_80074788;
        }
    }
    return 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E84A8);
#endif

#ifdef NON_MATCHING
f32 func_800E8500(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == 0) {
            return 1.0f - D_8007478C;
        }
    }
    return 1.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E8500);
#endif

#ifdef NON_MATCHING
f32 func_800E855C(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == 1) {
            return 1.0f - D_80074794;
        }
    }
    return 1.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E855C);
#endif

#ifdef NON_MATCHING
f32 func_800E85BC(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == 2) {
            return 1.0f - D_8007479C;
        }
    }
    return 1.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E85BC);
#endif

#ifdef NON_MATCHING
f32 func_800E861C(AiUnitContext *context) {
    AiGroup *group = &context->team->own;
    u16 i;

    for (i = 0; i < group->entityCount; i++) {
        if ((u16)group->entityIds[i] == 3) {
            return 1.0f - D_800747A4;
        }
    }
    return 1.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E861C);
#endif

#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800E99E0(Unknown800E99E0 *params, s32 value)
{
    params->value30[params->value44] = value;
    params->value44++;
}
void func_800E9A00(Unknown800E9A00 *context, f32 value)
{
    context->value20[context->value40] = value;
    context->value40++;
}
#include "shared/bt_span_1000_code_800E9200.h"

              /* size 0x0 */

s32 func_800E9A20(void) {
    return 0;
}

              /* size 0x0 */

s32 func_800E9A28(void) {
    return 0;
}

#include "game/ai_commands.h"

f32 func_800E9A30(AiScoreContext *context) {
    f32 score = D_800748E4;

    if (context->memberPlay != context->slotPlay) {
        score = 0.0f;
    }
    return score;
}
#ifdef NON_MATCHING
#include "shared/bt_ai_team.h"

f32 func_800E9A54(AiScoreContext *context) {
    if (context->memberPlay == context->slotPlay) {
        return 1.0f;
    }
    return context->unit->flags & 4 ? 1.0f : 0.0f;
}
#else
INCLUDE_ASM("span_1000", func_800E9A54);
#endif
INCLUDE_ASM("span_1000", func_800E9A9C);
INCLUDE_ASM("span_1000", func_800E9B24);

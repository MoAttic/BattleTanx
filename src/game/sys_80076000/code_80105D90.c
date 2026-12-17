#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void func_80105D90(void *context, u8 *text, s32 lineCount, s32 lineHeight, s32 left, s32 right)
{
    s32 line;
    s32 width;
    s32 len;
    s32 span;
    u8 *p;
    s32 c;
    u8 *q;
    for (line = 0; line < lineCount; line++) {
        span = right - left;
        q = text;
        width = 0;
        p = text;
        for (;;) {
            c = *p++;
            if (c == '\n') {
                goto measured;
            }
            if (c == ' ') {
                width += (s32)((D_803B75A0 * 3) * D_803AAD90);
            } else {
                c = *(D_803AAD98 + c + 0x18);
                if (c == 0xFF) {
                    continue;
                }
                width += (s32)(*(D_803AAD98 + (c << 2) + 0x9A) * D_803AAD90);
            }
        }
    measured:
        D_803AAD88 = (span - width) / 2 + left;
        c = *q;
        len = 0;
        q++;
        while (c != '\n') {
            func_80106010(context, c);
            c = *q;
            len++;
            q++;
        }
        text += len + 1;
        D_803AAD8C += lineHeight;
    }
}

#ifdef NON_MATCHING
void func_80105F24(void *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    f32 var_f0;
    s32 var_a0;
    u8 *var_s0;
    u8 *var_t0;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 var_a1;

    var_s0 = arg1;
    var_a1 = *var_s0;
    var_a0 = 0;
    var_t0 = var_s0 + 1;
    if (var_a1 != 0) {
        do {
            if (var_a1 == 0x20) {
                var_f0 = (f32) (D_803B75A0 * 3) * D_803AAD90;
                goto block_6;
            }
            temp_a1 = (*(u8 *)((u8 *)(&D_803AAD98[var_a1]) + 0x18));
            if (temp_a1 != 0xFF) {
                var_f0 = (f32) (*(u8 *)((u8 *)((D_803AAD98 + (temp_a1 * 4))) + 0x9A)) * D_803AAD90;
block_6:
                var_a0 += (s32) var_f0;
            }
            var_a1 = *var_t0;
            var_t0 += 1;
        } while (var_a1 != 0);
    }
    D_803AAD8C = arg3;
    D_803AAD88 = arg2 - var_a0;
loop_10:
    temp_a1_2 = *var_s0;
    var_s0 += 1;
    if (temp_a1_2 != 0) {
        func_80106010(arg0, temp_a1_2);
        goto loop_10;
    }
}
#else
INCLUDE_ASM("span_1000", func_80105F24);
#endif
INCLUDE_ASM("span_1000", func_80106010);
INCLUDE_ASM("span_1000", func_8010647C);
#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8010698C(Unknown800AB128 **gfxp)
{
    Unknown800AB128 *gfx = *gfxp;

    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xE7000000);            command->value04 = (0);            });           
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xBA001402);            command->value04 = (0);            });           
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xBA000602);            command->value04 = (0x40);            });        
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xBA000402);            command->value04 = (0x20);            });        
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xB900031D);            command->value04 = (0x504240);            });    
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xFC119623);            command->value04 = (0xFF2FFFFF);            });  
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xBB000001);            command->value04 = (0x10001000);            });  
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xBA001301);            command->value04 = (0);            });           
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xBA001001);            command->value04 = (0);            });           
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xBA001102);            command->value04 = (0);            });           
    ({                                     Unknown800AB128 *command = (gfx)++;        command->value00 = (0xBA000E02);            command->value04 = (0);            });           
    *gfxp = gfx;
}

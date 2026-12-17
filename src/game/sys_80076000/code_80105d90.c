#include "game/render_calls.h"
#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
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
#ifdef NON_MATCHING
extern f64 D_80075430, D_auto_80075440;
extern f32 D_auto_80075450, D_auto_80075458;

static void emitFontTile(void **list, u8 *glyph, f64 scaleS, f64 scaleT, f32 stepS, f32 stepT) {
    u32 *cmd = *list;
    s32 x = glyph[0], y = glyph[1], width = glyph[2];
    s32 height = ((s32 *)D_803AAD98)[1];
    s32 right = D_803AAD88 + (s32)(width * D_803AAD90);
    s32 bottom = D_803AAD8C + (s32)(height * D_803AAD94);
    u32 tile = 0xF5680000 | (((width + 8) >> 3) << 9);
    u32 start = (x << 14) | (y << 2);
    u32 end = ((x + width) << 14) | (((y + height) * 4) & 0xFFF);

    *cmd++ = 0xFA000000;
    *cmd++ = ((u32)D_803B75A4 << 24) | (D_803B75A5 << 16) | (D_803B75A6 << 8) | D_803B75A7;
    *cmd++ = 0xFD680000 | ((((s32 *)D_803AAD98)[3] - 1) & 0xFFF);
    *cmd++ = (u32)(D_803AAD98 + ((s32 *)D_803AAD98)[5]);
    *cmd++ = tile;
    *cmd++ = 0x07080200;
    *cmd++ = 0xE6000000;
    *cmd++ = 0;
    *cmd++ = 0xF4000000 | start;
    *cmd++ = 0x07000000 | end;
    *cmd++ = 0xE7000000;
    *cmd++ = 0;
    *cmd++ = tile;
    *cmd++ = 0x80200;
    *cmd++ = 0xF2000000 | start;
    *cmd++ = end;
    *cmd++ = 0xE4000000 | (((right * 4) & 0xFFF) << 12) | ((bottom * 4) & 0xFFF);
    *cmd++ = (((D_803AAD88 * 4) & 0xFFF) << 12) | ((D_803AAD8C * 4) & 0xFFF);
    *cmd++ = 0xB4000000;
    *cmd++ = ((u32)(x * scaleS) << 16) | ((u32)(y * scaleT) & 0xFFFF);
    *cmd++ = 0xB3000000;
    *cmd++ = ((u32)(stepS / D_803AAD90) << 16) | ((u32)(stepT / D_803AAD94) & 0xFFFF);
    *list = cmd;
}

void func_80106010(void *context, u8 ch) {
    u8 index, *glyph;

    D_803B75A8++;
    if (ch == ' ') {
        D_803AAD88 += (s32)((D_803B75A0 * 3) * D_803AAD90);
        return;
    }
    index = D_803AAD98[0x18 + ch];
    if (index != 0xFF) {
        glyph = D_803AAD98 + 0x98 + index * 4;
        emitFontTile(context, glyph, D_80075430, D_auto_80075440, D_auto_80075450, D_auto_80075458);
        D_803AAD88 += (s32)((glyph[2] * D_803B75A0) * D_803AAD90);
    }
}
#else
INCLUDE_ASM("span_1000", func_80106010);
#endif
#ifdef NON_MATCHING
extern f64 D_80075460, D_auto_80075470;
extern f32 D_auto_80075480, D_auto_80075488;

void func_8010647C(void **displayList, u8 ch) {
    u8 index, *glyph;
    s32 advance;

    D_803B75A8++;
    if (ch == ' ') {
        D_803AAD88 += (s32)((D_803B75A0 * 3) * D_803AAD90);
        return;
    }
    index = D_803AAD98[0x18 + ch];
    if (index != 0xFF) {
        glyph = D_803AAD98 + 0x98 + index * 4;
        advance = D_803B75A9 ? D_803B75AC : glyph[2];
        if (D_803B75A0 == -1) {
            D_803AAD88 += (s32)(-advance * D_803AAD90);
        }
        emitFontTile(displayList, glyph, D_80075460, D_auto_80075470, D_auto_80075480, D_auto_80075488);
        if (D_803B75A0 == 1) {
            D_803AAD88 += (s32)(advance * D_803AAD90);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8010647C);
#endif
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

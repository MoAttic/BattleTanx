#include "include_asm.h"
#include "game/mapped_data.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800F29F0.h"
f32 func_800F3AE0(u32 angle) {
    u32 index = (angle & 0xFFFF) >> 8;
    u32 next = index + 1;
    f32 base = D_80139620[index];
    return base + (D_80139620[next] - base) * (f32)(s32)(angle & 0xFF) * D_80074F50;
}

f32 func_800F3B40(u32 angle) {
    u32 index = (((angle & 0xFFFF) >> 8) + 0x40) & 0xFF;
    u32 next = index + 1;
    f32 base = D_80139620[index];
    return base + (D_80139620[next] - base) * (f32)(s32)(angle & 0xFF) * D_80074F54;
}

#ifdef NON_MATCHING
s32 func_800F3BA8(f32 arg0) {
    s32 temp_v1;
    s32 var_a0;

    temp_v1 = func_800F3BE4(arg0) + 0x4000;
    var_a0 = temp_v1;
    if ((u32) (temp_v1 & 0xFFFF) <= 0x8000U) {
        var_a0 = 0x8000 - temp_v1;
    }
    return var_a0 & 0xFFFF;
}
#else
INCLUDE_ASM("span_1000", func_800F3BA8);
#endif

#ifdef NON_MATCHING
u16 func_800F3BE4(f32 radians) {
    u32 index = 0;
    u32 step;
    f32 base;
    f64 fraction;

    if (radians == D_80074F58) {
        index = 128;
    } else {
        for (step = 64; step && radians < D_80139720[index + 1]; step >>= 1) {
            if (D_80139720[index + step] >= radians) {
                index += step;
            }
        }
    }
    base = D_80139720[index];
    fraction = (base - radians) * D_80074F60 / (base - D_80139720[index + 1]);
    return (index << 8) + (u32)fraction;
}
#else
INCLUDE_ASM("span_1000", func_800F3BE4);
#endif

#include "game/ai_commands.h"

u16 angleDistance(u16 a, u16 b) {
    u16 distance = a > b ? a - b : b - a;

    if (distance > 0x8000) {
        distance = (u16)~distance;
    }
    return distance;
}
#ifdef NON_MATCHING
#include "game/effect_drawing.h"

void func_800F3D40(void *list, void *texture, s32 format, s32 size, s32 width, s32 height,
                   s32 tileWidth, s32 tileHeight, s32 x, s32 y, s32 drawWidth, s32 drawHeight,
                   s32 offsetX, s32 offsetY, f32 scaleX, f32 scaleY) {
    Gfx *cmd = *(Gfx **)list;
    s32 dx = (s32)(scaleX * D_80074F70);
    s32 dy = (s32)(scaleY * D_80074F70);
    s32 stepX = (s32)(tileWidth / scaleX);
    s32 stepY = (s32)(tileHeight / scaleY);
    s32 bytes = size == G_IM_SIZ_32b ? 2 : size;
    s32 line = ((tileWidth + 1) * bytes + 7) >> 3;
    s32 left, top, right, bottom, s, t;

    for (top = y, t = offsetY; top < y + drawHeight; top += stepY, t += tileHeight) {
        for (left = x, s = offsetX; left < x + drawWidth; left += stepX, s += tileWidth) {
            gDPSetTextureImage(cmd++, format, size, width, texture);
            gDPSetTile(cmd++, format, size, line, 0, G_TX_LOADTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(cmd++);
            gDPLoadTile(cmd++, G_TX_LOADTILE, s * 4, t * 4,
                        (s + tileWidth) * 4, (t + tileHeight) * 4);
            gDPPipeSync(cmd++);
            gDPSetTile(cmd++, format, size, line, 0, G_TX_RENDERTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPSetTileSize(cmd++, G_TX_RENDERTILE, 0, 0, tileWidth * 4, tileHeight * 4);
            right = MIN(left + stepX, x + drawWidth);
            bottom = MIN(top + stepY, y + drawHeight);
            gSPScisTextureRectangle(cmd++, left * 4, top * 4, right * 4, bottom * 4,
                                    G_TX_RENDERTILE, 0, 0, dx, dy);
        }
    }
    *(Gfx **)list = cmd;
}
#else
INCLUDE_ASM("span_1000", func_800F3D40);
#endif
#ifdef NON_MATCHING
#include "game/effect_drawing.h"

void func_800F41C0(void *list, void *texture, s32 format, s32 width, s32 height,
                   s32 tileWidth, s32 tileHeight, s32 x, s32 y, s32 drawWidth, s32 drawHeight,
                   s32 offsetX, s32 offsetY, f32 scaleX, f32 scaleY) {
    Gfx *cmd = *(Gfx **)list;
    s32 dx = (s32)(scaleX * D_80074F74);
    s32 dy = (s32)(scaleY * D_80074F74);
    s32 stepX = (s32)(tileWidth / scaleX);
    s32 stepY = (s32)(tileHeight / scaleY);
    s32 line = (((tileWidth + 1) >> 1) + 7) >> 3;
    s32 left, top, right, bottom, s, t;

    for (top = y, t = offsetY; top < y + drawHeight; top += stepY, t += tileHeight) {
        for (left = x, s = offsetX; left < x + drawWidth; left += stepX, s += tileWidth) {
            gDPSetTextureImage(cmd++, G_IM_FMT_CI, G_IM_SIZ_8b, (width >> 1), texture);
            gDPSetTile(cmd++, G_IM_FMT_CI, G_IM_SIZ_8b, line, 0, G_TX_LOADTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPLoadSync(cmd++);
            gDPLoadTile(cmd++, G_TX_LOADTILE, s * 2, t * 4,
                        (s + tileWidth) * 2, (t + tileHeight) * 4);
            gDPPipeSync(cmd++);
            gDPSetTile(cmd++, G_IM_FMT_CI, G_IM_SIZ_4b, line, 0, G_TX_RENDERTILE, 0,
                       G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
            gDPSetTileSize(cmd++, G_TX_RENDERTILE, 0, 0, tileWidth * 4, tileHeight * 4);
            right = MIN(left + stepX, x + drawWidth);
            bottom = MIN(top + stepY, y + drawHeight);
            gSPScisTextureRectangle(cmd++, left * 4, top * 4, right * 4, bottom * 4,
                                    G_TX_RENDERTILE, 0, 0, dx, dy);
        }
    }
    *(Gfx **)list = cmd;
}
#else
INCLUDE_ASM("span_1000", func_800F41C0);
#endif

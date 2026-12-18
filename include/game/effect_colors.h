#ifndef GAME_EFFECT_COLORS_H
#define GAME_EFFECT_COLORS_H

#include "game/offset_effect.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"

static inline void effectBlendColors(EffectProfile *profile, f32 phase, s32 reverse,
                              s32 countdown, u32 *commands) {
    u8 prim[4], env[4];
    void **colors = D_80139048;

    colorLerpRgba(env, colors[reverse ? profile->envEnd : profile->envStart],
                  colors[reverse ? profile->envStart : profile->envEnd], phase);
    colorLerpRgba(prim, colors[reverse ? profile->primEnd : profile->primStart],
                  colors[reverse ? profile->primStart : profile->primEnd], phase);
    if (countdown) {
        prim[3] = (30 - countdown * prim[3]) / 30;
        env[3] = (30 - countdown * env[3]) / 30;
    }
    commands[0] = 0xFA000000;
    commands[1] = ((u32)prim[0] << 24) | ((u32)prim[1] << 16) | ((u32)prim[2] << 8) | prim[3];
    commands[2] = 0xFB000000;
    commands[3] = ((u32)env[0] << 24) | ((u32)env[1] << 16) | ((u32)env[2] << 8) | env[3];
}

#endif

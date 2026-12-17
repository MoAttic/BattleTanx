#include "include_asm.h"

#include "game/sys_80076000.h"
void func_80094060(ViewCone *cone, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6) {
    cone->disabled = 0;
    cone->m00 = arg3;
    cone->offsetZ = (f32) -arg1;
    cone->m01 = arg4;
    cone->mode = arg6;
    cone->offsetX = (f32) -arg2;
    cone->m10 = (f32) (arg3 * arg5);
    cone->m11 = (f32) (arg4 * arg5);
}

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct Record800940ACA {
    f32 value00;
    f32 value04;
    f32 value08;
    f32 value0C;
    f32 value10;
    f32 value14;
    u8 value18;
} Record800940ACA;

s32 func_800940AC(f32 arg0, f32 arg1, void *arg2) {
    Record800940ACA *arg2Record = arg2;
    f32 temp_f0;
    f32 temp_f6;
    f32 temp_f8;
    f32 var_f0;
    s32 var_v0;

    if (arg2Record->value18 != 0) {
        return 0;
    }
    temp_f8 = arg1 + arg2Record->value14;
    temp_f0 = arg0 + arg2Record->value10;
    temp_f6 = (arg2Record->value00 * temp_f8) + (arg2Record->value04 * temp_f0);
    var_f0 = (arg2Record->value08 * temp_f0) - (arg2Record->value0C * temp_f8);
    if (!(temp_f6 <= 0.0f)) {
        if (!(var_f0 > 0.0f)) {
            var_f0 = -var_f0;
        }
        var_v0 = 0;
        if (temp_f6 <= var_f0) {
            goto block_7;
        }
    } else {
block_7:
        var_v0 = 1;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800940AC);
#endif

#include "game/sys_80076000.h"
s32 func_8009412C(f32 x, f32 z, ViewCone *probe)
{
    f32 adjustedZ;
    f32 adjustedX;
    f32 forwardDistance;
    f32 sideDistance;

    if (probe->disabled != 0) {
        return 0;
    }
    adjustedZ = z + probe->offsetX;
    adjustedX = x + probe->offsetZ;
    forwardDistance = probe->m00 * adjustedZ + probe->m01 * adjustedX;
    sideDistance = probe->m10 * adjustedX - probe->m11 * adjustedZ;
    if (forwardDistance <= 0.0f) {
        return sideDistance > 0.0f ? 1 : 2;
    }
    if (sideDistance > 0.0f) {
        if (sideDistance < forwardDistance) {
            return 0;
        }
    } else if (-sideDistance < forwardDistance) {
        return 0;
    }
    return sideDistance > 0.0f ? 1 : 2;
}

#include "shared/bt_span_1000_code_80091a60.h"
#include <ultra64.h>
#include "game/sys_80076000.h"

s32 func_800941E0(f32 x, f32 y, f32 r, SceneView *c) {
    f32 dx;
    f32 dy;
    f32 a;
    f32 b;
    if (c->disableCulling != 0) {
        return 0;
    }
    dy = y + c->offsetZ;
    dx = x + c->offsetX;
    a = c->forwardZ * dy + c->forwardX * dx;
    b = c->sideX * dx - c->sideZ * dy;
    if (a <= 0.0f) {
        return 1;
    }
    if (b > 0.0f) {
        if (b - r * D_80072020 < a) {
            return 0;
        }
    } else {
        if (-b - r * D_80072028 < a) {
            return 0;
        }
    }
    return 1;
}

#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_80114520.h"

void perspectiveBuildPacked(s32 arg0, u16 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    struct {
        s32 sp28;
        u8 reserved2C[0x3C];
    } local;

    perspectiveBuildMatrix(&local.sp28, arg1, arg2, arg3, arg4, arg5, arg6);
    matrixPackFixed(&local.sp28, arg0);
}

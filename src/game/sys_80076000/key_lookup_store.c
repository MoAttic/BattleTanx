#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void keyLookupThenStore(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 key)
{
    s32 value0;
    s32 value1;
    s32 value2;
    s32 value3;
    if (sceneClipEdgeToView(arg0, arg1, arg2, arg3, key, &value0, &value1, &value2, &value3) != 0) {
        depthSamplesWriteRect(value0, value1, value2, value3, arg4, arg5, key);
    }
}


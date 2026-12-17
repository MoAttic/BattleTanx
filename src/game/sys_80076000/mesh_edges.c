#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_navigation_mesh.h"
#include "include_asm.h"
#include "shared/bt_span_1000_code_80091a60.h"
#include "shared/bt_span_1000_code_800e0b00.h"
#include <ultra64.h>


#ifdef NON_MATCHING
typedef struct Record800E1710A {
    f32 value00;
    f32 value04;
} Record800E1710A;

void func_800E1710(void *arg0, void *arg1, f32 arg2, void *arg3) {
    Record800E1710A *arg0Record = arg0;
    Record800E1710A *arg1Record = arg1;
    Record800E1710A *arg3Record = arg3;
    f32 sp0;
    f32 sp4;
    f32 sp8;
    f32 spC;
    f32 var_f0;
    f32 var_f2;
    f32 var_f4;
    f32 var_f4_2;
    f32 var_f6;

    sp4 = arg1Record->value04 - arg0Record->value04;
    sp0 = arg1Record->value00 - arg0Record->value00;
    var_f4 = arg1Record->value04 - arg0Record->value04;
    if (!(var_f4 > 0.0f)) {
        var_f4 = -var_f4;
    }
    spC = var_f4;
    var_f0 = arg1Record->value00 - arg0Record->value00;
    if (!(var_f0 > 0.0f)) {
        var_f0 = -var_f0;
    }
    var_f6 = var_f4;
    sp8 = var_f0;
    if (!(var_f6 > 0.0f)) {
        var_f6 = -var_f6;
    }
    var_f4_2 = var_f0;
    if (!(var_f4_2 > 0.0f)) {
        var_f4_2 = -var_f4_2;
    }
    if (var_f4_2 < var_f6) {
        var_f2 = var_f6 + ((var_f4_2 * D_800744B8) / 8.0f);
    } else {
        var_f2 = var_f4_2 + ((var_f6 * 3.0f) / 8.0f);
    }
    arg3Record->value04 = (f32) ((sp4 * arg2) / var_f2);
    arg3Record->value00 = (f32) ((sp0 * arg2) / var_f2);
}
#else
INCLUDE_ASM("span_1000", func_800E1710);
#endif

#ifdef NON_MATCHING
void func_800E1818(s32 index, u16 *first, u16 *second) {
    s32 corner = (u16)index % 3;
    u16 next = index - corner + (corner + 1) % 3;

    *first = D_80135834->corners[(u16)index].vertex;
    *second = D_80135834->corners[next].vertex;
}
#else
INCLUDE_ASM("span_1000", func_800E1818);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_navigation_mesh.h"




static inline struct PolygonPoint *meshVertex(u16 *index)
{
    if (*index >= D_80135834->vertexCount) {
        return 0;
    }
    if (*index == 0) {
        return 0;
    }
    return &D_80135834->vertices[*index];
}
void func_800E18B0(u16 corner, struct PolygonPoint **start, struct PolygonPoint **end)
{
    u16 first;
    u16 second;
    u16 offset;
    u16 next;

    offset = corner % 3;
    next = (offset + 1) % 3 + (corner - offset);
    first = D_80135834->corners[corner].vertex;
    second = D_80135834->corners[next].vertex;
    *start = meshVertex(&first);
    *end = meshVertex(&second);
}

void meshDisableKind(u8 kind) {
    if (D_80135834) {
        D_80135834->enabled[kind] = 0;
    }
}
u8 meshCellEnabled(u16 cell) {
    return D_80135834->enabled[D_80135834->kinds[cell]];
}
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_800e0b00.h"



              /* size 0x0 */

s32 func_800E1A08(s32 arg0, s32 arg1) {
    return arg0 & arg1 & 0xFF;
}

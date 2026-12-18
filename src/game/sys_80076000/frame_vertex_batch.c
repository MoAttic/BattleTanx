#include "include_asm.h"

#include "shared/bt_gfx.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007eba0.h"

void frameBeginVertexBatch(void)
{
    FrameState *record = frameGetState();
    record->firstVertex = record->vertexCount;
    record->totalVertices = 0;
}

void frameEmitVertexLoadMain(void) {
    FrameState *frame = frameGetState();
    Gfx *command;
    FrameVertex *vertices;
    s32 count, first;

    if (!frame->overflow) {
        command = frame->main++;
        count = frame->totalVertices;
        first = frame->firstVertex;
        vertices = frame->vertices;
        command->words.w0 = 0x04000000 | (((count << 10) | (count * 16 - 1)) & 0xFFFF);
        command->words.w1 = (u32)&vertices[first] - 0x80000000;
    }
}

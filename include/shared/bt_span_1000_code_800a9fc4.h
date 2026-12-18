#ifndef SHARED_BT_SPAN_1000_CODE_800A9FC4_H
#define SHARED_BT_SPAN_1000_CODE_800A9FC4_H
#include <ultra64.h>
#include "shared/bt_gfx.h"




/* Texture metadata and command buffers shared by the table loaders. */
typedef struct FrameTexture TextureInfo;
typedef struct TextureTable {
    TextureInfo *info;
    void *images;
} TextureTable;
typedef FrameState RenderFrame;
void *tableLookupClamped(u32 table, u16 index);
TextureInfo *textureTableGetInfo(s32 table);
void *textureTableLookupStub(u32 table, u16 index);



extern void noopStub800ABFA0(void);











extern void frameEmitTriangleOverlay(s32 arg0, s32 arg1, s32 arg2);


extern void frameEmitTriangleMain(s32 arg0, s32 arg1, s32 arg2);


extern void noopStub800AB200(void);









#endif

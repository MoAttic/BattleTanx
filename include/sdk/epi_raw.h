#ifndef SDK_EPI_RAW_H
#define SDK_EPI_RAW_H

#include <ultra64.h>

s32 osEPiRawStartDma(OSPiHandle *handle, s32 direction, u32 offset, void *buffer, u32 size);

#endif

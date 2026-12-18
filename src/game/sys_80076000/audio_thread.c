#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"

void audioCreateThread(s32 priority) {
    osCreateMesgQueue((OSMesgQueue *)&D_801B4A28, D_80152A18, 8);
    osCreateMesgQueue((OSMesgQueue *)&D_80152F90, D_801529F0, 8);
    osCreateMesgQueue((OSMesgQueue *)&D_801529D8, D_80152F00, 0x20);
    osCreateThread((OSThread *)&D_80152A38, 4, audioThreadMain, NULL, &D_801529D8, priority);
}

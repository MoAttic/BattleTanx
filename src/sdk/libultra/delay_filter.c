#include <ultra64.h>

#include "sdk/delay_line.h"

typedef struct {
    s16 cutoff, gain;
    s32 reserved;
    s16 taps[16];
    void *state;
    s32 first;
} LowPassFilter;

void *audioLowPassBuildCommands(void *filter, s32 destination, s32 count, void *commands) {
    Acmd *cmd = commands;

    aSetBuffer(cmd++, 0, destination, destination, count * 2);
    aLoadADPCM(cmd++, 32, osVirtualToPhysical(((LowPassFilter *)filter)->taps));
    aPoleFilter(cmd++, ((LowPassFilter *)filter)->first, ((LowPassFilter *)filter)->gain,
                osVirtualToPhysical(((LowPassFilter *)filter)->state));
    ((LowPassFilter *)filter)->first = 0;
    return cmd;
}

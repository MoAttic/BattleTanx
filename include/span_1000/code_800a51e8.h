#include <ultra64.h>
#pragma once
struct PlayerRecord;

s32 gameStateModeIs3To7();
void playerAddKill(struct PlayerRecord *player, s32 threshold);

extern u16 D_802DF34A;


#ifndef SDK_SET_TIMER_H
#define SDK_SET_TIMER_H

#include <PR/os_time.h>

s32 osSetTimer(OsTimer *timer, OSTime delay, OSTime interval, OSMesgQueue *queue, OSMesg msg);

#endif

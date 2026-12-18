#include "include_asm.h"

#include "game/sys_80076000.h"
#include "span_1000/code_80077930.h"
#include <ultra64.h>
static inline AudioFrameInfo *audioMessageFrame(void *received)
{
    AudioDoneMessage *message = received;
    return message->frame;
}
void audioThreadMain(void *arg)
{
    s32 done = 0;
    AudioFrameInfo *previous = 0;
    void *command = 0;
    void *received = 0;

    do {
        osRecvMesg(&D_80152F90, &command, 1);
        switch ((s32)command) {
        case 1:
            if (audioBuildFrameTask(D_801B4A48[(u32)D_80125768 % 3], previous) != 0) {
                osRecvMesg(&D_801B4A28, &received, 1);
                audioCheckFrameLength(audioMessageFrame(received));
                previous = audioMessageFrame(received);
            }
            break;
        case 10:
            previous = 0;
            audioSynthDriverDetach(D_801502F0);
            D_80125764 = 0;
            osStopThread(0);
            break;
        }
    } while (!done);
}


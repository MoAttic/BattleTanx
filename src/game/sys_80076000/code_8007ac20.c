#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void gameStateMachineRun(u16 state) {
    for (;;) {
        switch (state) {
        case 2:
            gameStartStageFromMode(2);
            D_801B4AE0 = D_80327B4C;
            state = 0;
            break;
        case 1:
            D_8012579D = 0;
            state = gameStartStageFromMode(1);
            break;
        case 0:
            state = gameRunScreenStateMachine(0);
            break;
        }
    }
}


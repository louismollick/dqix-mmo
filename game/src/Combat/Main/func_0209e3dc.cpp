#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ResetQuestBattleScript_0209e3dc
extern "C" ARM void ResetQuestBattleScript_0209e3dc(char* script, int battle) {
    *(int*)(script + 0x0) = 0;
    *(int*)(script + 0x4) = battle;
    *(int*)(script + 0x8) = 0;
    *(int*)(script + 0xc) = 0;
    *(int*)(script + 0x64) = -1;
    *(int*)(script + 0x68) = -1;
    *(int*)(script + 0x6c) = -1;
    memset(script + 0x70, 0, 0x10);
    *(int*)(script + 0x90) = -1;
    *(int*)(script + 0x94) = 0;
    *(int*)(script + 0x98) = 0;
    memset(script + 0x9c, 0, 0x400);
    *(int*)(script + 0x49c) = 0;
    memset(script + 0x4a0, 0, 0x400);
    memset(script + 0x10, 0, 0x54);
    *(int*)(script + 0x84) = 0;
    *(int*)(script + 0x88) = 0;
    *(int*)(script + 0x8c) = 0;
}

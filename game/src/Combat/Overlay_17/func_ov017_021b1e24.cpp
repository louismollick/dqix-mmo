#include "Resource/GameResources.h"

// Use the game's failed connection path. Leave the session and result
// flags empty and release both the queued task and the waiting menu.
extern "C" void UpdateWirelessTask_ov017_021b1e24(unsigned char* task, void*) {
    task[1] = 1;
    *(int*)((char*)GetGameResources() + 0x4494) = 0;
}

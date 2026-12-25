#include <globaldefs.h>

extern "C" ARM void InitNPC_020404c0(int* npc);

// USA: ResetNPC_02040504
extern "C" ARM void ResetNPC_02040504(int* npc) {
    npc[5] = 0;
    npc[6] = 0;
    npc[7] = 0;
    InitNPC_020404c0(npc);
}

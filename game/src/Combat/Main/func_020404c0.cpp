#include <globaldefs.h>
#include "std_library_functions.h"

// USA: InitNPC_020404c0
extern "C" ARM void InitNPC_020404c0(int* npc) {
    npc[0] = 0;
    npc[1] = rand() % 2000 + 2000;
    npc[3] = 0;
    npc[2] = 0;
    npc[5] = 0;
    npc[6] = 0;
    npc[7] = 0;
    npc[4] = 0;
}

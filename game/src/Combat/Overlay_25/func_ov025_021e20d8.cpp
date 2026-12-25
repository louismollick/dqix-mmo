#include <globaldefs.h>

// USA: InitPathfinder_ov025_021e20d8
extern "C" ARM void InitPathfinder_ov025_021e20d8(void* pathfinder) {
    *(int*)((char*)pathfinder + 0x0) = 0;
    *(int*)((char*)pathfinder + 0x4) = 0;
    *(unsigned char*)((char*)pathfinder + 0x14) = 0;
}

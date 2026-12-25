#include <globaldefs.h>

// USA: SetLoadingSlimeGrowthStep_020ddff4
extern "C" ARM void SetLoadingSlimeGrowthStep_020ddff4(void* slime, int growthStep) {
    *(int*)((char*)slime + 0x20) = growthStep;
}

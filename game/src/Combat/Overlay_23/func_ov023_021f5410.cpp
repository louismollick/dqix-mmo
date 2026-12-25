#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"


struct Struct_ov023_021f5410 {
    char unknown_0_[0xc];
    short loadState_c_;
    char unknown_e_[2];
    int loadTaskId_10_;
    int pAllocator_14_;
};

// USA: ResetExperienceAdjustTableLoad_ov023_021f5410
extern "C" ARM int ResetExperienceAdjustTableLoad_ov023_021f5410(struct Struct_ov023_021f5410* experienceAdjustTable) {
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    if (experienceAdjustTable->loadTaskId_10_ >= 0) {
        ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(experienceAdjustTable->loadTaskId_10_));
        experienceAdjustTable->loadTaskId_10_ = -1;
    }
    experienceAdjustTable->loadState_c_ = 0;
    experienceAdjustTable->pAllocator_14_ = 0;
    return 1;
}

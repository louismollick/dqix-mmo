#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_02040184 {
    char* pName_0_;
    char unknown_4_[0x10];
};
struct Struct_0203f0fc_2 {
    void* isLoaded_0_;
    char unknown_4_[0x14];
    unsigned int animationCount_18_;
    Struct_02040184* pAnimations_1c_;
};

// USA: FindNPCSpriteDataAnimation_02040184
extern "C" ARM int FindNPCSpriteDataAnimation_02040184(Struct_0203f0fc_2* spriteData, const char* animationName) {
    unsigned int i;
    if (spriteData->isLoaded_0_ == NULL)
        return -1;
    for (i = 0; i < spriteData->animationCount_18_; i++) {
        if (strcmp(animationName, spriteData->pAnimations_1c_[i].pName_0_) == 0)
            return i;
    }
    return -1;
}

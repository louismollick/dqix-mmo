#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

struct Struct_ov000_0216fd38 {
    int loadTaskId_0_;
    unsigned char unknown_4_[0xa0 - 0x4];
    unsigned char isLoaded_a0_;
};

// USA: IsStringFileLoaded_ov000_0216fd38
extern "C" ARM int IsStringFileLoaded_ov000_0216fd38(struct Struct_ov000_0216fd38* actionMessages) {
    if (actionMessages->isLoaded_a0_) return 1;
    if (actionMessages->loadTaskId_0_ < 0) return 0;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (backgroundLoader->GetTaskStatus(actionMessages->loadTaskId_0_) == 0) {
        return 0;
    }
    actionMessages->isLoaded_a0_ = 1;
    return 1;
}

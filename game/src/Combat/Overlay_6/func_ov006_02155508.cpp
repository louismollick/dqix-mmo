#include <globaldefs.h>

#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif
#include "Filesystem/BackgroundLoader.h"

struct Struct_ov006_02155508 {
    unsigned char unknown_0_[LOW_REGION(0x34, 0x1b4)];
    unsigned int shownRecipe_1b4_;
    unsigned int requestedRecipe_1b8_;
    unsigned char unknown_1bc_[0x1c0 - 0x1bc];
    unsigned int recipeState_1c0_;
    unsigned char unknown_1c4_[0xad4 - 0x1c4];
    int loadTaskId_ad4_;
    int backgroundLoadTaskId_ad8_;
    unsigned char unknown_adc_[0xade - 0xadc];
    unsigned char itemInfoLoadStep_ade_;
    unsigned char backgroundLoadStep_adf_;
    unsigned char unknown_ae0_[0xae2 - 0xae0];
    unsigned short flags_ae2_;
};

// USA: CancelItemInfoLoads_ov006_02155508
extern "C" ARM void CancelItemInfoLoads_ov006_02155508(Struct_ov006_02155508* krakPotMainScreen) {
    if (krakPotMainScreen->flags_ae2_ & 1)
        return;

    BackgroundLoader* loader = BackgroundLoader::GetInstance();

    if (krakPotMainScreen->loadTaskId_ad4_ >= 0) {
        loader->RemoveTask(krakPotMainScreen->loadTaskId_ad4_);
        krakPotMainScreen->loadTaskId_ad4_ = -1;
    }
    krakPotMainScreen->loadTaskId_ad4_ = -1;

    krakPotMainScreen->itemInfoLoadStep_ade_ = 0;
    krakPotMainScreen->flags_ae2_ &= ~2;

    if (krakPotMainScreen->backgroundLoadTaskId_ad8_ >= 0) {
        loader->RemoveTask(krakPotMainScreen->backgroundLoadTaskId_ad8_);
        krakPotMainScreen->backgroundLoadTaskId_ad8_ = -1;
    }
    krakPotMainScreen->backgroundLoadTaskId_ad8_ = -1;

    krakPotMainScreen->backgroundLoadStep_adf_ = 0;
    krakPotMainScreen->shownRecipe_1b4_ = 0;
    krakPotMainScreen->requestedRecipe_1b8_ = 0;
    krakPotMainScreen->recipeState_1c0_ = 0;

    krakPotMainScreen->flags_ae2_ = (krakPotMainScreen->flags_ae2_ | 1) & ~4;
}

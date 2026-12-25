#include <globaldefs.h>

struct Struct_020dafd4 {
    char unknown_0_[0x50];
    unsigned char isShown_50_;
    unsigned char isDisplayed_51_;
    unsigned char isFadeWaitSkipped_52_;
    unsigned char isScreenBlanked_53_;
    char unknown_54_[0x64 - 0x54];
    unsigned char isOBJLayerAlreadyShown_64_;
    char unknown_65_[0x68 - 0x65];
    short showDelay_68_;
    short brightness_6a_;
};

// USA: ResetLoadingIndicatorState_020db0c4
extern "C" ARM void ResetLoadingIndicatorState_020db0c4(struct Struct_020dafd4* indicator) {
    indicator->showDelay_68_ = -1;
    indicator->brightness_6a_ = 0;
    indicator->isShown_50_ = 0;
    indicator->isFadeWaitSkipped_52_ = 0;
    indicator->isScreenBlanked_53_ = 1;
    indicator->isDisplayed_51_ = 0;
    indicator->isOBJLayerAlreadyShown_64_ = 0;
}

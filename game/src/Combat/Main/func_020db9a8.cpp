#include <globaldefs.h>

struct Struct_020db264 {
    unsigned char unknown_0_[0x54];
    unsigned char isMainScreenForced_54_;
};

// USA: GetLoadingIndicatorScreen_020db9a8
extern "C" ARM int GetLoadingIndicatorScreen_020db9a8(struct Struct_020db264* indicator) {
    if (indicator->isMainScreenForced_54_ == 0) {
        return (*(unsigned short*)0x4000304 & 0x8000) >> 15;
    }
    return 0;
}

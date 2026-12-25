#include <globaldefs.h>

struct Struct_02000c9c_14 {
    char unknown_0_[0x63D6];
    unsigned char unknown_63d6_;
};

// USA: ClearRequestedMovie_020115c0
extern "C" ARM void ClearRequestedMovie_020115c0(struct Struct_02000c9c_14* gameState) {
    gameState->unknown_63d6_ = 0;
}

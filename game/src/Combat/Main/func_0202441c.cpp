#include <globaldefs.h>

#if defined(jpn)
enum { Enum_0202441c_2492 = 0x910 };
#else
enum { Enum_0202441c_2492 = 0x9bc };
#endif
#include "GameState/GameState.h"


struct Struct_0202441c {
    char unknown_0_[Enum_0202441c_2492];
    unsigned int blinkTimer_9bc_;
    unsigned char isBlinkPhase_9c0_;
};

// USA: UpdateMinimapBlink_0202441c
extern "C" ARM void UpdateMinimapBlink_0202441c(struct Struct_0202441c* subScreenDisplay) {
    subScreenDisplay->blinkTimer_9bc_ += ((GameState*)(GameState::GetInstance()))->GetTrueDeltaTime();
    if (subScreenDisplay->blinkTimer_9bc_ >= 0x4b0) {
        subScreenDisplay->isBlinkPhase_9c0_ = 0;
        subScreenDisplay->blinkTimer_9bc_ = 0;
        return;
    }
    if (subScreenDisplay->blinkTimer_9bc_ >= 0x1f4) {
        subScreenDisplay->isBlinkPhase_9c0_ = 1;
    }
}

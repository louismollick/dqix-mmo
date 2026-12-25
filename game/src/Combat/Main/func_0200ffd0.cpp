#include <globaldefs.h>

struct Struct_0200ffd0 {
    char unknown_0_[0x330];
    void* pStarflight_330_;
};

// USA: GetStarflight_0200ffd0
extern "C" ARM void* GetStarflight_0200ffd0(struct Struct_0200ffd0* gameState) {
    return gameState->pStarflight_330_ ? gameState->pStarflight_330_ : 0;
}

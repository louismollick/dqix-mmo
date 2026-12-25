#include <globaldefs.h>

struct Struct_0200ffc0 {
    char unknown_0_[0x32c];
    void* pShip_32c_;
};

// USA: GetShip_0200ffc0
extern "C" ARM void* GetShip_0200ffc0(struct Struct_0200ffc0* gameState) {
    return gameState->pShip_32c_ ? gameState->pShip_32c_ : 0;
}

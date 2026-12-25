#include <globaldefs.h>

struct Struct_02011544 {
    char unknown_0_[0x5CCC];
    signed int isErrorScreenRequested_5ccc_0_ : 1;
};

// USA: RequestErrorScreen_02011544
extern "C" ARM void RequestErrorScreen_02011544(struct Struct_02011544* gameState) {
    gameState->isErrorScreenRequested_5ccc_0_ = 1;
}

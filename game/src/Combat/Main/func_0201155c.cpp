#include <globaldefs.h>

struct Struct_02000c9c_11 {
    char unknown_0_[0x5CCC];
    signed int isErrorScreenRequested_5ccc_0_ : 1;
};

// USA: ClearErrorScreenRequest_0201155c
extern "C" ARM void ClearErrorScreenRequest_0201155c(struct Struct_02000c9c_11* gameState) {
    gameState->isErrorScreenRequested_5ccc_0_ = 0;
}

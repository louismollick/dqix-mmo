#include <globaldefs.h>

// USA: SetDisplayWindowScreen_020e2d4c
extern "C" ARM void SetDisplayWindowScreen_020e2d4c(unsigned char* displayWindow, unsigned char isSubScreen) {
    displayWindow[1] = isSubScreen;
}

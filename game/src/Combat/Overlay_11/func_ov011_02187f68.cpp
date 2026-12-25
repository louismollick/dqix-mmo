#include <globaldefs.h>

extern "C" void SetMainScreenOnTop_ov011_02187f4c(int isOnTop);

// USA: func_ov011_02187f68
extern "C" ARM int func_ov011_02187f68(void) {
    SetMainScreenOnTop_ov011_02187f4c(0);
    return 1;
}

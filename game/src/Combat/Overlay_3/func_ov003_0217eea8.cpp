#define R(j,u) (u)
#include <globaldefs.h>

// USA: SetMainScreenOnTop_ov003_0217eea8
extern "C" ARM int SetMainScreenOnTop_ov003_0217eea8(int isOnTop) {
    volatile unsigned short* powerControlRegister = (volatile unsigned short*)0x4000304;
    int newValue = (*powerControlRegister & ~0x8000) | (isOnTop << 15);
    *powerControlRegister = newValue;
    return newValue;
}

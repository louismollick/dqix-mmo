#include <globaldefs.h>

// USA: SetMainScreenOnTop_ov017_021b1ca8
extern "C" ARM int SetMainScreenOnTop_ov017_021b1ca8(int isOnTop) {
    volatile unsigned short* powerControlRegister = (volatile unsigned short*)0x4000304;
    int newValue = (*powerControlRegister & ~0x8000) | (isOnTop << 15);
    *powerControlRegister = newValue;
    return newValue;
}

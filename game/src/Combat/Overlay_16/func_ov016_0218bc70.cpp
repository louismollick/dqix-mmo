#include <globaldefs.h>

// USA: SetMainScreenOnTop_ov016_0218bc70
extern "C" ARM int SetMainScreenOnTop_ov016_0218bc70(int isOnTop) {
    volatile unsigned short* powerControlRegister = (volatile unsigned short*)0x4000304;
    int newValue = (*powerControlRegister & ~0x8000) | (isOnTop << 15);
    *powerControlRegister = newValue;
    return newValue;
}

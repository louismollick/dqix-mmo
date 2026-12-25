#include <globaldefs.h>

// USA: SetMainScreenOnTop_ov001_0215b598
extern "C" ARM void SetMainScreenOnTop_ov001_0215b598(int isOnTop) {
	volatile unsigned short* powerControlRegister = (volatile unsigned short*)0x4000304;
	*powerControlRegister = (*powerControlRegister & ~0x8000) | (isOnTop << 15);
}

#include <globaldefs.h>

// USA: ComputeCurrentKeys_ov016_0218ca70
extern "C" ARM unsigned short ComputeCurrentKeys_ov016_0218ca70(void) {
	unsigned short keyInput = *(volatile unsigned short*)0x4000130;
	unsigned short extraKeyInput = *(volatile unsigned short*)0x27fffa8;
	return (unsigned short)(((keyInput | extraKeyInput) ^ 0x2fff) & 0x2fff);
}

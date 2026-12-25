#include <globaldefs.h>

// USA: func_ov017_0219a644
extern "C" ARM void func_ov017_0219a644(void* arg0, int) {
	unsigned char var0;
	for (var0 = 0; var0 < 4; var0++) {
		*(short*)((char*)arg0 + var0 * 0xe0 +
        0x3db6
        ) = 0;
	}
}

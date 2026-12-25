#include <globaldefs.h>

#define FIELD_OFFSET 0x320

// USA: func_ov017_02195540
extern "C" ARM void func_ov017_02195540(unsigned char* arg0) {
	arg0 += 0x4000;
	*(int*)(arg0 + FIELD_OFFSET) = 0;
}

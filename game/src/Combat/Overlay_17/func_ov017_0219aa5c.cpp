#include <globaldefs.h>

#define FIELD_OFFSET 0x658

// USA: func_ov017_0219aa5c
extern "C" ARM void func_ov017_0219aa5c(unsigned char* arg0) {
	arg0 += 0x3000;
	arg0[FIELD_OFFSET] = 0;
}

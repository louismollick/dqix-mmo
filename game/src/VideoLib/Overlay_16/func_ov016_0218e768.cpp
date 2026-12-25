#include <globaldefs.h>

extern "C" int func_ov016_0218f340(void* arg0, void* arg1);

// USA: func_ov016_0218e768
extern "C" ARM int func_ov016_0218e768(void* arg0, void* arg1) {
	if (arg0 == NULL) return 0;
	return func_ov016_0218f340(arg0, arg1) == 1;
}

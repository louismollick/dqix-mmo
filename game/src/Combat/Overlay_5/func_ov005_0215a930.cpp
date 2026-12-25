#define R(j,u) (u)
#include <globaldefs.h>

extern unsigned char data_ov005_0215cd20;

// USA: func_ov005_0215a930
extern "C" ARM unsigned char func_ov005_0215a930(void *arg0, int arg1) {
	if ((unsigned int)arg1 >= 8) return 0;
	return (&data_ov005_0215cd20)[arg1];
}

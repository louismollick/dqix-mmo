#if defined(jpn)
#define R(j,u) (j)
#define func_ov008_021889f8 func_ov008_0218973c
#define data_ov005_0215cd20 data_ov005_0215e100
#define data_ov014_021894b8 data_ov014_0218a2f8
#define data_ov015_02193cfc data_ov015_0219482c
#define data_ov015_02194078 data_ov015_02194bb8
#define func_ov008_02188730 func_ov008_02189444
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

extern unsigned char data_ov005_0215cd20;

// USA: func_ov005_0215a930
extern "C" ARM unsigned char func_ov005_0215a930(void *arg0, int arg1) {
	if ((unsigned int)arg1 >= 8) return 0;
	return (&data_ov005_0215cd20)[arg1];
}

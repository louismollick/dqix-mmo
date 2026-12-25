#include <globaldefs.h>

// USA: func_02083bc0
extern "C" ARM int func_02083bc0(unsigned char* arg0, int arg1) {
    enum { Enum_02083bc0_2320 = 0x910 };
    unsigned char* var0 = arg0 + Enum_02083bc0_2320;
    return var0[arg1 / 8] & (1 << (arg1 % 8));
}

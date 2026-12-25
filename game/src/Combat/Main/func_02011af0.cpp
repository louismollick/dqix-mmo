#include <globaldefs.h>

// USA: func_02011af0
extern "C" ARM void func_02011af0(void* arg0) {
    unsigned char* var0 = (unsigned char*)arg0;
    int var1 = ((var0 + 0x6000)[0x3dc] & 0x10) != 0;
    (var0 + 0x6000)[0x3dc] = 0;
    if (var1) {
        (var0 + 0x6000)[0x3dc] |= 0x10;
    }
}

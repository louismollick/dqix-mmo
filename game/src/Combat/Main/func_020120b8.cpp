#include <globaldefs.h>

// USA: func_020120b8
extern "C" ARM int* func_020120b8(char* arg0, int arg1) {
    int* var0 = (int*)(arg0 + 0x5cdc);
    int* var1 = &var0[arg1];
    if (((unsigned int)*var1 >> 31) == 0) {
        var1 = 0;
    }
    return var1;
}

#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void __clear(void* arg0, int arg1);
extern "C" int func_020420e8(void* arg0, void* arg1);
extern char gDecimalFormat_020f0046;

// USA: func_02042658
extern "C" ARM int func_02042658(void* arg0, int arg1) {
    char var0[0x20];
    __clear(var0, 0x20);
    if (arg1 < 0) arg1 = -arg1;
    sprintf(var0, &gDecimalFormat_020f0046, arg1);
    return func_020420e8(var0, arg0);
}

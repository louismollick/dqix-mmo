#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void __clear(void*, int);
extern "C" int func_020420e8(char*, int);
struct Struct_0208d42c;
extern "C" void func_0204f41c(Struct_0208d42c*, short, short, char*, int, unsigned char, short*, short*, int);
extern char gTwoDigitFormat_020f120d, gFourDigitFormat_020f1212, gDecimalFormat_020f1217;

// USA: func_0208d42c
extern "C" ARM void func_0208d42c(void*, Struct_0208d42c* arg1, short arg2, short arg3, int arg4, unsigned char arg5, unsigned char arg6, unsigned char arg7, unsigned char arg8) {
    if (arg1) {
        char var0[8];
        short var1, var2;
        short var3 = 0;
        __clear(var0, 8);
        if (arg8) {
            if (arg6 == 2) sprintf(var0, &gTwoDigitFormat_020f120d, arg4);
            else sprintf(var0, &gFourDigitFormat_020f1212, arg4);
        } else sprintf(var0, &gDecimalFormat_020f1217, arg4);
        if (arg7) var3 = -func_020420e8(var0, 0);
        func_0204f41c(arg1, arg2 + var3, arg3, var0, 8, arg5, &var1, &var2, 0);
    }
}

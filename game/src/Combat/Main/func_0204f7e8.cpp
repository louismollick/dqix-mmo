#include <globaldefs.h>

#pragma opt_common_subs off

extern "C" void* __clear(void* arg0, int arg1);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" int GetFontForFontSize_02042190(int fontSize);
extern "C" int func_020420e8(char* arg0, int arg1);
extern "C" void func_0204f41c(int arg0, short arg1, short arg2, char* arg3, int arg4, int arg5, void* arg6, void* arg7, int arg8);
extern char gZeroPaddedDecimalFormatFormat_020f02f5;
extern char data_020f02fc;
extern char gDecimalFormat_020f0300;

// USA: func_0204f7e8
extern "C" ARM void func_0204f7e8(int arg0, short arg1, short arg2, int arg3,
                                  unsigned char arg4, unsigned char arg5, void* arg6, void* arg7,
                                  unsigned char arg8, unsigned char arg9,
                                  unsigned char arg10, unsigned char arg11) {
    int var5 = arg3;
    do {
        var5 = var5 / 10;
    } while (var5 != 0);

    char var6[0x40];
    __clear(var6, 0x40);
    if (arg11) {
        char var7[8];
        __clear(var7, 8);
        sprintf(var7, &gZeroPaddedDecimalFormatFormat_020f02f5, arg9);
        sprintf(var6, var7, arg3);
    } else if (arg10 && arg3 > 0) {
        sprintf(var6, &data_020f02fc, arg3);
    } else {
        sprintf(var6, &gDecimalFormat_020f0300, arg3);
    }

    int var8 = GetFontForFontSize_02042190(arg4);
    if (arg8) {
        arg1 = arg1 - func_020420e8(var6, var8);
    }
    func_0204f41c(arg0, arg1, arg2, var6, arg4, arg5, arg6, arg7, var8);
}

#include <globaldefs.h>

typedef char* Type_02001bdc;

extern "C" int FormatArgumentListToBuffer_02003c80(char* buffer, int bufferSize, const char* format, Type_02001bdc formatArgs);
extern "C" void func_0202ad4c(int arg0, int arg1, int arg2, char* arg3);

// USA: func_0202ad98
extern "C" ARM void func_0202ad98(int arg0, int arg1, int arg2, const char* arg3, ...) {
    char var0[0x21];
    __builtin_va_list args;
    __builtin_va_start(args, arg3);
    FormatArgumentListToBuffer_02003c80(var0, 0x21, arg3, (char*)args);
    func_0202ad4c(arg0, arg1, arg2, var0);
}

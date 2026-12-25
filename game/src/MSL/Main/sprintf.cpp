#include <globaldefs.h>

extern "C" int FormatArgumentListToBuffer_02003c80(char* buffer, int bufferSize, const char* format, void* formatArgs);

// KEEP-NAME: the ROM symbol is the C library name, not a func_ tag.
// USA: func_02003ce8
extern "C" ARM int sprintf(char* arg0, const char* arg1, ...) {
    __builtin_va_list args;
    __builtin_va_start(args, arg1);
    return FormatArgumentListToBuffer_02003c80(arg0, -1, arg1, args);
}

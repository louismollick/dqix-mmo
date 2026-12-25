#include <globaldefs.h>
#include "std_library_functions.h"

extern const char gBinExtension_020f2e20[];
extern const char gNatExtension_020f2e25[];

// USA: func_020e55c0
extern "C" ARM int func_020e55c0(char* arg0, const char* arg1, int number) {
    if (!arg0 || !arg1) return 0;
    sprintf(arg0, arg1, number);
    char* var0 = strstr(arg0, gBinExtension_020f2e20);
    if (var0) strcpy(var0, gNatExtension_020f2e25);
    return 1;
}

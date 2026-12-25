#include <globaldefs.h>
#include "std_library_functions.h"


extern "C" int func_020d2ff0(const char* string);

// USA: func_ov000_0217aa08
extern "C" ARM void func_ov000_0217aa08(char* arg0, char* arg1) {
    if (arg0 == NULL || arg1 == NULL) return;
    if (arg0[0] == 0) return;
    sprintf(arg1, arg0);
    int var0 = func_020d2ff0(arg1);
    if (var0 <= 0) return;
    if (arg1[var0 - 1] < 'A') return;
    if (arg1[var0 - 1] > 'Q') return;
    arg1[var0 - 1] = 0;
    if (arg1[var0 - 2] == ' ') arg1[var0 - 2] = 0;
}

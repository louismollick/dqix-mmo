#include <globaldefs.h>

extern "C" int EndsInGermanSibilant_020680cc(int);

// USA: func_02068dec
extern "C" ARM int func_02068dec(int arg0, void* arg1) {
    int* var0 = *(int**)((char*)arg1 + 0x10);
    if (var0 != NULL) {
        return EndsInGermanSibilant_020680cc(*var0) == 0;
    }
    return 0;
}

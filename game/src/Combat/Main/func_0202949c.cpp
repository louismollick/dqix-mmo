#include <globaldefs.h>
#include "std_library_functions.h"

// USA: InitTextMenuEntry_0202949c
extern "C" ARM void InitTextMenuEntry_0202949c(char* entry) {
    *(char*)(entry + 0x4) = 0;
    memset(entry + 0x4, 0, 0x30);
    *(int*)(entry + 0x0) = 0;
    *(int*)(entry + 0x34) = 0;
    *(int*)(entry + 0x38) = 0;
}

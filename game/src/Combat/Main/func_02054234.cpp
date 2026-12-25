#include <globaldefs.h>

enum { Enum_02054234_396 = 0x18c };

// USA: func_02054234
extern "C" ARM void func_02054234(void* arg0) {
    unsigned int* var0 = (unsigned int*)((char*)arg0 + Enum_02054234_396);
    *var0 = (*var0 & ~0x80) | 0x100;
}

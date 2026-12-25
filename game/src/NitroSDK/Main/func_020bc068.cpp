#include <globaldefs.h>

extern "C" void* func_020bc594(void* arg0, int arg1);

// USA: func_020bc068
extern "C" ARM void* func_020bc068(void* arg0, int arg1) {
    return func_020bc594(*(void**)arg0, arg1);
}

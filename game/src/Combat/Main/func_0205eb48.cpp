#include <globaldefs.h>

extern "C" void StopSound_0203acc8(void* manager, void* handle, int fadeDuration);

// USA: func_0205eb48
extern "C" ARM void func_0205eb48(void* arg0, void* arg1, int arg2) {
    StopSound_0203acc8(arg0, arg1, arg2);
}

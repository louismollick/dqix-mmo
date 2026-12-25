#include <globaldefs.h>
extern "C" void func_02028cfc(void*);

extern "C" void ResetActiveZones_020287b4(void* zones);
extern "C" void DestroyArrayElements_0200ef44(void* elements, int elementCount, int elementSize, void* destructor);

// USA: func_02028d2c
extern "C" ARM void* func_02028d2c(void* arg0) {
    ResetActiveZones_020287b4(arg0);
#if defined(jpn)
    DestroyArrayElements_0200ef44(arg0, 4, 0x314, (void*)func_02028cfc);
#else
    DestroyArrayElements_0200ef44(arg0, 4, 0x318, (void*)func_02028cfc);
#endif
    return arg0;
}

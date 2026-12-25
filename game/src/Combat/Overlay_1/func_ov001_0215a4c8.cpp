#include <globaldefs.h>

extern "C" void* AppendActorAlphaRadiusCommand_ov001_0215a054(void*);

// USA: func_ov001_0215a4c8
extern "C" ARM void* func_ov001_0215a4c8(void* arg0, int arg1) {
    void* var0 = AppendActorAlphaRadiusCommand_ov001_0215a054(arg0);
    if (var0 != NULL) {
        *(int*)var0 = 0x12;
        *(int*)((char*)var0 + 0x10) = arg1;
    }
    return var0;
}

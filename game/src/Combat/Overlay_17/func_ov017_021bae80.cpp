#include <globaldefs.h>

extern "C" void DrawInnWindows_ov003_0215ca1c(void*);

// USA: func_ov017_021bae80
extern "C" ARM void func_ov017_021bae80(void* arg0) {
    void* var0 = *(void**)((char*)arg0 + 0x20);
    if (var0) DrawInnWindows_ov003_0215ca1c(var0);
}

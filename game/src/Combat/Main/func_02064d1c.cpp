#include <globaldefs.h>

extern "C" void func_0205facc(void*);
extern "C" void ResetFlagManager_0206ddb8(void*);

// USA: func_02064d1c
extern "C" ARM void* func_02064d1c(void* arg0) {
    ResetFlagManager_0206ddb8(arg0);
    func_0205facc(arg0);
    return arg0;
}

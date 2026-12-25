#include <globaldefs.h>

// USA: RequestGameLoopExit_ov017_0218d258
extern "C" ARM void RequestGameLoopExit_ov017_0218d258(void* gameResources) {
    #if defined(jpn)
    *(int*)((char*)gameResources + 0x4104) = 1;
#else
    *(int*)((char*)gameResources + 0x4324) = 1;
#endif
}

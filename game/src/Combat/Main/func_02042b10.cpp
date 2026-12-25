#include <globaldefs.h>

// USA: SetMessageWindowFrameRect_02042b10
extern "C" ARM void SetMessageWindowFrameRect_02042b10(void* messageWindow, void* frameRect) {
#if defined(jpn)
    *(void**)((char*)messageWindow + 0x1c44) = frameRect;
#else
    *(void**)((char*)messageWindow + 0x1e20) = frameRect;
#endif
}

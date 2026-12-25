#include <globaldefs.h>

// USA: SetMessageWindowFrameRect_02042b10
extern "C" ARM void SetMessageWindowFrameRect_02042b10(void* messageWindow, void* frameRect) {
    *(void**)((char*)messageWindow + 0x1e20) = frameRect;
}

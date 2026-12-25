#include <globaldefs.h>

enum { Enum_ov025_021dcc64_24576 = 0x6000, Enum_ov025_021dcc64_3659 = 0xe4b };

// USA: GetRedirectStep_ov025_021dcc64
extern "C" ARM unsigned char GetRedirectStep_ov025_021dcc64(void* battleScene) {
    unsigned char* battleSceneBytes = (unsigned char*)battleScene;
    return (battleSceneBytes + Enum_ov025_021dcc64_24576)[Enum_ov025_021dcc64_3659];
}

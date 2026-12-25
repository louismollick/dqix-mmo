// KEEP-NAME
#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
enum { Enum_ov012_0218a574_4977 = 0x1341, Enum_ov012_0218a574_4980 = 0x1344, Enum_ov012_0218a574_2400 = 0x800, Enum_ov012_0218a574_144 = 0x90 };
extern "C" void OpenTextWindow_0205d304(void*, void*, int, int, int, int, int);
#else
enum { Enum_ov012_0218a574_4977 = 0x1371, Enum_ov012_0218a574_4980 = 0x1374, Enum_ov012_0218a574_2400 = 0x960, Enum_ov012_0218a574_172 = 0xac };
extern "C" void OpenTextWindow_0205d304(void*, void*, int, int, int, int, int, int);
#endif

extern "C" void SetNextTextWindow_ov012_021893b4(void*, int, int, int);
extern "C" void BuildProfileOccupationText_ov012_0218a5f0(void*, void*, int);

// USA: func_ov012_0218a574
extern "C" ARM void func_ov012_0218a574(char* arg0) {
    SetNextTextWindow_ov012_021893b4(arg0, *(unsigned char*)(arg0 + Enum_ov012_0218a574_4977), 15, 1);
    memset(*(void**)(arg0 + Enum_ov012_0218a574_4980), 0, Enum_ov012_0218a574_2400);
    BuildProfileOccupationText_ov012_0218a5f0(arg0, *(void**)(arg0 + Enum_ov012_0218a574_4980), 0);
#if defined(jpn)
    OpenTextWindow_0205d304(arg0 + Enum_ov012_0218a574_144, *(void**)(arg0 + Enum_ov012_0218a574_4980), 0, 0, 1, 1, 0);
#else
    OpenTextWindow_0205d304(arg0 + Enum_ov012_0218a574_172, *(void**)(arg0 + Enum_ov012_0218a574_4980), 0, 0, 1, 1, 0, 0);
#endif
}

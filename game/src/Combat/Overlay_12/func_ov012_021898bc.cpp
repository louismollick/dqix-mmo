// KEEP-NAME
#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
enum { Enum_ov012_021898bc_4977 = 0x1341, Enum_ov012_021898bc_4980 = 0x1344, Enum_ov012_021898bc_2400 = 0x800, Enum_ov012_021898bc_144 = 0x90 };
extern "C" void OpenTextWindow_0205d304(void*, void*, int, int, int, int, int);
#else
enum { Enum_ov012_021898bc_4977 = 0x1371, Enum_ov012_021898bc_4980 = 0x1374, Enum_ov012_021898bc_2400 = 0x960, Enum_ov012_021898bc_172 = 0xac };
extern "C" void OpenTextWindow_0205d304(void*, void*, int, int, int, int, int, int);
#endif

extern "C" void SetNextTextWindow_ov012_021893b4(void*, int, int, int);
extern "C" void BuildProfileLocationCategoryWindowText_ov012_02189934(void*, void*, int);

// USA: OpenProfileLocationCategoryWindow_ov012_021898bc
extern "C" ARM void OpenProfileLocationCategoryWindow_ov012_021898bc(char* profileMenu) {
    SetNextTextWindow_ov012_021893b4(profileMenu, *(unsigned char*)(profileMenu + Enum_ov012_021898bc_4977), 20, 1);
    void* textBuffer = *(void**)(profileMenu + Enum_ov012_021898bc_4980);
    memset(textBuffer, 0, Enum_ov012_021898bc_2400);
    BuildProfileLocationCategoryWindowText_ov012_02189934(profileMenu, *(void**)(profileMenu + Enum_ov012_021898bc_4980), 0);
#if defined(jpn)
    OpenTextWindow_0205d304(profileMenu + Enum_ov012_021898bc_144, *(void**)(profileMenu + Enum_ov012_021898bc_4980), 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(profileMenu + Enum_ov012_021898bc_172, *(void**)(profileMenu + Enum_ov012_021898bc_4980), 0, 1, 0, 1, 0, 0);
#endif
}

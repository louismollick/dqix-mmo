#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0215c01c_2400 = 0x800 };
#else
enum { Enum_ov003_0215c01c_2400 = 0x960 };
#endif

#include "std_library_functions.h"

struct TextWindowManager_0205d81c;
extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);

struct TextWindowManager_0205d5d0;
#if defined(jpn)
#endif
extern "C" void BuildChurchServiceMenuText_ov003_0215b6f0(char* church, char* buffer, int hasFrame);
extern "C" void BuildChurchMemberListText_ov003_0215b964(void* church, void* buffer, int hasFrame);
extern "C" void func_ov003_0215be70(char* arg0, char* arg1, int arg2);

// USA: RebuildChurchWindowText_ov003_0215c01c
extern "C" ARM void RebuildChurchWindowText_ov003_0215c01c(unsigned char* church, int windowId, int hasCursorMark) {
    unsigned char* window = (unsigned char*)FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)(church + 0xf4), windowId);
    if (window == 0) return;

    if (hasCursorMark) window[0xc5] |= 0x40;
    else window[0xc5] &= ~0x40;
    hasCursorMark = 0;

    if (*(unsigned char*)(window + 0xc5) & 2) hasCursorMark = 1;
    memset(*(void**)(church + 0x7c), 0, Enum_ov003_0215c01c_2400);

    switch (windowId) {
    case 1: BuildChurchServiceMenuText_ov003_0215b6f0((char*)church, *(char**)(church + 0x7c), hasCursorMark); break;
    case 2: BuildChurchMemberListText_ov003_0215b964(church, *(void**)(church + 0x7c), hasCursorMark); break;
    case 3: func_ov003_0215be70((char*)church, *(char**)(church + 0x7c), hasCursorMark); break;
    }
#if defined(jpn)
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)(church + 0xf4), windowId, *(int*)(church + 0x7c), 1);
#else
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)(church + 0xf4), windowId, *(int*)(church + 0x7c), 1, 0);
#endif
}

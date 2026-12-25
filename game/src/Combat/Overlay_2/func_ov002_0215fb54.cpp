#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void SetNextTextWindow_ov002_0215be00(void* menu, int windowId, int x, int y);
extern "C" void BuildSetTacticsWindowText_ov002_0215fbd4(char* menu, char* buffer, int hasFrame);
#if defined(jpn)
enum { Enum_ov002_0215fb54_3000 = 0xa80, Enum_ov002_0215fb54_3024 = 0xa98, Enum_ov002_0215fb54_2400 = 0x800, Enum_ov002_0215fb54_3784 = 0xe20, Enum_ov002_0215fb54_17 = 0x12 };
#define FINAL_ARG_0215fb54
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
enum { Enum_ov002_0215fb54_3000 = 0xbb8, Enum_ov002_0215fb54_3024 = 0xbd0, Enum_ov002_0215fb54_2400 = 0x960, Enum_ov002_0215fb54_3784 = 0xec8, Enum_ov002_0215fb54_17 = 0x11 };
#define FINAL_ARG_0215fb54 , 0
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov002_0215fb54 { char unknown_0_[Enum_ov002_0215fb54_3024]; void* pTextBuffer_bd0_; };
struct Struct_ov002_0215fb54_2 { char unknown_0_[Enum_ov002_0215fb54_3000]; int activeWindowId_bb8_; };

// USA: OpenSetTacticsWindow_ov002_0215fb54
extern "C" ARM void OpenSetTacticsWindow_ov002_0215fb54(char* menu) {
    SetNextTextWindow_ov002_0215be00(menu, ((struct Struct_ov002_0215fb54_2*)(menu + 0x1000))->activeWindowId_bb8_ & 0xff, Enum_ov002_0215fb54_17, 1);

    memset(((struct Struct_ov002_0215fb54*)(menu + 0x1000))->pTextBuffer_bd0_, 0, Enum_ov002_0215fb54_2400);
    BuildSetTacticsWindowText_ov002_0215fbd4(menu, (char*)((struct Struct_ov002_0215fb54*)(menu + 0x1000))->pTextBuffer_bd0_, 0);

    OpenTextWindow_0205d304(menu + Enum_ov002_0215fb54_3784, ((struct Struct_ov002_0215fb54*)(menu + 0x1000))->pTextBuffer_bd0_, 0, 1, 0, 1, 0 FINAL_ARG_0215fb54);
}

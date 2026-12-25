#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void SetNextTextWindow_ov002_0215be00(void* menu, int windowId, int x, int y);
extern "C" void BuildAttributesMemberListWindowText_ov002_0215e250(void* menu, void* buffer, int hasFrame);
#if defined(jpn)
#define RG(u, j) (j)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
#define RG(u, j) (u)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov002_0215e1d0 { char unknown_0_[RG(0xbd0, 0xa98)]; void* pTextBuffer_bd0_; };
struct Struct_ov002_0215e1d0_2 { char unknown_0_[RG(0xbb8, 0xa80)]; int activeWindowId_bb8_; };

// USA: OpenAttributesMemberListWindow_ov002_0215e1d0
extern "C" ARM void OpenAttributesMemberListWindow_ov002_0215e1d0(char* menu) {
    SetNextTextWindow_ov002_0215be00(menu, ((struct Struct_ov002_0215e1d0_2*)(menu + 0x1000))->activeWindowId_bb8_ & 0xff, 1, 1);

    memset(((struct Struct_ov002_0215e1d0*)(menu + 0x1000))->pTextBuffer_bd0_, 0, RG(0x960, 0x800));
    BuildAttributesMemberListWindowText_ov002_0215e250(menu, ((struct Struct_ov002_0215e1d0*)(menu + 0x1000))->pTextBuffer_bd0_, 0);

#if defined(jpn)
    OpenTextWindow_0205d304(menu + 0xe20, ((struct Struct_ov002_0215e1d0*)(menu + 0x1000))->pTextBuffer_bd0_, 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_0215e1d0*)(menu + 0x1000))->pTextBuffer_bd0_, 0, 1, 0, 1, 0, 0);
#endif
}

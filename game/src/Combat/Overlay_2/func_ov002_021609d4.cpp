#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void GetMenuWindowRect_ov002_02157030(void* menu, int windowId, short* x, short* y, short* width, short* height);
extern "C" void SetNextTextWindow_ov002_0215be00(void* menu, int windowId, int x, int y);
extern "C" void BuildPartyTrickListWindowText_ov002_02160aa0(void* menu, void* buffer, int hasFrame);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

#if defined(jpn)
struct Struct_ov002_021609d4 { char unknown_0_[0xa98]; void* unknown_a98_; };
struct Struct_ov002_021609d4_2 { char unknown_0_[0xa80]; int unknown_a80_; };
#else
struct Struct_ov002_021609d4 { char unknown_0_[0xbd0]; void* pTextBuffer_bd0_; };
struct Struct_ov002_021609d4_2 { char unknown_0_[0xbb8]; int activeWindowId_bb8_; };
#endif

// USA: OpenPartyTrickListWindow_ov002_021609d4
#if defined(jpn)
struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c*, int, int);
extern "C" void BuildPartyTrickListWindowText_ov002_02160aa0(void* arg0, void* arg1, int arg2);
extern "C" ARM void OpenPartyTrickListWindow_ov002_021609d4(char* menu) {
    short x = 0, y = 0, width = 1, height = 1;
    GetMenuWindowRect_ov002_02157030(menu, 0x24, &x, &y, &width, &height);
    x = x + 0xc;
    SetNextTextWindow_ov002_0215be00(menu, ((struct Struct_ov002_021609d4_2*)(menu + 0x1000))->unknown_a80_ & 0xff, 4, y);

    memset(((struct Struct_ov002_021609d4*)(menu + 0x1000))->unknown_a98_, 0, 0x800);
    BuildPartyTrickListWindowText_ov002_02160aa0(menu, ((struct Struct_ov002_021609d4*)(menu + 0x1000))->unknown_a98_, 0);

    OpenTextWindow_0205d304(menu + 0xe20, ((struct Struct_ov002_021609d4*)(menu + 0x1000))->unknown_a98_, 0, 0, 0, 1, 0);
    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)(menu + 0xe20), 0x22, 0);
    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)(menu + 0xe20), 0x23, 0);
}
#else
extern "C" ARM void OpenPartyTrickListWindow_ov002_021609d4(char* menu) {
    short x = 0, y = 0, width = 1, height = 1;
    GetMenuWindowRect_ov002_02157030(menu, 0x21, &x, &y, &width, &height);
    x = x + 0xc;
    SetNextTextWindow_ov002_0215be00(menu, ((struct Struct_ov002_021609d4_2*)(menu + 0x1000))->activeWindowId_bb8_ & 0xff, 4, y);

    memset(((struct Struct_ov002_021609d4*)(menu + 0x1000))->pTextBuffer_bd0_, 0, 0x960);
    BuildPartyTrickListWindowText_ov002_02160aa0(menu, ((struct Struct_ov002_021609d4*)(menu + 0x1000))->pTextBuffer_bd0_, 0);

    OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_021609d4*)(menu + 0x1000))->pTextBuffer_bd0_, 0, 0, 1, 1, 0, 0);
}
#endif

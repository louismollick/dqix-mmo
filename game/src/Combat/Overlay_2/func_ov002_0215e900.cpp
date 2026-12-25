#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void SetNextTextWindow_ov002_0215be00(void* menu, int windowId, int x, int y);
extern "C" void BuildPartyListWindowText_ov002_0215e9c4(void* menu, void* buffer, int hasFrame);
#if defined(jpn)
#define RG(u, j) (j)
extern "C" void OpenTextWindow_0205d304(void* windowManager, int text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
#define RG(u, j) (u)
extern "C" void OpenTextWindow_0205d304(void* windowManager, int text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif
extern "C" void OpenActionListWindow_ov002_0215eadc(void* menu, int isListOnly);

struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c* windowManager, int windowId, int palette);

struct TextWindowManager_0205dee8 {
    char unknown_0_[0xb0];
    unsigned char cursorWindowId_b0_;
};
extern "C" void SetCursorTextWindow_0205dee8(struct TextWindowManager_0205dee8* windowManager, int windowId);

// USA: OpenPartyListWindow_ov002_0215e900
extern "C" ARM void OpenPartyListWindow_ov002_0215e900(unsigned char* arg0) {
    SetNextTextWindow_ov002_0215be00(arg0, (*(int*)(arg0 + 0x1000 + RG(0xbb8, 0xa80))) & 0xff, 1, 1);

    memset(*(void**)(arg0 + 0x1000 + RG(0xbd0, 0xa98)), 0, RG(0x960, 0x800));

    BuildPartyListWindowText_ov002_0215e9c4(arg0, *(void**)(arg0 + 0x1000 + RG(0xbd0, 0xa98)), 0);

#if defined(jpn)
    OpenTextWindow_0205d304(arg0 + 0xe20, *(int*)(arg0 + 0x1000 + 0xa98), 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(arg0 + 0x2c8 + 0xc00, *(int*)(arg0 + 0x1000 + RG(0xbd0, 0xa98)), 0, 1, 0, 1, 0, 0);
#endif

    OpenActionListWindow_ov002_0215eadc(arg0, 1);

    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)(arg0 + RG(0x2c8 + 0xc00, 0xe20)), RG(0x11, 0x12), 1);

    SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8*)(arg0 + RG(0x2c8 + 0xc00, 0xe20)), RG(0x10, 0x11));

    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)(arg0 + RG(0x2c8 + 0xc00, 0xe20)), RG(0x10, 0x11), 0);
}

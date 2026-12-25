#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void SetNextTextWindow_ov002_0215be00(void* menu, int windowId, int x, int y);
extern "C" void func_ov002_0215d72c(void* arg0, void* arg1, int arg2);
#if defined(jpn)
#define RG(u, j) (j)
extern "C" void OpenTextWindow_0205d304(void* windowManager, int text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
#define RG(u, j) (u)
extern "C" void OpenTextWindow_0205d304(void* windowManager, int text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif
extern "C" void func_ov002_0215ddbc(void* arg0);

struct TextWindowManager_0205dee8 {
    char unknown_0_[0xb0];
    unsigned char cursorWindowId_b0_;
};
extern "C" void SetCursorTextWindow_0205dee8(struct TextWindowManager_0205dee8* windowManager, int windowId);

struct TextWindowManager_0205d81c;
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c* windowManager, int windowId, int palette);

// USA: OpenItemTransferTargetWindow_ov002_0215d654
extern "C" ARM void OpenItemTransferTargetWindow_ov002_0215d654(unsigned char* menu) {
    SetNextTextWindow_ov002_0215be00(menu, (*(int*)(menu + 0x1000 + RG(0xbb8, 0xa80))) & 0xff, RG(4, 6), 1);

    memset(*(void**)(menu + 0x1000 + RG(0xbd0, 0xa98)), 0, RG(0x960, 0x800));

    func_ov002_0215d72c(menu, *(void**)(menu + 0x1000 + RG(0xbd0, 0xa98)), 0);

#if defined(jpn)
    OpenTextWindow_0205d304(menu + 0xe20, *(int*)(menu + 0x1000 + 0xa98), 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(menu + 0x2c8 + 0xc00, *(int*)(menu + 0x1000 + RG(0xbd0, 0xa98)), 0, 1, 0, 1, 0, 0);
#endif

    func_ov002_0215ddbc(menu);

    SetNextTextWindow_ov002_0215be00(menu, (*(int*)(menu + 0x1000 + RG(0xbb8, 0xa80))) & 0xff, 7, 1);

    SetCursorTextWindow_0205dee8((struct TextWindowManager_0205dee8*)(menu + RG(0x2c8 + 0xc00, 0xe20)), (*(int*)(menu + 0x1000 + RG(0xbb8, 0xa80))) & 0xff);

    SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)(menu + RG(0x2c8 + 0xc00, 0xe20)), (*(int*)(menu + 0x1000 + RG(0xbb8, 0xa80))) & 0xff, 0);
}

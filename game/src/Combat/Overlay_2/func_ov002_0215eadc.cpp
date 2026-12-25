#include "std_library_functions.h"
#include <globaldefs.h>

struct Struct_ov002_02155960_2;
struct Struct_ov002_02155960_4;
extern "C" struct Struct_ov002_02155960_4 *FindTextWindow_0205d81c(struct Struct_ov002_02155960_2 *windowManager, int windowId);
struct Struct_ov002_0215624c_11;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);
extern "C" void SetTextWindowPalette_0205deb4(struct Struct_ov002_02155960_2 *windowManager, int windowId, int palette);
extern "C" void OpenActionDescriptionWindow_ov002_0215ee04(char *menu);

extern "C" void OpenMPRequiredWindow_ov002_0215ef60(void *menu);
extern "C" void GetMenuWindowRect_ov002_02157030(void *menu, int windowId, short *x, short *y, short *width, short *height);
extern "C" void SetNextTextWindow_ov002_0215be00(void *menu, int windowId, int x, int y);
extern "C" void BuildActionListWindowText_ov002_0215ec4c(void *menu, void *buffer, int hasFrame);
#if defined(jpn)
#define RG(u, j) (j)
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
#define RG(u, j) (u)
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov002_0215eadc {
    char unknown_0_[RG(0xbd0, 0xa98)];
    void *pTextBuffer_bd0_;
};
struct Struct_ov002_0215eadc_2 {
    char unknown_0_[RG(0xbb8, 0xa80)];
    int activeWindowId_bb8_;
};
struct Struct_ov002_0215eadc_3 {
    char unknown_0_[0x58];
    int pageCount_58_;
};

// USA: OpenActionListWindow_ov002_0215eadc
extern "C" ARM void OpenActionListWindow_ov002_0215eadc(char *menu, int isListOnly) {
    struct Struct_ov002_0215eadc_3 *windowManager = (struct Struct_ov002_0215eadc_3 *) (menu + RG(0x2c8 + 0xc00, 0xe20)) + 1;
    windowManager--;
    int hasPageArrows = 0;
    if (windowManager->pageCount_58_ > 1) hasPageArrows = 1;
    if (isListOnly == 0) {
        OpenActionDescriptionWindow_ov002_0215ee04(menu);
        OpenMPRequiredWindow_ov002_0215ef60(menu);
    }
    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + RG(0xec8, 0xe20)), 0, 2);
    short x = 0, y = 0, width = 1, height = 1;
    GetMenuWindowRect_ov002_02157030(menu, RG(0x10, 0x11), &x, &y, &width, &height);
    x    = x + width;
    int windowId = ((struct Struct_ov002_0215eadc_2 *) (menu + 0x1000))->activeWindowId_bb8_ & 0xff;
    if (isListOnly != 0) windowId = RG(0x11, 0x12);
    if (FindTextWindow_0205d81c((struct Struct_ov002_02155960_2 *) (menu + RG(0xec8, 0xe20)), windowId) == 0) {
        SetNextTextWindow_ov002_0215be00(menu, windowId, x, y);
        memset(((struct Struct_ov002_0215eadc *) (menu + 0x1000))->pTextBuffer_bd0_, 0, RG(0x960, 0x800));
        BuildActionListWindowText_ov002_0215ec4c(menu, ((struct Struct_ov002_0215eadc *) (menu + 0x1000))->pTextBuffer_bd0_, 0);
#if defined(jpn)
        OpenTextWindow_0205d304(menu + 0xe20, ((struct Struct_ov002_0215eadc *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0, hasPageArrows, 1, 0);
#else
        OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_0215eadc *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0, hasPageArrows, 1, 0, 0);
#endif
    }
    if (isListOnly == 0) {
        SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) (menu + RG(0xec8, 0xe20)), RG(0x12, 0x13), 0);
        SetTextWindowPalette_0205deb4((struct Struct_ov002_02155960_2 *) (menu + RG(0xec8, 0xe20)), RG(0x13, 0x14), 0);
    }
}

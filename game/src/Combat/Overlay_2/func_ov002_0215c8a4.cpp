#include "std_library_functions.h"
#include <globaldefs.h>

extern "C" void GetMenuWindowRect_ov002_02157030(void *menu, int windowId, short *x, short *y, short *width, short *height);
extern "C" void SetNextTextWindow_ov002_0215be00(void *menu, int windowId, int x, int y);
extern "C" void BuildItemListWindowText_ov002_0215c988(void *arg0, void *arg1, int arg2);
#if defined(jpn)
#define RG(u, j) (j)
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
#define RG(u, j) (u)
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov002_0215c8a4 {
    char unknown_0_[RG(0xbd0, 0xa98)];
    void *pTextBuffer_bd0_;
};
struct Struct_ov002_0215c8a4_2 {
    char unknown_0_[0x58];
    int pageCount_58_;
};

// USA: OpenItemListWindow_ov002_0215c8a4
extern "C" ARM void OpenItemListWindow_ov002_0215c8a4(char *menu) {
    struct Struct_ov002_0215c8a4_2 *windowManager = (struct Struct_ov002_0215c8a4_2 *) (menu + RG(0x2c8 + 0xc00, 0xe20)) + 1;
    windowManager--;
    int hasPageArrows = 0;
    if (windowManager->pageCount_58_ > 1) {
        hasPageArrows = 1;
    }
    short x = 0, y = 0, width = 1, height = 1;
    GetMenuWindowRect_ov002_02157030(menu, 4, &x, &y, &width, &height);
    x = x + width;
    SetNextTextWindow_ov002_0215be00(menu, 5, x, 1);

    memset(((struct Struct_ov002_0215c8a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, RG(0x960, 0x800));
    BuildItemListWindowText_ov002_0215c988(menu, ((struct Struct_ov002_0215c8a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0);

#if defined(jpn)
    OpenTextWindow_0205d304(menu + 0xe20, ((struct Struct_ov002_0215c8a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0, hasPageArrows, 1, 0);
#else
    OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_0215c8a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0, hasPageArrows, 1, 0, 0);
#endif
}

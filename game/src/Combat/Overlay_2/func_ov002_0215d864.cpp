#include "std_library_functions.h"
#include <globaldefs.h>

extern "C" void GetMenuWindowRect_ov002_02157030(void *menu, int windowId, short *x, short *y, short *width, short *height);
extern "C" void SetNextTextWindow_ov002_0215be00(void *menu, int windowId, int x, int y);
extern "C" void BuildImportantItemsWindowText_ov002_0215d950(void *menu, void *buffer, int hasFrame);
#if defined(jpn)
#define RG(u, j) (j)
extern "C" int OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
#define RG(u, j) (u)
extern "C" int OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov002_0215d864 {
    char unknown_0_[RG(0xbd0, 0xa98)];
    void *unknown_bd0_;
};
struct Struct_ov002_0215d864_2 {
    char unknown_0_[RG(0xbb8, 0xa80)];
    int unknown_bb8_;
};
struct Struct_ov002_0215d864_3 {
    char unknown_0_[0x58];
    int unknown_58_;
};

// USA: func_ov002_0215d864
extern "C" ARM int func_ov002_0215d864(char *arg0) {
    struct Struct_ov002_0215d864_3 *var0 = (struct Struct_ov002_0215d864_3 *) (arg0 + RG(0x2c8 + 0xc00, 0xe20)) + 1;
    var0--;
    int var1 = 0;
    if (var0->unknown_58_ > 1) {
        var1 = 1;
    }
    short var2 = 0, var3 = 0, var4 = 1, var5 = 1;
    GetMenuWindowRect_ov002_02157030(arg0, 3, &var2, &var3, &var4, &var5);
    var2 = var2 + var4;
    SetNextTextWindow_ov002_0215be00(arg0, ((struct Struct_ov002_0215d864_2 *) (arg0 + 0x1000))->unknown_bb8_ & 0xff, var2, 1);

    memset(((struct Struct_ov002_0215d864 *) (arg0 + 0x1000))->unknown_bd0_, 0, RG(0x960, 0x800));
    BuildImportantItemsWindowText_ov002_0215d950(arg0, ((struct Struct_ov002_0215d864 *) (arg0 + 0x1000))->unknown_bd0_, 0);

#if defined(jpn)
    return OpenTextWindow_0205d304(arg0 + 0xe20, ((struct Struct_ov002_0215d864 *) (arg0 + 0x1000))->unknown_bd0_, 0, 0, var1, 1, 0);
#else
    return OpenTextWindow_0205d304(arg0 + 0xec8, ((struct Struct_ov002_0215d864 *) (arg0 + 0x1000))->unknown_bd0_, 0, 0, var1, 1, 0, 0);
#endif
}

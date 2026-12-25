#include "std_library_functions.h"
#include <globaldefs.h>

extern "C" void SetNextTextWindow_ov002_0215be00(void *menu, int windowId, int x, int y);
extern "C" void BuildTacticsDescriptionWindowText_ov002_02160004(void *menu, void *arg1, int arg2);
extern "C" void BuildTacticsMemberStatsWindowText_ov002_0215fcc0(void *menu, void *buffer, int arg2);
extern "C" void BuildTacticsWindowText_ov002_0215f8b8(void *menu, void *buffer, int hasFrame);
#if defined(jpn)
#define RG(u, j) (j)
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#define D304(a, b, p2, p3, p4, p5, p6, p7) OpenTextWindow_0205d304(a, b, 0, 1, 0, 1, 0)
#else
#define RG(u, j) (u)
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#define D304(a, b, p2, p3, p4, p5, p6, p7) OpenTextWindow_0205d304(a, b, p2, p3, p4, p5, p6, p7)
#endif

struct Struct_ov002_02155960_2;
struct Struct_ov002_02155960_4 {
    char unknown_0_[0xaa];
    short unknown_aa_;
    short unknown_ac_;
    short unknown_ae_;
    char unknown_b0_[0xc2 - 0xb0];
    short unknown_c2_;
};
extern "C" struct Struct_ov002_02155960_4 *FindTextWindow_0205d81c(struct Struct_ov002_02155960_2 *windowManager, int windowId);
struct Struct_ov002_0215624c_11;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);

struct Struct_ov002_0215f6a4 {
    char unknown_0_[RG(0xbd0, 0xa98)];
    char *pTextBuffer_bd0_;
};
struct Struct_ov002_0215f6a4_2 {
    char unknown_0_[RG(0xbb8, 0xa80)];
    int activeWindowId_bb8_;
};

static inline void inline_ov002_0215f6a4(struct Struct_ov002_02155960_4 *arg0, short arg1, short arg2) {
    arg0->unknown_ac_ = arg1;
    arg0->unknown_ae_ = arg2;
    arg0->unknown_c2_ = 0;
}

// USA: OpenTacticsWindows_ov002_0215f6a4
extern "C" ARM void OpenTacticsWindows_ov002_0215f6a4(char *menu) {
    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + RG(0xec8, 0xe20)), 0, 3);
    SetNextTextWindow_ov002_0215be00(menu, RG(0x1b, 0x1c), RG(0x11, 0x13), 1);
    memset(((struct Struct_ov002_0215f6a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, RG(0x960, 0x800));
    BuildTacticsDescriptionWindowText_ov002_02160004(menu, ((struct Struct_ov002_0215f6a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0);
    D304(menu + RG(0xec8, 0xe20), ((struct Struct_ov002_0215f6a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0, 0, 0, 0, 0);

    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + RG(0xec8, 0xe20)), 0, 3);
    SetNextTextWindow_ov002_0215be00(menu, RG(0x1a, 0x1b), 1, 1);
    memset(((struct Struct_ov002_0215f6a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, RG(0x960, 0x800));
    BuildTacticsMemberStatsWindowText_ov002_0215fcc0(menu, ((struct Struct_ov002_0215f6a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0);
    D304(menu + RG(0xec8, 0xe20), ((struct Struct_ov002_0215f6a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 1, 0, 1, 0, 0);

    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + RG(0xec8, 0xe20)), 0, 2);
    SetNextTextWindow_ov002_0215be00(menu, ((struct Struct_ov002_0215f6a4_2 *) (menu + 0x1000))->activeWindowId_bb8_ & 0xff, 1, 1);
    memset(((struct Struct_ov002_0215f6a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, RG(0x960, 0x800));
    BuildTacticsWindowText_ov002_0215f8b8(menu, ((struct Struct_ov002_0215f6a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0);
    D304(menu + RG(0xec8, 0xe20), ((struct Struct_ov002_0215f6a4 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 1, 0, 1, 0, 0);

    struct Struct_ov002_02155960_4 *window = FindTextWindow_0205d81c(
        (struct Struct_ov002_02155960_2 *) (menu + RG(0xec8, 0xe20)), ((struct Struct_ov002_0215f6a4_2 *) (menu + 0x1000))->activeWindowId_bb8_ & 0xff);
    if (window == NULL) return;
    short listX = window->unknown_ac_;
    short listY = window->unknown_ae_;
    short listHeight = window->unknown_aa_;
    window    = FindTextWindow_0205d81c((struct Struct_ov002_02155960_2 *) (menu + RG(0xec8, 0xe20)), RG(0x1a, 0x1b));
    if (window != NULL) {
        inline_ov002_0215f6a4(window, listX, listY + listHeight);
    }
    window = FindTextWindow_0205d81c((struct Struct_ov002_02155960_2 *) (menu + RG(0xec8, 0xe20)), RG(0x1b, 0x1c));
    if (window != NULL) {
        inline_ov002_0215f6a4(window, RG(0x11, 0x13), listY + listHeight);
    }
}

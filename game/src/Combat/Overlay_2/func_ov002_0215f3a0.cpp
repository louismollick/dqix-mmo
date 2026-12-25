#include "std_library_functions.h"
#include <globaldefs.h>

extern "C" void SetNextTextWindow_ov002_0215be00(void *menu, int windowId, int x, int y);
extern "C" void BuildMiscMenuWindowText_ov002_0215f4e8(void *menu, void *buffer, int hasFrame);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif
extern "C" void BuildMiscDescriptionWindowText_ov002_0215f644(void *menu, char *buffer, int);

struct Struct_ov002_02155960_2;
struct Struct_ov002_02155960_4 {
    char unknown_0_[0xa8];
    short unknown_a8_;
    short unknown_aa_;
    short unknown_ac_;
    short unknown_ae_;
};
extern "C" struct Struct_ov002_02155960_4 *FindTextWindow_0205d81c(struct Struct_ov002_02155960_2 *windowManager, int windowId);
struct Struct_ov002_0215624c_11;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct Struct_ov002_0215624c_11 *windowManager, unsigned char isSubScreen,
                                                                        unsigned char bgIndex);

struct Struct_ov002_0215f3a0 {
    char unknown_0_[0xbd0];
    char *pTextBuffer_bd0_;
};
struct Struct_ov002_0215f3a0_2 {
    char unknown_0_[0xbb8];
    int activeWindowId_bb8_;
};

static inline void inline_ov002_0215f3a0(struct Struct_ov002_02155960_4 *arg0, short arg1, short arg2) {
    arg0->unknown_ac_ = arg1;
    arg0->unknown_ae_ = arg2;
}

// USA: OpenMiscMenuWindows_ov002_0215f3a0
extern "C" ARM void OpenMiscMenuWindows_ov002_0215f3a0(char *menu) {
#if defined(jpn)
    SetNextTextWindow_ov002_0215be00(menu, 0x17, 0x10, 1);
    memset(*(char **) (menu + 0x1000 + 0xa98), 0, 0x800);
    BuildMiscDescriptionWindowText_ov002_0215f644(menu, *(char **) (menu + 0x1000 + 0xa98), 0);
    OpenTextWindow_0205d304(menu + 0xe20, *(char **) (menu + 0x1000 + 0xa98), 0, 1, 0, 1, 0);

    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + 0xe20), 0, 2);
    SetNextTextWindow_ov002_0215be00(menu, *(int *) (menu + 0x1000 + 0xa80) & 0xff, 1, 1);
    memset(*(char **) (menu + 0x1000 + 0xa98), 0, 0x800);
    BuildMiscMenuWindowText_ov002_0215f4e8(menu, *(char **) (menu + 0x1000 + 0xa98), 0);
    OpenTextWindow_0205d304(menu + 0xe20, *(char **) (menu + 0x1000 + 0xa98), 0, 0, 0, 1, 0);
#else
    SetNextTextWindow_ov002_0215be00(menu, 0x16, 0x10, 0x14);
    memset(((struct Struct_ov002_0215f3a0 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0x960);
    BuildMiscDescriptionWindowText_ov002_0215f644(menu, ((struct Struct_ov002_0215f3a0 *) (menu + 0x1000))->pTextBuffer_bd0_, 0);
    OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_0215f3a0 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0, 0, 0, 0, 0);

    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + 0xec8), 0, 2);
    SetNextTextWindow_ov002_0215be00(menu, ((struct Struct_ov002_0215f3a0_2 *) (menu + 0x1000))->activeWindowId_bb8_ & 0xff, 1, 1);
    memset(((struct Struct_ov002_0215f3a0 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0x960);
    BuildMiscMenuWindowText_ov002_0215f4e8(menu, ((struct Struct_ov002_0215f3a0 *) (menu + 0x1000))->pTextBuffer_bd0_, 0);
    OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_0215f3a0 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0, 0, 1, 0, 0);

    struct Struct_ov002_02155960_4 *window = FindTextWindow_0205d81c(
        (struct Struct_ov002_02155960_2 *) (menu + 0xec8), ((struct Struct_ov002_0215f3a0_2 *) (menu + 0x1000))->activeWindowId_bb8_ & 0xff);
    if (window == NULL) return;
    short listX = window->unknown_ac_;
    short listY = window->unknown_ae_;
    short listWidth = window->unknown_a8_;
    window    = FindTextWindow_0205d81c((struct Struct_ov002_02155960_2 *) (menu + 0xec8), 0x16);
    if (window != NULL) {
        inline_ov002_0215f3a0(window, listX + listWidth, listY);
    }
#endif
}

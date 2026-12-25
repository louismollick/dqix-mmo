#include "std_library_functions.h"
#include <globaldefs.h>

extern "C" void SetNextTextWindow_ov002_0215be00(void *menu, int windowId, int x, int y);
extern "C" void BuildMPRequiredWindowText_ov002_0215f084(void *arg0, void *arg1, int arg2);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void *windowManager, void *text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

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
struct Struct_ov002_0215bba8_3;
extern "C" void SetTextWindowText_0205d5d0(struct Struct_ov002_0215bba8_3 *windowManager, int windowId, int text, int isWrappedAtScreenWidth,
                                                                     unsigned char font);

struct Struct_ov002_0215ef60 {
    char unknown_0_[0xbd0];
    void *pTextBuffer_bd0_;
};

static inline void inline_ov002_0215ef60(struct Struct_ov002_02155960_4 *arg0, short arg1, short arg2) {
    arg0->unknown_ac_ = arg1;
    arg0->unknown_ae_ = arg2;
}

// USA: OpenMPRequiredWindow_ov002_0215ef60
extern "C" ARM void OpenMPRequiredWindow_ov002_0215ef60(char *menu) {
#if defined(jpn)
    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + 0xe20), 0, 2);
    SetNextTextWindow_ov002_0215be00(menu, 0x14, 0x15, 8);

    memset(*(void **) (menu + 0x1000 + 0xa98), 0, 0x800);
    BuildMPRequiredWindowText_ov002_0215f084(menu, *(void **) (menu + 0x1000 + 0xa98), 0);

    OpenTextWindow_0205d304(menu + 0xe20, *(void **) (menu + 0x1000 + 0xa98), 0, 0, 0, 1, 0);
#else
    short x = 0x17;
    short y = 9;
    short partyListWidth = 0;
    struct Struct_ov002_02155960_4 *window =
        FindTextWindow_0205d81c((struct Struct_ov002_02155960_2 *) (menu + 0xec8), 0x10);
    if (window != NULL) {
        x = window->unknown_ac_;
        partyListWidth = window->unknown_a8_;
        y = window->unknown_ae_ + window->unknown_aa_;
    }
    SetNextTextWindowBGLayer_0205de24((struct Struct_ov002_0215624c_11 *) (menu + 0xec8), 0, 2);
    SetNextTextWindow_ov002_0215be00(menu, 0x13, x, y);

    memset(((struct Struct_ov002_0215ef60 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0x960);
    BuildMPRequiredWindowText_ov002_0215f084(menu, ((struct Struct_ov002_0215ef60 *) (menu + 0x1000))->pTextBuffer_bd0_, 0);

    OpenTextWindow_0205d304(menu + 0xec8, ((struct Struct_ov002_0215ef60 *) (menu + 0x1000))->pTextBuffer_bd0_, 0, 0, 0, 1, 0, 0);

    window = FindTextWindow_0205d81c((struct Struct_ov002_02155960_2 *) (menu + 0xec8), 0x13);
    if (window == NULL) return;
    inline_ov002_0215ef60(window, x + partyListWidth - window->unknown_a8_, window->unknown_ae_);
    SetTextWindowText_0205d5d0((struct Struct_ov002_0215bba8_3 *) (menu + 0xec8), 0x13,
                                                         (int) ((struct Struct_ov002_0215ef60 *) (menu + 0x1000))->pTextBuffer_bd0_, 1, 0);
#endif
}

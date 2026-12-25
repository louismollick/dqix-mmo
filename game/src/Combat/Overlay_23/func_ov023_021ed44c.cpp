#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>

#include "std_library_functions.h"

extern "C" void BuildAccoladeText_ov023_021ed254(void* display, void* buffer);
struct TextWindowManager_0205d5d0;
struct Struct_ov023_021ed44c {
    char unknown_0_[0x1c];
    void* pMessageBuffer_1c_;
    char unknown_20_[0x438 - 0x20];
    unsigned short flags_438_;
};

// USA: RefreshAccoladeText_ov023_021ed44c
extern "C" ARM void RefreshAccoladeText_ov023_021ed44c(Struct_ov023_021ed44c* display) {
    if ((display->flags_438_ & 1) == 0) return;
    memset(display->pMessageBuffer_1c_, 0,
#if defined(jpn)
        0x800);
#else
        0x960);
#endif
    BuildAccoladeText_ov023_021ed254(display, display->pMessageBuffer_1c_);
#if defined(jpn)
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)display + 0xc4), 0, (int)display->pMessageBuffer_1c_, 0);
#else
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)((char*)display + 0xc4), 0, (int)display->pMessageBuffer_1c_, 0, 1);
#endif
    display->flags_438_ &= ~1;
}

#include <globaldefs.h>

#include "std_library_functions.h"

extern "C" void SetNextTextWindow_ov012_021893b4(void* profileMenu, int windowId, int x, int y);
extern "C" void BuildProfileSettingsText_ov012_021894b4(void* profileMenu, void* buffer, int hasFrame);
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);

struct Struct_ov012_0218943c {
    char unknown1_0_[0x374];
    void* unknown_374_;
};

// USA: func_ov012_0218943c
extern "C" ARM void func_ov012_0218943c(char* arg0) {
    unsigned char var0 = *(unsigned char*)(arg0 + 0x1000 + 0x371);
    SetNextTextWindow_ov012_021893b4(arg0, var0, 2, 1);

    memset(((struct Struct_ov012_0218943c*)(arg0 + 0x1000))->unknown_374_, 0, 0x960);

    BuildProfileSettingsText_ov012_021894b4(arg0, ((struct Struct_ov012_0218943c*)(arg0 + 0x1000))->unknown_374_, 0);

    OpenTextWindow_0205d304(arg0 + 0xac, ((struct Struct_ov012_0218943c*)(arg0 + 0x1000))->unknown_374_, 0, 1, 0, 0, 0, 0);
}

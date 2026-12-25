#include <globaldefs.h>
#include "NitroSDK/OverlayId.h"

extern "C" void SetScriptRefInt_ov017_021d6134(void* value, int number);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" int UnloadOverlay_020a1bb4(unsigned int overlayId);
extern "C" int GetScriptValueAsInt_ov017_021d60f4(void* value);
extern "C" int func_ov001_0215a6fc(void (*arg0)());
extern "C" int func_ov001_0215a718(void (*arg0)());
extern "C" int func_ov001_0215a734(void (*arg0)());
extern "C" void func_ov001_021622f0();
extern "C" void func_ov001_02162308();
extern "C" void func_ov001_02162320();
extern char data_ov001_02165880;

static inline int inline_ov001_02162338(int arg0, int arg1) {
    return arg0 == arg1;
}

// USA: func_ov001_02162338
// EUR: func_ov001_02162338

extern "C" ARM int func_ov001_02162338(void* arg0, int arg1) {
    SetScriptRefInt_ov017_021d6134(arg0, 1);
    unsigned int var1 = OVERLAY_ID(29);
    LoadOverlay_020a1940(var1);
    *(unsigned int*)(&data_ov001_02165880 + 0x28) = 0;
    if (arg1 > 1 && GetScriptValueAsInt_ov017_021d60f4((char*)arg0 + 8) == 1) {
        // The original asked overlay 29, its copy protection, whether this is a real cartridge.
        {
            SetScriptRefInt_ov017_021d6134(arg0, 0);
        }
    } else {
        SetScriptRefInt_ov017_021d6134(arg0, 0);
    }
    *(unsigned int*)(&data_ov001_02165880 + 0x28) = 0;
    UnloadOverlay_020a1bb4(var1);
    return 1;
}

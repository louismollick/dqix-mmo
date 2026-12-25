#include <globaldefs.h>

extern "C" void HideMenuLayoutWindowTexts_02080b54(void* menuLayout, int windowId);
extern "C" void ShowMenuLayoutText_02080b40(void* menuLayout, int textId);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);

struct Struct_ov017_021aa59c_4 {
    char unknown_0_[0x18];
    void* unknown_18_;
    char unknown_1c_[0x4c - 0x1c];
    short unknown_4c_;
};

// USA: func_ov017_021ab060
extern "C" ARM void func_ov017_021ab060(Struct_ov017_021aa59c_4* arg0) {
    int var0 = 2;
    if (arg0->unknown_4c_ == 1) {
        var0 = 5;
    }
    void* var1 = arg0->unknown_18_;
    int var2;
    HideMenuLayoutWindowTexts_02080b54(var1, 1);
    for (var2 = 0; var2 < 3; var2++) {
        ShowMenuLayoutText_02080b40(var1, var0);
        var0 = (short)(var0 + 1);
    }
    OpenMenuLayoutWindow_020813ec(var1, 1);
}

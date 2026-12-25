#include <globaldefs.h>
#include "std_library_functions.h"


extern "C" void* FindControlCode_0206ac94(void* window, unsigned short code, void* text);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void ReleaseMessageTextGlyphs_0206b104(void* window);
extern "C" void CopyMessagePage_0206aa28(void* window);
extern "C" void WrapMessageText_0206b974(void* arg0, int arg1, void* arg2, void* arg3, int arg4, int arg5, int arg6, unsigned char arg7);
extern "C" int func_020d2ff0(const char* arg0);

struct Struct_020678bc {
    char unknown_0_[0x4c];
    void* unknown_4c_;
    void* unknown_50_;
    void* unknown_54_;
    void* unknown_58_;
    char unknown_5c_[4];
    void* unknown_60_;
    char unknown_64_[0x93c];
    int unknown_9a0_;
};

// USA: func_0206b2c8
extern "C" ARM void func_0206b2c8(Struct_020678bc* arg0, int arg1, void* arg2) {
    void* var0 = FindControlCode_0206ac94(arg0, arg1, arg2);
    if (var0 == NULL) {
        ResetMessageWindow_02043204((char*)arg0);
        CloseMessageWindow_02043124(arg0);
        return;
    }

    ReleaseMessageTextGlyphs_0206b104(arg0);
    memset(arg0->unknown_4c_, 0, 0x280);
    memset(arg0->unknown_50_, 0, 0x280);
    arg0->unknown_58_ = var0;
    arg0->unknown_54_ = var0;
    arg0->unknown_9a0_ = 5;
    CopyMessagePage_0206aa28(arg0);
    WrapMessageText_0206b974(arg0, 1, arg0->unknown_50_, arg0->unknown_60_, 0xe3, 0, 1, 1);
    int var1 = func_020d2ff0((const char*)arg0->unknown_60_);
    memcpy(arg0->unknown_50_, arg0->unknown_60_, var1);
}


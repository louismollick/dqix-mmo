#include "battle-view.h"
#include <globaldefs.h>
#include "std_library_functions.h"


extern "C" int func_020d2ff0(const char* arg0);

extern "C" void CopyMessagePage_0206aa28(void* window);
extern "C" void WrapMessageText_0206b974(void* arg0, int arg1, void* arg2, void* arg3, int arg4, int arg5, int arg6, unsigned char arg7);

struct Struct_0204500c_3 {
    char unknown_0_[0x48];
    void* unknown_48_;
    void* unknown_4c_;
    void* unknown_50_;
    void* unknown_54_;
    void* unknown_58_;
    char unknown_5c_[4];
    void* unknown_60_;
    char unknown_64_[4];
    int unknown_68_;
};

// USA: func_0206a974
extern "C" ARM void func_0206a974(struct Struct_0204500c_3* arg0, const char* arg1, int arg2) {
    if (arg1 == 0) return;
    BattleView::Text(arg1);
    {
        void* var0 = arg0->unknown_48_;
        memcpy(var0, (void*)arg1, (arg0->unknown_68_ = func_020d2ff0(arg1)));
    }
    {
        void* var1 = arg0->unknown_48_;
        arg0->unknown_58_ = var1;
        arg0->unknown_54_ = var1;
    }
    memset(arg0->unknown_4c_, 0, 0x280);
    memset(arg0->unknown_50_, 0, 0x280);
    CopyMessagePage_0206aa28(arg0);
    WrapMessageText_0206b974(arg0, 1, arg0->unknown_50_, arg0->unknown_60_, arg2, 0, 1, 1);
    {
        int var2 = func_020d2ff0((const char*)arg0->unknown_60_);
        memcpy(arg0->unknown_50_, arg0->unknown_60_, var2);
    }
}


#include <globaldefs.h>
#include "Input/Input.h"

extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);

struct TextWindowManager_0205d5d0;
extern "C" int SetTextWindowText_0205d5d0(struct TextWindowManager_0205d5d0* windowManager, int windowId, int text, int isWrappedAtScreenWidth, unsigned char font);

struct Struct_ov023_021da1dc {
    char unknown_0_[0x30];
    int unknown_30_;
};

struct Struct_ov023_021da1dc_2 {
    char unknown_0_[0xf8];
    void* unknown_f8_;
    char unknown_fc_[0x2b4 - 0xfc];
    char unknown_2b4_[0xd85 - 0x2b4];
    unsigned char unknown_d85_;
};

extern "C" void func_ov023_021da100(Struct_ov023_021da1dc_2* arg0, char* arg1, int arg2);

static inline Struct_ov023_021da1dc* inline_ov023_021da1dc(void* arg0)
{
    return (Struct_ov023_021da1dc*)((char*)arg0 + 4);
}

// USA: func_ov023_021da1dc
extern "C" ARM void func_ov023_021da1dc(Struct_ov023_021da1dc_2* arg0)
{
    unsigned char var3 = arg0->unknown_d85_;
    if (var3 != 0)
    {
        int var4 = 0;
        if (var3 == 2 && g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0)
        {
            Struct_ov023_021da1dc* var5 = inline_ov023_021da1dc(arg0->unknown_2b4_);
            if (var5->unknown_30_ < 0)
                return;
            var4 = 1;
        }
        char* var6 = (char*)arg0->unknown_f8_;
        memset(var6, 0, 0x960);
        func_ov023_021da100(arg0, var6, var4);
        SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)arg0->unknown_2b4_, 1, (int)var6, 0, 1);
    }
}

#include <globaldefs.h>
#include "std_library_functions.h"

#if defined(jpn)
#define func_02046608 func_020474a8
#define func_0204f41c func_02050678
#endif

struct StringList_02072a68_2;
struct MessageWindow_020465c0;

extern "C" int GetMessageWindow_020421a0();
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);

extern "C" void ClearMessageParams_02046380(int window);
#if defined(jpn)
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void func_02046608(int arg0, int arg1, void* arg2, void* arg3);
extern "C" void func_0204f41c(void* arg0, short arg1, int arg2, void* arg3, int arg4, int arg5, short* arg6, short* arg7);
#else
extern "C" void func_02046608(int arg0, int arg1, void* arg2, void* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" int func_020420e8(void* arg0, int arg1);
extern "C" void func_0204f41c(void* arg0, short arg1, int arg2, void* arg3, int arg4, int arg5, short* arg6, short* arg7, int arg8);
#endif

struct Struct_02081a14 {
    struct StringList_02072a68_2* unknown_0_;
    char unknown_4_[0x18 - 0x4];
    void* unknown_18_;
};

struct Struct_02081a14_2 {
    char unknown_0_[0xb4];
    unsigned short unknown_b4_;
    unsigned short unknown_b6_;
};

struct Struct_02081a14_3 {
    int value_0_;
    char unknown_4_[0x6 - 0x4];
    short x_6_;
    short y_8_;
    short width_a_;
    short height_c_;
    short stringId_e_;
    short messageParamIndex_10_;
    char unknown_12_[0x13 - 0x12];
    unsigned char fontSize_13_0_ : 4;
    unsigned char color_13_4_ : 4;
    unsigned char alignment_14_0_ : 2;
#if defined(jpn)
    unsigned char unknown_14_2_ : 6;
#endif
    char unknown_15_[0x28 - 0x15];
    short offsetX_28_;
    unsigned char flags_2a_;
};

// USA: func_02081a14
extern "C" ARM void func_02081a14(struct Struct_02081a14* arg0, struct Struct_02081a14_2* arg1, struct Struct_02081a14_3* arg2) {
    int var0 = arg2->color_13_4_;
    if (arg2->flags_2a_ & 0x4) {
        var0 = 5;
    }

    int var1 = GetMessageWindow_020421a0();
#if defined(jpn)
    memset(arg0->unknown_18_, 0, 0x800);
    ClearMessageParams_02046380(var1);
    int var2 = arg2->messageParamIndex_10_;
    SetMessageNumber_020465c0((struct MessageWindow_020465c0*)var1, var2, arg2->value_0_);
    SetMessageNumberAlignment_020465d8((unsigned char*)var1, var2, arg2->alignment_14_0_);
    SetMessageNumberWidth_020465f0((unsigned char*)var1, var2, arg2->unknown_14_2_);

    void* var3 = FindStringInList_02072a68(arg0->unknown_0_, arg2->stringId_e_);
    func_02046608(var1, arg2->fontSize_13_0_, var3, arg0->unknown_18_);

    int var4 = arg2->fontSize_13_0_;
    arg1->unknown_b4_ = var4;
    arg1->unknown_b6_ = var4 + 1;

    func_0204f41c(arg1, (short)(arg2->x_6_ + arg2->offsetX_28_), arg2->y_8_, arg0->unknown_18_,
                  arg2->fontSize_13_0_, var0, &arg2->width_a_, &arg2->height_c_);
#else
    memset(arg0->unknown_18_, 0, 0x960);
    ClearMessageParams_02046380(var1);
    SetMessageNumber_020465c0((struct MessageWindow_020465c0*)var1, arg2->messageParamIndex_10_, arg2->value_0_);

    void* var5 = FindStringInList_02072a68(arg0->unknown_0_, arg2->stringId_e_);
    func_02046608(var1, arg2->fontSize_13_0_, var5, arg0->unknown_18_, 0x100, 0, 0);

    int var6 = 0;
    if (arg2->alignment_14_0_ != 0) {
        var6 = func_020420e8(arg0->unknown_18_, 0);
    }

    int var7 = arg2->fontSize_13_0_;
    arg1->unknown_b4_ = var7;
    arg1->unknown_b6_ = var7 + 1;

    func_0204f41c(arg1, (short)(arg2->x_6_ + arg2->offsetX_28_ - var6), arg2->y_8_, arg0->unknown_18_,
                  arg2->fontSize_13_0_, var0, &arg2->width_a_, &arg2->height_c_, 0);
#endif
}

#include <globaldefs.h>
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"
#include "Graphics/BGLayer.h"

struct Struct_0204c980_2 {
    char unknown_0_[0x1c];
    unsigned char unknown_1c_0_ : 4;
    unsigned char unknown_1c_4_ : 4;
};

struct Struct_0204c980 {
    int unknown_0_;
    Struct_0204c980_2* pBGLayer_4_;
    void* pCharacterData_8_;
    short unknown_c_[4][18];
    int unknown_9c_;
    unsigned int characterDataOffset_a0_;
    unsigned int characterDataSize_a4_;
    short width_a8_;
    short height_aa_;
    short unknown_ac_;
    short unknown_ae_;
    short unknown_b0_;
    char unknown_b2_[0xe];
    short shownRows_c0_;
    short unknown_c2_;
    unsigned char unknown_c4_;
    unsigned char flags_c5_;
    unsigned char unknown_c6_;
    unsigned char fontSize_c7_;
    short unknown_c8_;
    short unknown_ca_;
    int unknown_cc_;
    int unknown_d0_;
    void* unknown_d4_;
};

extern "C" void ClearTextWindowEntryRects_0204f0ec(char*);
extern "C" void* GetMessageWindow_020421a0();
#if defined(jpn)
extern "C" void func_020474a8(void*, unsigned char, const char*, char*);
extern "C" short func_0204f6a0(Struct_0204c980*, char*, int, unsigned char, unsigned char);
extern "C" void func_0204daf8(Struct_0204c980*, char*, short);
#else
extern "C" void func_02046608(void*, unsigned char, const char*, char*, int, int, unsigned char);
extern "C" short func_0204e3e0(Struct_0204c980*, char*, int, unsigned char, unsigned char, unsigned char);
extern "C" void func_0204cd60(Struct_0204c980*, char*, short, short);
#endif
typedef void (*Type_0204c980)(const void*, unsigned int, unsigned int);

inline int inline_0204c980(int arg0, int arg1) { return ((int)GetCharVRAMLoadProc(arg1, arg0)); }

inline int inline_0204c980_2(Struct_0204c980_2* arg0) { return arg0->unknown_1c_4_; }

// USA: func_0204c980
#if defined(jpn)
extern "C" ARM void func_0204d790(Struct_0204c980* arg0, const char* arg1, unsigned int arg2, int arg3, unsigned char arg4, unsigned char arg5) {
#else
extern "C" ARM void func_0204c980(Struct_0204c980* arg0, const char* arg1, unsigned int arg2, int arg3, unsigned char arg4, unsigned char arg5, unsigned char arg6) {
#endif
    if (arg0->pBGLayer_4_ && arg0->pCharacterData_8_ && arg1) {
        ClearTextWindowEntryRects_0204f0ec((char*)arg0);
#if defined(jpn)
        char var0[0x800] = {};
        func_020474a8(GetMessageWindow_020421a0(), arg0->fontSize_c7_, arg1, var0);
        short var1 = func_0204f6a0(arg0, var0, arg3, arg4, arg5);
        func_0204daf8(arg0, var0, var1);
#else
        int var2 = arg0->width_a8_ * 8;
        if (!(arg0->flags_c5_ & 0x10)) var2 -= 4;
        if (arg5) var2 = 256;
        char var3[0x800] = {};
        func_02046608(GetMessageWindow_020421a0(), arg0->fontSize_c7_, arg1, var3, var2, arg0->unknown_b0_, arg6);
        short var4 = func_0204e3e0(arg0, var3, arg3, arg4, arg5, arg6);
        func_0204cd60(arg0, var3, var4, arg6);
#endif
        arg0->characterDataOffset_a0_ = arg2;
        Type_0204c980 var5 = (Type_0204c980)inline_0204c980(inline_0204c980_2(arg0->pBGLayer_4_), arg0->pBGLayer_4_->unknown_1c_0_);
        CleanInvalidateCacheRange((const void*)(arg0->pCharacterData_8_), arg0->characterDataSize_a4_);
        var5(arg0->pCharacterData_8_, arg0->characterDataOffset_a0_, arg0->characterDataSize_a4_);
        if (arg0->flags_c5_ & 1) {
            arg0->shownRows_c0_ = 0;
            short var6 = arg0->height_aa_;
            short var7 = arg0->width_a8_;
            int var8 = var7 * var6 * 2;
            arg0->unknown_c8_ = var7;
            arg0->unknown_ca_ = var6;
            arg0->unknown_d0_ = var8;
            arg0->unknown_c2_ = 0;
            arg0->unknown_9c_ = 1;
        } else {
            arg0->flags_c5_ |= 1;
            arg0->shownRows_c0_ = 0;
            int var9 = arg0->width_a8_ * arg0->height_aa_ * 2;
            memset(arg0->unknown_d4_, 0, var9);
            short var10 = arg0->height_aa_;
            short var11 = arg0->width_a8_;
            arg0->unknown_c8_ = var11;
            arg0->unknown_ca_ = var10;
            arg0->unknown_d0_ = var9;
            arg0->unknown_c2_ = 0;
            arg0->unknown_9c_ = 1;
        }
    }
}

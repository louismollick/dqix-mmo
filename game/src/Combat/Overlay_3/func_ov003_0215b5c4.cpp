#include <globaldefs.h>
#include "Resource/StringList.h"
#if defined(jpn)
enum { Enum_ov003_0215b5c4_2400 = 0x800 };
#else
enum { Enum_ov003_0215b5c4_2400 = 0x960 };
#endif

#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void*, void*, int, int, int, int, int);
#endif

struct Struct_0201099c_3;
struct TextWindowManager_0205de24_2;

extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" void BuildChurchServiceMenuText_ov003_0215b6f0(char* church, char* buffer, int hasFrame);
#if !defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

struct Struct_ov003_0215b5c4 {
    char unknown_0_[0x64];
    char unknown_64_[0x7c - 0x64];
    char* pTextBuffer_7c_;
    char unknown_80_[0xf4 - 0x80];
    char unknown_f4_[0x194 - 0xf4];
    short windowWidth_194_;
    short windowHeight_196_;
    short windowTileX_198_;
    short windowTileY_19a_;
    short textX_19c_;
    short textY_19e_;
    short characterAdvance_1a0_;
    short lineHeight_1a2_;
    char unknown_1a4_;
    unsigned char nextWindowId_1a5_;
    char unknown_1a6_[3];
    unsigned char unknown_1a9_;
    char unknown_1aa_[0x584 - 0x1aa];
    unsigned char serviceCursor_584_;
    char unknown_585_[0x589 - 0x585];
    unsigned char optionCount_589_;
    signed char unknown_58a_[1];
};

// USA: func_ov003_0215b5c4
extern "C" ARM void func_ov003_0215b5c4(Struct_ov003_0215b5c4* arg0) {
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)arg0->unknown_f4_, 0, 2);
    short var0 = (arg0->optionCount_589_ * 14 + 0x12) / 8;
#if defined(jpn)
    short var4 = 0xb;
#else
    int var1 = 0;
    for (int var2 = 0; var2 < arg0->optionCount_589_; var2++) {
        short var3 = func_020420e8(((StringList*)((struct Struct_0201099c_3*)arg0->unknown_64_))->GetString(arg0->unknown_58a_[var2]), 0);
        if (var1 < var3) {
            var1 = var3;
        }
    }
    short var4 = (var1 + 0x18) >> 3;
#endif
    arg0->windowWidth_194_ = var4;
    arg0->windowHeight_196_ = var0;
    arg0->windowTileX_198_ = 0x1f - var4;
    arg0->windowTileY_19a_ = 2;
    arg0->textX_19c_ = 0xc;
    arg0->textY_19e_ = 8;
    arg0->characterAdvance_1a0_ = 0xa;
    arg0->lineHeight_1a2_ = 0xe;
    arg0->nextWindowId_1a5_ = 1;
    arg0->unknown_1a9_ = 1;
    arg0->serviceCursor_584_ = 0;
    memset(arg0->pTextBuffer_7c_, 0, Enum_ov003_0215b5c4_2400);
    BuildChurchServiceMenuText_ov003_0215b6f0((char*)arg0, arg0->pTextBuffer_7c_, 0);
#if defined(jpn)
    OpenTextWindow_0205d304(arg0->unknown_f4_, arg0->pTextBuffer_7c_, 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(arg0->unknown_f4_, arg0->pTextBuffer_7c_, 0, 1, 0, 1, 0, 0);
#endif
}

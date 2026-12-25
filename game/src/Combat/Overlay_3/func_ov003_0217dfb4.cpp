#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#include "Resource/StringList.h"
#if defined(jpn)
enum { Enum_ov003_0217dfb4_20=0x10 };
extern "C" void ClearMessageParams_02046380(void*);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*,int,int);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*,int,unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*,int,unsigned char);
extern "C" void AppendFontSizeTag_02041d9c(char*, int);
#else
enum { Enum_ov003_0217dfb4_20=0x14 };
#endif

struct Struct_0205c570;
struct TextWindowManager_0205d81c;
struct TextWindowManager_0205d5d0;
struct Struct_0201099c_3;

struct Struct_ov003_0217dfb4 {
    char unknown_0_[0x68];
    int unknown_68_;
};

struct Struct_ov003_0217dfb4_2 {
    char unknown_0_[Enum_ov003_0217dfb4_20];
    int unknown_14_;
    unsigned char unknown_18_[0x30 - 0x18];
    unsigned char unknown_30_;
    char unknown_31_;
    unsigned char pageCount_32_;
    char unknown_33_[0x90 - 0x33];
    struct Struct_ov003_0217dfb4* pTextWindows_90_;
    char unknown_94_[0xcc - 0x94];
    char unknown_cc_[4];
};

extern "C" void* GetZone3D_02012fe4(void);
extern "C" int GetMessageWindow_020421a0();
extern "C" void __clear(void* arg0, int arg1);
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" unsigned char* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void SetTextWindowPageNumberShown_02050400(unsigned char* textWindow, int isShown);
extern "C" void SetTextWindowPage_0205042c(unsigned char* textWindow, unsigned char page);
extern "C" void SetTextWindowPageCount_02050440(unsigned char* textWindow, int pageCount);
extern const char gMenuEntrySeparatorText_ov003_02180c7f[];

// USA: func_ov003_0217dfb4
extern "C" ARM void func_ov003_0217dfb4(struct Struct_ov003_0217dfb4_2* arg0) {
    char var0[0x400];
    GetZone3D_02012fe4();
#if defined(jpn)
    int var1 = GetMessageWindow_020421a0();
#else
    GetMessageWindow_020421a0();
#endif
    __clear(var0, 0x400);
    int var2;
    int var3;
    int var4 = arg0->pTextWindows_90_->unknown_68_;
    var2 = (var4 + 1) * 6;
    if (var2 > arg0->unknown_30_) {
        var2 = arg0->unknown_30_;
    }
    if (arg0->unknown_14_ == 2) {
        AppendFrameTag_02041c08(var0, GetCursorIndex_0205d794((struct Struct_0205c570*)arg0->pTextWindows_90_) % 6, 8, 5, 5, 5);
    }
    for (var3 = var4 * 6; var3 < var2; var3++) {
        const char* var5 = (const char*)((int)((StringList*)((struct Struct_0201099c_3*)arg0->unknown_cc_))->GetString((short)(arg0->unknown_18_[var3] + 100)));
        AppendMenuEntry_02041b70(var0, var3 % 6, var5);
        if (var3 != var2 - 1) {
            AppendText_02042058(var0, gMenuEntrySeparatorText_ov003_02180c7f);
        }
    }
    if (arg0->pageCount_32_ > 1) {
#if defined(jpn)
        ClearMessageParams_02046380((void*)var1);
        SetMessageNumber_020465c0((MessageWindow_020465c0*)var1, 0, var4 + 1);
        SetMessageNumber_020465c0((MessageWindow_020465c0*)var1, 1, arg0->pageCount_32_);
        SetMessageNumberWidth_020465f0((unsigned char*)var1, 0, 2);
        SetMessageNumberWidth_020465f0((unsigned char*)var1, 1, 2);
        SetMessageNumberAlignment_020465d8((unsigned char*)var1, 0, 1);
        SetMessageNumberAlignment_020465d8((unsigned char*)var1, 1, 0);
        AppendFontSizeTag_02041d9c(var0, 8);
        AppendText_02042058(var0, (const char*)((int)((StringList*)((Struct_0201099c_3*)arg0->unknown_cc_))->GetString(0xc8)));
#else
        unsigned char* var6 = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)arg0->pTextWindows_90_, 0);
        if (var6 != NULL) {
            SetTextWindowPageNumberShown_02050400(var6, 1);
            SetTextWindowPage_0205042c(var6, var4);
            SetTextWindowPageCount_02050440(var6, arg0->pageCount_32_);
        }
#endif
    }
#if defined(jpn)
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)arg0->pTextWindows_90_, 0, (int)var0, 1);
#else
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)arg0->pTextWindows_90_, 0, (int)var0, 1, 0);
#endif
}

#include <globaldefs.h>
#include "Resource/StringList.h"

struct TextWindowManager_0205de24_2;
struct MenuCursor_0205ba68;
struct TextWindowManager_0205d81c;
struct MenuCursor_0205bacc;
struct Struct_0201099c_3;

struct Struct_ov003_0217dd60 {
    char unknown_0_[0x8];
    int unknown_8_;
    char unknown_c_[0x58 - 0xc];
    int unknown_58_;
    char unknown_5c_[0x68 - 0x5c];
    int unknown_68_;
    char unknown_6c_[0x94 - 0x6c];
    unsigned char unknown_94_;
    unsigned char unknown_95_;
    char unknown_96_[0xa0 - 0x96];
    short unknown_a0_;
    short unknown_a2_;
    short unknown_a4_;
    short unknown_a6_;
    short unknown_a8_;
    short unknown_aa_;
    short unknown_ac_;
    short unknown_ae_;
    char unknown_b0_;
    unsigned char unknown_b1_;
    char unknown_b2_[0xb5 - 0xb2];
    unsigned char unknown_b5_;
};

#if defined(jpn)
struct Struct_ov003_0217dd60_2 {
    char unknown_0_[0x14];
    unsigned char unknown_14_[0x2c - 0x14];
    unsigned char unknown_2c_;
    char unknown_2d_;
    unsigned char unknown_2e_;
    char unknown_2f_[0x8c - 0x2f];
    struct Struct_ov003_0217dd60* unknown_8c_;
    char unknown_90_[0xc8 - 0x90];
    char unknown_c8_[4];
};
#else
struct Struct_ov003_0217dd60_2 {
    char unknown_0_[0x10];
    int unknown_10_;
    char unknown_14_[0x18 - 0x14];
    unsigned char unknown_18_[0x30 - 0x18];
    unsigned char unknown_30_;
    char unknown_31_;
    unsigned char unknown_32_;
    char unknown_33_[0x90 - 0x33];
    struct Struct_ov003_0217dd60* unknown_90_;
    char unknown_94_[0xcc - 0x94];
    char unknown_cc_[4];
};
#endif

extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2*, unsigned char, unsigned char);
extern "C" void EnableKeyMenuCursor_0205cf04(void*);
extern "C" void EnableTouchMenuCursor_0205cef8(void*);
extern "C" int GetMessageWindow_020421a0();
extern "C" void GetZone3D_02012fe4();
extern "C" void __clear(void* arg0, int arg1);
extern "C" void AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" unsigned char* GetNextTextWindowSlot_0205e00c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void SetTextWindowPageNumberShown_02050400(unsigned char* textWindow, int isShown);
extern "C" void SetTextWindowPage_0205042c(unsigned char* textWindow, unsigned char page);
extern "C" void SetTextWindowPageCount_02050440(unsigned char* textWindow, int pageCount);
#if defined(jpn)
struct MessageWindow_020465c0;
extern "C" void OpenTextWindow_0205d304(void* windowManager, char* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0*, int, int);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
extern "C" void AppendFontSizeTag_02041d9c(char* buffer, int fontSize);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, char* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);

extern const char gMenuEntrySeparatorText_ov003_02180c7f[];

// USA: func_ov003_0217dd60
#if defined(jpn)
extern "C" ARM void func_ov003_0217dd60(struct Struct_ov003_0217dd60_2* arg0) {
    char var0[0x400];
    GetZone3D_02012fe4();
    struct MessageWindow_020465c0* var1 = (struct MessageWindow_020465c0*)GetMessageWindow_020421a0();
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)arg0->unknown_8c_, 0, 1);
    arg0->unknown_8c_->unknown_b1_ = 0;
    {
        struct Struct_ov003_0217dd60* var2 = arg0->unknown_8c_;
        var2->unknown_a0_ = 14;
        var2->unknown_a2_ = 11;
    }
    {
        struct Struct_ov003_0217dd60* var3 = arg0->unknown_8c_;
        var3->unknown_a4_ = 9;
        var3->unknown_a6_ = 2;
    }
    {
        struct Struct_ov003_0217dd60* var4 = arg0->unknown_8c_;
        var4->unknown_a8_ = 13;
        var4->unknown_aa_ = 6;
    }
    {
        struct Struct_ov003_0217dd60* var5 = arg0->unknown_8c_;
        var5->unknown_ac_ = 10;
        var5->unknown_ae_ = 13;
    }
    arg0->unknown_8c_->unknown_b5_ = 1;
    EnableKeyMenuCursor_0205cf04(arg0->unknown_8c_);
    EnableTouchMenuCursor_0205cef8(arg0->unknown_8c_);
    int var6;
    int var7;
    int var8 = arg0->unknown_8c_->unknown_68_;
    __clear(var0, 0x400);
    var6 = (var8 + 1) * 6;
    if (var6 > arg0->unknown_2c_) {
        var6 = arg0->unknown_2c_;
    }
    for (var7 = var8 * 6; var7 < var6; var7++) {
        const char* var9 = (const char*)((int)((StringList*)((struct Struct_0201099c_3*)arg0->unknown_c8_))->GetString((short)(arg0->unknown_14_[var7] + 100)));
        AppendMenuEntry_02041b70(var0, var7 % 6, var9);
        if (var7 != var6 - 1) {
            AppendText_02042058(var0, gMenuEntrySeparatorText_ov003_02180c7f);
        }
    }
    if (arg0->unknown_2e_ > 1) {
        ClearMessageParams_02046380(var1);
        SetMessageNumber_020465c0(var1, 0, var8 + 1);
        SetMessageNumber_020465c0(var1, 1, arg0->unknown_2e_);
        SetMessageNumberWidth_020465f0((unsigned char*)var1, 0, 2);
        SetMessageNumberWidth_020465f0((unsigned char*)var1, 1, 2);
        SetMessageNumberAlignment_020465d8((unsigned char*)var1, 0, 1);
        SetMessageNumberAlignment_020465d8((unsigned char*)var1, 1, 0);
        AppendFontSizeTag_02041d9c(var0, 8);
        AppendText_02042058(var0, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)arg0->unknown_c8_))->GetString(200)));
    }
    if (arg0->unknown_2e_ > 1) {
        OpenTextWindow_0205d304(arg0->unknown_8c_, var0, 0, 0, 1, 1, 0);
    } else {
        OpenTextWindow_0205d304(arg0->unknown_8c_, var0, 0, 0, 0, 1, 0);
    }
    int var10 = arg0->unknown_2e_;
    struct Struct_ov003_0217dd60* var11 = arg0->unknown_8c_;
    var11->unknown_8_ = var10;
    var11->unknown_58_ = var10;
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)((char*)var11 + 4), 1, 6, 0);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)((char*)var11 + 0x54), 1, 6, 0);
    unsigned char var12 = arg0->unknown_2c_;
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)((char*)var11 + 4), var12);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)((char*)var11 + 0x54), var12);
    var11->unknown_94_ = 1;
    var11->unknown_95_ = 1;
}
#else
extern "C" ARM void func_ov003_0217dd60(struct Struct_ov003_0217dd60_2* arg0) {
    char var13[0x400];
    GetZone3D_02012fe4();
    GetMessageWindow_020421a0();
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)arg0->unknown_90_, 0, 1);
    int var14 = arg0->unknown_10_;
    arg0->unknown_90_->unknown_b1_ = 0;
    short var15 = (short)(var14 >> 3);
    {
        struct Struct_ov003_0217dd60* var16 = arg0->unknown_90_;
        var16->unknown_a0_ = var15;
        var16->unknown_a2_ = 11;
    }
    {
        struct Struct_ov003_0217dd60* var17 = arg0->unknown_90_;
        var17->unknown_a4_ = (32 - var15) >> 1;
        var17->unknown_a6_ = 2;
    }
    {
        struct Struct_ov003_0217dd60* var18 = arg0->unknown_90_;
        var18->unknown_a8_ = 12;
        var18->unknown_aa_ = 6;
    }
    {
        struct Struct_ov003_0217dd60* var19 = arg0->unknown_90_;
        var19->unknown_ac_ = 10;
        var19->unknown_ae_ = 13;
    }
    if (arg0->unknown_32_ > 1) {
        struct Struct_ov003_0217dd60* var20 = arg0->unknown_90_;
        var20->unknown_a0_ = var15;
        var20->unknown_a2_ = 12;
    }
    arg0->unknown_90_->unknown_b5_ = 1;
    EnableKeyMenuCursor_0205cf04(arg0->unknown_90_);
    EnableTouchMenuCursor_0205cef8(arg0->unknown_90_);
    int var21;
    int var22;
    int var23 = arg0->unknown_90_->unknown_68_;
    __clear(var13, 0x400);
    var21 = (var23 + 1) * 6;
    if (var21 > arg0->unknown_30_) {
        var21 = arg0->unknown_30_;
    }
    for (var22 = var23 * 6; var22 < var21; var22++) {
        const char* var24 = (const char*)((int)((StringList*)((struct Struct_0201099c_3*)arg0->unknown_cc_))->GetString((short)(arg0->unknown_18_[var22] + 100)));
        AppendMenuEntry_02041b70(var13, var22 % 6, var24);
        if (var22 != var21 - 1) {
            AppendText_02042058(var13, gMenuEntrySeparatorText_ov003_02180c7f);
        }
    }
    if (arg0->unknown_32_ > 1) {
        unsigned char* var25 = GetNextTextWindowSlot_0205e00c((struct TextWindowManager_0205d81c*)arg0->unknown_90_, 0);
        if (var25 != NULL) {
            SetTextWindowPageNumberShown_02050400(var25, 1);
            SetTextWindowPage_0205042c(var25, var23);
            SetTextWindowPageCount_02050440(var25, arg0->unknown_32_);
        }
    }
    if (arg0->unknown_32_ > 1) {
        OpenTextWindow_0205d304(arg0->unknown_90_, var13, 0, 0, 1, 1, 0, 0);
    } else {
        OpenTextWindow_0205d304(arg0->unknown_90_, var13, 0, 0, 0, 1, 0, 0);
    }
    int var26 = arg0->unknown_32_;
    struct Struct_ov003_0217dd60* var27 = arg0->unknown_90_;
    var27->unknown_8_ = var26;
    var27->unknown_58_ = var26;
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)((char*)var27 + 4), 1, 6, 0);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)((char*)var27 + 0x54), 1, 6, 0);
    unsigned char var28 = arg0->unknown_30_;
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)((char*)var27 + 4), var28);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)((char*)var27 + 0x54), var28);
    var27->unknown_94_ = 1;
    var27->unknown_95_ = 1;
}
#endif

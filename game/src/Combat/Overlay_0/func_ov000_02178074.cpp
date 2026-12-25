#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#include "std_library_functions.h"

struct TextWindowManager_0205d81c;
struct TextWindowManager_0205d5d0;

struct TextWindow_0205d0e0 {
    char unknown_0_[0xc2];
    short palette_c2_;
};

struct Struct_ov000_02178074 {
    char unknown_0_[0x58];
    int unknown_58_;
    char unknown_5c_[0x44];
    short unknown_a0_;
    short unknown_a2_;
    short unknown_a4_;
    short unknown_a6_;
    short unknown_a8_;
    short nextTextY_aa_;
    short unknown_ac_;
    short unknown_ae_;
    char unknown_b0_;
    unsigned char unknown_b1_;
};

struct Struct_ov000_02178074_2 {
    char unknown_0_[0x188];
    struct Struct_ov000_02178074 unknown_188_;
};

struct Struct_ov000_02178074_3 {
    char unknown_0_[0x44];
    int unknown_44_;
    int unknown_48_;
};

struct Struct_ov000_02178074_4 {
#if defined(jpn)
    char unknown_0_[0x28];
#else
    char unknown1_0_[0x5c];
#endif
    char* unknown_5c_;
};

extern "C" Struct_ov000_02178074_4* GetMessageWindow_020421a0();
extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void ShowItemDescriptionWindow_ov000_021781f8(struct Struct_ov000_02178074_2* battleUI, struct Struct_ov000_02178074_3* panel);
extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(struct Struct_ov000_02178074_2* battleUI, int panelCount, int enemyTargetCount);
extern "C" void BuildBattleWeaponListText_ov000_0217831c(struct Struct_ov000_02178074_2* battleUI, void* buffer);
extern "C" void PositionAttachedWindowPair_ov000_02176210(struct Struct_ov000_02178074* windowManager, int windowId, int attachedWindowId);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(struct Struct_ov000_02178074* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(struct Struct_ov000_02178074* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: func_ov000_02178074
extern "C" ARM void func_ov000_02178074(struct Struct_ov000_02178074_2* arg0, struct Struct_ov000_02178074_3* arg1, int arg2, int arg3) {
    if (arg1 == 0) {
        return;
    }
    int var0 = arg1->unknown_44_;
    int var1 = arg1->unknown_48_;
    ShowItemDescriptionWindow_ov000_021781f8(arg0, arg1);
    ConfigureBattleMenuCursors_ov000_0217c638(arg0, arg2, arg3);
    struct Struct_ov000_02178074* var2 = &arg0->unknown_188_;
#if defined(jpn)
    var2->unknown_a0_ = 0x10;
#else
    var2->unknown_a0_ = 0x12;
#endif
    var2->unknown_a2_ = 9;
#if defined(jpn)
    var2->unknown_a4_ = (var0 >> 3) + 9;
#else
    var2->unknown_a4_ = (var0 >> 3) + 0xe;
#endif
    var2->unknown_a6_ = var1 >> 3;
    var2->unknown_a8_ = 0xc;
    var2->nextTextY_aa_ = 8;
    var2->unknown_ac_ = 0xa;
    var2->unknown_ae_ = 0xc;
    var2->unknown_b1_ = 7;
#if defined(jpn)
    char* var4;
#endif
    int var3 = var2->unknown_58_;
#if defined(jpn)
    var4 = GetMessageWindow_020421a0()->unknown_5c_;
#else
    char* var4 = GetMessageWindow_020421a0()->unknown_5c_;
#endif
#if defined(jpn)
    memset(var4, 0, 0x800);
#else
    memset(var4, 0, 0x960);
#endif
    BuildBattleWeaponListText_ov000_0217831c(arg0, var4);
    int var5 = (var3 > 1) ? 1 : 0;
#if defined(jpn)
    OpenTextWindow_0205d304(&arg0->unknown_188_, var4, 0, 0, var5, 1, 0);
#else
    OpenTextWindow_0205d304(var2, var4, 0, 0, var5, 1, 0, 0);
#endif
    struct TextWindow_0205d0e0* var6 = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)var2, 0x21);
    if (var6 != 0) {
        var6->palette_c2_ = 0;
    }
#if defined(jpn)
    PositionAttachedWindowPair_ov000_02176210(&arg0->unknown_188_, 7, 0x21);
#else
    PositionAttachedWindowPair_ov000_02176210(var2, 7, 0x21);
#endif
#if defined(jpn)
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)&arg0->unknown_188_, 7, (int)var4, 1);
#else
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)var2, 7, (int)var4, 1, 0);
#endif
}

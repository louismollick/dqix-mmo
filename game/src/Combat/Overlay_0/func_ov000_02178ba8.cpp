#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x28
#define REGION_OFFSET_1 0x800
#else
#define REGION_OFFSET_0 0x5c
#define REGION_OFFSET_1 0x960
#endif

#include "std_library_functions.h"

struct TextWindow_0205d0e0 {
    char unknown_0_[0xc2];
    short palette_c2_;
};

struct TextWindowManager_0205d81c {
    char unknown_0_[0x54];
    int unknown_54_;
    char unknown_58_[0xa0 - 0x58];
    short unknown_a0_;
    short unknown_a2_;
    short unknown_a4_;
    short unknown_a6_;
    short unknown_a8_;
    short unknown_aa_;
    short unknown_ac_;
    short unknown_ae_;
    char cursorWindowId_b0_;
    unsigned char unknown_b1_;
};

struct Struct_ov000_02178ba8 {
    char unknown_0_[REGION_OFFSET_0];
    void* unknown_5c_;
};

struct Struct_ov000_02178ba8_2 {
    char unknown_0_[0x44];
    int x_44_;
    int y_48_;
};

struct Struct_ov000_02178ba8_3 {
    char unknown_0_[0x188];
    TextWindowManager_0205d81c windowManager_188_;
};

extern "C" Struct_ov000_02178ba8* GetMessageWindow_020421a0();
extern "C" int GetMenuCursorItemCount_0205bafc(void* cursor);
extern "C" TextWindow_0205d0e0* FindTextWindow_0205d81c(TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void func_ov000_02178d28(Struct_ov000_02178ba8_3* arg0, Struct_ov000_02178ba8_2* arg1);
extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(Struct_ov000_02178ba8_2* panel, int panelCount, int enemyTargetCount);
extern "C" void BuildSpellListText_ov000_02178f28(Struct_ov000_02178ba8_3* battleUI, Struct_ov000_02178ba8_2* panel, void* buffer);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(TextWindowManager_0205d81c* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(TextWindowManager_0205d81c* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif
extern "C" void PositionAttachedWindowPair_ov000_02176210(TextWindowManager_0205d81c* windowManager, int windowId, int attachedWindowId);

// USA: func_ov000_02178ba8
extern "C" ARM void func_ov000_02178ba8(Struct_ov000_02178ba8_3* arg0, Struct_ov000_02178ba8_2* arg1, int arg2, int arg3) {
    func_ov000_02178d28(arg0, arg1);
    int var0 = arg1->x_44_;
    int var1 = arg1->y_48_;
    ConfigurePanelMenuCursors_ov000_0217ab8c(arg1, arg2, arg3);
    TextWindowManager_0205d81c* var2 = &arg0->windowManager_188_;
#if defined(jpn)
    var2->unknown_a0_ = 0xd;
#else
    var2->unknown_a0_ = 0x10;
#endif
    var2->unknown_a2_ = 9;
#if defined(jpn)
    var2->unknown_a4_ = (var0 >> 3) + 9;
#else
    var2->unknown_a4_ = (var0 >> 3) + 0x10;
#endif
    var2->unknown_a6_ = var1 >> 3;
    var2->unknown_a8_ = 0xc;
    var2->unknown_aa_ = 8;
    var2->unknown_ac_ = 0xa;
    var2->unknown_ae_ = 0xc;
    var2->unknown_b1_ = 0xf;
    int var3 = 0;
    if (GetMenuCursorItemCount_0205bafc(&var2->unknown_54_) > 4) {
        var3 = 1;
    }
    void* var4 = GetMessageWindow_020421a0()->unknown_5c_;
    memset(var4, 0, REGION_OFFSET_1);
    BuildSpellListText_ov000_02178f28(arg0, arg1, var4);
#if defined(jpn)
    OpenTextWindow_0205d304(var2, var4, 0, 0, var3, 1, 0);
#else
    OpenTextWindow_0205d304(var2, var4, 0, 0, var3, 1, 0, 0);
#endif
    TextWindow_0205d0e0* var5 = FindTextWindow_0205d81c(var2, 0x22);
    if (var5 != NULL) {
        var5->palette_c2_ = 0;
    }
    PositionAttachedWindowPair_ov000_02176210(&arg0->windowManager_188_, 0xf, 0x22);
}

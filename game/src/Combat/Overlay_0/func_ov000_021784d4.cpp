#include <globaldefs.h>
#include "std_library_functions.h"
#include "Combat/Main/BattleList.h"
#include "GameState/GameState.h"

struct Struct_ov000_021784d4 {
    char unknown_0_[0xa0];
    short nextWidth_a0_;
    short nextHeight_a2_;
    short nextX_a4_;
    short nextY_a6_;
    short nextTextX_a8_;
    short nextTextY_aa_;
    short nextCharacterAdvance_ac_;
    short nextLineHeight_ae_;
    char unknown_b0_;
    unsigned char nextWindowId_b1_;
};

struct Struct_ov000_021784d4_2 {
    char unknown_0_[0x79];
    unsigned char unknown_79_;
    char unknown_7a_[0x10e];
    struct Struct_ov000_021784d4 unknown_188_;
};

struct Struct_ov000_021784d4_3 {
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

extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(struct Struct_ov000_021784d4_2* battleUI, int panelCount, int enemyTargetCount);
extern "C" void BuildBattleLineUpMenuText_ov000_02178648(struct Struct_ov000_021784d4_2* battleUI, void* buffer);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(struct Struct_ov000_021784d4* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(struct Struct_ov000_021784d4* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: func_ov000_021784d4
extern "C" ARM void func_ov000_021784d4(struct Struct_ov000_021784d4_2* arg0, struct Struct_ov000_021784d4_3* arg1, int arg2, int arg3) {
    if (arg1 == 0) {
        return;
    }
    int var0 = arg1->unknown_44_;
    int var1 = arg1->unknown_48_;
    GetParty_02010828(GameState::GetInstance());
    unsigned char var2 = arg0->unknown_79_;
    ConfigureBattleMenuCursors_ov000_0217c638(arg0, arg2, arg3);
    struct Struct_ov000_021784d4* var3 = &arg0->unknown_188_;
#if defined(jpn)
    var3->nextWidth_a0_ = 0xa;
#else
    var3->nextWidth_a0_ = 0x10;
#endif
    var3->nextHeight_a2_ = 1;
    var3->nextX_a4_ = (var0 >> 3) + 9;
    var3->nextY_a6_ = (var1 >> 3) + 1;
    var3->nextTextX_a8_ = 0xc;
    var3->nextTextY_aa_ = 0xa;
    var3->nextCharacterAdvance_ac_ = 0xa;
    var3->nextLineHeight_ae_ = 0xd;
    if (var2 == 2) {
        var3->nextTextX_a8_ = 0xc;
        var3->nextTextY_aa_ = 0xa;
    }
    if (var2 == 3) {
        var3->nextTextX_a8_ = 0xc;
        var3->nextTextY_aa_ = 8;
    }
    if (var2 == 4) {
        var3->nextTextX_a8_ = 0xc;
        var3->nextTextY_aa_ = 4;
        var3->nextCharacterAdvance_ac_ = 0xa;
        var3->nextLineHeight_ae_ = 0xb;
    }
    var3->nextWindowId_b1_ = 8;
    char* var4 = GetMessageWindow_020421a0()->unknown_5c_;
#if defined(jpn)
    memset(var4, 0, 0x800);
#else
    memset(var4, 0, 0x960);
#endif
    BuildBattleLineUpMenuText_ov000_02178648(arg0, var4);
#if defined(jpn)
    OpenTextWindow_0205d304(&arg0->unknown_188_, var4, 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(var3, var4, 0, 1, 0, 1, 0, 0);
#endif
}

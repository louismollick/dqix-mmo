#include "battle-view.h"
#include <globaldefs.h>
#define IS_JPN 0

#include <std_library_functions.h>
#include <Graphics/VRAMStaging.h>
#include <NitroSDK/BGBases.h>
struct CanvasWindow_020e1cb8;
extern "C" void CloseCanvasWindow_020e1cb8(CanvasWindow_020e1cb8*);
extern void* data_02107800;
struct Struct_02043124 {
    char unknown_0_[IS_JPN ? 4 : 0x38];
    CanvasWindow_020e1cb8* unknown_38_;
    char unknown_3c_[IS_JPN ? 0x860 : 0x95c];
    int unknown_998_, unknown_99c_, unknown_9a0_;
    char unknown_9a4_[IS_JPN ? 0xf89 : 0x1028];
    unsigned char unknown_19cc_;
};
#define REG_BG_OFFSET (*(volatile unsigned int*)0x04000018)
#define REG_DISPCNT (*(volatile unsigned int*)0x04000000)
// USA: CloseMessageWindow_02043124
extern "C" ARM void CloseMessageWindow_02043124(Struct_02043124* window) {
    BattleView::Record(BattleView::Clear);
    window->unknown_9a0_ = 0;
    window->unknown_998_ = 0;
    if (window->unknown_19cc_) {
        window->unknown_19cc_ = 0;
        void* screenBuffer = data_02107800;
        memset(screenBuffer, 0, 0x1000);
        StageMemoryToVRAM((VRAMSubregion)7, screenBuffer, 0, 0x800, true, false);
        StageMemoryToVRAM((VRAMSubregion)9, screenBuffer, 0, 0x800, true, false);
        void* bg1Screen = (void*)GetMainBG1ScreenBase();
        if (bg1Screen) memset(bg1Screen, 0, 0x800);
        REG_BG_OFFSET = 0;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | 0x1300;
    }
    if (window->unknown_38_) {
        CloseCanvasWindow_020e1cb8(window->unknown_38_);
    }
    window->unknown_38_ = 0;
}

#if defined(jpn)
enum {Enum_ov023_021e3f34_312=0x134, Enum_ov023_021e3f34_1252=0x4e0, Enum_ov023_021e3f34_1255=0x4e3, Enum_ov023_021e3f34_1254=0x4e2, Enum_ov023_021e3f34_230=0xe2};
#else
enum {Enum_ov023_021e3f34_312=0x138, Enum_ov023_021e3f34_1252=0x4e4, Enum_ov023_021e3f34_1255=0x4e7, Enum_ov023_021e3f34_1254=0x4e6, Enum_ov023_021e3f34_230=0xe6};
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetResources_0200fb8c(int* gameState);
struct GameResources;
void SetBrightness(GameResources*, int, int);
int IsBrightnessTransitionActive(GameResources*);
extern "C" int IsJinglePlaying_0209ca2c(void* manager);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern int gMusicManager_02109bf4;

struct Struct_ov023_021e3f34 { char unknown_0_[Enum_ov023_021e3f34_312]; int pPreviousCamera_138_; char unknown_13c_[Enum_ov023_021e3f34_1252 - Enum_ov023_021e3f34_312 - 4]; unsigned char step_4e4_; };

// USA: CloseEquipMenu_ov023_021e3f34
extern "C" ARM void CloseEquipMenu_ov023_021e3f34(struct Struct_ov023_021e3f34* equipMenu) {
    GameState* gameState = GameState::GetInstance();
    int gameResources = GetResources_0200fb8c((int*)gameState);
    if (equipMenu->step_4e4_ == 0) {
        SetBrightness((GameResources*)gameResources, -16, 15);
        equipMenu->step_4e4_++;
    }
    if (IsBrightnessTransitionActive((GameResources*)gameResources)) return;
    if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4)) return;
    SetCamera_020100c4(gameState, equipMenu->pPreviousCamera_138_);
    equipMenu->step_4e4_ = 0;
    *(signed char*)((char*)equipMenu + Enum_ov023_021e3f34_1255) = *(signed char*)((char*)equipMenu + 0x400 + Enum_ov023_021e3f34_230);
    *(signed char*)((char*)equipMenu + Enum_ov023_021e3f34_1254) = -1;
}

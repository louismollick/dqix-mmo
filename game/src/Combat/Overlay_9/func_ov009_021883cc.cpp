// USA: func_ov009_021883cc
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Resource/CharacterCreationUI.h"
#include "NitroSDK/ColorEffects.h"

extern "C" int GetResources_0200fb8c(int*);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
#if defined(jpn)
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char*, int);
#else
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char*, int);
#endif

extern "C" ARM void func_ov009_021883cc(unsigned char* arg0) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
    GameResources* var1 = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
    unsigned char var2 = var0->subStep_c59_;
    if (var2 == 0) {
        SetBrightness(var1, -16, 15);
        ++var0->subStep_c59_;
        return;
    }
    if (var2 != 1 || IsBrightnessTransitionActive(var1))
        return;
    CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)&var0->windowManagers_1f8_[0], 1);
    CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)&var0->windowManagers_1f8_[1], 1);
    ColorEffect_ConfigureBrightnessAdjust(0x04001050, 1, 0);
#if defined(jpn)
    SetCompanionCreationStep_ov009_021855dc(arg0, 12);
#else
    SetCompanionCreationStep_ov009_021855dc(arg0, 12);
#endif
}

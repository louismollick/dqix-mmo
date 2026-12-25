#if defined(jpn)
enum {Enum_ov023_021e3db0_296=0x124, Enum_ov023_021e3db0_304=0x12c, Enum_ov023_021e3db0_1252=0x4e0};
#else
enum {Enum_ov023_021e3db0_296=0x128, Enum_ov023_021e3db0_304=0x130, Enum_ov023_021e3db0_1252=0x4e4};
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int GetResources_0200fb8c(int* gameState);
struct GameResources;
void SetBrightness(GameResources*, int, int);
int IsBrightnessTransitionActive(GameResources*);

extern "C" void UpdateCharacterModelLoad_ov023_021e5020(void* characterModel);
extern "C" void SwitchEquipMenuMember_ov023_021e4c18(void* equipMenu);
extern "C" void RotateEquipMenuModel_ov023_021e463c(void* equipMenu, int tickCount);
extern "C" void SwapInNextEquipMenuModel_ov023_021e447c(void* equipMenu);
extern "C" void func_ov023_021e456c(void* arg0);
extern "C" void func_ov023_021e3e98(void* arg0);
extern "C" void func_ov005_02154de8(void* arg0);

struct Struct_ov023_021e3db0 {
    void* pEquipMenuUI_0_;
    char unknown_4_[Enum_ov023_021e3db0_296 - 0x4];
    void* pShownModel_128_;
    void* pNextModel_12c_;
    char unknown_130_[Enum_ov023_021e3db0_1252 - Enum_ov023_021e3db0_304];
    unsigned char step_4e4_;
};

// USA: UpdateOpenEquipMenu_ov023_021e3db0
extern "C" ARM void UpdateOpenEquipMenu_ov023_021e3db0(struct Struct_ov023_021e3db0* equipMenu) {
    int resources = GetResources_0200fb8c((int*)GameState::GetInstance());

    if (equipMenu->pShownModel_128_ != 0) {
        UpdateCharacterModelLoad_ov023_021e5020(equipMenu->pShownModel_128_);
    }
    if (equipMenu->pNextModel_12c_ != 0) {
        UpdateCharacterModelLoad_ov023_021e5020(equipMenu->pNextModel_12c_);
    }

    if (equipMenu->step_4e4_ == 0) {
        if (equipMenu->pShownModel_128_ != 0 && *((unsigned char*)equipMenu->pShownModel_128_ + 0xc12) != 0) {
            return;
        }
        SetBrightness((GameResources*)resources, 0, 15);
        equipMenu->step_4e4_++;
    } else if (equipMenu->step_4e4_ == 1) {
        if (!IsBrightnessTransitionActive((GameResources*)resources)) {
            equipMenu->step_4e4_++;
        }
    } else if (equipMenu->step_4e4_ == 2) {
        SwitchEquipMenuMember_ov023_021e4c18(equipMenu);
        int tickCount = GameState::GetInstance()->GetTickCount();
        RotateEquipMenuModel_ov023_021e463c(equipMenu, tickCount);
        SwapInNextEquipMenuModel_ov023_021e447c(equipMenu);
        func_ov023_021e456c(equipMenu);
        func_ov023_021e3e98(equipMenu);
    }

    if (equipMenu->pEquipMenuUI_0_ == 0) {
        return;
    }
    func_ov005_02154de8(equipMenu->pEquipMenuUI_0_);
}

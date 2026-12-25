#include <globaldefs.h>

struct Struct_ov009_02188454 { unsigned int unknown_0_, unknown_4_, unknown_8_; };
extern "C" void SetCharacterModelFacing_ov023_021e60e0(void* characterModel, unsigned int angle);
extern "C" void SetCharacterModelRotation_ov023_021e6088(void* characterModel, Struct_ov009_02188454* rotation);
extern "C" void GetCharacterModelRotation_ov023_021e613c(Struct_ov009_02188454* rotation, char* model);
extern "C" void ClearCharacterModelPartItemId_ov023_021e6158(void* characterModel, int part);

struct Struct_ov023_021e447c {
#if defined(jpn)
    char unknown_0_[0x124];
#else
    char unknown1_0_[0x128];
#endif
    void* pShownModel_128_;
    void* pNextModel_12c_;
#if defined(jpn)
    char unknown1_12c_[0x56c - 0x12c];
#else
    char unknown_130_[0x634 - 0x130];
#endif
    unsigned short flags_634_;
};

// USA: SwapInNextEquipMenuModel_ov023_021e447c
extern "C" ARM void SwapInNextEquipMenuModel_ov023_021e447c(Struct_ov023_021e447c* equipMenu) {
    if (!(equipMenu->flags_634_ & 0x8)) return;
    if (*(unsigned char*)((char*)equipMenu->pNextModel_12c_ + 0xc12) != 0) return;
    if (equipMenu->flags_634_ & 0x40) {
        SetCharacterModelFacing_ov023_021e60e0(equipMenu->pShownModel_128_, 0x1eb);
        SetCharacterModelFacing_ov023_021e60e0(equipMenu->pNextModel_12c_, 0x1eb);
    } else {
        Struct_ov009_02188454 rotation;
        GetCharacterModelRotation_ov023_021e613c(&rotation, (char*)equipMenu->pShownModel_128_);
        SetCharacterModelRotation_ov023_021e6088(equipMenu->pNextModel_12c_, &rotation);
    }
    void* shownModel = equipMenu->pShownModel_128_;
    equipMenu->pShownModel_128_ = equipMenu->pNextModel_12c_;
    equipMenu->pNextModel_12c_ = shownModel;
    ClearCharacterModelPartItemId_ov023_021e6158(equipMenu->pNextModel_12c_, 0);
    ClearCharacterModelPartItemId_ov023_021e6158(equipMenu->pNextModel_12c_, 1);
    ClearCharacterModelPartItemId_ov023_021e6158(equipMenu->pNextModel_12c_, 5);
    ClearCharacterModelPartItemId_ov023_021e6158(equipMenu->pNextModel_12c_, 6);
    ClearCharacterModelPartItemId_ov023_021e6158(equipMenu->pNextModel_12c_, 2);
    ClearCharacterModelPartItemId_ov023_021e6158(equipMenu->pNextModel_12c_, 3);
    ClearCharacterModelPartItemId_ov023_021e6158(equipMenu->pNextModel_12c_, 4);
    equipMenu->flags_634_ &= ~0x8;
    equipMenu->flags_634_ &= ~0x40;
}

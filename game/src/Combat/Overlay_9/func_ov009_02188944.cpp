#include <globaldefs.h>
#include "Resource/CharacterCreationUI.h"

struct Struct_ov009_02187b34 {
    short equippedItems_0_[10];
    unsigned char gender_14_0_ : 1;
    unsigned char skinColor_14_1_ : 3;
    unsigned char eyeColor_14_4_ : 4;
    unsigned char hairColor_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
    short unknown_16_;
    short widthScale_18_;
    short heightScale_1a_;
};

struct Struct_ov005_0215840c_2 {
    char unknown_0_[0x488];
    Struct_ov009_02187b34 appearance_488_;
};

extern "C" void ClearCharacterModelPartItemId_ov023_021e6158(void* characterModel, int part);
extern "C" void func_ov009_02188bf8(unsigned char* arg0, int arg1, short* arg2, short* arg3);
extern "C" void func_ov023_021e5e68(void* arg0, int arg1, int arg2);
extern "C" int func_ov009_02188b14(void* arg0, int arg1, int arg2);
extern "C" void StageCharacterModelPalettes_ov023_021e540c(void* characterModel);

// USA: ApplyCompanionCreationPick_ov009_02188944
#if defined(jpn)
extern "C" ARM void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex)
{
    Struct_ov009_02187b34* appearance = &((Struct_ov005_0215840c_2*)menu->pMemberData_d88_)->appearance_488_;
    int step = menu->step_c58_;
    if (step == 1)
    {
        appearance->gender_14_0_ = pickIndex;
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 0);
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 2);
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 3);
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 4);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 2)
    {
        func_ov009_02188bf8((unsigned char*)menu, pickIndex, &appearance->widthScale_18_, &appearance->heightScale_1a_);
        func_ov023_021e5e68(menu->pShownModel_7f8_, appearance->widthScale_18_, appearance->heightScale_1a_);
        func_ov023_021e5e68(menu->pNextModel_7fc_, appearance->widthScale_18_, appearance->heightScale_1a_);
    }
    else if (step == 5)
    {
        appearance->equippedItems_0_[2] = func_ov009_02188b14(menu, 5, pickIndex) + 0x233c;
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 2);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 3)
    {
        appearance->equippedItems_0_[3] = func_ov009_02188b14(menu, 3, pickIndex) + 0x2328;
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 3);
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 4);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 4)
    {
        appearance->hairColor_15_0_ = pickIndex;
        ClearCharacterModelPartItemId_ov023_021e6158(menu->pNextModel_7fc_, 4);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 6)
    {
        appearance->skinColor_14_1_ = pickIndex;
        StageCharacterModelPalettes_ov023_021e540c(menu->pShownModel_7f8_);
    }
    else if (step == 7)
    {
        appearance->eyeColor_14_4_ = pickIndex;
        StageCharacterModelPalettes_ov023_021e540c(menu->pShownModel_7f8_);
    }
}
#else
extern "C" ARM void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex)
{
    Struct_ov009_02187b34* appearance = &((Struct_ov005_0215840c_2*)menu->pMemberData_d88_)->appearance_488_;
    int step = menu->step_c58_;
    void* nextModel = menu->pNextModel_7fc_;
    void* shownModel = menu->pShownModel_7f8_;
    if (step == 1)
    {
        appearance->gender_14_0_ = pickIndex;
        ClearCharacterModelPartItemId_ov023_021e6158(nextModel, 0);
        ClearCharacterModelPartItemId_ov023_021e6158(nextModel, 2);
        ClearCharacterModelPartItemId_ov023_021e6158(nextModel, 3);
        ClearCharacterModelPartItemId_ov023_021e6158(nextModel, 4);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 2)
    {
        func_ov009_02188bf8((unsigned char*)menu, pickIndex, &appearance->widthScale_18_, &appearance->heightScale_1a_);
        func_ov023_021e5e68(shownModel, appearance->widthScale_18_, appearance->heightScale_1a_);
        func_ov023_021e5e68(nextModel, appearance->widthScale_18_, appearance->heightScale_1a_);
    }
    else if (step == 5)
    {
        appearance->equippedItems_0_[2] = func_ov009_02188b14(menu, 5, pickIndex) + 0x233c;
        ClearCharacterModelPartItemId_ov023_021e6158(nextModel, 2);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 3)
    {
        appearance->equippedItems_0_[3] = func_ov009_02188b14(menu, 3, pickIndex) + 0x2328;
        ClearCharacterModelPartItemId_ov023_021e6158(nextModel, 3);
        ClearCharacterModelPartItemId_ov023_021e6158(nextModel, 4);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 4)
    {
        appearance->hairColor_15_0_ = pickIndex;
        ClearCharacterModelPartItemId_ov023_021e6158(nextModel, 4);
        menu->flags_d9c_ |= 2;
    }
    else if (step == 6)
    {
        appearance->skinColor_14_1_ = pickIndex;
        StageCharacterModelPalettes_ov023_021e540c(shownModel);
    }
    else if (step == 7)
    {
        appearance->eyeColor_14_4_ = pickIndex;
        StageCharacterModelPalettes_ov023_021e540c(shownModel);
    }
}
#endif

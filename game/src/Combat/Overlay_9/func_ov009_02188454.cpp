#include <globaldefs.h>
#include "World/Object3D.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif


struct Struct_ov009_021863d0 {
    char unknown_0_[0xc12];
    unsigned char isLoading_c12_;
};

struct Struct_ov009_02187b34 {
    short equippedItems_0_[10];
    unsigned char unknown_14_[4];
    short widthScale_18_;
    short heightScale_1a_;
};

struct Struct_ov005_0215840c_2 {
    char unknown_0_[0x488];
    Struct_ov009_02187b34 appearance_488_;
};

struct Struct_ov009_021842a0_2 {
#if defined(jpn)
    char unknown_0_[0x7bc];
#else
    char unknown1_0_[0x7f8];
#endif
    Struct_ov009_021863d0* pShownModel_7f8_;
    Struct_ov009_021863d0* unknown_7fc_;
    char unknown_800_[0xd88 - 0x800];
    Struct_ov005_0215840c_2* pMemberData_d88_;
    char unknown_d8c_[0xd9c - 0xd8c];
    unsigned int flags_d9c_;
    signed char unknown_da0_[2];
    unsigned char unknown_da2_;
    unsigned char gender_da3_;
    unsigned char unknown_da4_[2];
};

extern "C" void SetCharacterModelFacing_ov023_021e60e0(void*, unsigned int);
extern "C" Vector3i GetCharacterModelRotation_ov023_021e613c(Struct_ov009_021863d0* rotation);
struct Struct_ov009_02188454;
extern "C" void SetCharacterModelRotation_ov023_021e6088(void*, Struct_ov009_02188454*);
extern "C" Object3D* GetCharacterModelObject_ov023_021e6194(Struct_ov009_021863d0* characterModel);
extern "C" void func_ov009_02188bf8(unsigned char*, int, short*, short*);
extern "C" void func_ov023_021e5e68(Struct_ov009_021863d0* arg0, int arg1, int arg2);
extern "C" int func_020d2ff0(const char* arg0);

// USA: ShowNextCompanionModel_ov009_02188454
extern "C" ARM void ShowNextCompanionModel_ov009_02188454(Struct_ov009_021842a0_2* menu) {
    if (menu->flags_d9c_ & 4) {
        Struct_ov009_021863d0* nextModel = menu->unknown_7fc_;
        if (nextModel != NULL && nextModel->isLoading_c12_ != 0)
            return;

        if (menu->flags_d9c_ & 0x40000) {
            SetCharacterModelFacing_ov023_021e60e0(menu->pShownModel_7f8_, 0x1eb);
            menu->flags_d9c_ &= ~0x40000;
        }
        const Vector3i& rotation = GetCharacterModelRotation_ov023_021e613c(menu->pShownModel_7f8_);
        SetCharacterModelRotation_ov023_021e6088(menu->unknown_7fc_, (Struct_ov009_02188454*)&rotation);

        Object3D* shownObject = GetCharacterModelObject_ov023_021e6194(menu->pShownModel_7f8_);
        Object3D* nextObject = GetCharacterModelObject_ov023_021e6194(menu->unknown_7fc_);
        const BCFG::AnimationRecord* nextAnimation = nextObject->activeAnimationRecord_;
        int nextAnimationNameLength = 0;
        int shownAnimationNameLength = 0;
        const BCFG::AnimationRecord* shownAnimation = shownObject->activeAnimationRecord_;
        if (nextAnimation != NULL)
            nextAnimationNameLength = func_020d2ff0(nextAnimation->name);
        if (shownAnimation != NULL)
            shownAnimationNameLength = func_020d2ff0(shownAnimation->name);
        if (nextAnimationNameLength == shownAnimationNameLength && shownAnimation != NULL) {
            nextObject->MaybeSetRegularAnimation(shownAnimation->name, 0);
            nextObject->SetCurrentAnimationTime(shownObject->animationTime_);
        }

        Struct_ov009_021863d0* previousModel = menu->pShownModel_7f8_;
        menu->pShownModel_7f8_ = menu->unknown_7fc_;
        menu->unknown_7fc_ = previousModel;

        if (menu->flags_d9c_ & 0x20000) {
            unsigned char gender = menu->gender_da3_;
            Struct_ov009_02187b34* appearance = &menu->pMemberData_d88_->appearance_488_;
            unsigned char bodyType = menu->unknown_da4_[gender];
            func_ov009_02188bf8((unsigned char*)menu, bodyType, &appearance->widthScale_18_, &appearance->heightScale_1a_);
            func_ov023_021e5e68(menu->pShownModel_7f8_, appearance->widthScale_18_, appearance->heightScale_1a_);
            func_ov023_021e5e68(menu->unknown_7fc_, appearance->widthScale_18_, appearance->heightScale_1a_);
            menu->flags_d9c_ &= ~0x20000;
        }
        menu->flags_d9c_ &= ~4;
    }
}

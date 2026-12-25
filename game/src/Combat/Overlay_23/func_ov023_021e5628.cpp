#include <globaldefs.h>
#include "World/Object3D.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"

#if defined(jpn)
#define func_02031234 func_02030d6c
#endif

#if defined(jpn)
#define func_020c555c func_020c7028
#endif

extern "C" unsigned short (*GetCharacterPalettes_02099cac(void))[2];
extern "C" int func_020c555c(int arg0);
extern "C" void func_02031234(int arg0);

extern char gHeadBoneName_ov023_021fdcef;
extern char gRightArmBoneName_ov023_021fdcf4;
extern char gLeftArmBoneName_ov023_021fdcfa;
extern char gRightWeaponBoneName_ov023_021fdd00;
extern char gLeftWeaponBoneName_ov023_021fdd08;
extern char gChestBoneName_ov023_021fdd10;

struct Struct_ov023_021e5628 {
    Object3D bodyObject_0_;
    Object3D trousersObject_ac_;
    Object3D faceObject_158_;
    Object3D hairObject_204_;
    Object3D unknown_2b0_;
    Object3D armObject_35c_;
    Object3D shoesObject_408_;
    Object3D helmetObject_4b4_;
    Object3D weaponObject_560_;
    Object3D shieldObject_60c_;
    unsigned char unknown_6b8_[0xc10 - 0x6b8];
    unsigned char isWeaponOnBothArms_c10_;
    unsigned char unknown_c11_[0xc12 - 0xc11];
    unsigned char isLoading_c12_;
    unsigned char unknown_c13_[0xc14 - 0xc13];
    unsigned char isVisible_c14_;
};

struct Struct_ov023_021e5628_2 {
    Object3D* pWingsObject_0_;
    Object3D* pHaloObject_4_;
};

// USA: DrawCharacterModel_ov023_021e5628
extern "C" ARM void DrawCharacterModel_ov023_021e5628(Struct_ov023_021e5628* characterModel, Struct_ov023_021e5628_2* wingsAndHalo) {
    if (characterModel->isLoading_c12_ != 0) return;
    if (characterModel->isVisible_c14_ == 0) return;

    unsigned short (*characterPalettes)[2] = GetCharacterPalettes_02099cac();
    if (characterPalettes == 0) return;

    unsigned short edgeColor = *(unsigned short*)((char*)characterPalettes + 0x128);
    unsigned short edgeColors[8] = {edgeColor, edgeColor, edgeColor, edgeColor, edgeColor, edgeColor, edgeColor, edgeColor};
    func_020c555c((int)edgeColors);

    if (characterModel->bodyObject_0_.unknown_2_ >= 0) {
        characterModel->bodyObject_0_.AdvanceEffects();
        fix32_t animationTime = characterModel->bodyObject_0_.animationTime_;
        characterModel->shoesObject_408_.SetCurrentAnimationTime(animationTime);
        characterModel->trousersObject_ac_.SetCurrentAnimationTime(animationTime);
        characterModel->armObject_35c_.SetCurrentAnimationTime(animationTime);
    }
    if (characterModel->bodyObject_0_.unknown_2_ <= -1) return;

    characterModel->bodyObject_0_.Draw(true);

    Model3D* bodyModel;
    Model3D* renderModel = *(Model3D**)((char*)characterModel + 8);
    if (renderModel == 0) goto skipMessages;
    if (!renderModel->unknown_flags_a8_0_) renderModel = 0;
    if (renderModel == 0) goto skipMessages;

    {
        bodyModel = characterModel->bodyObject_0_.pModel_;
        if (bodyModel == 0) return;

        int boneIndex = bodyModel->GetBoneIndex(&gHeadBoneName_ov023_021fdcef);
        if (boneIndex > -1) {
            Nitro3D_GetBonePosDirMatrices(&renderModel->renderContext_, 0, 0, boneIndex);
            if (wingsAndHalo != 0 && wingsAndHalo->pHaloObject_4_ != 0) {
                wingsAndHalo->pHaloObject_4_->DrawSimple2(false);
            }
            characterModel->faceObject_158_.SendTransformToFifo();
            characterModel->faceObject_158_.DrawSimple2(false);
            characterModel->hairObject_204_.DrawSimple2(false);
            characterModel->helmetObject_4b4_.DrawSimple2(false);

            if (characterModel->isWeaponOnBothArms_c10_ != 0) {
                boneIndex = bodyModel->GetBoneIndex(&gRightArmBoneName_ov023_021fdcf4);
                if (boneIndex > -1 && characterModel->weaponObject_560_.unknown_2_ > -1) {
                    Nitro3D_GetBonePosDirMatrices(&renderModel->renderContext_, 0, 0, boneIndex);
                    characterModel->weaponObject_560_.DrawSimple2(false);
                }
                boneIndex = bodyModel->GetBoneIndex(&gLeftArmBoneName_ov023_021fdcfa);
                if (boneIndex > -1 && characterModel->weaponObject_560_.unknown_2_ > -1) {
                    Nitro3D_GetBonePosDirMatrices(&renderModel->renderContext_, 0, 0, boneIndex);
                    func_02031234(0x3244);
                    characterModel->weaponObject_560_.DrawSimple2(false);
                }
            } else {
                boneIndex = bodyModel->GetBoneIndex(&gRightWeaponBoneName_ov023_021fdd00);
                if (boneIndex > -1 && characterModel->weaponObject_560_.unknown_2_ > -1) {
                    Nitro3D_GetBonePosDirMatrices(&renderModel->renderContext_, 0, 0, boneIndex);
                    characterModel->weaponObject_560_.DrawSimple2(false);
                }
            }

            boneIndex = bodyModel->GetBoneIndex(&gLeftWeaponBoneName_ov023_021fdd08);
            if (boneIndex > -1 && characterModel->shieldObject_60c_.unknown_2_ > -1) {
                Nitro3D_GetBonePosDirMatrices(&renderModel->renderContext_, 0, 0, boneIndex);
                characterModel->shieldObject_60c_.DrawSimple2(false);
            }

            if (wingsAndHalo != 0 && wingsAndHalo->pWingsObject_0_ != 0) {
                boneIndex = bodyModel->GetBoneIndex(&gChestBoneName_ov023_021fdd10);
                if (boneIndex > -1) {
                    Nitro3D_GetBonePosDirMatrices(&renderModel->renderContext_, 0, 0, boneIndex);
                    wingsAndHalo->pWingsObject_0_->DrawSimple2(false);
                }
            }
        }
    }

skipMessages:
    characterModel->bodyObject_0_.ApplyAnimations(&characterModel->shoesObject_408_);
    characterModel->shoesObject_408_.Draw(true);
    characterModel->bodyObject_0_.ApplyAnimations(&characterModel->trousersObject_ac_);
    characterModel->trousersObject_ac_.Draw(true);
    characterModel->bodyObject_0_.ApplyAnimations(&characterModel->armObject_35c_);
    characterModel->armObject_35c_.Draw(true);
}

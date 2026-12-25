#if defined(jpn)
#define R(j,u) (j)
#define data_0210a00c data_02109cc4
#define data_ov005_0215cd74 data_ov005_0215e154
#define data_ov006_0215ff6c data_ov006_021612d0
#define func_ov005_021556e4 func_ov005_02156cd4
#define func_ov005_02158878 func_ov005_02159e70
#define func_ov005_0215cb4c func_ov005_0215df2c
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "World/Object3D.h"
#include "NitroSDK/Graphics3D/RenderConfig.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0203be40 func_0203b898
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

#if defined(jpn)
#define func_0202ec84 func_0202e7f4
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct Struct_ov006_02154a60 {
    char unknown_0_[0x14];
    void* pOAMEntries_14_;
    char unknown_18_[0x2c];
    int affineIndex_44_;
    char unknown_48_[4];
    int transformFlags_4c_;
    char unknown_50_[0x26];
    short x_76_;
    short y_78_;
    char unknown_7a_[2];
};
struct Struct_ov006_02154a60_2 {
    char unknown_0_[R(0x54, 0x1d4)];
    void* pMenuLayout_1d4_;
    char unknown_1d8_[0x130];
    int normalizedAnimationTime_308_;
    char unknown_30c_[0x1c];
    Vector3fix objectPosition_328_;
    char unknown_334_[0x560];
    Struct_ov006_02154a60 itemSprites_894_[4];
    char unknown_a84_[0x58];
    unsigned char state_adc_;
    char unknown_add_[5];
    unsigned short flags_ae2_;
    char unknown_ae4_[R(0x717, 0x79b)];
    unsigned char unknown_127f_0_ : 1;
    unsigned char isItemInfoPanelShown_127f_1_ : 1;
    unsigned char unknown_127f_2_ : 6;
    char unknown_1280_[0x3b];
    unsigned char ingredientCount_12bb_;
};
extern "C" {
void ClearMenuLayoutBGScreenData_0207fcb8(void*);
void FlushMenuLayoutBGScreenData_0207fd44(void*);
void ResetMatrixStacks_020c5414();
extern Matrix4x3* gBoneMatrixOutputs_ov006_0216038c[3];
struct Struct_ov006_0215ff6c { unsigned char boneIndices_0_[4][4]; };
extern Struct_ov006_0215ff6c data_ov006_0215ff6c;
extern int data_0210a00c;
void* func_020100bc(GameState*);
void func_0202ec84(void*, const Vector3fix*, int*, int*);
void func_0203bd08();
void* func_0203be40();
void func_02076988(Struct_ov006_02154a60*, int, int);
void DrawOBJSPRSprite_02075db0(Struct_ov006_02154a60*, short, short);
}
inline int inline_ov006_02154a60(int arg0, int arg1)
{
    return (int)(((int64_t)arg0 * arg1 + 0x800) >> 12);
}
extern "C" ARM void DrawKrakPotItemSprites_ov006_02154a60(Struct_ov006_02154a60_2* krakPotMainScreen)
{
    if (krakPotMainScreen->isItemInfoPanelShown_127f_1_) return;
    if (!krakPotMainScreen->state_adc_) return;
    void* menuLayout = krakPotMainScreen->pMenuLayout_1d4_;
    ClearMenuLayoutBGScreenData_0207fcb8(menuLayout);
    FlushMenuLayoutBGScreenData_0207fd44(menuLayout);
    if (krakPotMainScreen->flags_ae2_ & 8) return;
    Matrix4x3 boneMatrices[3];
    for (int i = 0; i < 3; i++) gBoneMatrixOutputs_ov006_0216038c[i] = &boneMatrices[i];
    ResetMatrixStacks_020c5414();
    Nitro3DRenderConfig::SubmitToFifo();
    ((Object3D*)((char*)krakPotMainScreen + R(0x368, 0x4e8)))->MaybeUpdateBonePositions();
    for (int i = 0; i < 3; i++) gBoneMatrixOutputs_ov006_0216038c[i] = NULL;
    Vector3fix bonePositions[3] = {
        {boneMatrices[0].translation.x, boneMatrices[0].translation.y, boneMatrices[0].translation.z},
        {boneMatrices[1].translation.x, boneMatrices[1].translation.y, boneMatrices[1].translation.z},
        {boneMatrices[2].translation.x, boneMatrices[2].translation.y, boneMatrices[2].translation.z}};
    int xScales[3] = {boneMatrices[0].entries[0], boneMatrices[1].entries[0], boneMatrices[2].entries[0]};
    int yScales[3] = {boneMatrices[0].entries[4], boneMatrices[1].entries[4], boneMatrices[2].entries[4]};
    for (int i = 0; i < 3; i++) {
        if (xScales[i] < 40) xScales[i] = 40;
        if (yScales[i] < 40) yScales[i] = 40;
    }
    unsigned char ingredientCount = krakPotMainScreen->ingredientCount_12bb_;
    Struct_ov006_0215ff6c boneIndexTable = data_ov006_0215ff6c;
    void* camera = func_020100bc(GameState::GetInstance());
    if (camera) {
        Struct_ov006_02154a60* itemSprite = krakPotMainScreen->itemSprites_894_;
        for (unsigned char i = 0; i < 4; i++, itemSprite++) {
            Vector3fix scaledPosition = bonePositions[boneIndexTable.boneIndices_0_[ingredientCount][i]];
            scaledPosition.x = inline_ov006_02154a60(scaledPosition.x, ((Object3D*)((char*)krakPotMainScreen + R(0x164, 0x2e4)))->GetScale().x);
            scaledPosition.y = inline_ov006_02154a60(scaledPosition.y, ((Object3D*)((char*)krakPotMainScreen + R(0x164, 0x2e4)))->GetScale().y);
            scaledPosition.z = inline_ov006_02154a60(scaledPosition.z, ((Object3D*)((char*)krakPotMainScreen + R(0x164, 0x2e4)))->GetScale().z);
            Vector3fix worldPosition;
            Vector3fix objectPosition = krakPotMainScreen->objectPosition_328_;
            Vector3fix_Add(&scaledPosition, &objectPosition, &worldPosition);
            int screenX, screenY;
            func_0202ec84(camera, &worldPosition, &screenX, &screenY);
            itemSprite->x_76_ = screenX - 18;
            itemSprite->y_78_ = screenY - 12;
        }
    }
    func_0203bd08();
    void* mainOAMBuffer = func_0203be40();
    Struct_ov006_02154a60* ingredientSprite;
    unsigned char spriteIndex;
    int normalizedAnimationTime = krakPotMainScreen->normalizedAnimationTime_308_;
    if ((krakPotMainScreen->flags_ae2_ & 0x2000) || (krakPotMainScreen->flags_ae2_ & 0x80)) {
        if (!((Object3D*)((char*)krakPotMainScreen + R(0x368, 0x4e8)))->HasAnimationStopped()) {
            spriteIndex = 1;
            ingredientSprite = &krakPotMainScreen->itemSprites_894_[1];
            for (; spriteIndex < 4; spriteIndex++) {
                int boneIndex = boneIndexTable.boneIndices_0_[ingredientCount][spriteIndex];
                int oamIndex = spriteIndex * 4 + 0x20;
                ingredientSprite->transformFlags_4c_ = 0x300;
                ingredientSprite->pOAMEntries_14_ = (char*)mainOAMBuffer + oamIndex * 8;
                ingredientSprite->affineIndex_44_ = oamIndex / 4;
                func_02076988(ingredientSprite, xScales[boneIndex], yScales[boneIndex]);
                DrawOBJSPRSprite_02075db0(ingredientSprite, ingredientSprite->x_76_, ingredientSprite->y_78_);
                ingredientSprite++;
            }
        }
    }
    if (krakPotMainScreen->flags_ae2_ & 0x200) {
        data_0210a00c = 0;
        Struct_ov006_02154a60* madeItemSprite = &krakPotMainScreen->itemSprites_894_[0];
        if (normalizedAnimationTime > 983 && madeItemSprite->y_78_ < 192) {
            madeItemSprite->transformFlags_4c_ = 0x300;
            madeItemSprite->pOAMEntries_14_ = (char*)mainOAMBuffer + 0x120;
            madeItemSprite->affineIndex_44_ = 9;
            func_02076988(madeItemSprite, xScales[0], yScales[0]);
            DrawOBJSPRSprite_02075db0(madeItemSprite, madeItemSprite->x_76_, madeItemSprite->y_78_);
        }
    }
}

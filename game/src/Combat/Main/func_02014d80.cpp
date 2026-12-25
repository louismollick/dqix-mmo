#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "World/ZoneObjectResourceLoading.h"
#include "Filesystem/FileIO.h"
#include "NitroSDK/Filesystem/NarcHandle.h"
#include "Graphics/TextureArena.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"
#include "World/Zone3DTypes.h"

struct Struct_02014d80_2 {
    short contentKind_0_, unknown_2_;
    Model3D* pModel_4_;
    Animation3D* pAnimations_8_[4];
};
struct Struct_02014d80_3 {
    short idOrTimeOfDay_0_;
    unsigned char flags_2_, textureFileMask_3_;
    int fileName_4_;
    Struct_02014d80_3* pNextVariant_8_;
};
struct Struct_0201f368 { unsigned char unknown_0_[0x18]; const char* unknown_18_[8]; unsigned char unknown_38_; };
struct Struct_02014d80_4 { int unknown_0_; Struct_0201f368 unknown_4_; };
struct Struct_02014d80_5 {
    unsigned int flag_0_;
    char extension_4_[8];
    Animation3D** pAnimationSlot_c_;
    int unknown_10_;
};
struct Struct_020e6fa8 { Struct_02014d80_5 entries_0_[5]; };
#if defined(jpn)
#define data_020e6fa8 data_020e784c
#endif
extern const Struct_020e6fa8 data_020e6fa8;
extern "C" const char* func_0201f368(Struct_0201f368*, int);
extern "C" void func_020e2fc0(Nitro3DRenderCommandHandler*);

// USA: LoadBMDJModel_02014d80
extern "C" ARM int LoadBMDJModel_02014d80(Zone3D* zone, void* bmdjStruct, Struct_02012ff0* slot, Struct_02014a24* record) {
    Struct_02014d80_4* bmdj = (Struct_02014d80_4*)bmdjStruct;
    Struct_02014d80_2* modelSlot = (Struct_02014d80_2*)slot;
    Struct_02014d80_3* modelRecord = (Struct_02014d80_3*)record;
    GameState* gameState = GameState::GetInstance();
    char* textureArena = (char*)zone->textureArena_50_;
    SafeAllocator* allocator = zone->pAllocator_68_;
    LightingManager* lightingManager = LightingManager::GetInstance();
    int timeOfDayIndex = lightingManager->timeOfDayIndex_;
    Zone3D::Model3DListNode* textureSourceNode = 0;
    int isOutsideEvent = ((Struct_02014d80*)GetZoneEntry_0200fd0c(gameState))->eventId_20_ < 0;
    zone->unknown_834_ = isOutsideEvent;
    for (Struct_02014d80_3* variant = modelRecord->pNextVariant_8_; variant; variant = variant->pNextVariant_8_) {
        if (variant->idOrTimeOfDay_0_ == timeOfDayIndex) { modelRecord = variant; break; }
    }
    char filePath[80];
    unsigned int unpackedSize;
    func_02014d18(modelRecord->fileName_4_, data_020ef1e8, filePath);
    const void* packedFile = GetFileFromNARCInMemory(filePath);
    if (packedFile) {
        modelSlot->pModel_4_ = static_cast<Model3D*>(allocator->Allocate(sizeof(Model3D)));
        void* modelFileData = DecompressLZ77FileIntoAllocatedSpace(&(*allocator), packedFile, &unpackedSize);
        if (modelFileData && modelSlot->pModel_4_) {
            modelSlot->pModel_4_->Clear();
            ((TextureArena*)(textureArena))->Restore();
            modelSlot->pModel_4_->SetAndProcessRawFile(modelFileData, unpackedSize, Model3D::TextureStagingMode_Normal);
            ((TextureArena*)(textureArena))->Save();
            Nitro3DTextureSet* textureSet = modelSlot->pModel_4_->GetTEX0();
            if (textureSet) {
                zone->textureImageMemory_ += Nitro3D_GetTextureBlock1Length((const Nitro3DTextureSet*)(textureSet));
                zone->texturePaletteMemory_ += Nitro3D_GetTextureBlock4Length((const Nitro3DTextureSet*)(textureSet));
            }
            Nitro3DRenderContext* renderContext = modelSlot->pModel_4_->unknown_flags_a8_0_ ? &modelSlot->pModel_4_->renderContext_ : 0;
            if (renderContext) Nitro3D_SetRenderHook(renderContext, func_020e2fc0, 0, 8, 1);
            if (!(modelRecord->flags_2_ & 0x20) && isOutsideEvent) lightingManager->ModelTransformTintBrightnessContrast(modelSlot->pModel_4_->rawInternalModel_);
            for (Zone3D::Model3DListNode* modelNode = zone->firstModel_418_; modelNode; modelNode = modelNode->pNext_) {
                modelSlot->pModel_4_->ApplyTexturesFromModel(&modelNode->model_);
                modelSlot->pModel_4_->SetTEX0(modelNode->model_.GetTEX0());
            }
            Zone3D::Model3DListNode* firstModelNode = zone->firstModel_418_;
            const char* textureFileName;
            int i;
            for (i = 0; i < 8; i++) {
                if (modelRecord->textureFileMask_3_ & (1 << i)) {
                    textureFileName = func_0201f368(&bmdj->unknown_4_, i);
                    if (textureFileName) {
                        textureSourceNode = firstModelNode;
                        while (textureSourceNode) {
                            if (strstr(textureSourceNode->filename_, textureFileName)) goto selected;
                            textureSourceNode = textureSourceNode->pNext_;
                        }
                    }
                }
            }
            textureSourceNode = 0;
    selected:
            int arrayFlags = 0;
            if (!(modelRecord->flags_2_ & 1)) arrayFlags |= 1;
            if (arrayFlags) modelSlot->pModel_4_->CreateBoneMatrixAndMaterialArrays(allocator, arrayFlags);
        }
        if (!modelSlot->pModel_4_) { modelSlot->contentKind_0_ = -1; return 0; }
    } else { modelSlot->contentKind_0_ = -1; return 0; }
    if (modelSlot->pModel_4_) {
        Struct_020e6fa8 animationFileTable;
        animationFileTable = data_020e6fa8;
        animationFileTable.entries_0_[0].pAnimationSlot_c_ = &modelSlot->pAnimations_8_[3];
        animationFileTable.entries_0_[1].pAnimationSlot_c_ = &modelSlot->pAnimations_8_[2];
        animationFileTable.entries_0_[2].pAnimationSlot_c_ = &modelSlot->pAnimations_8_[1];
        animationFileTable.entries_0_[3].pAnimationSlot_c_ = &modelSlot->pAnimations_8_[0];
        Struct_02014d80_5* animationFile = animationFileTable.entries_0_;
        while (animationFile->flag_0_) {
            if (animationFile->flag_0_ & modelRecord->flags_2_) {
                func_02014d18(modelRecord->fileName_4_, animationFile->extension_4_, filePath);
                packedFile = GetFileFromNARCInMemory(filePath);
                if (packedFile) {
                    Animation3D* animation = static_cast<Animation3D*>(allocator->Allocate(sizeof(Animation3D)));
                    void* animationFileData = DecompressLZ77FileIntoAllocatedSpace(&(*allocator), packedFile, &unpackedSize);
                    if (animationFileData && animation) {
                        animation->DefaultInitialize();
                        animation->SetRawFile((Nitro3DFileHeader*)animationFileData);
                        if (textureSourceNode) {
                            animation->CreateData(modelSlot->pModel_4_, allocator, &textureSourceNode->model_);
                            modelSlot->pModel_4_->AddAnimation(animation);
                            *animationFile->pAnimationSlot_c_ = animation;
                        } else {
                            animation->CreateData(modelSlot->pModel_4_, allocator, 0);
                            modelSlot->pModel_4_->AddAnimation(animation);
                            *animationFile->pAnimationSlot_c_ = animation;
                        }
                    }
                }
            }
            animationFile++;
        }
    }
    modelSlot->contentKind_0_ = 0;
    return 1;
}

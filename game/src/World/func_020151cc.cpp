#include "World/ZoneObjectResourceLoading.h"
#include <globaldefs.h>
#include "Graphics/TextureArena.h"
#include "NitroSDK/Graphics3D/Graphics3D.h"
#include "World/Zone3DTypes.h"

// USA: LoadBMDJObject3D_020151cc
extern "C" ARM int LoadBMDJObject3D_020151cc(Zone3D *zone, Struct_02012ff0 *slot, Struct_02014a24 *record) {
    GameState *gameState      = GameState::GetInstance();
    SafeAllocator *allocator  = zone->pAllocator_68_;
    char *textureArena          = (char *)(zone->textureArena_50_);
    LightingManager *lightingManager = LightingManager::GetInstance();
    int isOutsideEvent         = static_cast<Struct_02014d80 *>(GetZoneEntry_0200fd0c(gameState))->eventId_20_ < 0;
    zone->unknown_834_        = isOutsideEvent;
    char filePath[0x50];
    unsigned int unpackedSize;
    func_02014d18(record->fileName_4_, data_020ef1e8, filePath);
    const void *packedModelFile = GetFileFromNARCInMemory(filePath);
    Object3D *object;
    if (packedModelFile != NULL) {
        slot->pContent_4_    = static_cast<Object3D*>(allocator->Allocate(sizeof(Object3D)));
        void *modelFileData = DecompressLZ77FileIntoAllocatedSpace(&(*allocator), packedModelFile, &unpackedSize);
        if (modelFileData != NULL && slot->pContent_4_ != 0) {
            Object3D *newObject = slot->pContent_4_;
            newObject->Initialize();
            ((TextureArena*)(textureArena))->Restore();
            newObject = slot->pContent_4_;
            newObject->SetModelFromFile(allocator, modelFileData, unpackedSize, Model3D::TextureStagingMode_Normal);
            ((TextureArena*)(textureArena))->Save();
            Model3D *model = slot->pContent_4_->pModel_;
            if (model != NULL) {
                Nitro3DTextureSet *textureSet = model->GetTEX0();
                if (textureSet != NULL) {
                    zone->textureImageMemory_ += Nitro3D_GetTextureBlock1Length((const Nitro3DTextureSet*)(textureSet));
                    zone->texturePaletteMemory_ += Nitro3D_GetTextureBlock4Length((const Nitro3DTextureSet*)(textureSet));
                }
                if (!(static_cast<unsigned char>(record->headerBytes_0_[2]) & 0x20) && isOutsideEvent) {
                    lightingManager->ModelTransformTintBrightnessContrast(model->rawInternalModel_);
                }
                for (Zone3D::Model3DListNode *modelNode = zone->firstModel_418_; modelNode != NULL; modelNode = modelNode->pNext_) {
                    model->ApplyTexturesFromModel(&modelNode->model_);
                    model->SetTEX0(modelNode->model_.GetTEX0());
                }
            }
        }
        object = slot->pContent_4_;
        if (object == NULL || object->pModel_ == NULL) {
            slot->contentKind_0_ = -1;
            return 0;
        }
    } else {
        slot->contentKind_0_ = -1;
        return 0;
    }
    if (object != NULL) {
        Struct_020e6f48 animationFileTable = gZoneObjectAnimationFileTable_020e6f48;
        for (Struct_020151cc *animationFile = animationFileTable.entries_0_; animationFile->flag_0_ != 0; animationFile++) {
            if (animationFile->flag_0_ & static_cast<unsigned char>(record->headerBytes_0_[2])) {
                func_02014d18(record->fileName_4_, animationFile->extension_8_, filePath);
                const void *packedAnimationFile = GetFileFromNARCInMemory(filePath);
                if (packedAnimationFile != NULL) {
                    void *animationFileData = DecompressLZ77FileIntoAllocatedSpace(&(*allocator), packedAnimationFile, &unpackedSize);
                    if (animationFileData != NULL) {
                        if (animationFile->animationIndex_4_ < 0) {
                            object->LoadType0AnimationPackageFromBCFGScript(allocator, animationFileData, unpackedSize);
                        } else {
                            object->LoadType0AnimationFromPersistentMemory(animationFile->animationIndex_4_, allocator, animationFileData, unpackedSize);
                        }
                    }
                }
            }
        }
    }
    slot->contentKind_0_ = 2;
    return 1;
}

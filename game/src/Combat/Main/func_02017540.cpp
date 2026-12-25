#include <globaldefs.h>
#include <World/Zone3D.h>
#include "World/Zone3DTypes.h"
#include <NitroSDK/Graphics3D/RenderConfig.h>
#include "NitroSDK/Graphics3D/Graphics3D.h"

#if defined(jpn)
#define func_02016d8c func_02016b2c
#endif

extern Vector3i gChestModelScale_020e6e2c;
extern Vector3i gChestLidOffset_020e6e38;
extern "C" void func_02016d8c(void* arg0);

// USA: DrawChests_02017540
extern "C" ARM void DrawChests_02017540(Zone3D* zone) {
    if ((*(int*)(zone->unk_2730 + 0x1c)) == 0) return;
    Nitro3DModel* models[3] = {};
    models[0] = zone->models_498_[0].rawInternalModel_;
    models[1] = zone->models_498_[1].rawInternalModel_;
    Nitro3DTextureSet* textureSets[3] = {};
    textureSets[0] = zone->models_498_[0].GetTEX0();
    textureSets[1] = zone->models_498_[1].GetTEX0();
    Vector3i modelScale = gChestModelScale_020e6e2c;
    Nitro3DRenderConfig::SetObjectScale(&modelScale);
    int* paletteOffsetCursor = ((int*)zone->unk_5f0);
    for (int i = 0; i < 2; i++) {
        Nitro3DTextureSet** textureSetCursor;
        Nitro3DModel** modelCursor;
        modelCursor = models;
        textureSetCursor = textureSets;
        while (*textureSetCursor != NULL && *modelCursor != NULL) {
            int paletteVRAMOffset = *paletteOffsetCursor;
            paletteOffsetCursor++;
            Nitro3D_StoreTexturePaletteVRAMOffsets((Nitro3DTextureSet*)(*textureSetCursor), paletteVRAMOffset);
            Nitro3D_DetachTexturePalette((Nitro3DModel*)(*modelCursor));
            Nitro3DModel* model = *modelCursor++;
            Nitro3DTextureSet* textureSet = *textureSetCursor++;
            Nitro3D_AttachTexturePalette((Nitro3DModel*)(model), (Nitro3DTextureSet*)(textureSet));
        }
        Struct_020133fc* chest = (Struct_020133fc*)(zone->unknown_47c_);
        for (int j = 0; j < zone->numChests_; chest++, j++) {
            if (chest->state_16_ != 0 && ((i == 0 && chest->chestType_17_ == 0) || (i == 1 && chest->chestType_17_ != 0))) {
                Vector3i position = chest->position_0_;
                short rotationY = chest->rotationY_c_;
                short lidAngle = chest->lidAngle_e_;
                Nitro3DRenderConfig::SetObjectPosition(&position);
                Matrix3x3 rotation;
                fix32_t cosine = fix32cos(rotationY);
                fix32_t sine = fix32sin(rotationY);
                Mat3x3_WriteRotationY(&rotation, sine, cosine);
                func_02016d8c(&rotation);
                Nitro3DRenderConfig::SubmitToFifo();
                zone->models_498_[0].DrawMeshWithMaterial(true, 0, 0, 1);
                Vector3i lidOffset = gChestLidOffset_020e6e38;
                Mat3x3_ApplyToVector(&lidOffset, &rotation, &lidOffset);
                Vector3fix_Add(&position, &lidOffset, &position);
                Nitro3DRenderConfig::SetObjectPosition(&position);
                Matrix3x3 lidTilt;
                fix32_t lidCosine = fix32cos(lidAngle);
                fix32_t lidSine = fix32sin(lidAngle);
                Mat3x3_WriteRotationX(&lidTilt, lidSine, lidCosine);
                Matrix3x3 lidRotation;
                Mat3x3_Multiply(&lidTilt, &rotation, &lidRotation);
                func_02016d8c(&lidRotation);
                Nitro3DRenderConfig::SubmitToFifo();
                zone->models_498_[1].DrawMeshWithMaterial(true, 0, 0, 1);
            }
        }
    }
}

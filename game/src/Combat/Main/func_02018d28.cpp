#include <globaldefs.h>
#include "Graphics/Model3D.h"
#include "Memory/SafeAllocator.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Filesystem/FileIO.h"
#include "NitroSDK/VRAMAllocation.h"

#if defined(jpn)
#define data_020ef22c data_020ef168
#endif

extern char data_020ef22c[];
extern char gBlueChestBasePaletteFileName_020ef233[];
extern char gBlueChestLidPaletteFileName_020ef242[];
extern char gChestBaseModelFileName_020ef251[];
extern char gChestLidModelFileName_020ef260[];

extern "C" void __clear(void* arg0, int arg1);
extern "C" void* _ZN7Model3DC1Ev(void*);
extern "C" void* _ZN7Model3DD1Ev(void*);
extern "C" void SetChestModelsDiffuseColor_02018f30(unsigned char*);

// USA: LoadChestModels_02018d28
extern "C" ARM void LoadChestModels_02018d28(Zone3D* zone, SafeAllocator* allocator, void* archiveData, unsigned int archiveSize) {
    unsigned int fileSize;
    int savedTextureImageAllocation[10];
    Model3D* blueChestModels[3];
    Model3D* chestModels[3];
    char filePath[0x50];
    Model3D blueChestBaseModel;
    Model3D blueChestLidModel;
    void* fileData;
    int* bluePaletteOffsetCursor;
    Model3D** blueModelCursor;
    int* paletteOffsetCursor;
    Model3D** modelCursor;

    SaveTextureImageAllocationState((unsigned int*)(savedTextureImageAllocation));
    _ZN7Model3DC1Ev(&blueChestBaseModel);
    blueChestBaseModel.Clear();
    sprintf(filePath, data_020ef22c, gBlueChestBasePaletteFileName_020ef233);
    if ((fileData = LoadFileIntoNewAllocation(filePath, &(*allocator), &fileSize)) != 0) {
        blueChestBaseModel.SetAndProcessRawFile(fileData, fileSize, Model3D::TextureStagingMode_Normal);
    }
    _ZN7Model3DC1Ev(&blueChestLidModel);
    blueChestLidModel.Clear();
    sprintf(filePath, data_020ef22c, gBlueChestLidPaletteFileName_020ef242);
    if ((fileData = LoadFileIntoNewAllocation(filePath, &(*allocator), &fileSize)) != 0) {
        blueChestLidModel.SetAndProcessRawFile(fileData, fileSize, Model3D::TextureStagingMode_Normal);
    }

    __clear(blueChestModels, 0xc);
    blueChestModels[0] = &blueChestBaseModel;
    blueChestModels[1] = &blueChestLidModel;
    bluePaletteOffsetCursor = (int*)&zone->unk_5f0[8];
    blueModelCursor = blueChestModels;
    while (*blueModelCursor != 0) {
        Nitro3DTextureSet* blueTextureSet = (*blueModelCursor)->GetTEX0();
        if (blueTextureSet != 0) {
            *bluePaletteOffsetCursor = blueTextureSet->block4VRAMLoadOffset;
        }
        blueModelCursor++;
        bluePaletteOffsetCursor++;
    }

    allocator->Reset();
    RestoreTextureImageAllocationState((const unsigned int*)(savedTextureImageAllocation));
    sprintf(filePath, data_020ef22c, gChestBaseModelFileName_020ef251);
    if ((fileData = LoadFileIntoNewAllocation(filePath, &(*allocator), &fileSize)) != 0) {
        zone->models_498_[0].SetAndProcessRawFile(fileData, fileSize, Model3D::TextureStagingMode_Normal);
    }
    sprintf(filePath, data_020ef22c, gChestLidModelFileName_020ef260);
    if ((fileData = LoadFileIntoNewAllocation(filePath, &(*allocator), &fileSize)) != 0) {
        zone->models_498_[1].SetAndProcessRawFile(fileData, fileSize, Model3D::TextureStagingMode_Normal);
    }

    __clear(chestModels, 0xc);
    chestModels[0] = &zone->models_498_[0];
    chestModels[1] = &zone->models_498_[1];
    paletteOffsetCursor = ((int*)zone->unk_5f0);
    modelCursor = chestModels;
    while (*modelCursor != 0) {
        Nitro3DTextureSet* textureSet = (*modelCursor)->GetTEX0();
        if (textureSet != 0) {
            *paletteOffsetCursor = textureSet->block4VRAMLoadOffset;
        }
        modelCursor++;
        paletteOffsetCursor++;
    }

    SetChestModelsDiffuseColor_02018f30((unsigned char*)zone);
    _ZN7Model3DD1Ev(&blueChestLidModel);
    _ZN7Model3DD1Ev(&blueChestBaseModel);
}

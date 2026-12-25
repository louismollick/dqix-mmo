#include <globaldefs.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "World/ZoneFeatures.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Filesystem/NarcHandle.h"
#include "NitroSDK/Filesystem/NitroVM.h"
#include "NitroSDK/Filesystem/LowNitroHandle.h"
#include "NitroSDK/Filesystem/FileAccessor.h"
#include "std_library_functions.h"

extern "C"
{
    int _ZN6Zone3D13func_02014900EPKvjPN12ZoneFeatures13Opcode64EntryE(Zone3D* arg0, const void* arg1, unsigned int arg2, Struct_020134e0::Struct_020146fc* arg3);
    int func_02014a24(Zone3D* arg0, void* arg1);
}

extern char data_020ef13a[];
#if defined(jpn)
#define data_020ef199 data_020ef0d5
#endif
extern char data_020ef199[];

// KEEP-NAME
// USA: FinishZoneAMDJLoad_020146fc
// USA: _ZN6Zone3D27FinishZoneAMDJLoad_020146fcEv
extern "C" ARM int FinishZoneAMDJLoad_020146fc(Zone3D* zone)
{
    if (zone->mapAMDJLoadHandle_ < 0)
        return 1;

    BackgroundLoader* loader = BackgroundLoader::GetInstance();

    if (loader->GetTaskStatus(zone->mapAMDJLoadHandle_) == 0)
        return 0;

    if (loader->GetDetailedTaskStatus(zone->mapAMDJLoadHandle_) != BackgroundLoader::TaskStatus_Complete)
    {
        loader->RemoveTask(zone->mapAMDJLoadHandle_);
        zone->mapAMDJLoadHandle_ = -1;
        return 1;
    }

    void* fileData;
    unsigned int fileSize;
    loader->GetLoadedFileByID(zone->mapAMDJLoadHandle_, &fileData, &fileSize);

    NarcHandle narc;
    if (narc.Initialize(data_020ef13a, (const unsigned char*)fileData))
    {
        NitroVM machine;
        unsigned int fileIndex = 0;
        NitroVM_Initialize(&machine);

        while (PrepareReadFileInNARCByID(&machine, &narc, fileIndex))
        {
            char filePath[0x50];
            NitroVM_WriteOutFilePath(&machine, filePath, sizeof(filePath));
            const char* extension = strrchr(filePath, '.');
            if (extension == NULL)
            {
                NitroVM_FinishRead(&machine);
                fileIndex++;
                continue;
            }

            unsigned int entrySize = machine.fileInfo.endOffset - machine.fileInfo.startOffset;
            NitroVM_FinishRead(&machine);
            const void* entryData = narc.GetFileByIndex(fileIndex);

            if (strcmp(data_020ef199, extension) == 0)
            {
                Struct_020134e0* zoneFeatures = (Struct_020134e0*)(((Struct_020134e0*)zone->substruct_6c_));
                int bmdjPlacementCount = zoneFeatures->bmdjPlacementCount_4_;
                for (int i = 0; i < bmdjPlacementCount; i++)
                {
                    Struct_020134e0::Struct_020146fc* placement = zoneFeatures->GetBMDJPlacement_0201e2d8(i);
                    if (strstr(filePath, placement->fileName_10_) != NULL)
                        _ZN6Zone3D13func_02014900EPKvjPN12ZoneFeatures13Opcode64EntryE(zone, entryData, entrySize, placement);
                }
            }
            fileIndex++;
        }

        BMDJStruct_02013454* bmdj = (BMDJStruct_02013454*)(zone->firstBMDJStruct_41c_);
        while (bmdj != NULL)
        {
            func_02014a24(zone, bmdj);
            if (zone->unknown_42c_ == 2)
                break;
            bmdj = bmdj->pNext_54_;
        }

        narc.Destroy();
    }

    loader->RemoveTask(zone->mapAMDJLoadHandle_);
    zone->mapAMDJLoadHandle_ = -1;

    if (zone->unknown_42c_ == 1)
    {
        QueueZoneAMDJLoad_020145a8(zone);
        return 0;
    }

    if (zone->substruct_c_.buffer2[0] != 0)
        zone->atmosphericEffects_.LoadArchive(zone->substruct_c_.buffer2);

    return 1;
}

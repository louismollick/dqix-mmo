#include <globaldefs.h>
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/Filesystem/NarcHandle.h"
#include "NitroSDK/Filesystem/LowNitroHandle.h"
#include "NitroSDK/Filesystem/FileAccessor.h"
#include "Filesystem/FileIO.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif

extern "C" {
    void func_020c9be0();
    void _ZN6Zone3D13func_02014b04Ev(void* arg0);
}

extern "C" void func_0205e104(char*, SafeAllocator*, const void*, unsigned int);
#if defined(jpn)
#define data_020ef13e data_020ef07a
#define data_020ef145 data_020ef081
#define data_020ef14b data_020ef087
#define data_020ef150 data_020ef08c
#endif

extern char data_020ef13a;
extern char data_020ef13e;
extern char data_020ef145;
extern char data_020ef14b;
extern char data_020ef150;

// KEEP-NAME
// USA: FinishZoneAMBLLoad_02014108
extern "C" ARM int FinishZoneAMBLLoad_02014108(Zone3D* zone) {
    if (zone->mapAMBLLoadHandle_ < 0) {
        return 1;
    }

    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (!loader->GetTaskStatus(zone->mapAMBLLoadHandle_)) {
        return 0;
    }

    if (loader->GetDetailedTaskStatus(zone->mapAMBLLoadHandle_) != 2) {
        loader->RemoveTask(zone->mapAMBLLoadHandle_);
        zone->mapAMBLLoadHandle_ = -1;
        return 1;
    }

    void* fileData;
    unsigned int fileSize;
    loader->GetLoadedFileByID(zone->mapAMBLLoadHandle_, &fileData, &fileSize);

    for (int pass = 0; pass < 2; pass++) {
        NarcHandle narc;
        if (narc.Initialize(&data_020ef13a, static_cast<const unsigned char*>(fileData))) {
            NitroVM machine;
            unsigned int fileIndex = 0;
            NitroVM_Initialize(&machine);
            while (PrepareReadFileInNARCByID(&machine, &narc, fileIndex)) {
                char filePath[0x50];
                NitroVM_WriteOutFilePath(&machine, filePath, 0x50);
                char* extension = strrchr(filePath, '.');
                if (extension == 0) {
                    NitroVM_FinishRead(&machine);
                    fileIndex++;
                    continue;
                }
                unsigned int entrySize = machine.fileInfo.endOffset - machine.fileInfo.startOffset;
                NitroVM_FinishRead(&machine);
                const void* entryData = narc.GetFileByIndex(fileIndex);
                if (pass == 0) {
                    if (strcmp(&data_020ef13e, extension) == 0) {
                        LoadZoneTextureSet_0201445c(zone, entryData, entrySize, filePath);
                    }
                } else if (pass == 1) {
                    if (strcmp(&data_020ef145, extension) == 0) {
                        LoadZoneBMBL_02014390(zone, entryData, entrySize);
                    } else if (strcmp(&data_020ef14b, extension) == 0) {
                        SafeAllocator* allocator = zone->pAllocator_68_;
                        unsigned int decompressedSize;
                        void* decompressed = DecompressLZ77FileIntoScratchSpace(&(*allocator), entryData, &decompressedSize);
                        func_0205e104(zone->substruct_c_.buffer1, allocator, decompressed, decompressedSize);
                    } else if (strcmp(&data_020ef150, extension) == 0) {
                        LoadZoneBPOS_020143d8(zone, entryData, entrySize);
                    }
                }
                fileIndex++;
            }
            narc.Destroy();
        }

        if (pass == 0) {
            unsigned int blockSize = zone->pAllocator_4c_->GetMaxPossibleAllocation();
            void* block = zone->pAllocator_4c_->Allocate(blockSize);
            if (block == 0) {
                func_020c9be0();
            }
            zone->internalAllocator_.ResetAllocatorPointer();
            zone->internalAllocator_.CreateTypeA(block, blockSize);
            zone->pAllocator_68_ = &zone->internalAllocator_;
            zone->internalAllocator_.Reset();
        }
    }

    loader->RemoveTask(zone->mapAMBLLoadHandle_);
    zone->mapAMBLLoadHandle_ = -1;
    _ZN6Zone3D13func_02014b04Ev(zone);
    return 1;
}

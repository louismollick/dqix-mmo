#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct Struct_020e0688_2 {
    unsigned char unknown_0_[0x55c];
    unsigned char isRedrawPending_55c_;
#if defined(jpn)
    unsigned char unknown_55d_[0x6bc - 0x55d];
#else
    unsigned char unknown1_55d_[0x768 - 0x55d];
#endif
    unsigned char hasTreasureMapImage_768_;
    unsigned char unknown_769_[0x9c5 - 0x769];
    unsigned char isMinimapLoadPending_9c5_;
    unsigned char unknown_9c6_[0xa0c - 0x9c6];
    int minimapLoadTaskId_a0c_;
};

struct GlobalFlags_02012de8;
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" void* func_020d6c00(void);
extern "C" void RemoveLoadTask_02022b90(void* subScreenDisplay, int* taskId);
extern "C" void WaitForVBlank_020c9820(void);

struct PacEntry_02020cb8_4;

struct PacEntry_02020aec;

struct BGLayer_02020cb8;



struct BGLayer_02020cb8_5;


struct BGLayer_02020cb8_6;

struct BGLayer_02020cb8_2;

struct BGLayer_02020cb8_3;

struct Struct_020e0688 {
    unsigned char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_[3];
};

// USA: UpdateTreasureMapInfoMinimapLoad_020e0688
extern "C" ARM void UpdateTreasureMapInfoMinimapLoad_020e0688(struct Struct_020e0688_2* subScreenDisplay) {
    if (subScreenDisplay->isMinimapLoadPending_9c5_ == 0) {
        return;
    }

    if (func_02046708((struct GlobalFlags_02012de8*)func_020d6c00(), 0x41)) {
        return;
    }

    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int taskStatus = backgroundLoader->GetTaskStatus(subScreenDisplay->minimapLoadTaskId_a0c_);
    if (taskStatus == 0) {
        return;
    }

    if (taskStatus == -1) {
        *(volatile unsigned int*)0x04001000 = (*(volatile unsigned int*)0x04001000 & ~0x1f00) | 0x200;
        subScreenDisplay->hasTreasureMapImage_768_ = 0;
    } else {
        int pacFile = 0;
        int fileSize = 0;
        void* fileName;
        void* files[3];
        int fileSizes[3];
        Struct_020e0688 bgLayer;

        backgroundLoader->GetLoadedFileByID(subScreenDisplay->minimapLoadTaskId_a0c_, (void**)(&pacFile), (unsigned int*)(&fileSize));
        int fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pacFile));
        for (int i = 0; i < fileCount; i++) {
            files[i] = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pacFile), i, (const char**)(&fileName), (unsigned int*)(&fileSizes[i]));
        }

        WaitForVBlank_020c9820();
        ((BGLayer*)((struct BGLayer_02020cb8*)&bgLayer))->Reset();
        bgLayer.isSubScreen_1c_0_ = 1;
        bgLayer.bgIndex_1c_4_ = 0;
        ((BGLayer*)(&bgLayer))->SetPriority(2);
        ((BGLayer*)((unsigned char*)&bgLayer))->ConfigureTextMode(0);
        ((BGLayer*)((struct BGLayer_02020cb8_5*)&bgLayer))->SetOffset(0, 0);

        for (int i = 0; i < fileCount; i++) {
            ((BGLayer*)(&bgLayer))->ProcessGraphicsFileMetadata((const void*)((char*)files[i]));
            ((BGLayer*)((struct BGLayer_02020cb8_6*)&bgLayer))->StageGraphicsFileBuffer((const void*)((char*)files[i]));
        }

        ((BGLayer*)((struct BGLayer_02020cb8_2*)&bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)((struct BGLayer_02020cb8_3*)&bgLayer))->MaybeDestroy();
    }

    RemoveLoadTask_02022b90(subScreenDisplay, &subScreenDisplay->minimapLoadTaskId_a0c_);
    subScreenDisplay->isRedrawPending_55c_ = 1;
    subScreenDisplay->isMinimapLoadPending_9c5_ = 0;
}

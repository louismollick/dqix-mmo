#include <globaldefs.h>
#include "Combat/MapDisplay.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

struct Struct_020534ac;

struct PacEntry_02020cb8_4;

struct PacEntry_02020aec;

struct BGLayer_02020cb8;



struct BGLayer_02020cb8_5;


struct BGLayer_02020cb8_6;

struct BGLayer_02020cb8_2;

struct BGLayer_02020cb8_3;

// USA: UploadTreasureMapImage_02020e58
extern "C" ARM void UploadTreasureMapImage_02020e58(void* subScreenDisplay, Type_02020aec taskId) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    void* fileData = 0;
    unsigned int fileSize = 0;
    int taskStatus = loader->GetTaskStatus(
#if defined(jpn)
        taskId
#else
        *taskId
#endif
);
    if (taskStatus == -1) {
        *(unsigned int*)0x04001000 = (*(unsigned int*)0x04001000 & ~0x1f00) | 0x200;
        ((Struct_02020554*)subScreenDisplay)->hasTreasureMapImage_768_ = 0;
    } else {
        void* innerFileName;
        void* innerFiles[3];
        int innerFileSizes[3];
        BGLayer_02020cb8 bgLayer;

        loader->GetLoadedFileByID(
#if defined(jpn)
        taskId
#else
        *taskId
#endif
, &fileData, &fileSize);
        int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)fileData));
        for (int i = 0; i < fileCount; i++) {
            innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)fileData), i, (const char**)(&innerFileName), (unsigned int*)(&innerFileSizes[i]));
        }
        ((BGLayer*)((BGLayer_02020cb8*)&bgLayer))->Reset();
        bgLayer.isSubScreen_1c_0_ = 1;
        bgLayer.bgIndex_1c_4_ = 0;
        ((BGLayer*)(&bgLayer))->SetPriority(2);
        ((BGLayer*)((unsigned char*)&bgLayer))->ConfigureTextMode(0);
        ((BGLayer*)((BGLayer_02020cb8_5*)&bgLayer))->SetOffset(0, 0);
        for (int i = 0; i < fileCount; i++) {
            ((BGLayer*)(&bgLayer))->ProcessGraphicsFileMetadata((const void*)((char*)innerFiles[i]));
            ((BGLayer*)((BGLayer_02020cb8_6*)&bgLayer))->StageGraphicsFileBuffer((const void*)((char*)innerFiles[i]));
        }
        ((BGLayer*)((BGLayer_02020cb8_2*)&bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)((BGLayer_02020cb8_3*)&bgLayer))->MaybeDestroy();
        ((Struct_02020554*)subScreenDisplay)->isRedrawPending_55c_ = 1;
    }
    BackgroundLoader* taskLoader = BackgroundLoader::GetInstance();
    taskLoader->RemoveTask(
#if defined(jpn)
        taskId
#else
        *taskId
#endif
);
#if !defined(jpn)
    *taskId = -1;
#endif
}

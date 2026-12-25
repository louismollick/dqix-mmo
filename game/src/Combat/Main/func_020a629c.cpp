#include <globaldefs.h>
#include <Filesystem/BackgroundLoader.h>
#include <NitroSDK/Cache.h>
#include <NitroSDK/LoadToVRAM.h>
#include "Resource/GameResources.h"
#include "Resource/PAC.h"
struct Struct_020a629c { char unknown_0_[0xa]; unsigned char state_a_, loadStep_b_; int loadTaskId_c_; };
struct Struct_020a629c_2 { char unknown_0_[0xc]; unsigned int contentSize_c_; char content_10_[1]; };
struct Struct_020a629c_3 { char unknown_0_[0xc]; char colors_c_[0x200]; };
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
extern char gCanvassingSlimeBGPath_020f1b28;
// USA: LoadCanvassingSlimeBG_020a629c
extern "C" ARM void LoadCanvassingSlimeBG_020a629c(Struct_020a629c* scrollingBackground) {
    GetGameResources();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (scrollingBackground->loadStep_b_ == 0) {
        scrollingBackground->loadTaskId_c_ = backgroundLoader->QueueLoadFile(&gCanvassingSlimeBGPath_020f1b28, 0);
        scrollingBackground->loadStep_b_ = 1;
    } else if (scrollingBackground->loadStep_b_ == 1 && backgroundLoader->GetTaskStatus(scrollingBackground->loadTaskId_c_)) {
        void* innerName;
        void* fileData;
        unsigned int fileSize;
        void* innerFiles[3];
        int innerLengths[3];
        backgroundLoader->GetLoadedFileByID(scrollingBackground->loadTaskId_c_, &fileData, &fileSize);
        int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)fileData));
        for (int i = 0;i < numFiles;i++) innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)fileData), i, (const char**)(&innerName), (unsigned int*)(&innerLengths[i]));
        Struct_020a629c_2* characterFile = (Struct_020a629c_2*)innerFiles[0];
        unsigned int characterDataSize = characterFile->contentSize_c_;
        CleanInvalidateCacheRange((const void*)(characterFile->content_10_), characterDataSize);
        LoadToSubBG1CharacterData(((Struct_020a629c_2*)innerFiles[0])->content_10_, 0, characterDataSize);
        Struct_020a629c_3* paletteFile = (Struct_020a629c_3*)innerFiles[1];
        CleanInvalidateCacheRange((const void*)(paletteFile->colors_c_), 0x200);
        LoadToSubBGStandardPalette(paletteFile->colors_c_, 0, 0x40);
        LoadToSubBGStandardPalette(paletteFile->colors_c_+0x180, 0x180, 0x80);
        unsigned int screenDataSize;
        Struct_020a629c_2* screenFile = (Struct_020a629c_2*)innerFiles[2];
        screenDataSize = screenFile->contentSize_c_;
        CleanInvalidateCacheRange((const void*)(screenFile->content_10_), screenDataSize);
        LoadToSubBG1ScreenData(screenFile->content_10_, 0, screenDataSize);
        backgroundLoader->RemoveTask(scrollingBackground->loadTaskId_c_);
        scrollingBackground->loadTaskId_c_ = -1;
        scrollingBackground->state_a_ = 1;
        scrollingBackground->loadStep_b_ = 0;
    }
}

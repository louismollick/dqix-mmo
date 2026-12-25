#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include <Filesystem/BackgroundLoader.h>
#include <Memory/SafeAllocator.h>
#include <Resource/Brightness.h>
#include <Resource/CharacterCreationUI.h>
#include <Combat/MapDisplay.h>
#include "Resource/GameResources.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

struct TextWindowManager_0205d6a0;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
struct Struct_02081870_2 {
    char unknown_0_[0x98];
    BGLayer_02020cb8* unknown_98_;
    char unknown_9c_[0xb2 - 0x9c];
    unsigned char unknown_b2_;
    char unknown_b3_[0xbc - 0xb3];
};
struct Struct_ov006_02158478 {
    Struct_ov006_02158478* unknown_0_;
    BGLayer_02020cb8* pBGLayer_4_;
    char unknown_8_[0xe0 - 8];
};
struct Struct_ov008_021842a0_2 {
    char unknown_0_[0x14];
    SafeAllocator subBGAllocator_14_;
    char unknown_28_[0xa0 - 0x28];
    Struct_0201099c_3 unknown_a0_;
    char unknown_a8_[0xf0 - 0xa8];
    BGLayer_02020cb8 backgroundLayer_f0_;
    BGLayer_02020cb8 textLayer_110_;
    Struct_02081870_2 unknown_130_;
    Struct_ov006_02158478 unknown_1ec_[6];
    int unknown_72c_;
    char unknown_730_[0xb12 - 0x730];
    unsigned char loadStep_b12_;
    char unknown_b13_[0xb20 - 0xb13];
    int loadTaskId_b20_;
};

extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8*, SafeAllocator*, int, unsigned int);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78*, TextWindow_0205cf78_2*, unsigned char);

// USA: LoadBattleRecordsSubScreenBG_ov008_02188a54
extern "C" ARM int LoadBattleRecordsSubScreenBG_ov008_02188a54(Struct_ov008_021842a0_2* battleRecords, int isClearRecords) {
    GameResources* gameResources = GetGameResources();
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int loadStep = battleRecords->loadStep_b12_;
    if (loadStep == 0) {
#if defined(jpn)
        int filenameId = 1;
        if (isClearRecords) filenameId = 2;
        const char* filename = ((StringList*)(&battleRecords->unknown_a0_))->GetString(filenameId);
        battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFile(filename, 0);
#else
        int gp2PathId = 1;
        int innerFilePathId = 2;
        if (isClearRecords) {
            gp2PathId = 3;
            innerFilePathId = 4;
        }
        const char* innerFilePath = ((StringList*)(&battleRecords->unknown_a0_))->GetString(innerFilePathId);
        const char* gp2Path = ((StringList*)(&battleRecords->unknown_a0_))->GetString(gp2PathId);
        battleRecords->loadTaskId_b20_ = backgroundLoader->QueueLoadFileInGP2(gp2Path, innerFilePath, 0);
#endif
        ++battleRecords->loadStep_b12_;
    }
    if (loadStep == 1) {
        if (IsBrightnessTransitionActive(gameResources)) return 0;
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)&battleRecords->unknown_130_, 1);
        ++battleRecords->loadStep_b12_;
    }
    if (loadStep == 2) {
        if (backgroundLoader->GetTaskStatus(battleRecords->loadTaskId_b20_)) {
            battleRecords->subBGAllocator_14_.Reset();
            ((BGLayer*)(&battleRecords->backgroundLayer_f0_))->Reset();
            ((BGLayer*)((unsigned char*)&battleRecords->backgroundLayer_f0_))->ConfigureTextMode(0);
            battleRecords->backgroundLayer_f0_.isSubScreen_1c_0_ = 1;
            battleRecords->backgroundLayer_f0_.bgIndex_1c_4_ = 0;
            ((BGLayer*)(&battleRecords->backgroundLayer_f0_))->SetPriority(1);
            ((BGLayer*)((BGLayer_02020cb8_5*)&battleRecords->backgroundLayer_f0_))->SetOffset(0, 0);
            ((BGLayer*)((BGLayer_0204b12c*)&battleRecords->backgroundLayer_f0_))->AllocateIndexBuffer((SafeAllocator*)(&battleRecords->subBGAllocator_14_));
            ((BGLayer*)((BGLayer_0204af38*)&battleRecords->backgroundLayer_f0_))->AllocateSprites(1, (SafeAllocator*)(&battleRecords->subBGAllocator_14_));
            ((BGLayer*)(&battleRecords->textLayer_110_))->Reset();
            ((BGLayer*)((unsigned char*)&battleRecords->textLayer_110_))->ConfigureTextMode(0);
            battleRecords->textLayer_110_.isSubScreen_1c_0_ = 1;
            battleRecords->textLayer_110_.bgIndex_1c_4_ = 1;
            ((BGLayer*)(&battleRecords->textLayer_110_))->SetPriority(0);
            ((BGLayer*)((BGLayer_02020cb8_5*)&battleRecords->textLayer_110_))->SetOffset(0, 0);
            ((BGLayer*)((BGLayer_0204b12c*)&battleRecords->textLayer_110_))->AllocateIndexBuffer((SafeAllocator*)(&battleRecords->subBGAllocator_14_));
            void* bgFileName;
            void* bgPacData;
            unsigned int bgPacSize;
            backgroundLoader->GetLoadedFileByID(battleRecords->loadTaskId_b20_, &bgPacData, &bgPacSize);
            int bgFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)bgPacData));
            int bgFileSize;
            for (int i = 0; i < bgFileCount; ++i) {
                void* bgFileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)bgPacData), i, (const char**)(&bgFileName), (unsigned int*)(&bgFileSize));
                if (bgFileData) {
                    if (i == bgFileCount - 1) ((BGLayer*)(&battleRecords->textLayer_110_))->ProcessGraphicsFile((const void*)bgFileData, (SafeAllocator*)(&battleRecords->subBGAllocator_14_), bgFileSize);
                    else ((BGLayer*)(&battleRecords->backgroundLayer_f0_))->ProcessGraphicsFile((const void*)bgFileData, (SafeAllocator*)(&battleRecords->subBGAllocator_14_), bgFileSize);
                }
            }
            backgroundLoader->RemoveTask(battleRecords->loadTaskId_b20_);
            battleRecords->loadTaskId_b20_ = -1;
            ((BGLayer*)((BGLayer_0204b8d0*)&battleRecords->backgroundLayer_f0_))->BlitSpriteByIndex(0, 0, 0, 0, 0, 32, 24, 0xffff);
            ((BGLayer*)((BGLayer_02020cb8_2*)&battleRecords->backgroundLayer_f0_))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&battleRecords->textLayer_110_))->SetTileInRectangle(0, 0, 0, 32, 25, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&battleRecords->textLayer_110_))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            Struct_ov006_02158478* textWindow;
            for (int i = 0; i < 6; ++i) {
                textWindow = &battleRecords->unknown_1ec_[i];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)textWindow, &battleRecords->subBGAllocator_14_, battleRecords->unknown_72c_, 512);
                textWindow->pBGLayer_4_ = &battleRecords->textLayer_110_;
            }
            battleRecords->unknown_130_.unknown_98_ = &battleRecords->textLayer_110_;
            battleRecords->unknown_130_.unknown_b2_ = 1;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)&battleRecords->unknown_130_, (TextWindow_0205cf78_2*)battleRecords->unknown_1ec_, 6);
            battleRecords->loadStep_b12_ = 0;
            return 1;
        }
    }
    return 0;
}

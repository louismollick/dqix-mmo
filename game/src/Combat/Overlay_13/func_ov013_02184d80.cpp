#include <globaldefs.h>
#include "Resource/FontBankLoader.h"

#if defined(jpn)
extern char data_ov013_02188d20[];
#endif
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Graphics.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

extern "C" void* GetMessageWindow_020421a0(void);
extern "C" void EnableTouchMenuCursor_0205cef8(void* windowManager);
extern "C" void EnableKeyMenuCursor_0205cf04(void* windowManager);
extern "C" void OpenSkillPointAllocationWindow_ov013_02185310(unsigned char* allocationWindows);
extern "C" void OpenSkillPointAllocationStatusWindow_ov013_02185cc0(void* allocationWindows);
struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78* windowManager, TextWindow_0205cf78_2* textWindows, unsigned char textWindowCapacity);

extern char gSkillPointAllocationStringPath_ov013_02187e00[];
extern char gSkillPointAllocationStringFileName_ov013_02187e19[];
extern char gTopMenuBGPath_ov013_02187e29[];
extern const unsigned char data_ov013_02187d88[2];
extern const unsigned char data_ov013_02187d8a[2];

struct Struct_ov013_02184d80 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_;
    char unknown_1e_[2];
};

struct Struct_ov013_02184d80_2 {
    void* unknown_0_;
    Struct_ov013_02184d80* pBGLayer_4_;
    char unknown_8_[0xe0 - 8];
};

struct Struct_ov013_02184d80_3 {
    char unknown_0_[0x98];
    Struct_ov013_02184d80* pBGLayers_98_;
    char unknown_9c_[0xb2 - 0x9c];
    unsigned char bgLayerCount_b2_;
    char unknown_b3_[0xbc - 0xb3];
};

struct Struct_ov013_02184d80_4 {
    SafeAllocator allocator_0_;
#if defined(jpn)
    char unknown_14_[0x34 - 0x14];
#else
    char unknown1_14_[0x38 - 0x14];
#endif
    Struct_ov013_02184d80_3 windowManager_38_;
    Struct_ov013_02184d80 bgLayers_f4_[2];
    Struct_ov013_02184d80_2 textWindows_134_[3];
#if defined(jpn)
    char unknown_3d0_[0x598 - 0x3d0];
#else
    char unknown_3d4_[0x60c - 0x3d4];
#endif
    SafeAllocator stringListAllocator_60c_;
    char stringList_620_[0x18];
    unsigned char unknown_638_[4];
    unsigned char state_63c_;
    unsigned char unknown_63d_;
    unsigned char step_63e_;
    bool unknown_63f_;
    bool isInBattle_640_;
    unsigned int unknown_644_;
    int unknown_648_;
#if !defined(jpn)
    int unknown_64c_;
#endif
    int loadTaskId_650_;
    void* pCharacterData_654_;
    char* pTextBuffer_658_;
};

// USA: LoadSkillPointAllocationWindows_ov013_02184d80
extern "C" ARM void LoadSkillPointAllocationWindows_ov013_02184d80(Struct_ov013_02184d80_4* allocationWindows) {
    if (allocationWindows->state_63c_ != 0)
        return;
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (allocationWindows->isInBattle_640_)
    {
        if (allocationWindows->step_63e_ == 0)
        {
#if defined(jpn)
            allocationWindows->loadTaskId_650_ = loader->QueueLoadFile(data_ov013_02188d20, NULL);
#else
            allocationWindows->loadTaskId_650_ = loader->QueueLoadFileInGP2(gSkillPointAllocationStringPath_ov013_02187e00, gSkillPointAllocationStringFileName_ov013_02187e19, NULL);
#endif
            allocationWindows->step_63e_++;
        }
        else if (allocationWindows->step_63e_ == 1)
        {
            if (loader->GetTaskStatus(allocationWindows->loadTaskId_650_))
            {
                void* stringFile;
                unsigned int stringFileSize;
                loader->GetLoadedFileByID(allocationWindows->loadTaskId_650_, &stringFile, &stringFileSize);
                allocationWindows->stringListAllocator_60c_.Reset();
                ((StringList*)(allocationWindows->stringList_620_))->LoadFromMemory((SafeAllocator*)(&allocationWindows->stringListAllocator_60c_), (const void*)(stringFile), stringFileSize);
                loader->RemoveTask(allocationWindows->loadTaskId_650_);
                allocationWindows->loadTaskId_650_ = -1;
                allocationWindows->step_63e_++;
            }
        }
        else if (allocationWindows->step_63e_ == 2)
        {
            allocationWindows->pTextBuffer_658_ = *(char**)((char*)GetMessageWindow_020421a0()
#if defined(jpn)
                + 0x28);
#else
                + 0x5c);
#endif
            BG2CNTSUB = (BG2CNTSUB & ~3) | 1;
            BG0CNTSUB = (BG0CNTSUB & ~3) | 2;
            BG1CNTSUB = (BG1CNTSUB & ~3) | 3;
            DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1700;
            EnableTouchMenuCursor_0205cef8(&allocationWindows->windowManager_38_);
            EnableKeyMenuCursor_0205cf04(&allocationWindows->windowManager_38_);
            OpenSkillPointAllocationWindow_ov013_02185310((unsigned char*)allocationWindows);
            OpenSkillPointAllocationStatusWindow_ov013_02185cc0(allocationWindows);
            allocationWindows->step_63e_ = 0;
            allocationWindows->state_63c_ = 1;
        }
    }
    else
    {
        if (allocationWindows->step_63e_ == 0)
        {
            FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
            ClearLoadedFontSetForSize_02094b3c(fontLoader, 0xc);
            RequestSingleFontLoad_02094b30(fontLoader, 0x1f7, 0);
            allocationWindows->step_63e_++;
        }
        else if (allocationWindows->step_63e_ == 1)
        {
            if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()))
            {
                allocationWindows->pTextBuffer_658_ = *(char**)((char*)GetMessageWindow_020421a0()
#if defined(jpn)
                + 0x28);
#else
                + 0x5c);
#endif
#if defined(jpn)
                ((BGLayer*)((unsigned char*)&allocationWindows->bgLayers_f4_[0]))->ConfigureTextMode(0);
                allocationWindows->bgLayers_f4_[0].isSubScreen_1c_0_ = 0;
                allocationWindows->bgLayers_f4_[0].bgIndex_1c_4_ = 1;
                ((BGLayer*)(&allocationWindows->bgLayers_f4_[0]))->SetPriority(1);
                ((BGLayer*)((BGLayer_0204b12c*)&allocationWindows->bgLayers_f4_[0]))->AllocateIndexBuffer((SafeAllocator*)(&allocationWindows->allocator_0_));
                ((BGLayer*)((BGLayer_02020cb8_5*)&allocationWindows->bgLayers_f4_[0]))->SetOffset(0, 0);
                BG1CNT = (BG1CNT & (3 | 0x40)) | (0x1d << 8);
                ((BGLayer*)((unsigned char*)&allocationWindows->bgLayers_f4_[1]))->ConfigureTextMode(0);
                allocationWindows->bgLayers_f4_[1].isSubScreen_1c_0_ = 0;
                allocationWindows->bgLayers_f4_[1].bgIndex_1c_4_ = 2;
                ((BGLayer*)(&allocationWindows->bgLayers_f4_[1]))->SetPriority(0);
                ((BGLayer*)((BGLayer_0204b12c*)&allocationWindows->bgLayers_f4_[1]))->AllocateIndexBuffer((SafeAllocator*)(&allocationWindows->allocator_0_));
                ((BGLayer*)((BGLayer_02020cb8_5*)&allocationWindows->bgLayers_f4_[1]))->SetOffset(0, 0);
                BG2CNT = (BG2CNT & (3 | 0x40)) | (0x1e << 8);
#else
                Struct_ov013_02184d80* bgLayer = allocationWindows->bgLayers_f4_;
                for (int i = 0; i < 2; bgLayer++, i++)
                {
                    ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
                    bgLayer->isSubScreen_1c_0_ = 0;
                    bgLayer->bgIndex_1c_4_ = data_ov013_02187d8a[i];
                    ((BGLayer*)(bgLayer))->SetPriority(data_ov013_02187d88[i]);
                    ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(&allocationWindows->allocator_0_));
                    ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
                }
                BG1CNT = (BG1CNT & (3 | 0x40)) | (0x1d << 8);
                BG2CNT = (BG2CNT & (3 | 0x40)) | (0x1e << 8);
#endif
                ColorEffect_ConfigureAlphaBlend(0x04000050, 2, 1, 0xa, 6);
                allocationWindows->loadTaskId_650_ = loader->QueueLoadFile(gTopMenuBGPath_ov013_02187e29, NULL);
                allocationWindows->step_63e_++;
            }
        }
        else if (allocationWindows->step_63e_ == 2)
        {
            if (loader->GetTaskStatus(allocationWindows->loadTaskId_650_))
            {
                void* fileName = NULL;
                void* pacFile;
                unsigned int pacFileSize;
                void* files[2];
                unsigned int fileSizes[2];
                loader->GetLoadedFileByID(allocationWindows->loadTaskId_650_, &pacFile, &pacFileSize);
                int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacFile));
                for (int i = 0; i < fileCount; i++)
                {
                    files[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacFile), i, (const char**)(&fileName), (unsigned int*)((int*)&fileSizes[i]));
                }
                for (int i = 0; i < fileCount; i++)
                {
                    if (files[i] != NULL)
                        ((BGLayer*)(&allocationWindows->bgLayers_f4_[1]))->ProcessGraphicsFile((const void*)files[i], (SafeAllocator*)(&allocationWindows->allocator_0_), fileSizes[i]);
                }
                loader->RemoveTask(allocationWindows->loadTaskId_650_);
                allocationWindows->loadTaskId_650_ = -1;
                ((BGLayer*)(&allocationWindows->bgLayers_f4_[0]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((BGLayer_02020cb8_2*)&allocationWindows->bgLayers_f4_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(NULL));
                ((BGLayer*)(&allocationWindows->bgLayers_f4_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((BGLayer_02020cb8_2*)&allocationWindows->bgLayers_f4_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(NULL));
                allocationWindows->pCharacterData_654_ = allocationWindows->allocator_0_.Allocate(0x3c00);
                for (int i = 0; i < 3; i++)
                {
                    SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)&allocationWindows->textWindows_134_[i], &allocationWindows->allocator_0_, (int)allocationWindows->pCharacterData_654_, 0x380);
                    allocationWindows->textWindows_134_[i].pBGLayer_4_ = &allocationWindows->bgLayers_f4_[1];
                }
                allocationWindows->windowManager_38_.pBGLayers_98_ = &allocationWindows->bgLayers_f4_[0];
                allocationWindows->windowManager_38_.bgLayerCount_b2_ = 2;
                SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)&allocationWindows->windowManager_38_, (TextWindow_0205cf78_2*)allocationWindows->textWindows_134_, 3);
    #if defined(jpn)
            allocationWindows->loadTaskId_650_ = loader->QueueLoadFile(data_ov013_02188d20, NULL);
#else
            allocationWindows->loadTaskId_650_ = loader->QueueLoadFileInGP2(gSkillPointAllocationStringPath_ov013_02187e00, gSkillPointAllocationStringFileName_ov013_02187e19, NULL);
#endif
                allocationWindows->step_63e_++;
            }
        }
        else if (allocationWindows->step_63e_ == 3)
        {
            if (loader->GetTaskStatus(allocationWindows->loadTaskId_650_))
            {
                void* stringFile;
                unsigned int stringFileSize;
                loader->GetLoadedFileByID(allocationWindows->loadTaskId_650_, &stringFile, &stringFileSize);
                allocationWindows->stringListAllocator_60c_.Reset();
                ((StringList*)(allocationWindows->stringList_620_))->LoadFromMemory((SafeAllocator*)(&allocationWindows->stringListAllocator_60c_), (const void*)(stringFile), stringFileSize);
                loader->RemoveTask(allocationWindows->loadTaskId_650_);
                allocationWindows->loadTaskId_650_ = -1;
                allocationWindows->step_63e_++;
            }
        }
        else if (allocationWindows->step_63e_ == 4)
        {
            BG0CNT = (BG0CNT & ~3) | 2;
            BG1CNT = (BG1CNT & ~3) | 1;
            BG2CNT = BG2CNT & ~3;
            DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
            EnableTouchMenuCursor_0205cef8(&allocationWindows->windowManager_38_);
            EnableKeyMenuCursor_0205cf04(&allocationWindows->windowManager_38_);
            OpenSkillPointAllocationWindow_ov013_02185310((unsigned char*)allocationWindows);
            OpenSkillPointAllocationStatusWindow_ov013_02185cc0(allocationWindows);
            allocationWindows->step_63e_ = 0;
            allocationWindows->state_63c_ = 1;
        }
    }
}

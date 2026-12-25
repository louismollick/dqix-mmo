#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Graphics.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

struct StringTable_0201099c_14;
struct BGLayer_02020cb8_5;
extern "C" int SetBG1Control_ov017_02199964(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot);
extern "C" int SetBG2Control_ov017_021999b4(int screenSize, int colorMode, int screenBase, int characterBase);
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct Struct_ov017_02199684;
extern "C" void func_ov017_02199684(Struct_ov017_02199684* arg0, int arg1, int arg2);
extern "C" void func_ov017_021996bc(Struct_ov017_02199684* arg0, int arg1);
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78* windowManager, TextWindow_0205cf78_2* textWindows, unsigned char textWindowCapacity);

struct Struct_ov017_021999fc;
extern "C" void func_ov017_0219a388(Struct_ov017_021999fc* arg0);

struct Struct_ov017_021d643c {
    unsigned char unknown_0_[2];
};

#if defined(jpn)
#define data_ov017_021d643c data_ov017_021d688c
enum { Enum_ov017_021999fc_15536 = 0x3a90, Enum_ov017_021999fc_15956 = 0x3e54 };
#else
enum { Enum_ov017_021999fc_15536 = 0x3cb0, Enum_ov017_021999fc_16500 = 0x4074 };
#endif

extern char gGestureStringPath_ov017_021d73f8[];
extern char gGestureStringFileName_ov017_021d7412[];
extern char gTopMenuBGPath_ov017_021d7423[];
extern const Struct_ov017_021d643c data_ov017_021d643c[2];

struct Struct_ov017_021999fc_2 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_;
    char unknown_1e_[2];
};

struct Struct_ov017_021999fc_3 {
    void* unknown_0_;
    Struct_ov017_021999fc_2* pBGLayer_4_;
    char unknown_8_[0xe0 - 8];
};

struct Struct_ov017_021999fc_4 {
    char unknown_0_[0x98];
    Struct_ov017_021999fc_2* pBGLayers_98_;
    char unknown_9c_[0xb2 - 0x9c];
    unsigned char bgLayerCount_b2_;
};

struct Struct_ov017_021999fc {
    char unknown_0_[0x178];
    SafeAllocator gestureMenuAllocator_178_;
    char unknown_18c_[Enum_ov017_021999fc_15536 - 0x18c];
    Struct_ov017_021999fc_4* pGestureMenuWindowManager_3cb0_;
    Struct_ov017_021999fc_2 gestureMenuBGLayers_3cb4_[2];
    Struct_ov017_021999fc_3 gestureMenuTextWindows_3cf4_[4];
    void* pGestureMenuCharacterData_4074_;
    int gestureMenuLoadStep_4078_;
    int gestureMenuLoadTaskId_407c_;
    int isGestureMenuActive_4080_;
    StringTable_0201099c_14* pGestureMenuStringList_4084_;
};

// USA: UpdateGestureMenuLoad_ov017_021999fc
// JPN: func_ov017_0219a5ac
extern "C" ARM void UpdateGestureMenuLoad_ov017_021999fc(Struct_ov017_021999fc* gameResources) {
    if (gameResources->pGestureMenuCharacterData_4074_ != 0)
        return;
    if (gameResources->isGestureMenuActive_4080_ == 0)
        return;
    if (gameResources->gestureMenuLoadStep_4078_ == 0)
    {
        gameResources->gestureMenuAllocator_178_.Reset();
        gameResources->pGestureMenuStringList_4084_ = (StringTable_0201099c_14*)gameResources->gestureMenuAllocator_178_.Allocate(0x18);
        ((StringList*)(gameResources->pGestureMenuStringList_4084_))->Reset();
#if defined(jpn)
        gameResources->gestureMenuLoadTaskId_407c_ = BackgroundLoader::GetInstance()->QueueLoadFile(gGestureStringPath_ov017_021d73f8, NULL);
#else
        gameResources->gestureMenuLoadTaskId_407c_ = BackgroundLoader::GetInstance()->QueueLoadFileInGP2(gGestureStringPath_ov017_021d73f8, gGestureStringFileName_ov017_021d7412, NULL);
#endif
        gameResources->gestureMenuLoadStep_4078_++;
    }
    else if (gameResources->gestureMenuLoadStep_4078_ == 1)
    {
        BackgroundLoader* loader = BackgroundLoader::GetInstance();
        if (loader->GetTaskStatus(gameResources->gestureMenuLoadTaskId_407c_))
        {
            void* fileData;
            unsigned int fileSize;
            loader->GetLoadedFileByID(gameResources->gestureMenuLoadTaskId_407c_, &fileData, &fileSize);
            ((StringList*)(gameResources->pGestureMenuStringList_4084_))->LoadFromMemory((SafeAllocator*)(&gameResources->gestureMenuAllocator_178_), (const void*)(fileData), fileSize);
            loader->RemoveTask(gameResources->gestureMenuLoadTaskId_407c_);
            gameResources->gestureMenuLoadTaskId_407c_ = -1;
            gameResources->gestureMenuLoadStep_4078_++;
        }
    }
    if (gameResources->gestureMenuLoadStep_4078_ == 2)
    {
        Struct_ov017_021d643c bgIndices = data_ov017_021d643c[0];
        Struct_ov017_021d643c priorities = data_ov017_021d643c[1];
        Struct_ov017_021999fc_2* bgLayer;
        for (int i = 0; i < 2; i++)
        {
            bgLayer = &gameResources->gestureMenuBGLayers_3cb4_[i];
            ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
            bgLayer->isSubScreen_1c_0_ = 0;
            bgLayer->bgIndex_1c_4_ = bgIndices.unknown_0_[i];
            ((BGLayer*)(bgLayer))->SetPriority(priorities.unknown_0_[i]);
            ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
        }
        DISPCNT = (DISPCNT & ~0x1f00) | 0x100;
        SetBG1Control_ov017_02199964(0, 0, 0x1d, 0, 0);
        SetBG2Control_ov017_021999b4(0, 0, 0x1e, 0);
        ColorEffect_ConfigureAlphaBlend(0x04000050, 2, 1, 0xa, 6);
        gameResources->gestureMenuLoadTaskId_407c_ = BackgroundLoader::GetInstance()->QueueLoadFile(gTopMenuBGPath_ov017_021d7423, NULL);
        gameResources->gestureMenuLoadStep_4078_++;
    }
    else if (gameResources->gestureMenuLoadStep_4078_ == 3)
    {
        BackgroundLoader* loader = BackgroundLoader::GetInstance();
        if (loader->GetTaskStatus(gameResources->gestureMenuLoadTaskId_407c_))
        {
            void* innerName;
            void* fileData;
            void* innerFiles[2];
            unsigned int fileSize;
            unsigned int innerLengths[2];
            loader->GetLoadedFileByID(gameResources->gestureMenuLoadTaskId_407c_, &fileData, &fileSize);
            int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)fileData));
            for (int i = 0; i < fileCount; i++)
            {
                innerFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)fileData), i, (const char**)(&innerName), (unsigned int*)((int*)&innerLengths[i]));
            }
            for (int i = 0; i < fileCount; i++)
            {
                if (innerFiles[i] != NULL)
                    ((BGLayer*)(&gameResources->gestureMenuBGLayers_3cb4_[1]))->ProcessGraphicsFile((const void*)innerFiles[i], (SafeAllocator*)(&gameResources->gestureMenuAllocator_178_), innerLengths[i]);
            }
            loader->RemoveTask(gameResources->gestureMenuLoadTaskId_407c_);
            gameResources->gestureMenuLoadTaskId_407c_ = -1;
            func_ov017_02199684((Struct_ov017_02199684*)gameResources->gestureMenuBGLayers_3cb4_, 2, 0x800);
            Struct_ov017_021999fc_2* bgLayer;
            for (int i = 0; i < 2; i++)
            {
                bgLayer = &gameResources->gestureMenuBGLayers_3cb4_[i];
                ((BGLayer*)(bgLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
                ((BGLayer*)((BGLayer_02020cb8_2*)bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(NULL));
            }
            func_ov017_021996bc((Struct_ov017_02199684*)gameResources->gestureMenuBGLayers_3cb4_, 2);
            gameResources->pGestureMenuCharacterData_4074_ = gameResources->gestureMenuAllocator_178_.Allocate(0x400);
            Struct_ov017_021999fc_3* textWindow;
            for (int i = 0; i < 4; i++)
            {
                textWindow = &gameResources->gestureMenuTextWindows_3cf4_[i];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)textWindow, &gameResources->gestureMenuAllocator_178_, (int)gameResources->pGestureMenuCharacterData_4074_, 0x40);
                textWindow->pBGLayer_4_ = &gameResources->gestureMenuBGLayers_3cb4_[1];
            }
            Struct_ov017_021999fc_4* windowManager = gameResources->pGestureMenuWindowManager_3cb0_;
            windowManager->pBGLayers_98_ = &gameResources->gestureMenuBGLayers_3cb4_[0];
            windowManager->bgLayerCount_b2_ = 2;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)gameResources->pGestureMenuWindowManager_3cb0_, (TextWindow_0205cf78_2*)gameResources->gestureMenuTextWindows_3cf4_, 4);
            BG0CNT = (BG0CNT & ~3) | 2;
            BG1CNT = (BG1CNT & ~3) | 1;
            BG2CNT = BG2CNT & ~3;
            BG3CNT = (BG3CNT & ~3) | 3;
            DISPCNT = (DISPCNT & ~0x1f00) | 0x1700;
            func_ov017_0219a388(gameResources);
            gameResources->gestureMenuLoadStep_4078_++;
        }
    }
}

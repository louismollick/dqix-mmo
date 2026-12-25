#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "GameState/GameState.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct GameResources;
struct Struct_0201099c_3;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
struct PacEntry_02020aec;
struct PacEntry_02020cb8_4;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_02020cb8;
struct BGLayer_0204af38;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
struct BGLayer_0204b8d0;
struct Sprite_02043368_2;
struct SpriteAnimationList_02043368;

extern "C" int GetResources_0200fb8c(int* gameState);
void SetSubBrightness(GameResources* resources, int brightness, int duration);
void SetMainBrightness(GameResources* resources, int brightness, int duration);
int IsBrightnessTransitionActive(GameResources* resources);
extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void SuspendMapDisplay_020dc2bc(void);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void SetBG1SubControl_ov023_021ec368(int screenSize, int colorMode, int screenBase, int arg3, int extPaletteSlot);
extern "C" void SetBG2SubControl_ov023_021ec39c(int screenSize, int colorMode, int screenBase, int arg3);
extern "C" void SetBG3SubControl_ov023_021ec3c8(int screenSize, int colorMode, int screenBase, int arg3);
extern "C" void SetBG3Control_ov023_021ec3f4(int screenSize, int colorMode, int screenBase, int arg3);
extern "C" void func_ov023_021ec420(int arg0, int arg1, int arg2, int arg3, int arg4);
extern "C" void SetBG2Control_ov023_021ec454(int screenSize, int colorMode, int screenBase, int characterBase);
extern "C" void SetTextWindowBuffers_0204c7a8(struct TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(struct TextWindowManager_0205cf78* windowManager, struct TextWindow_0205cf78_2* textWindows, unsigned char textWindowCapacity);

extern char gAccoladeStringPath_ov023_021fe108[];
#if defined(jpn)
extern char gAccoladeStringPath_ov023_jpn_021fd39c[];
#endif
extern char gAccoladeStringFileName_ov023_021fe121[];
extern char gTopMenuBGPath_ov023_021fe131[];
extern unsigned char data_ov023_021fd844[];

struct Struct_ov008_021895a8 {
    unsigned char unknown_0_[2];
};

struct Struct_ov023_021eb578 {
    char unknown_0_[0x1c];
    unsigned char unknown_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    char unknown_1d_[3];
};

struct Struct_ov023_021eb578_2 {
    char unknown_0_[4];
    Struct_ov023_021eb578* pBGLayer_4_;
    char unknown_8_[0xd8];
};

struct Struct_ov023_021eb578_3 {
    char unknown_0_[0x3c];
    char* pSpriteList_3c_;
    char* pMetatiles_40_;
    char unknown_44_[8];
    short metatileCount_4c_;
    char unknown_4e_[2];
    unsigned char isSubScreen_50_;
};

struct Struct_ov023_021eb578_4 {
    SafeAllocator* pAllocators_0_;
    char stringList_4_[0x18];
    int pMessageBuffer_1c_;
    int pEntries_20_;
    int entryCount_24_;
    char unknown_28_[0x1c];
    Struct_ov023_021eb578 backgroundLayers_44_[2];
    Struct_ov023_021eb578 textLayers_84_[2];
    char windowManager_c4_[0x98];
    Struct_ov023_021eb578* unknown_15c_;
    char unknown_160_[0x16];
    unsigned char unknown_176_;
    char unknown_177_[9];
    Struct_ov023_021eb578_2 textWindows_180_[3];
    char* pWindowCharacterData_420_;
    Struct_ov023_021eb578_3* pSpriteSet_424_;
    char* pMetatiles_428_;
    char* pSpriteList_42c_;
    unsigned char kind_430_;
    unsigned char state_431_;
    unsigned char step_432_;
    char unknown_433_;
    int loadTaskId_434_;
    unsigned short flags_438_;
};

#define IS_SUB_SCREEN_MODE(self)     ((self)->kind_430_ == 0 || (self)->kind_430_ == 1 || (self)->kind_430_ == 6 || ((self)->kind_430_ == 7 && !((self)->flags_438_ & 8)))
#define IS_MAIN_SCREEN_MODE(self) ((self)->kind_430_ == 2 || ((self)->kind_430_ == 7 && ((self)->flags_438_ & 8)))

#define REG16(a) (*(volatile unsigned short*)(a))
#define REG32(a) (*(volatile unsigned int*)(a))

#define SET_LAYER_PRIORITIES(m0, m1, m2, m3, mPlanes, s0, s1, s2, s3, sPlanes)     do {         REG16(0x4000008) = (REG16(0x4000008) & ~3) | (m0);         REG16(0x400000a) = (REG16(0x400000a) & ~3) | (m1);         REG16(0x400000c) = (REG16(0x400000c) & ~3) | (m2);         REG16(0x400000e) = (REG16(0x400000e) & ~3) | (m3);         REG32(0x4000000) = (REG32(0x4000000) & ~0x1f00) | ((mPlanes) << 8);         REG16(0x4001008) = (REG16(0x4001008) & ~3) | (s0);         REG16(0x400100a) = (REG16(0x400100a) & ~3) | (s1);         REG16(0x400100c) = (REG16(0x400100c) & ~3) | (s2);         REG16(0x400100e) = (REG16(0x400100e) & ~3) | (s3);         REG32(0x4001000) = (REG32(0x4001000) & ~0x1f00) | ((sPlanes) << 8);     } while (0)

// USA: UpdateAccoladeLoad_ov023_021eb578
extern "C" ARM void UpdateAccoladeLoad_ov023_021eb578(Struct_ov023_021eb578_4* display) {
    SafeAllocator* allocators;
    FontLoader_0208cb08* fontLoader;
    GameResources* resources;
    BackgroundLoader* backgroundLoader;
    unsigned char step;
    resources = (GameResources*)GetResources_0200fb8c((int*)GameState::GetInstance());
    fontLoader = GetFontLoader_02094a00();
    backgroundLoader = BackgroundLoader::GetInstance();
    step = display->step_432_;

    if (step == 0) {
        if (IS_SUB_SCREEN_MODE(display)) {
            SetSubBrightness(resources, -16, 15);
        } else if (IS_MAIN_SCREEN_MODE(display)) {
            SetMainBrightness(resources, -16, 15);
        }
        ClearLoadedFontSets_02094b40(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x71, 0x201, 0, 0);
        display->step_432_++;
    }

    if (step == 1) {
        if (IsBrightnessTransitionActive(resources)) {
            return;
        }
        if (UpdateFontLoad_02094b4c(fontLoader) == 0) {
            return;
        }
        if (display->flags_438_ & 0x10) {
            SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 1);
            SuspendMapDisplay_020dc2bc();
        }
#if defined(jpn)
        display->loadTaskId_434_ = backgroundLoader->QueueLoadFile(gAccoladeStringPath_ov023_jpn_021fd39c, NULL);
#else
        display->loadTaskId_434_ = backgroundLoader->QueueLoadFileInGP2(gAccoladeStringPath_ov023_021fe108, gAccoladeStringFileName_ov023_021fe121, NULL);
#endif
        display->step_432_++;
    }

    if (step == 2) {
        void* fileData;
        unsigned int fileSize;
        unsigned char textLayerIsSubScreen[2];
        int i;
        if (backgroundLoader->GetTaskStatus(display->loadTaskId_434_) == 0) {
            return;
        }
        backgroundLoader->GetLoadedFileByID(display->loadTaskId_434_, &fileData, &fileSize);
        allocators = display->pAllocators_0_;
        allocators[2].Reset();
        ((StringList*)(display->stringList_4_))->LoadFromMemory((SafeAllocator*)(&allocators[2]), (const void*)(fileData), fileSize);
        backgroundLoader->RemoveTask(display->loadTaskId_434_);
        display->loadTaskId_434_ = -1;
#if defined(jpn)
        display->pMessageBuffer_1c_ = *(int*)(GetMessageWindow_020421a0() + 0x28);
#else
        display->pMessageBuffer_1c_ = *(int*)(GetMessageWindow_020421a0() + 0x5c);
#endif
        if (display->kind_430_ == 0 || display->kind_430_ == 1) {
            SetBG1SubControl_ov023_021ec368(0, 0, 0x1a, 4, 0);
            SetBG2SubControl_ov023_021ec39c(0, 0, 0x1b, 4);
            SetBG3SubControl_ov023_021ec3c8(0, 0, 0x1c, 6);
            SetBG3Control_ov023_021ec3f4(0, 0, 0x1d, 2);
            textLayerIsSubScreen[0] = 1;
            textLayerIsSubScreen[1] = 0;
        } else if (display->kind_430_ == 7) {
            if (!(display->flags_438_ & 8)) {
                SetBG1SubControl_ov023_021ec368(0, 0, 0xe, 0, 0);
                SetBG2SubControl_ov023_021ec39c(0, 0, 0xf, 0);
                SetBG3SubControl_ov023_021ec3c8(0, 0, 7, 1);
                SetBG3Control_ov023_021ec3f4(0, 0, 0x1e, 2);
                textLayerIsSubScreen[0] = 1;
                textLayerIsSubScreen[1] = 0;
            } else {
                func_ov023_021ec420(0, 0, 0, 1, 0);
                SetBG2Control_ov023_021ec454(0, 0, 0x1f, 1);
                SetBG3Control_ov023_021ec3f4(0, 0, 0x17, 3);
                SetBG3SubControl_ov023_021ec3c8(0, 0, 0x17, 2);
                textLayerIsSubScreen[0] = 0;
                textLayerIsSubScreen[1] = 1;
            }
        } else if (display->kind_430_ == 2) {
            func_ov023_021ec420(0, 0, 0, 1, 0);
            SetBG2Control_ov023_021ec454(0, 0, 0x1f, 1);
            SetBG3Control_ov023_021ec3f4(0, 0, 0x17, 3);
            SetBG3SubControl_ov023_021ec3c8(0, 0, 0x17, 2);
            textLayerIsSubScreen[0] = 0;
            textLayerIsSubScreen[1] = 1;
        } else if (display->kind_430_ == 6) {
            SetBG1SubControl_ov023_021ec368(0, 0, 0xe, 0, 0);
            SetBG2SubControl_ov023_021ec39c(0, 0, 0xf, 0);
            SetBG3SubControl_ov023_021ec3c8(0, 0, 7, 1);
            SetBG3Control_ov023_021ec3f4(0, 0, 0x1d, 2);
            textLayerIsSubScreen[0] = 1;
            textLayerIsSubScreen[1] = 0;
        }
        for (i = 0; i < 2; i++) {
            Struct_ov023_021eb578* textLayer = &display->textLayers_84_[i];
            ((BGLayer*)((unsigned char*)textLayer))->ConfigureTextMode(0);
            textLayer->unknown_1c_0_ = textLayerIsSubScreen[i];
            textLayer->bgIndex_1c_4_ = 3;
            ((BGLayer*)(textLayer))->SetPriority(0);
            ((BGLayer*)((struct BGLayer_02020cb8_5*)textLayer))->SetOffset(0, 0);
            ((BGLayer*)((struct BGLayer_0204b12c*)textLayer))->AllocateIndexBuffer((SafeAllocator*)(&display->pAllocators_0_[1]));
        }
        display->loadTaskId_434_ = backgroundLoader->QueueLoadFile(gTopMenuBGPath_ov023_021fe131, NULL);
        display->step_432_++;
    }

    if (step == 3) {
        void* fileName;
        void* pacData;
        unsigned int pacSize;
        int fileSize;
        void* fileData;
        unsigned char windowLayerIndices[3];
        int fileCount;
        int fileIndex;
        int layerIndex;
        int windowIndex;
        if (backgroundLoader->GetTaskStatus(display->loadTaskId_434_) == 0) {
            return;
        }
        allocators = display->pAllocators_0_;
        backgroundLoader->GetLoadedFileByID(display->loadTaskId_434_, &pacData, &pacSize);
        fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pacData));
        for (fileIndex = 0; fileIndex < fileCount; fileIndex++) {
            fileData = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pacData), fileIndex, (const char**)(&fileName), (unsigned int*)(&fileSize));
            if (fileData != NULL && fileIndex != 1) {
                ((BGLayer*)(&display->textLayers_84_[0]))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)(&allocators[1]), fileSize);
                ((BGLayer*)(&display->textLayers_84_[1]))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)(&allocators[1]), fileSize);
            }
        }
        backgroundLoader->RemoveTask(display->loadTaskId_434_);
        display->loadTaskId_434_ = -1;
        for (layerIndex = 0; layerIndex < 2; layerIndex++) {
            Struct_ov023_021eb578* textLayer = &display->textLayers_84_[layerIndex];
            ((BGLayer*)(textLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((struct BGLayer_02020cb8_2*)textLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        }
        display->pWindowCharacterData_420_ = (char*)allocators[1].Allocate(0x2a00);
        windowLayerIndices[0] = 0;
        windowLayerIndices[1] = 0;
        windowLayerIndices[2] = 1;
        for (windowIndex = 0; windowIndex < 3; windowIndex++) {
            Struct_ov023_021eb578_2* textWindow = &display->textWindows_180_[windowIndex];
            SetTextWindowBuffers_0204c7a8((struct TextWindow_0204c7a8*)textWindow, &allocators[1], (int)display->pWindowCharacterData_420_, 0x400);
            textWindow->pBGLayer_4_ = &display->textLayers_84_[windowLayerIndices[windowIndex]];
        }
        display->unknown_15c_ = &display->textLayers_84_[0];
        display->unknown_176_ = 2;
        SetTextWindowArray_0205cf78((struct TextWindowManager_0205cf78*)display->windowManager_c4_, (struct TextWindow_0205cf78_2*)display->textWindows_180_, 3);
        display->loadTaskId_434_ = backgroundLoader->QueueLoadFile((const char*)((int)((StringList*)((struct Struct_0201099c_3*)display->stringList_4_))->GetString(3)), NULL);
        display->step_432_++;
    }

    if (step == 4) {
        void* fileName;
        void* pacData;
        unsigned int pacSize;
        int fileSize;
        void* fileData;
        unsigned char bgIndices[2];
        signed char priorities[2];
        unsigned char spriteCounts[2];
        int isSubScreen;
        int fileCount;
        int fileIndex;
        int layerIndex;
        if (backgroundLoader->GetTaskStatus(display->loadTaskId_434_) == 0) {
            return;
        }
        allocators = display->pAllocators_0_;
        allocators->Reset();
        isSubScreen = 0;
        if (IS_SUB_SCREEN_MODE(display)) {
            isSubScreen = 1;
        } else if (IS_MAIN_SCREEN_MODE(display)) {
            isSubScreen = 0;
        }
        *(Struct_ov008_021895a8*)bgIndices = *(Struct_ov008_021895a8*)&data_ov023_021fd844[8];
        *(Struct_ov008_021895a8*)priorities = *(Struct_ov008_021895a8*)&data_ov023_021fd844[6];
        *(Struct_ov008_021895a8*)spriteCounts = *(Struct_ov008_021895a8*)&data_ov023_021fd844[0];
        for (layerIndex = 0; layerIndex < 2; layerIndex++) {
            Struct_ov023_021eb578* layer = &display->backgroundLayers_44_[layerIndex];
            ((BGLayer*)((struct BGLayer_02020cb8*)layer))->Reset();
            layer->unknown_1c_0_ = isSubScreen;
            layer->bgIndex_1c_4_ = bgIndices[layerIndex];
            ((BGLayer*)(layer))->SetPriority(priorities[layerIndex]);
            ((BGLayer*)((struct BGLayer_02020cb8_5*)layer))->SetOffset(0, 0);
            ((BGLayer*)((struct BGLayer_0204b12c*)layer))->AllocateIndexBuffer((SafeAllocator*)(allocators));
            ((BGLayer*)((struct BGLayer_0204af38*)layer))->AllocateSprites(spriteCounts[layerIndex], (SafeAllocator*)(allocators));
        }
        backgroundLoader->GetLoadedFileByID(display->loadTaskId_434_, &pacData, &pacSize);
        fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pacData));
        for (fileIndex = 0; fileIndex < fileCount; fileIndex++) {
            fileData = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pacData), fileIndex, (const char**)(&fileName), (unsigned int*)(&fileSize));
            if (fileData != NULL) {
                if (fileIndex < 3) {
                    ((BGLayer*)(&display->backgroundLayers_44_[0]))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)allocators, fileSize);
                } else {
                    ((BGLayer*)(&display->backgroundLayers_44_[1]))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)allocators, fileSize);
                }
            }
        }
        backgroundLoader->RemoveTask(display->loadTaskId_434_);
        display->loadTaskId_434_ = -1;
        ((BGLayer*)((struct BGLayer_0204b8d0*)&display->backgroundLayers_44_[0]))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
        ((BGLayer*)((struct BGLayer_02020cb8_2*)&display->backgroundLayers_44_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&display->backgroundLayers_44_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((struct BGLayer_02020cb8_2*)&display->backgroundLayers_44_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        if (display->kind_430_ == 0 || display->kind_430_ == 1) {
            SET_LAYER_PRIORITIES(1, 2, 3, 0, 0x1b, 3, 2, 1, 0, 0x1e);
        } else if (display->kind_430_ == 7) {
            if (!(display->flags_438_ & 8)) {
                SET_LAYER_PRIORITIES(1, 2, 3, 0, 0x1b, 3, 2, 1, 0, 0x1e);
            } else {
                SET_LAYER_PRIORITIES(3, 2, 1, 0, 0x1e, 2, 3, 1, 0, 0x1f);
            }
        } else if (display->kind_430_ == 2) {
            SET_LAYER_PRIORITIES(3, 2, 1, 0, 0x1e, 2, 3, 1, 0, 0x1f);
        } else if (display->kind_430_ == 6) {
            SET_LAYER_PRIORITIES(3, 1, 2, 0, 0x19, 3, 2, 1, 0, 0x1e);
        }
        display->loadTaskId_434_ = backgroundLoader->QueueLoadFile((const char*)((int)((StringList*)((struct Struct_0201099c_3*)display->stringList_4_))->GetString(4)), NULL);
        display->step_432_++;
    }

    if (step == 5) {
        void* fileName;
        void* pacData;
        unsigned int pacSize;
        int fileSize;
        void* fileData;
        int isSubScreen;
        Struct_ov023_021eb578_3* spriteSet;
        int fileCount;
        int fileIndex;
        int metatileIndex;
        if (backgroundLoader->GetTaskStatus(display->loadTaskId_434_) == 0) {
            return;
        }
        isSubScreen = display->backgroundLayers_44_[0].unknown_1c_0_;
        allocators = display->pAllocators_0_;
        ((OBJSpriteSet*)((char*)display->pSpriteSet_424_))->Reset();
        display->pSpriteSet_424_->isSubScreen_50_ = isSubScreen;
        spriteSet = display->pSpriteSet_424_;
        spriteSet->pMetatiles_40_ = display->pMetatiles_428_;
        spriteSet->metatileCount_4c_ = 4;
        display->pSpriteSet_424_->pSpriteList_3c_ = display->pSpriteList_42c_;
        for (metatileIndex = 0; metatileIndex < 4; metatileIndex++) {
            ((OBJSpriteSet::Metatile*)((struct Sprite_02043368_2*)(display->pMetatiles_428_ + metatileIndex * 0x28)))->Reset();
        }
        ((OBJSpriteSet::List*)((struct SpriteAnimationList_02043368*)display->pSpriteList_42c_))->Reset();
        backgroundLoader->GetLoadedFileByID(display->loadTaskId_434_, &pacData, &pacSize);
        fileCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pacData));
        allocators[3].Reset();
        for (fileIndex = 0; fileIndex < fileCount; fileIndex++) {
            fileData = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pacData), fileIndex, (const char**)(&fileName), (unsigned int*)(&fileSize));
            if (fileData != NULL) {
                ((OBJSpriteSet*)(display->pSpriteSet_424_))->LoadFromNitroFile((void*)(fileData), fileSize, (SafeAllocator*)(&allocators[3]));
            }
        }
        backgroundLoader->RemoveTask(display->loadTaskId_434_);
        display->loadTaskId_434_ = -1;
        display->step_432_++;
    }

    if (step == 6) {
        if (display->backgroundLayers_44_[0].unknown_1c_0_ == 0) {
            SetMainBrightness(resources, 0, 15);
        } else {
            SetSubBrightness(resources, 0, 15);
        }
        if (display->pEntries_20_ == 0 || display->entryCount_24_ == 0) {
            display->state_431_ = 2;
            display->step_432_ = 0;
        } else {
            display->state_431_ = 1;
            display->step_432_ = 0;
        }
    }
}

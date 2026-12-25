#include <globaldefs.h>
#include <GameState/GameState.h>
#include <Filesystem/BackgroundLoader.h>
#include <Combat/MapDisplay.h>
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"

struct Struct_ov017_021a5cbc { unsigned char unknown_0_[2]; };
struct Struct_ov017_021a5ad0 {
    char unknown_0_[0x18];
    int unknown_18_;
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    char unknown_1d_[3];
};
struct Struct_ov017_021a5cbc_2 { short widths_0_[5]; };
struct Struct_ov017_021a5cbc_3 {
    char unknown_0_[0x98];
    Struct_ov017_021a5ad0* pBGLayers_98_;
    char unknown_9c_[4];
    short nextWidth_a0_;
    short nextHeight_a2_;
    short nextX_a4_;
    short nextY_a6_;
    short nextTextX_a8_;
    short nextTextY_aa_;
    short nextCharacterAdvance_ac_;
    short nextLineHeight_ae_;
    char unknown_b0_;
    unsigned char nextWindowId_b1_;
    unsigned char bgLayerCount_b2_;
    char unknown_b3_[2];
    unsigned char isNextWindowTransparent_b5_;
};
struct TextWindow_0204c7a8 {
    char unknown_0_[4];
    Struct_ov017_021a5ad0* unknown_4_;
    char unknown_8_[0xba];
    unsigned short palette_c2_;
};
struct BGLayer_02020cb8_5;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_2;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
struct Struct_02000c9c_8;
#if defined(jpn)
enum { Enum_ov017_021a5cbc_1280 = 0x400 };
#define data_ov017_021d7719 data_ov017_021d7b54
extern const char gTreasureMapFieldSpritePath_ov017_jpn_021d7b3b[];
#else
enum { Enum_ov017_021a5cbc_1280 = 0x500 };
#endif
extern "C" void ColorEffect_ConfigureAlphaBlend(void*, int, int, int, int);
extern "C" void func_ov017_021a5ad0(Struct_ov017_021a5ad0*, int, int);
extern "C" void func_ov017_021a5b08(Struct_ov017_021a5ad0*, int);
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8*, SafeAllocator*, int, unsigned int);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78*, TextWindow_0205cf78_2*, unsigned char);
extern "C" int func_0200fb08(Struct_02000c9c_8*);
extern "C" void OpenTextWindow_0205d304(Struct_ov017_021a5cbc_3*, const char*, int, unsigned char, unsigned char, unsigned char, void*
#if !defined(jpn)
    , unsigned char
#endif
);
extern "C" void UpdateTextWindowManager_0205d0e0(Struct_ov017_021a5cbc_3*, unsigned int);
extern const unsigned char data_ov017_021d6a8c[];
extern const char gTopMenuBGPath_ov017_021d76e8[];
extern const char gTreasureMapFieldSpritePath_ov017_021d76fb[];
extern const char gTreasureMapFieldSpriteFileName_ov017_021d770c[];
extern const short data_ov017_021d6a94[];
extern const char data_ov017_021d7719[];
#define REG_DISPLAY_CONTROL (*(volatile unsigned int*)0x04000000)
#define REG_BACKGROUND_1 (*(volatile unsigned short*)0x0400000a)
#define REG_BACKGROUND_2 (*(volatile unsigned short*)0x0400000c)
#define REG_BACKGROUND_0 (*(volatile unsigned short*)0x04000008)
#define REG_BACKGROUND_3 (*(volatile unsigned short*)0x0400000e)

// USA: LoadPutMapAwayButton_ov017_021a5cbc
extern "C" ARM void LoadPutMapAwayButton_ov017_021a5cbc(GameResources* gameResources) {
    if ((*reinterpret_cast<void**>(gameResources->unknown_4094 + 0x120)) || !(*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x12c))) return;
    if ((*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x124)) == 0) {
        gameResources->allocator_array_38[16].Reset();
        Struct_ov017_021a5cbc bgIndices = *(const Struct_ov017_021a5cbc*)(data_ov017_021d6a8c + 2);
        Struct_ov017_021a5cbc priorities = *(const Struct_ov017_021a5cbc*)data_ov017_021d6a8c;
        for (int i = 0; i < 2; ++i) {
            Struct_ov017_021a5ad0* bgLayer = &reinterpret_cast<Struct_ov017_021a5ad0*>(gameResources->unknown_4094)[i];
            ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
            bgLayer->isSubScreen_1c_0_ = 0;
            bgLayer->bgIndex_1c_4_ = bgIndices.unknown_0_[i];
            ((BGLayer*)(bgLayer))->SetPriority(priorities.unknown_0_[i]);
            ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
        }
        REG_DISPLAY_CONTROL = (REG_DISPLAY_CONTROL & ~0x1f00) | 0x100;
        REG_BACKGROUND_1 = (REG_BACKGROUND_1 & 0x43) | 0x1d00;
        REG_BACKGROUND_2 = (REG_BACKGROUND_2 & 0x43) | 0x1e00;
        ColorEffect_ConfigureAlphaBlend((void*)0x04000050, 2, 1, 9, 7);
        (*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)) = BackgroundLoader::GetInstance()->QueueLoadFile(gTopMenuBGPath_ov017_021d76e8, 0);
        ++(*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x124));
    } else if ((*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x124)) == 1) {
        BackgroundLoader* loader = BackgroundLoader::GetInstance();
        if (!loader->GetTaskStatus((*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)))) return;
        void* fileName;
        void* pacFile;
        unsigned int pacFileSize;
        loader->GetLoadedFileByID((*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)), &pacFile, &pacFileSize);
        int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacFile));
        void* files[4];
        int fileSizes[4];
        for (int i = 0; i < fileCount; ++i) files[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacFile), i, (const char**)(&fileName), (unsigned int*)(&fileSizes[i]));
        for (int i = 0; i < fileCount; ++i) {
            if (files[i]) ((BGLayer*)(reinterpret_cast<Struct_ov017_021a5ad0*>(gameResources->unknown_4094 + sizeof(Struct_ov017_021a5ad0))))->ProcessGraphicsFile((const void*)files[i], (SafeAllocator*)(&gameResources->allocator_array_38[16]), fileSizes[i]);
        }
        loader->RemoveTask((*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)));
        (*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)) = -1;
        for (int i = 0; i < 7; ++i) ((OBJSpriteSet::Metatile*)(&reinterpret_cast<Sprite_02043368_2*>(gameResources->unknown_41c8)[i]))->Reset();
        ((OBJSpriteSet*)((char*)static_cast<Struct_02021578*>(gameResources->unknown_ptr_41c4)))->Reset();
        static_cast<Struct_02021578*>(gameResources->unknown_ptr_41c4)->isSubScreen_50_ = 0;
        Struct_02021578* spriteSet = static_cast<Struct_02021578*>(gameResources->unknown_ptr_41c4);
        spriteSet->pMetatiles_40_ = reinterpret_cast<Sprite_02043368_2*>(gameResources->unknown_41c8);
        spriteSet->metatileCount_4c_ = 7;
        #if defined(jpn)
        (*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)) = BackgroundLoader::GetInstance()->QueueLoadFile(gTreasureMapFieldSpritePath_ov017_jpn_021d7b3b, 0);
#else
        (*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)) = BackgroundLoader::GetInstance()->QueueLoadFileInGP2(gTreasureMapFieldSpritePath_ov017_021d76fb, gTreasureMapFieldSpriteFileName_ov017_021d770c, 0);
#endif
        ++(*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x124));
    } else if ((*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x124)) == 2) {
        BackgroundLoader* loader = BackgroundLoader::GetInstance();
        if (!loader->GetTaskStatus((*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)))) return;
        void* fileName;
        void* pacFile;
        unsigned int pacFileSize;
        loader->GetLoadedFileByID((*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)), &pacFile, &pacFileSize);
        int fileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pacFile));
        int fileSize;
        for (int i = 0; i < fileCount; ++i) {
            void* file = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pacFile), i, (const char**)(&fileName), (unsigned int*)(&fileSize));
            ((OBJSpriteSet*)(static_cast<Struct_02021578*>(gameResources->unknown_ptr_41c4)))->LoadFromNitroFile((void*)(file), fileSize, (SafeAllocator*)(&gameResources->allocator_array_38[16]));
        }
        loader->RemoveTask((*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)));
        (*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x128)) = -1;
        func_ov017_021a5ad0(reinterpret_cast<Struct_ov017_021a5ad0*>(gameResources->unknown_4094), 2, 0x800);
        for (int i = 0; i < 2; ++i) {
            Struct_ov017_021a5ad0* bgLayer = &reinterpret_cast<Struct_ov017_021a5ad0*>(gameResources->unknown_4094)[i];
            ((BGLayer*)(bgLayer))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        }
        func_ov017_021a5b08(reinterpret_cast<Struct_ov017_021a5ad0*>(gameResources->unknown_4094), 2);
        (*reinterpret_cast<void**>(gameResources->unknown_4094 + 0x120)) = gameResources->allocator_array_38[16].Allocate(Enum_ov017_021a5cbc_1280);
        SetTextWindowBuffers_0204c7a8(&(*reinterpret_cast<TextWindow_0204c7a8*>(gameResources->unknown_4094 + 0x40)), &gameResources->allocator_array_38[16], (int)(*reinterpret_cast<void**>(gameResources->unknown_4094 + 0x120)), 0x40);
        (*reinterpret_cast<TextWindow_0204c7a8*>(gameResources->unknown_4094 + 0x40)).unknown_4_ = reinterpret_cast<Struct_ov017_021a5ad0*>(gameResources->unknown_4094 + sizeof(Struct_ov017_021a5ad0));
        Struct_ov017_021a5cbc_3* windowManager = static_cast<Struct_ov017_021a5cbc_3*>(gameResources->unknown_ptr_array_4088[2]);
        windowManager->pBGLayers_98_ = reinterpret_cast<Struct_ov017_021a5ad0*>(gameResources->unknown_4094);
        windowManager->bgLayerCount_b2_ = 2;
        SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)static_cast<Struct_ov017_021a5cbc_3*>(gameResources->unknown_ptr_array_4088[2]), (TextWindow_0205cf78_2*)&(*reinterpret_cast<TextWindow_0204c7a8*>(gameResources->unknown_4094 + 0x40)), 1);
        REG_BACKGROUND_0 = (REG_BACKGROUND_0 & ~3) | 2;
        REG_BACKGROUND_1 = (REG_BACKGROUND_1 & ~3) | 1;
        REG_BACKGROUND_2 = REG_BACKGROUND_2 & ~3;
        REG_BACKGROUND_3 = (REG_BACKGROUND_3 & ~3) | 3;
        REG_DISPLAY_CONTROL = (REG_DISPLAY_CONTROL & ~0x1f00) | 0x1700;
        Struct_ov017_021a5cbc_3* openedWindowManager = static_cast<Struct_ov017_021a5cbc_3*>(gameResources->unknown_ptr_array_4088[2]);
        #if defined(jpn)
        int width = 9;
#else
        Struct_ov017_021a5cbc_2 widths = *(const Struct_ov017_021a5cbc_2*)data_ov017_021d6a94;
        int language = func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance());
        int width = widths.widths_0_[language - 1];
#endif
        openedWindowManager->nextWidth_a0_ = width;
        openedWindowManager->nextHeight_a2_ = 2;
        openedWindowManager->nextX_a4_ = 0x20 - (width + 1);
        openedWindowManager->nextY_a6_ = 0x15;
        openedWindowManager->nextTextX_a8_ = 3;
        openedWindowManager->nextTextY_aa_ = 3;
        openedWindowManager->nextCharacterAdvance_ac_ = 10;
        openedWindowManager->nextLineHeight_ae_ = 11;
        openedWindowManager->nextWindowId_b1_ = 0;
        openedWindowManager->isNextWindowTransparent_b5_ = 1;
        OpenTextWindow_0205d304(openedWindowManager, data_ov017_021d7719, 0, 0, 0, 1, 0
#if !defined(jpn)
            , 0
#endif
        );
        UpdateTextWindowManager_0205d0e0(openedWindowManager, GameState::GetInstance()->GetTickCount());
        (*reinterpret_cast<TextWindow_0204c7a8*>(gameResources->unknown_4094 + 0x40)).palette_c2_ = 0;
        ++(*reinterpret_cast<int*>(gameResources->unknown_4094 + 0x124));
    }
}

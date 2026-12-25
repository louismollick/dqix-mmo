#include <globaldefs.h>

#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"

struct Struct_ov003_021594c4 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char screenBlockCount_1d_;
    char unknown_1e_[2];
};

struct Struct_ov006_02158478 {
    Struct_ov006_02158478* unknown_0_;
    Struct_ov003_021594c4* pBGLayer_4_;
    char unknown_8_[0xd8];
};

struct Struct_ov014_02184f78;

struct Struct_020974b0 {
    char unknown_0_[0x10];
};

struct Struct_ov014_02186bc8 {
    char unknown_0_[0xa4];
    Struct_020974b0 monsterList_a4_;
    SafeAllocator* pAllocators_b4_;
    Struct_ov014_02184f78* pFirstListItem_b8_;
    Struct_ov014_02184f78* pPageFirstItem_bc_;
    void* pMenuLayout_c0_;
    Struct_ov003_021594c4* pBGLayers_c4_;
    Struct_ov006_02158478* pTextWindows_c8_;
    void* pCharacterData_cc_;
    short* pCursorTextId_d0_;
    void* pMetatiles_d4_;
    void* pSpriteList_d8_;
    void* pMonsterListEntries_dc_;
    char stringList_e0_[0x18];
    char spriteSet_f8_[0x54];
    char keyRepeat_14c_[0xc];
    unsigned short unknown_158_;
    unsigned char unknown_15a_;
    char unknown_15b_;
    int unknown_15c_;
    int cursorResult_160_;
    int unknown_164_;
    int loadTaskId_168_;
    int bgLoadTaskId_16c_;
    short activeWindowId_170_;
    short unknown_172_;
    short unknown_174_;
    short nameCursorTextId_176_;
    short previousCursorTextId_178_;
    unsigned char state_17a_;
    unsigned char stateStep_17b_;
    unsigned char bgLoadStep_17c_;
    signed char family_17d_;
    unsigned char flags_17e_;
    bool unknown_17f_;
    short totalMonsterCount_180_;
    short unknown_182_[8];
};

struct PacEntry_02020cb8_4;
struct BGLayer_02020cb8;
struct BGLayer_0204b12c;
struct BGLayer_02020cb8_5;
struct BGLayer_0204af38;
struct PacEntry_02020aec;
struct Struct_02000c9c_8;
struct BGLayer_0204b010;
struct BGLayer_0204b988;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;

extern "C" int func_0200fb08(Struct_02000c9c_8*);
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8*, SafeAllocator*, int, unsigned int);

extern "C" {
void InitTextWindow_0204c684(Struct_ov006_02158478* textWindow);
}

extern const char gDefeatedMonsterListTitleBGPath_ov014_02189795[];
extern const char gDefeatedMonsterListBGPath_ov014_021897ac[];

// USA: LoadDefeatedMonsterListBG_ov014_021886f8
extern "C" ARM void LoadDefeatedMonsterListBG_ov014_021886f8(Struct_ov014_02186bc8* defeatedMonsterList)
{
    SafeAllocator* allocators;
#if !defined(jpn)
    GameState* gameState = GameState::GetInstance();
#endif
    if (!(defeatedMonsterList->flags_17e_ & 0x10))
        return;

    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (defeatedMonsterList->bgLoadStep_17c_ == 0)
    {
        const char* bgFileName = gDefeatedMonsterListTitleBGPath_ov014_02189795;
        if (defeatedMonsterList->state_17a_ == 4)
            bgFileName = gDefeatedMonsterListBGPath_ov014_021897ac;
        defeatedMonsterList->bgLoadTaskId_16c_ = backgroundLoader->QueueLoadFile(bgFileName, NULL);
        defeatedMonsterList->bgLoadStep_17c_++;
    }
    else if (defeatedMonsterList->bgLoadStep_17c_ == 1)
    {
        if (!backgroundLoader->GetTaskStatus(defeatedMonsterList->bgLoadTaskId_16c_))
            return;

        Struct_ov003_021594c4 backgroundLayer;
        void* fileName;
        void* bgPacData;
        unsigned int bgPacSize;
        unsigned int bgFileSize;
        int bgFileCount;
        backgroundLoader->GetLoadedFileByID(defeatedMonsterList->bgLoadTaskId_16c_, &bgPacData, &bgPacSize);
        bgFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)bgPacData));
        allocators = defeatedMonsterList->pAllocators_b4_;
        allocators[1].Reset();
        ((BGLayer*)((BGLayer_02020cb8*)&backgroundLayer))->Reset();
        ((BGLayer*)((unsigned char*)&backgroundLayer))->ConfigureTextMode(0);
        backgroundLayer.isSubScreen_1c_0_ = 1;
        backgroundLayer.bgIndex_1c_4_ = 2;
        ((BGLayer*)(&backgroundLayer))->SetPriority(2);
        ((BGLayer*)((BGLayer_0204b12c*)&backgroundLayer))->AllocateIndexBuffer((SafeAllocator*)(&allocators[1]));
        ((BGLayer*)((BGLayer_02020cb8_5*)&backgroundLayer))->SetOffset(0, 0);
#if defined(jpn)
        ((BGLayer*)((BGLayer_0204af38*)&backgroundLayer))->AllocateSprites(1, (SafeAllocator*)(&allocators[1]));
#else
        ((BGLayer*)((BGLayer_0204af38*)&backgroundLayer))->AllocateSprites(5, (SafeAllocator*)(&allocators[1]));
#endif
        for (int i = 1; i < bgFileCount; i++)
        {
            void* bgFileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)bgPacData), i, (const char**)(&fileName), (unsigned int*)((int*)&bgFileSize));
            if (bgFileData != NULL)
                ((BGLayer*)(&backgroundLayer))->ProcessGraphicsFile((const void*)bgFileData, (SafeAllocator*)(&allocators[1]), bgFileSize);
        }
        backgroundLoader->RemoveTask(defeatedMonsterList->bgLoadTaskId_16c_);
        defeatedMonsterList->bgLoadTaskId_16c_ = -1;

#if !defined(jpn)
        int language = func_0200fb08((Struct_02000c9c_8*)gameState);
        int languageSpriteIndex = 0;
        switch (language)
        {
        case 2:
            languageSpriteIndex = 1;
            break;
        case 4:
            languageSpriteIndex = 2;
            break;
        case 3:
            languageSpriteIndex = 3;
            break;
        case 5:
            languageSpriteIndex = 4;
            break;
        }
#endif
        ((BGLayer*)((BGLayer_0204b010*)&backgroundLayer))->PrepareIndexBuffer((void*)(0));
        ((BGLayer*)((BGLayer_0204b988*)&backgroundLayer))->BlitSpriteByIndex(0, 0, 0, 0xffff);

#if !defined(jpn)
        if (languageSpriteIndex != 0)
            ((BGLayer*)((BGLayer_0204b8d0*)&backgroundLayer))->BlitSpriteByIndex(languageSpriteIndex, 0, 0, 0x16, 2, 9, 2, 0xffff);
#endif
        ((BGLayer*)((BGLayer_02020cb8_2*)&backgroundLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));

        allocators[1].Reset();
        for (unsigned char i = 0; i < 2; i++)
        {
            Struct_ov003_021594c4* bgLayer = &defeatedMonsterList->pBGLayers_c4_[i];
            ((BGLayer*)((BGLayer_02020cb8*)bgLayer))->Reset();
            bgLayer->isSubScreen_1c_0_ = 1;
            bgLayer->bgIndex_1c_4_ = i;
            ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
            ((BGLayer*)(bgLayer))->SetPriority(i);
            ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(&allocators[1]));
            ((BGLayer*)((BGLayer_02020cb8_5*)bgLayer))->SetOffset(0, 0);
        }
        void* firstFileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)bgPacData), 0, (const char**)(&fileName), (unsigned int*)((int*)&bgFileSize));
        if (firstFileData != NULL)
            ((BGLayer*)defeatedMonsterList->pBGLayers_c4_)->ProcessGraphicsFile((const void*)firstFileData, (SafeAllocator*)(&allocators[1]), bgFileSize);
        for (unsigned char i = 0; i < 2; i++)
        {
            Struct_ov003_021594c4* bgLayer = &defeatedMonsterList->pBGLayers_c4_[i];
            ((BGLayer*)((BGLayer_0204b010*)bgLayer))->PrepareIndexBuffer((void*)(0));
            ((BGLayer*)((BGLayer_02020cb8_2*)bgLayer))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        }
        for (unsigned char i = 0; i < 4; i++)
        {
            Struct_ov006_02158478* textWindow = &defeatedMonsterList->pTextWindows_c8_[i];
            InitTextWindow_0204c684(textWindow);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)textWindow, &allocators[1], (int)defeatedMonsterList->pCharacterData_cc_, 0x600);
            textWindow->pBGLayer_4_ = defeatedMonsterList->pBGLayers_c4_;
        }
        defeatedMonsterList->bgLoadStep_17c_ = 0;
        defeatedMonsterList->flags_17e_ &= ~0x10;
    }
}

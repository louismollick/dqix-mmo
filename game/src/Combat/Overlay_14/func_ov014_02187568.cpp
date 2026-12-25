#include "Combat/MenuNodeChain.h"
#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include <std_library_functions.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/ColorEffects.h"
#include "NitroSDK/Graphics.h"
#include "Resource/Brightness.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020c54a4 func_020c6f70
#endif

struct Struct_ov014_02184f78 {
    Struct_ov014_02184f78* pNextItem_0_;
    const char* pModelName_4_;
    const char* pName_8_;
    short monsterId_c_;
    char unknown_e_[4];
    signed char unknown_12_;
    unsigned char unknown_13_0_ : 1;
    unsigned char isDefeated_13_1_ : 1;
    unsigned char unknown_13_2_ : 6;
    char unknown_14_[6];
    short monsterListId_1a_;
    char unknown_1c_[4];
};

struct BGLayer_02020cb8;
struct TextWindow_0207f7f0_2;

struct Struct_020974b0 {
    char unknown_0_[0x10];
};

struct Struct_01ff8b48_13 {
    char unknown_0_[0x18];
};

struct Struct_ov008_02188d74 {
    char unknown_0_[0x3c];
    void* pSpriteList_3c_;
    void* unknown_40_;
    char unknown_44_[4];
    unsigned int unknown_48_;
    short unknown_4c_;
    unsigned short unknown_4e_;
    unsigned char isSubScreen_50_;
    char unknown_51_[3];

    void inline_ov008_02188d74(void* arg0, short arg1)
    {
        unknown_40_ = arg0;
        unknown_4c_ = arg1;
    }
};

struct Struct_ov014_02186bc8 {
    char unknown_0_[0xa4];
    Struct_020974b0 monsterList_a4_;
    SafeAllocator* pAllocators_b4_;
    Struct_ov014_02184f78* pFirstListItem_b8_;
    Struct_ov014_02184f78* pPageFirstItem_bc_;
    MenuLayout_0207f7f0* pMenuLayout_c0_;
    BGLayer_02020cb8* pBGLayers_c4_;
    TextWindow_0207f7f0_2* pTextWindows_c8_;
    void* pCharacterData_cc_;
    short* pCursorTextId_d0_;
    void* pMetatiles_d4_;
    void* pSpriteList_d8_;
    void* pMonsterListEntries_dc_;
    Struct_01ff8b48_13 stringList_e0_;
    Struct_ov008_02188d74 spriteSet_f8_;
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

struct Struct_02097420;
struct Struct_02097418;
struct Struct_0207f914;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct StringTable_0201099c_14;
struct MenuLayout_0207f7f0;
struct TextWindow_0207f7f0_2;

extern "C" int* GetResources_0200fb8c(int*);
extern "C" void func_020c54a4(int, unsigned int, unsigned int, unsigned short);
extern "C" void Set3DClearColorAndDepth_020c5588(int, int, int, int, int);
extern "C" int GetMonsterListItemCount_02097420(Struct_02097420*);
extern "C" Struct_ov014_02184f78* GetMonsterListItems_02097418(Struct_02097418*);
extern "C" void CopyCapitalizedText_0206819c(const char*, char*, int);
#if defined(jpn)
extern "C" void func_02080654(Struct_0207f914*, int, int);
#else
extern "C" void func_0207f914(Struct_0207f914*, int, int, int);
extern "C" void SetMenuLayoutTextAlignment_02080798(void*, int, int);
#endif
extern "C" void func_020abf38(void*);
extern "C" void SetMenuLayoutWindowArray_0207f7f0(MenuLayout_0207f7f0*, TextWindow_0207f7f0_2*, int);

extern "C" {
void func_020972e0(Struct_020974b0* arg0, SafeAllocator* arg1, void* arg2, unsigned int arg3);
int UpdateMenuLayoutLoad_0207f9f4(MenuLayout_0207f7f0* menuLayout);
void func_020abf60(Struct_020974b0* arg0);
void func_ov014_02187488(Struct_ov014_02186bc8* arg0);
Struct_ov014_02184f78* FilterAndSortMonsterList_020974b0(Struct_020974b0* monsterList, int family, int, bool isSortedByName, int, short* outItemCount);
}

#if defined(jpn)
extern const char data_ov014_0218a51c[];
extern const char data_ov014_0218a534[];
extern const char data_ov014_0218a551[];
extern const char data_ov014_0218a567[];
#else
extern const char data_ov014_0218970c[];
extern const char data_ov014_02189722[];
extern const char data_ov014_02189734[];
extern const char data_ov014_0218974d[];
extern const char data_ov014_02189754[];
extern const char data_ov014_0218976a[];
extern const char data_ov014_02189784[];
#endif

// USA: LoadDefeatedMonsterListMenu_ov014_02187568
extern "C" ARM void LoadDefeatedMonsterListMenu_ov014_02187568(Struct_ov014_02186bc8* defeatedMonsterList)
{
    SafeAllocator* allocators;
    int* gameResources = GetResources_0200fb8c((int*)GameState::GetInstance());
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (defeatedMonsterList->stateStep_17b_ == 0)
    {
        SetFlags04(GetGameResources(), 0x609fe);
        func_020c54a4(0, 0, 0, 0);
        Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        CancelFontLoad_02094ab0(fontLoader);
        ClearLoadedFontSets_02094b40(fontLoader);
        RequestSingleFontLoad_02094b30(fontLoader, 0x6a, 0);
        defeatedMonsterList->stateStep_17b_++;
    }
    else if (defeatedMonsterList->stateStep_17b_ == 1)
    {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()))
            defeatedMonsterList->stateStep_17b_++;
    }
    else if (defeatedMonsterList->stateStep_17b_ == 2)
    {
#if defined(jpn)
        defeatedMonsterList->loadTaskId_168_ = backgroundLoader->QueueLoadFile(data_ov014_0218a51c, NULL);
#else
        defeatedMonsterList->loadTaskId_168_ = backgroundLoader->QueueLoadFileInGP2(data_ov014_0218970c, data_ov014_02189722, NULL);
#endif
        defeatedMonsterList->stateStep_17b_++;
    }
    else if (defeatedMonsterList->stateStep_17b_ == 3)
    {
        if (backgroundLoader->GetTaskStatus(defeatedMonsterList->loadTaskId_168_))
        {
            void* monsterListFile;
            unsigned int monsterListFileSize;
            backgroundLoader->GetLoadedFileByID(defeatedMonsterList->loadTaskId_168_, &monsterListFile, &monsterListFileSize);
            if (monsterListFile != NULL)
            {
                defeatedMonsterList->pAllocators_b4_[0].Reset();
                func_020972e0(&defeatedMonsterList->monsterList_a4_, &defeatedMonsterList->pAllocators_b4_[0], monsterListFile, monsterListFileSize);
            }
            backgroundLoader->RemoveTask(defeatedMonsterList->loadTaskId_168_);
            defeatedMonsterList->loadTaskId_168_ = -1;
            defeatedMonsterList->stateStep_17b_++;
        }
    }
    else if (defeatedMonsterList->stateStep_17b_ == 4)
    {
#if !defined(jpn)
        int itemCount = GetMonsterListItemCount_02097420((Struct_02097420*)&defeatedMonsterList->monsterList_a4_);
        Struct_ov014_02184f78* monsterListItem = GetMonsterListItems_02097418((Struct_02097418*)&defeatedMonsterList->monsterList_a4_);
        for (int i = 0; i < itemCount; i++, monsterListItem++)
        {
            char capitalizedName[0x80] = {};
            CopyCapitalizedText_0206819c(monsterListItem->pName_8_, capitalizedName, 0);
            sprintf((char*)monsterListItem->pName_8_, capitalizedName);
        }
#endif
        BG0CNTSUB = (BG0CNTSUB & (3 | 0x40)) | (0x1d << 8);
        BG1CNTSUB = (BG1CNTSUB & (3 | 0x40)) | (0x1e << 8);
        BG2CNTSUB = (BG2CNTSUB & (3 | 0x40)) | (0x1f << 8) | (2 << 2);
        defeatedMonsterList->flags_17e_ |= 0x10;
        defeatedMonsterList->stateStep_17b_++;
    }
    else if (defeatedMonsterList->stateStep_17b_ == 5)
    {
        if (!(defeatedMonsterList->flags_17e_ & 0x10))
        {
            SafeAllocator* layoutAllocators = defeatedMonsterList->pAllocators_b4_;
            layoutAllocators[2].Reset();
#if defined(jpn)
            func_02080654((Struct_0207f914*)defeatedMonsterList->pMenuLayout_c0_, (int)&layoutAllocators[2], (int)data_ov014_0218a534);
#else
            func_0207f914((Struct_0207f914*)defeatedMonsterList->pMenuLayout_c0_, (int)&layoutAllocators[2], (int)data_ov014_02189734, (int)data_ov014_0218974d);
#endif
            defeatedMonsterList->stateStep_17b_++;
        }
    }
    else if (defeatedMonsterList->stateStep_17b_ == 6)
    {
        int layoutLoadResult = UpdateMenuLayoutLoad_0207f9f4(defeatedMonsterList->pMenuLayout_c0_);
        if (layoutLoadResult == 0)
            defeatedMonsterList->stateStep_17b_++;
        if (layoutLoadResult < 0)
            defeatedMonsterList->state_17a_ = 6;
    }
    else if (defeatedMonsterList->stateStep_17b_ == 7)
    {
#if !defined(jpn)
        SetMenuLayoutTextAlignment_02080798(defeatedMonsterList->pMenuLayout_c0_, 6, 1);
#endif
        defeatedMonsterList->spriteSet_f8_.isSubScreen_50_ = 1;
        defeatedMonsterList->spriteSet_f8_.inline_ov008_02188d74(defeatedMonsterList->pMetatiles_d4_, 8);
        defeatedMonsterList->spriteSet_f8_.pSpriteList_3c_ = defeatedMonsterList->pSpriteList_d8_;
#if defined(jpn)
        defeatedMonsterList->loadTaskId_168_ = backgroundLoader->QueueLoadFile(data_ov014_0218a551, NULL);
#else
        defeatedMonsterList->loadTaskId_168_ = backgroundLoader->QueueLoadFile(data_ov014_02189754, NULL);
#endif
        defeatedMonsterList->stateStep_17b_++;
    }
    else if (defeatedMonsterList->stateStep_17b_ == 8)
    {
        if (backgroundLoader->GetTaskStatus(defeatedMonsterList->loadTaskId_168_))
        {
            void* spriteFileName;
            void* spritePac;
            unsigned int spritePacSize;
            unsigned int spriteFileSize;
            int spriteFileCount;
            backgroundLoader->GetLoadedFileByID(defeatedMonsterList->loadTaskId_168_, &spritePac, &spritePacSize);
            spriteFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)spritePac));
            allocators = defeatedMonsterList->pAllocators_b4_;
            allocators[3].Reset();
            for (int i = 0; i < spriteFileCount; i++)
            {
                void* spriteFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)spritePac), i, (const char**)(&spriteFileName), (unsigned int*)((int*)&spriteFileSize));
                if (spriteFile != NULL)
                    ((OBJSpriteSet*)(&defeatedMonsterList->spriteSet_f8_))->LoadFromNitroFile((void*)(spriteFile), spriteFileSize, (SafeAllocator*)(&allocators[3]));
            }
            backgroundLoader->RemoveTask(defeatedMonsterList->loadTaskId_168_);
            defeatedMonsterList->loadTaskId_168_ = -1;
            defeatedMonsterList->stateStep_17b_++;
        }
    }
    else if (defeatedMonsterList->stateStep_17b_ == 9)
    {
        ((StringList*)((StringTable_0201099c_14*)&defeatedMonsterList->stringList_e0_))->Reset();
#if defined(jpn)
        defeatedMonsterList->loadTaskId_168_ = backgroundLoader->QueueLoadFile(data_ov014_0218a567, NULL);
#else
        defeatedMonsterList->loadTaskId_168_ = backgroundLoader->QueueLoadFileInGP2(data_ov014_0218976a, data_ov014_02189784, NULL);
#endif
        defeatedMonsterList->stateStep_17b_++;
    }
    else if (defeatedMonsterList->stateStep_17b_ == 10)
    {
        if (backgroundLoader->GetTaskStatus(defeatedMonsterList->loadTaskId_168_))
        {
            void* stringFile;
            unsigned int stringFileSize;
            backgroundLoader->GetLoadedFileByID(defeatedMonsterList->loadTaskId_168_, &stringFile, &stringFileSize);
            if (stringFile != NULL)
            {
                SafeAllocator* stringAllocators = defeatedMonsterList->pAllocators_b4_;
                stringAllocators[4].Reset();
                ((StringList*)(&defeatedMonsterList->stringList_e0_))->LoadFromMemory((SafeAllocator*)(&stringAllocators[4]), (const void*)(stringFile), stringFileSize);
            }
            backgroundLoader->RemoveTask(defeatedMonsterList->loadTaskId_168_);
            defeatedMonsterList->loadTaskId_168_ = -1;
            defeatedMonsterList->stateStep_17b_ += 3;
        }
    }
    else if (defeatedMonsterList->stateStep_17b_ == 11)
        defeatedMonsterList->stateStep_17b_++;
    else if (defeatedMonsterList->stateStep_17b_ == 12)
        defeatedMonsterList->stateStep_17b_++;
    else if (defeatedMonsterList->stateStep_17b_ == 13)
    {
        func_020abf60(&defeatedMonsterList->monsterList_a4_);
        func_020abf38(defeatedMonsterList->pMonsterListEntries_dc_);
        func_ov014_02187488(defeatedMonsterList);
        BG0CNTSUB = (BG0CNTSUB & ~3);
        BG1CNTSUB = (BG1CNTSUB & ~3) | 1;
        BG2CNTSUB = (BG2CNTSUB & ~3) | 2;
        BG3CNTSUB = (BG3CNTSUB & ~3) | 3;
        DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | (0x17 << 8);
        ColorEffect_ConfigureAlphaBlend(0x04001050, BLEND_TARGET_BG1, 4, 10, 6);
        MenuLayout_0207f7f0* menuLayout = defeatedMonsterList->pMenuLayout_c0_;
        menuLayout->pBGLayers_2c_ = defeatedMonsterList->pBGLayers_c4_;
        menuLayout->bgLayerCount_38_ = 2;
        SetMenuLayoutWindowArray_0207f7f0(defeatedMonsterList->pMenuLayout_c0_, defeatedMonsterList->pTextWindows_c8_, 4);
        defeatedMonsterList->pMenuLayout_c0_->windowBGIndex_3a_ = 0;
        FilterAndSortMonsterList_020974b0(&defeatedMonsterList->monsterList_a4_, -1, -1, false, 0, &defeatedMonsterList->totalMonsterCount_180_);
        short listItemCount = 0;
        defeatedMonsterList->pFirstListItem_b8_ = FilterAndSortMonsterList_020974b0(&defeatedMonsterList->monsterList_a4_, defeatedMonsterList->family_17d_, -1, (defeatedMonsterList->flags_17e_ & 8) != 0, 0x10, &listItemCount);
        defeatedMonsterList->pPageFirstItem_bc_ = defeatedMonsterList->pFirstListItem_b8_;
        defeatedMonsterList->state_17a_ = 1;
        defeatedMonsterList->stateStep_17b_ = 0;
    }
}

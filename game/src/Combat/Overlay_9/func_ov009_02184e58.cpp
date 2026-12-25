#include <globaldefs.h>
#include <std_library_functions.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "NitroSDK/Graphics.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"
#include "Filesystem/FileIO.h"
#include "Filesystem/GPC.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Graphics/OBJSpriteSet.h"
#include "Graphics/TextureArena.h"
#include "Resource/StringList.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/Brightness.h"

struct Struct_ov003_021594c4 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char screenBlockCount_1d_;
    char unknown_1e_[2];
};

struct Struct_ov009_02184e58 {
    char unknown_0_[0xc];
    void* pIndexBuffer_c_;
};

struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct PacEntry_02020aec;
struct PacEntry_02020cb8_4;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;
struct BGLayer_02020cb8_6;
struct BGLayer_0204af14;
struct Struct_02000c9c_8;

extern "C" int func_0200fb08(Struct_02000c9c_8* arg0);
extern "C" void func_ov023_021da274(void* arg0);
extern "C" void func_ov023_021d9d34(char* arg0);
extern "C" void func_ov023_021d9e60(char* arg0);

static const unsigned char data_ov009_0218a95f[2] = {0, 1};
static const unsigned char data_ov009_0218a95d[2] = {0, 1};
static const signed char data_ov009_0218a961[2] = {2, 1};
static const signed char data_ov009_0218a966[3] = {2, 1, 0};
static const unsigned char data_ov009_0218a963[3] = {1, 2, 3};
static const signed char data_ov009_0218a969[3] = {3, 1, 0};
extern const signed char data_ov009_0218aa54[];
extern char data_ov009_0218aca6[];
extern char data_ov009_0218acab[];

struct Struct_ov009_021842a0_2 {
    SafeAllocator unknown_0_[9];
    char unknown_b4_[0x138 - 0xb4];
    Struct_ov003_021594c4 unknown_138_[6];
    char unknown_1f8_[0xc58 - 0x1f8];
    signed char step_c58_;
    unsigned char unknown_c59_;
    char unknown_c5a_[0xd90 - 0xc5a];
    int unknown_d90_;
    unsigned char loadState_d94_;
    unsigned char isCompanion_d95_;
    char unknown_d96_[0xd9c - 0xd96];
    unsigned int flags_d9c_;
    char unknown_da0_[0xdb6 - 0xda0];
    unsigned char unknown_db6_;
};

#if defined(jpn)
extern const unsigned char data_ov009_0218b93b[];
extern const signed char data_ov009_0218b939[];
extern const unsigned char data_ov009_0218b93d[];
extern const signed char data_ov009_0218b943[];
extern const signed char data_ov009_0218b946[];
extern const signed char data_ov009_0218ba30[];
extern char data_ov009_0218bc20[];

struct Struct_ov009_02184e58_2 {
    SafeAllocator allocators_0_[2];
    char unknown_28_[0xfc - 0x28];
    Struct_ov003_021594c4 bgLayers_fc_[5];
    char unknown_19c_[0xc1c - 0x19c];
    signed char step_c1c_;
    unsigned char unknown_c1d_;
    char unknown_c1e_[0xd54 - 0xc1e];
    int loadTaskId_d54_;
    unsigned char loadState_d58_;
    unsigned char isCompanion_d59_;
    char unknown_d5a_[0xd60 - 0xd5a];
    unsigned int flags_d60_;
    char unknown_d64_[0xd8f - 0xd64];
    unsigned char isMetadataPass_d8f_;
};

// USA: BuildCompanionCreationStepBG_ov009_02184e58
extern "C" ARM void BuildCompanionCreationStepBG_ov009_02184e58(Struct_ov009_02184e58_2* menu)
{
    int firstLayerScreenBlockCount;
    int secondLayerFirstFile;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    if (menu->loadState_d58_ != 2)
        return;

    if (menu->step_c1c_ == 10)
    {
        menu->allocators_0_[0].Reset();
        Struct_ov003_021594c4* mainLayers[] = {&menu->bgLayers_fc_[0], &menu->bgLayers_fc_[1], &menu->bgLayers_fc_[2]};
        for (int i = 0; i < 3; i++)
        {
            Struct_ov003_021594c4* mainLayer = mainLayers[i];
            ((BGLayer*)((BGLayer_02020cb8*)mainLayer))->Reset();
            ((BGLayer*)((unsigned char*)mainLayer))->ConfigureTextMode(0);
            mainLayer->isSubScreen_1c_0_ = 0;
            mainLayer->bgIndex_1c_4_ = data_ov009_0218b93d[i];
            ((BGLayer*)(mainLayer))->SetPriority(data_ov009_0218b946[i]);
            ((BGLayer*)((BGLayer_02020cb8_5*)mainLayer))->SetOffset(0, 0);
            ((BGLayer*)((BGLayer_0204b12c*)mainLayer))->AllocateIndexBuffer((SafeAllocator*)(&menu->allocators_0_[0]));
            if (data_ov009_0218b943[i] > 0)
                ((BGLayer*)((BGLayer_0204af38*)mainLayer))->AllocateSprites((unsigned char)data_ov009_0218b943[i], (SafeAllocator*)(&menu->allocators_0_[0]));
        }
        char mainFileName[4];
        void* mainPac;
        unsigned int mainPacSize;
        backgroundLoader->GetLoadedFileByID(menu->loadTaskId_d54_, &mainPac, &mainPacSize);
        int mainFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)mainPac));
        if (menu->isCompanion_d59_ == 1)
            mainFileCount--;
        for (int i = 0; i < mainFileCount; i++)
        {
            unsigned int mainFileSize;
            void* mainFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)mainPac), i, (const char**)((void**)mainFileName), (unsigned int*)((int*)&mainFileSize));
            if (mainFile != NULL)
            {
                if (i == 2)
                {
                    ((BGLayer*)(&menu->bgLayers_fc_[1]))->ProcessGraphicsFile((const void*)mainFile, (SafeAllocator*)(&menu->allocators_0_[0]), mainFileSize);
                    ((BGLayer*)(&menu->bgLayers_fc_[2]))->ProcessGraphicsFile((const void*)mainFile, (SafeAllocator*)(&menu->allocators_0_[0]), mainFileSize);
                }
                else
                {
                    ((BGLayer*)(&menu->bgLayers_fc_[0]))->ProcessGraphicsFile((const void*)mainFile, (SafeAllocator*)(&menu->allocators_0_[0]), mainFileSize);
                }
            }
        }
        backgroundLoader->RemoveTask(menu->loadTaskId_d54_);
        menu->loadTaskId_d54_ = -1;
        ((BGLayer*)((BGLayer_0204b8d0*)&menu->bgLayers_fc_[0]))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
        ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&menu->bgLayers_fc_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&menu->bgLayers_fc_[2]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[2]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        menu->flags_d60_ &= ~0x80;
        menu->loadState_d58_ = 0;
        return;
    }

    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1500;
    menu->allocators_0_[1].Reset();
    firstLayerScreenBlockCount = 0;
    Struct_ov003_021594c4* subLayers[] = {&menu->bgLayers_fc_[3], &menu->bgLayers_fc_[4]};
    for (int i = 0; i < 2; i++)
    {
        Struct_ov003_021594c4* subLayer = subLayers[i];
        ((BGLayer*)((BGLayer_02020cb8*)subLayer))->Reset();
        ((BGLayer*)((unsigned char*)subLayer))->ConfigureTextMode(0);
        subLayer->isSubScreen_1c_0_ = 1;
        subLayer->bgIndex_1c_4_ = data_ov009_0218b93b[i];
        ((BGLayer*)(subLayer))->SetPriority(data_ov009_0218b939[i]);
        ((BGLayer*)((BGLayer_02020cb8_5*)subLayer))->SetOffset(0, 0);
        ((BGLayer*)((BGLayer_0204b12c*)subLayer))->AllocateIndexBuffer((SafeAllocator*)(&menu->allocators_0_[1]));
        unsigned char screenBlockCount = 0;
        for (int j = 0; data_ov009_0218ba30[j] >= 0; j += 3)
        {
            if (menu->step_c1c_ == data_ov009_0218ba30[j])
            {
                screenBlockCount = data_ov009_0218ba30[j + i + 1];
                if (i == 0)
                    firstLayerScreenBlockCount = screenBlockCount;
                break;
            }
        }
        if (screenBlockCount != 0)
            ((BGLayer*)((BGLayer_0204af38*)subLayer))->AllocateSprites(screenBlockCount, (SafeAllocator*)(&menu->allocators_0_[1]));
    }

    char subFileName[4];
    void* subPac;
    unsigned int subPacSize;
    unsigned int subFileSize;
    backgroundLoader->GetLoadedFileByID(menu->loadTaskId_d54_, &subPac, &subPacSize);
    void* subFile;
    int subFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)subPac));
    if (menu->step_c1c_ == 8)
    {
        if (menu->isMetadataPass_d8f_ != 0)
            menu->isMetadataPass_d8f_ = 0;
        else
            menu->isMetadataPass_d8f_ = 1;
    }
    if (menu->isCompanion_d59_ == 1)
        subFileCount--;
    int nameLayerFileEnd = firstLayerScreenBlockCount * 2 + 1;
    secondLayerFirstFile = firstLayerScreenBlockCount + 1;
    for (int i = 0; i < subFileCount; i++)
    {
        subFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)subPac), i, (const char**)((void**)subFileName), (unsigned int*)((int*)&subFileSize));
        if (subFile == NULL)
            continue;
        if (menu->step_c1c_ == 8)
        {
            Struct_ov003_021594c4* targetLayer = &menu->bgLayers_fc_[4];
            if (i < nameLayerFileEnd)
            {
                if (menu->isCompanion_d59_ == 1)
                {
                    if (i >= secondLayerFirstFile)
                        continue;
                }
                else if (i < secondLayerFirstFile && i != 0)
                {
                    continue;
                }
                targetLayer = &menu->bgLayers_fc_[3];
            }
            if (menu->isMetadataPass_d8f_ != 0)
            {
                ((BGLayer*)(targetLayer))->ProcessGraphicsFileMetadata((const void*)((char*)subFile));
            }
            else
            {
                char fileTag[5] = {};
                memcpy(fileTag, subFile, 4);
                ((BGLayer*)((BGLayer_02020cb8_6*)targetLayer))->StageGraphicsFileBuffer((const void*)((char*)subFile));
                if (memcmp(fileTag, data_ov009_0218bc20, 4) == 0)
                    ((BGLayer*)targetLayer)->ProcessGraphicsFile((const void*)subFile, (SafeAllocator*)(&menu->allocators_0_[1]), subFileSize);
            }
        }
        else if (i < secondLayerFirstFile)
        {
            ((BGLayer*)(&menu->bgLayers_fc_[3]))->ProcessGraphicsFile((const void*)subFile, (SafeAllocator*)(&menu->allocators_0_[1]), subFileSize);
        }
        else
        {
            ((BGLayer*)(&menu->bgLayers_fc_[4]))->ProcessGraphicsFile((const void*)subFile, (SafeAllocator*)(&menu->allocators_0_[1]), subFileSize);
        }
    }

    if (menu->isMetadataPass_d8f_ != 0)
        return;
    backgroundLoader->RemoveTask(menu->loadTaskId_d54_);
    menu->loadTaskId_d54_ = -1;
    int isHeroFirstStep = 0;
    if (menu->isCompanion_d59_ == 0 && menu->step_c1c_ == 1)
        isHeroFirstStep = 1;
    ((BGLayer*)((BGLayer_0204b8d0*)&menu->bgLayers_fc_[3]))->BlitSpriteByIndex(isHeroFirstStep, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
    ((BGLayer*)(&menu->bgLayers_fc_[4]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
    menu->flags_d60_ |= 0x2000;
    if (menu->bgLayers_fc_[4].screenBlockCount_1d_ != 0)
        func_ov023_021da274(menu);
    menu->flags_d60_ &= ~0x2000;
    ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[3]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
    ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_fc_[4]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
    menu->flags_d60_ |= 0x4000;
    func_ov023_021d9d34((char*)menu);
    menu->flags_d60_ &= ~0x4000;
    menu->flags_d60_ |= 0x8000;
    func_ov023_021d9e60((char*)menu);
    menu->flags_d60_ &= ~0x8000;
    menu->flags_d60_ &= ~0x80;
    menu->loadState_d58_ = 0;
    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1700;
}
#else
// USA: BuildCompanionCreationStepBG_ov009_02184e58
extern "C" ARM void BuildCompanionCreationStepBG_ov009_02184e58(Struct_ov009_021842a0_2* menu)
{
    int secondLayerFirstFile;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    int firstLayerScreenBlockCount;
    int lastFileIndex;
    signed char step = menu->step_c58_;
    if (menu->loadState_d94_ != 2)
        return;

    if (step == 10)
    {
        menu->unknown_0_[0].Reset();
        Struct_ov003_021594c4* mainLayers[] = {&menu->unknown_138_[0], &menu->unknown_138_[1], &menu->unknown_138_[2]};
        for (int i = 0; i < 3; i++)
        {
            Struct_ov003_021594c4* mainLayer = mainLayers[i];
            ((BGLayer*)((BGLayer_02020cb8*)mainLayer))->Reset();
            ((BGLayer*)((unsigned char*)mainLayer))->ConfigureTextMode(0);
            mainLayer->isSubScreen_1c_0_ = 0;
            mainLayer->bgIndex_1c_4_ = data_ov009_0218a963[i];
            ((BGLayer*)(mainLayer))->SetPriority(data_ov009_0218a969[i]);
            ((BGLayer*)((BGLayer_02020cb8_5*)mainLayer))->SetOffset(0, 0);
            ((BGLayer*)((BGLayer_0204b12c*)mainLayer))->AllocateIndexBuffer((SafeAllocator*)(&menu->unknown_0_[0]));
            if (data_ov009_0218a966[i] > 0)
                ((BGLayer*)((BGLayer_0204af38*)mainLayer))->AllocateSprites((unsigned char)data_ov009_0218a966[i], (SafeAllocator*)(&menu->unknown_0_[0]));
        }
        char mainFileName[4];
        void* mainPac;
        unsigned int mainPacSize;
        backgroundLoader->GetLoadedFileByID(menu->unknown_d90_, &mainPac, &mainPacSize);
        int mainFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)mainPac));
        if (menu->isCompanion_d95_ == 1)
            mainFileCount--;
        for (int i = 0; i < mainFileCount; i++)
        {
            unsigned int mainFileSize;
            void* mainFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)mainPac), i, (const char**)((void**)mainFileName), (unsigned int*)((int*)&mainFileSize));
            if (mainFile != NULL)
            {
                if (i == 2)
                {
                    ((BGLayer*)(&menu->unknown_138_[1]))->ProcessGraphicsFile((const void*)mainFile, (SafeAllocator*)(&menu->unknown_0_[0]), mainFileSize);
                    ((BGLayer*)(&menu->unknown_138_[2]))->ProcessGraphicsFile((const void*)mainFile, (SafeAllocator*)(&menu->unknown_0_[0]), mainFileSize);
                }
                else
                {
                    ((BGLayer*)(&menu->unknown_138_[0]))->ProcessGraphicsFile((const void*)mainFile, (SafeAllocator*)(&menu->unknown_0_[0]), mainFileSize);
                }
            }
        }
        backgroundLoader->RemoveTask(menu->unknown_d90_);
        menu->unknown_d90_ = -1;
        ((BGLayer*)((BGLayer_0204b8d0*)&menu->unknown_138_[0]))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
        ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&menu->unknown_138_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        ((BGLayer*)(&menu->unknown_138_[2]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
        ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[2]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
        menu->flags_d9c_ &= ~0x80;
        menu->loadState_d94_ = 0;
        return;
    }

    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1500;
    menu->unknown_0_[1].Reset();
    firstLayerScreenBlockCount = 0;
    Struct_ov003_021594c4* subLayers[] = {&menu->unknown_138_[3], &menu->unknown_138_[4]};
    for (int i = 0; i < 2; i++)
    {
        Struct_ov003_021594c4* subLayer = subLayers[i];
        ((BGLayer*)((BGLayer_02020cb8*)subLayer))->Reset();
        ((BGLayer*)((unsigned char*)subLayer))->ConfigureTextMode(0);
        subLayer->isSubScreen_1c_0_ = 1;
        subLayer->bgIndex_1c_4_ = data_ov009_0218a95f[i];
        ((BGLayer*)(subLayer))->SetPriority(data_ov009_0218a961[i]);
        ((BGLayer*)((BGLayer_02020cb8_5*)subLayer))->SetOffset(0, 0);
        ((BGLayer*)((BGLayer_0204b12c*)subLayer))->AllocateIndexBuffer((SafeAllocator*)(&menu->unknown_0_[1]));
        unsigned char screenBlockCount = 0;
        for (int j = 0; data_ov009_0218aa54[j] >= 0; j += 3)
        {
            if (step == data_ov009_0218aa54[j])
            {
                screenBlockCount = data_ov009_0218aa54[j + i + 1];
                if (i == 0)
                    firstLayerScreenBlockCount = screenBlockCount;
                break;
            }
        }
        if (screenBlockCount != 0)
            ((BGLayer*)((BGLayer_0204af38*)subLayer))->AllocateSprites(screenBlockCount, (SafeAllocator*)(&menu->unknown_0_[1]));
    }

    char subFileName[4];
    void* subPac;
    unsigned int subPacSize;
    unsigned int subFileSize;
    backgroundLoader->GetLoadedFileByID(menu->unknown_d90_, &subPac, &subPacSize);
    int subFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)subPac));
    if (step == 8)
        menu->unknown_db6_ = menu->unknown_db6_ == 0 ? 1 : 0;
    unsigned char paletteFileCount = 0;
    lastFileIndex = subFileCount - 1;
    secondLayerFirstFile = firstLayerScreenBlockCount + 1;
    void* subFile;
    for (int i = 0; i < subFileCount; i++)
    {
        subFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)subPac), i, (const char**)((void**)subFileName), (unsigned int*)((int*)&subFileSize));
        if (subFile == NULL)
            continue;
        char fileTag[5] = {};
        memcpy(fileTag, subFile, 4);
        if (memcmp(fileTag, data_ov009_0218aca6, 4) == 0 && data_ov009_0218a95d[paletteFileCount++] == menu->isCompanion_d95_)
            continue;
        if (step == 8)
        {
            Struct_ov003_021594c4* targetLayer = &menu->unknown_138_[4];
            if (i < firstLayerScreenBlockCount)
                targetLayer = &menu->unknown_138_[3];
            if (i == lastFileIndex)
                targetLayer = &menu->unknown_138_[3];
            if (menu->unknown_db6_ != 0)
            {
                if (i != lastFileIndex)
                    ((BGLayer*)(targetLayer))->ProcessGraphicsFileMetadata((const void*)((char*)subFile));
            }
            else
            {
                if (i != lastFileIndex)
                    ((BGLayer*)((BGLayer_02020cb8_6*)targetLayer))->StageGraphicsFileBuffer((const void*)((char*)subFile));
                if (memcmp(fileTag, data_ov009_0218acab, 4) == 0)
                    ((BGLayer*)targetLayer)->ProcessGraphicsFile((const void*)subFile, (SafeAllocator*)(&menu->unknown_0_[1]), subFileSize);
            }
        }
        else if (i < secondLayerFirstFile)
        {
            ((BGLayer*)(&menu->unknown_138_[3]))->ProcessGraphicsFile((const void*)subFile, (SafeAllocator*)(&menu->unknown_0_[1]), subFileSize);
        }
        else
        {
            ((BGLayer*)(&menu->unknown_138_[4]))->ProcessGraphicsFile((const void*)subFile, (SafeAllocator*)(&menu->unknown_0_[1]), subFileSize);
        }
    }

    if (menu->unknown_db6_ != 0)
        return;
    backgroundLoader->RemoveTask(menu->unknown_d90_);
    menu->unknown_d90_ = -1;
    int isHeroFirstStep = 0;
    if (menu->isCompanion_d95_ == 0 && step == 1)
        isHeroFirstStep = 1;
    if (step == 8 && menu->isCompanion_d95_ == 1)
    {
        void* sourceScreenBlock = ((void*)((BGLayer*)((BGLayer_0204af14*)&menu->unknown_138_[3]))->GetSprite(4));
        for (int i = 0; i < 4; i++)
        {
            Struct_ov009_02184e58* screenBlock = (Struct_ov009_02184e58*)((void*)((BGLayer*)((BGLayer_0204af14*)&menu->unknown_138_[3]))->GetSprite((unsigned char)i));
            Struct_ov003_021594c4 blitLayer;
            ((BGLayer*)((BGLayer_02020cb8*)&blitLayer))->Reset();
            ((BGLayer*)(&blitLayer))->BlitSpriteToBuffer((unsigned short*)(screenBlock->pIndexBuffer_c_), (const BGLayer::Sprite*)(sourceScreenBlock), 0, 0, 0x13, 0x11, 4, 2, 1);
        }
    }
    ((BGLayer*)((BGLayer_0204b8d0*)&menu->unknown_138_[3]))->BlitSpriteByIndex(isHeroFirstStep, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
    if (menu->unknown_138_[3].screenBlockCount_1d_ == 5)
    {
        int language = func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance());
        int languageBlockIndex = 0;
        switch (language)
        {
        case 2:
            languageBlockIndex = 1;
            break;
        case 4:
            languageBlockIndex = 2;
            break;
        case 3:
            languageBlockIndex = 3;
            break;
        case 5:
            languageBlockIndex = 4;
            break;
        }
        if (languageBlockIndex != 0)
            ((BGLayer*)((BGLayer_0204b8d0*)&menu->unknown_138_[3]))->BlitSpriteByIndex(languageBlockIndex, 0, 0, 1, 1, 0xd, 3, 0xffff);
    }
    ((BGLayer*)(&menu->unknown_138_[4]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
    menu->flags_d9c_ |= 0x2000;
    if (menu->unknown_138_[4].screenBlockCount_1d_ != 0)
        func_ov023_021da274(menu);
    menu->flags_d9c_ &= ~0x2000;
    ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[3]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
    ((BGLayer*)((BGLayer_02020cb8_2*)&menu->unknown_138_[4]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
    menu->flags_d9c_ |= 0x4000;
    func_ov023_021d9d34((char*)menu);
    menu->flags_d9c_ &= ~0x4000;
    menu->flags_d9c_ |= 0x8000;
    func_ov023_021d9e60((char*)menu);
    menu->flags_d9c_ &= ~0x8000;
    menu->flags_d9c_ &= ~0x80;
    menu->loadState_d94_ = 0;
    DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1700;
}
#endif

struct CompanionCreationMenu_ov009_021855dc {
#if defined(jpn)
    char unknown1_0_[0xc1c];
#else
    char unknown_0_[0xc58];
#endif
    signed char step_c58_;
    unsigned char subStep_c59_;
    char unknown_c5a_[0xd9c - 0xc5a];
    unsigned int flags_d9c_;
    signed char furthestSteps_da0_[2];
    unsigned char unknown_da2_;
    unsigned char gender_da3_;
};

// USA: SetCompanionCreationStep_ov009_021855dc
#if defined(jpn)
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step) {
#else
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step) {
#endif
    CompanionCreationMenu_ov009_021855dc* companionCreationMenu = (CompanionCreationMenu_ov009_021855dc*)menu;
    signed char stepByte = (signed char)step;
    companionCreationMenu->step_c58_ = stepByte;
    companionCreationMenu->subStep_c59_ = 0;
    int gender = companionCreationMenu->gender_da3_;
    if (companionCreationMenu->furthestSteps_da0_[gender] < step)
        companionCreationMenu->furthestSteps_da0_[gender] = stepByte;
    companionCreationMenu->flags_d9c_ |= 0x1100;
    if (step != 9 && step != 11 && step != 12)
        companionCreationMenu->flags_d9c_ |= 0x80;
}

extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

struct Struct_ov006_02158478 {
    char unknown_0_[4];
    Struct_ov003_021594c4* pBGLayer_4_;
    char unknown_8_[0xe0 - 8];
};

struct Struct_ov009_02185634_3 {
    char unknown_0_[0x98];
    Struct_ov003_021594c4* pBGLayers_98_;
    char unknown_9c_[0xb2 - 0x9c];
    unsigned char bgLayerCount_b2_;
    char unknown_b3_[0xbc - 0xb3];
};

struct Struct_ov008_02184a4c_8 { char unknown_0_[0x28]; };

#if defined(jpn)
struct Struct_ov009_02185634_4 { signed char unknown_0_[10]; };
#endif
struct Struct_ov009_02185634_5 {
    char unknown_0_[0x3c];
    void* pSpriteList_3c_;
    Struct_ov008_02184a4c_8* pMetatiles_40_;
    char unknown_44_[0x4c - 0x44];
    short metatileCount_4c_;
    char unknown_4e_[2];
    unsigned char isSubScreen_50_;
#if defined(jpn)
    void inline_ov009_02185634(unsigned char arg0) { isSubScreen_50_ = arg0; }
    void inline_ov009_02185634_2(Struct_ov008_02184a4c_8* arg0, short arg1)
    {
        pMetatiles_40_ = arg0;
        metatileCount_4c_ = arg1;
    }
#endif
};

struct Struct_ov009_02185634 {
    short unknown_0_;
    short unknown_2_;
    short unknown_4_;
    short unknown_6_;
    short unknown_8_;
    short unknown_a_;
    short unknown_c_;
    short weaponItemId_e_;
    short unknown_10_;
    short unknown_12_;
    unsigned char gender_14_0_ : 1;
    unsigned char skinColor_14_1_ : 3;
    unsigned char eyeColor_14_4_ : 4;
    unsigned char hairColor_15_0_ : 4;
    unsigned char unknown_15_4_ : 4;
    short unknown_16_;
    short widthScale_18_;
    short heightScale_1a_;
};

struct Struct_ov008_02187f6c_3 {
    char unknown_0_[0x488];
    Struct_ov009_02185634 appearance_488_;
    char unknown_4a4_[0x568 - 0x4a4];
    short objectIndex_568_;
};

struct Struct_ov009_0218aa40 { short itemIds_0_[10]; };
struct Struct_ov003_02154af4_3 {
    char unknown_0_[0x800];
    char unknown_800_[0xc58 - 0x924];
};

struct Struct_ov009_02185634_2 {
    char unknown_0_[4];
    void* pKeyList_4_;
};

struct Struct_ov009_02185634_6 {
#if defined(jpn)
    SafeAllocator allocators_0_[8];
    SafeAllocator* pModelAllocator_b4_;
    char unknown_a4_[0xa8 - 0xa4];
    char itemTable_c8_[0xc0 - 0xa8];
    char stringList_e0_[0xd8 - 0xc0];
    int unknown_d8_;
    char unknown_dc_[0xee - 0xdc];
    short unknown_ee_;
    char unknown_f0_[0xf8 - 0xf0];
    SafeAllocator* unknown_f8_;
#else
    SafeAllocator allocators_0_[9];
    SafeAllocator* pModelAllocator_b4_;
    char unknown_b8_[0xc0 - 0xb8];
    Struct_ov009_02185634_2* pKeyboard_c0_;
    void* pKeyList_c4_;
    char itemTable_c8_[0xe0 - 0xc8];
    char stringList_e0_[0xf8 - 0xe0];
    int pTextBuffer_f8_;
    char unknown_fc_[0x138 - 0xfc];
#endif
    Struct_ov003_021594c4 bgLayers_138_[6];
    Struct_ov009_02185634_3 mainWindowManager_1f8_;
    Struct_ov009_02185634_3 subWindowManager_2b4_;
    Struct_ov006_02158478 mainTextWindows_370_[1];
    Struct_ov006_02158478 subTextWindows_450_[4];
    void* pMainCharacterData_7d0_;
    void* pSubCharacterData_7d4_;
    Struct_ov009_02185634_5* pMainSpriteSet_7d8_;
    Struct_ov008_02184a4c_8* pMainMetatiles_7dc_;
    void* pMainSpriteList_7e0_;
    Struct_ov009_02185634_5* pSubSpriteSet_7e4_;
    Struct_ov008_02184a4c_8* pSubMetatiles_7e8_;
    void* pSubSpriteList_7ec_;
    void* pModels_7f0_[2];
    void* pShownModel_7f8_;
    void* pNextModel_7fc_;
    char unknown1_800_[0x808 - 0x800];
    char textureArena_808_[0x878 - 0x808];
    char unknown_878_[0x924 - 0x878];
    char unknown_800_[0xc58 - 0x924];
    signed char step_c58_;
    unsigned char subStep_c59_;
    char unknown_c5a_[0xc68 - 0xc5a];
    char textureArena_c68_[0xd88 - 0xc68];
    Struct_ov008_02187f6c_3* pMemberData_d88_;
    char unknown_d8c_[0xd90 - 0xd8c];
    int loadTaskId_d90_;
    unsigned char unknown_d94_;
    unsigned char isCompanion_d95_;
    char unknown_d96_[0xd9c - 0xd96];
    unsigned int flags_d9c_;
    char unknown_da0_[0xda2 - 0xda0];
    unsigned char vocation_da2_;
    unsigned char gender_da3_;
    unsigned char bodyTypes_da4_[2];
    unsigned char faces_da6_[2];
    unsigned char eyeColors_da8_[2];
    unsigned char skinColors_daa_[2];
    unsigned char hairstyles_dac_[2];
    unsigned char hairColors_dae_[2];
#if defined(jpn)
    char unknown_d74_[0xb];
    char unknown_d7f_[0xb];
    char unknown_d8a_;
    char unknown_d8b_;
#endif
};

struct BGLayer_02020cb8;
struct BGLayer_02020cb8_5;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct PacEntry_02020aec;
struct PacEntry_02020cb8_4;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
struct TextWindowManager_0205cf78;
struct TextWindow_0205cf78_2;
struct TextWindowManager_0205d81c;
struct Struct_0201099c_3;
struct TextureVRAMArea_0203d028;

struct GameResources;
extern "C" GameResources* GetResources_0200fb8c(int* gameState);
extern "C" char* GetMessageWindow_020421a0();
extern "C" void func_020de848(void* arg0);
extern "C" void LoadItemTableByIds_020de9a4(void* itemTable, SafeAllocator* allocator, void* fileData, unsigned int fileSize, const void* itemIds, int itemIdCount);
extern "C" void InitCharacterModel_ov023_021e4e8c(void* characterModel);
extern "C" void CreateCharacterModelAllocators_ov023_021e4f64(void* characterModel, SafeAllocator* allocator);
extern "C" void InitCharacterModelTextureArenas_ov023_021e4fd8(void* model);
extern "C" void SetCharacterModelItemTable_ov023_021e6198(void* model, int itemTable);
extern "C" void InitFollowCamera_020a2010(void* storage);
struct Camera_0202e5c0;
extern "C" void SetCameraEye_0202e5c0(Camera_0202e5c0* camera, int x, int y, int z);
extern "C" void SetCameraTarget_0202e5c8(unsigned char* camera, int x, int y, int z);
extern "C" void UpdateCamera_0202e0a4(void* camera);
extern "C" void DisableCameraFollow_020a27a0(void* camera);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern "C" void func_ov009_02188bf8(unsigned char* arg0, int arg1, short* arg2, short* arg3);
extern "C" int func_ov009_02188b14(void* arg0, int arg1, int arg2);
extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);
extern "C" void func_ov023_021e5e68(void* arg0, short arg1, short arg2);
extern "C" void func_ov023_021e6150(void* arg0, unsigned char arg1);
extern "C" void func_ov023_021da274(void* arg0);
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8* window, SafeAllocator* allocator, int characterData, unsigned int screenDataSize);
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78* windowManager, TextWindow_0205cf78_2* textWindows, unsigned char textWindowCapacity);
struct Sprite_02043368_2;
struct SpriteAnimationList_02043368;
extern "C" void LoadKeyList_ov003_0215e6f8(void* keyList, SafeAllocator* allocator, void* scriptData, unsigned int scriptSize);
extern "C" void func_ov003_0215f41c(Struct_ov009_02185634_2* arg0, const char* arg1);
extern "C" unsigned char* func_ov003_0215f4fc(Struct_ov009_02185634_2* arg0, const char* arg1);
extern "C" void SetCharacterModelFacing_ov023_021e60e0(void* characterModel, unsigned int angle);
extern "C" void StartCharacterModelLoad_ov023_021e5974(void* characterModel, Struct_ov008_02187f6c_3* memberData, short memberIndex, int arg3, int isReloadForced);
extern "C" void func_ov023_021d99a4(void* arg0);
extern "C" void func_ov023_021d9c7c(void* arg0);
extern "C" void func_ov023_021d9da4(void* arg0);
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c* windowManager, int windowId, int palette);
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);

#if defined(jpn)
#define data_ov009_0218acb0 data_ov009_0218bc25
#define data_ov009_0218ab48 data_ov009_0218bab0
#define data_ov009_0218acd9 data_ov009_0218bc3e
#define data_ov009_0218a9bc data_ov009_0218b998
#define data_ov009_0218aa40 data_ov009_0218ba1c
#define data_ov009_0218a96c data_ov009_0218b978
#define data_ov009_0218a994 data_ov009_0218b95c
#define data_ov009_0218a998 data_ov009_0218b968
#define data_ov009_0218a99c data_ov009_0218b952
#define data_ov009_0218a9a4 data_ov009_0218b990
#endif

extern const char data_ov009_0218acb0[];
extern const char data_ov009_0218acc9[];
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern const char data_ov009_0218ab48[];

extern const char data_ov009_0218acd9[];
extern signed char data_ov009_0218a9bc[10];
extern const Struct_ov009_0218aa40 data_ov009_0218aa40;
extern const unsigned char data_ov009_0218a96c[];
extern const unsigned char data_ov009_0218a994[];
extern const signed char data_ov009_0218a998[];
extern const signed char data_ov009_0218a99c[];
extern const unsigned short data_ov009_0218a9a4[];
extern const char data_ov009_0218acf4[];
extern const char data_ov009_0218ad0d[];
extern const char data_ov009_0218ad26[];
extern const char data_ov009_0218ad28[];

#if defined(jpn)
extern "C" void func_020e0484(void* arg0, SafeAllocator* arg1, const char* arg2, const void* arg3, int arg4, int arg5);
extern "C" void func_ov009_02185888(void* arg0);
extern "C" void func_ov009_02185850(void* arg0);
extern "C" int func_ov009_02185c58(void* arg0);
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
#define MODEL0 menu->pModels_7f0_[0]
#define MODEL1 menu->pModels_7f0_[1]
#define TABLE_A menu->pMainSpriteSet_7d8_
#define TABLE_B menu->pSubSpriteSet_7e4_
#else
#define MODEL0 shownModel
#define MODEL1 nextModel
#define TABLE_A mainSpriteSet
#define TABLE_B subSpriteSet
#endif

enum Enum_ov009_02185634 { Enum_ov009_02185634_3072 = 0xc00 };
enum Enum_ov009_02185634_B { Enum_ov009_02185634_B_48 = 0x30 };

// USA: LoadCompanionCreation_ov009_02185634
extern "C" ARM void LoadCompanionCreation_ov009_02185634(Struct_ov009_02185634_6* menu)
{
    unsigned int headerLength;
    GameState* gameState = GameState::GetInstance();
    GetResources_0200fb8c((int*)gameState);
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    unsigned char subStep = menu->subStep_c59_;
    if (subStep == 0)
    {
#if defined(jpn)
        menu->allocators_0_[1].Reset();
        void* var4 = menu->allocators_0_[1].Allocate(0x1800);
        unsigned int var5;
        LoadFileIntoMemory(data_ov009_0218acb0, var4, &var5);
        menu->allocators_0_[5].Reset();
        ((StringList*)(menu->stringList_e0_))->LoadFromMemory((SafeAllocator*)(&menu->allocators_0_[5]), (const void*)(var4), var5);
        menu->unknown_d8_ = *(int*)(GetMessageWindow_020421a0() + 0x28);
        func_020de848(menu->itemTable_c8_);
        func_020e0484(menu->itemTable_c8_, &menu->allocators_0_[4], gItemDataPath_020f2a38, data_ov009_0218ab48, 0x29, 1);
#else
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
        unsigned int stringFileSize;
        void* stringFile = ExtractFileFromGP2((const char*)(data_ov009_0218acb0), (const char*)(data_ov009_0218acc9), (unsigned int*)(&stringFileSize));
        menu->allocators_0_[5].Reset();
        ((StringList*)(menu->stringList_e0_))->LoadFromMemory((SafeAllocator*)(&menu->allocators_0_[5]), (const void*)(stringFile), stringFileSize);
        BackgroundLoader::RemoveLockGlobal();
        menu->pTextBuffer_f8_ = *(int*)(GetMessageWindow_020421a0() + 0x5c);
        func_020de848(menu->itemTable_c8_);
        BackgroundLoader::AddLockGlobal();
        unsigned int fileSize;
        void* fileData = ExtractFileFromGP2((const char*)(gItemDataPath_020f2a38), (const char*)(data_020f2a30), (unsigned int*)(&fileSize));
        if (fileData != NULL)
            LoadItemTableByIds_020de9a4(menu->itemTable_c8_, &menu->allocators_0_[4], fileData, fileSize, data_ov009_0218ab48, 0x29);
        BackgroundLoader::RemoveLockGlobal();
#endif

        menu->pModels_7f0_[0] = menu->allocators_0_[3].Allocate(0xc20);
#if !defined(jpn)
        void* shownModel = menu->pModels_7f0_[0];
#endif
        InitCharacterModel_ov023_021e4e8c(MODEL0);
        CreateCharacterModelAllocators_ov023_021e4f64(MODEL0, &menu->allocators_0_[3]);
        InitCharacterModelTextureArenas_ov023_021e4fd8(MODEL0);
        SetCharacterModelItemTable_ov023_021e6198(MODEL0, (int)menu->itemTable_c8_);
        menu->pModels_7f0_[1] = menu->allocators_0_[3].Allocate(0xc20);
#if !defined(jpn)
        void* nextModel = menu->pModels_7f0_[1];
#endif
        InitCharacterModel_ov023_021e4e8c(MODEL1);
        CreateCharacterModelAllocators_ov023_021e4f64(MODEL1, &menu->allocators_0_[3]);
        InitCharacterModelTextureArenas_ov023_021e4fd8(MODEL1);
        SetCharacterModelItemTable_ov023_021e6198(MODEL1, (int)menu->itemTable_c8_);

        if (menu->isCompanion_d95_ == 0)
        {
#if defined(jpn)
            Enum_ov009_02185634 imageSpace = Enum_ov009_02185634_3072;
            Enum_ov009_02185634_B paletteSpace = Enum_ov009_02185634_B_48;
#endif
            BackgroundLoader::AddLockGlobal();
            BackgroundLoader::FreeAllocationsGlobal();
            GPCReadPair gpcReadPair;
            GPCReadPair* pair = &gpcReadPair;
            unsigned int decompressedLength = 0;
            unsigned char* outputBuffer = g_fileScratchSpace;
            int outputCapacity = 0x30000;
            ZeroInitGPCPointer(&pair->pGPCFile);
            pair->ZeroInitializeMachine();
            if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReadPair.pGPCFile, &gpcReadPair.machine, data_ov009_0218acd9, outputBuffer, &decompressedLength, outputCapacity, false, 0))
            {
                headerLength = decompressedLength;
                outputCapacity -= headerLength;
#if !defined(jpn)
                Enum_ov009_02185634 imageSpace = Enum_ov009_02185634_3072;
                Enum_ov009_02185634_B paletteSpace = Enum_ov009_02185634_B_48;
#endif
                if (DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer + headerLength, &decompressedLength, outputCapacity, ((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(0x7d0)))
                {
                    ((TextureArena*)(menu->textureArena_808_))->Initialize(imageSpace, paletteSpace);
                    ((TextureArena*)((TextureVRAMArea_0203d028*)menu->textureArena_808_))->Reset();
                    ((TextureArena*)(menu->textureArena_808_))->Restore();
                    ((Object3D*)menu->unknown_878_)->SetModelFromFileCopy(menu->pModelAllocator_b4_, outputBuffer + headerLength, decompressedLength,
                                                       Model3D::TextureStagingMode_Normal);
                    ((TextureArena*)(menu->textureArena_808_))->Save();
                }
            }
            BackgroundLoader::RemoveLockGlobal();
            ((TextureArena*)(menu->textureArena_c68_))->Initialize(0x1a00, 0x20);
            gpcReadPair.Reset();
            ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
        }

#if defined(jpn)
        Struct_ov009_02185634_6* menuForCamera = menu;
#else
        Struct_ov003_02154af4_3* menuForCamera = (Struct_ov003_02154af4_3*)((char*)menu + 0x124);
#endif
        InitFollowCamera_020a2010(menuForCamera->unknown_800_);
        SetCameraEye_0202e5c0((Camera_0202e5c0*)menuForCamera->unknown_800_, 0xd000, 0xf800, 0x42ccc);
        SetCameraTarget_0202e5c8((unsigned char*)menuForCamera->unknown_800_, 0xd000, 0xf800, 0);
        UpdateCamera_0202e0a4(menuForCamera->unknown_800_);
        DisableCameraFollow_020a27a0(menuForCamera->unknown_800_);
        SetCamera_020100c4(gameState, (int)menuForCamera->unknown_800_);

        menu->gender_da3_ = 0;
        menu->bodyTypes_da4_[0] = 2;
        menu->bodyTypes_da4_[1] = 2;
        menu->faces_da6_[0] = 0;
        menu->faces_da6_[1] = 0;
        menu->eyeColors_da8_[0] = 0;
        menu->eyeColors_da8_[1] = 5;
        menu->skinColors_daa_[0] = 3;
        menu->skinColors_daa_[1] = 3;
        menu->hairstyles_dac_[0] = 0;
        menu->hairstyles_dac_[1] = 0;
        menu->hairColors_dae_[0] = 0;
        menu->hairColors_dae_[1] = 3;
        if (menu->isCompanion_d95_ == 1)
        {
            menu->faces_da6_[0] = 1;
            menu->faces_da6_[1] = 1;
            menu->hairstyles_dac_[1] = 1;
            menu->eyeColors_da8_[1] = 0;
            menu->hairColors_dae_[1] = 0;
        }
#if defined(jpn)
        memcpy(menu->unknown_d74_, ((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(0x4272), 0xb);
        menu->unknown_d8a_ = 0;
        memcpy(menu->unknown_d7f_, ((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(0x4272), 0xb);
        menu->unknown_d8b_ = 0;
#endif

        Struct_ov009_0218aa40 equippedItems;
        Struct_ov003_021594c4* layers[4];
        Struct_ov009_02185634* appearance = &menu->pMemberData_d88_->appearance_488_;
        appearance->gender_14_0_ = menu->gender_da3_;
        appearance->skinColor_14_1_ = menu->skinColors_daa_[menu->gender_da3_];
        int eyeColor = menu->eyeColors_da8_[menu->gender_da3_];
        {
#if defined(jpn)
            Struct_ov009_02185634_4 var24 = *(Struct_ov009_02185634_4*)data_ov009_0218a9bc;
#else
            signed char var25[10];
            int i;
            unsigned char* destination;
            unsigned char* source = (unsigned char*)data_ov009_0218a9bc;
            destination = (unsigned char*)var25;
            i = 10;
            do {
                unsigned char value = *source;
                source++;
                *destination = value;
                destination++;
            } while (--i);
#endif
        }
        appearance->eyeColor_14_4_ = eyeColor;
        {
            signed char var30[10];
            int i;
            unsigned char* destination;
            unsigned char* source;
            int hairColor = menu->hairColors_dae_[menu->gender_da3_];
            source = (unsigned char*)data_ov009_0218a9bc;
            destination = (unsigned char*)var30;
            i = 10;
            do {
                unsigned char value = *source;
                source++;
                *destination = value;
                destination++;
            } while (--i);
            appearance->hairColor_15_0_ = hairColor;
        }
        func_ov009_02188bf8((unsigned char*)menu, menu->bodyTypes_da4_[menu->gender_da3_], &appearance->widthScale_18_, &appearance->heightScale_1a_);
        short faceItemId = func_ov009_02188b14(menu, 5, menu->faces_da6_[menu->gender_da3_]) + 0x233c;
        short hairstyleItemId = func_ov009_02188b14(menu, 3, menu->hairstyles_dac_[menu->gender_da3_]) + 0x2328;
        equippedItems = data_ov009_0218aa40;
        equippedItems.itemIds_0_[2] = faceItemId;
        equippedItems.itemIds_0_[3] = hairstyleItemId;
        memcpy(appearance, &equippedItems, 0x14);
        appearance->unknown_16_ = -1;
        func_ov023_021e5e68(MODEL0, appearance->widthScale_18_, appearance->heightScale_1a_);
        func_ov023_021e5e68(MODEL1, appearance->widthScale_18_, appearance->heightScale_1a_);

        if (menu->vocation_da2_ != 0)
        {
            func_ov023_021e6150(MODEL0, 1);
            func_ov023_021e6150(MODEL1, 1);
            switch (menu->vocation_da2_)
            {
            case 1:
            case 7:
            case 8:
                appearance->weaponItemId_e_ = 0x4e24;
                break;
            case 2:
            case 9:
                appearance->weaponItemId_e_ = 0x5014;
                break;
            case 3:
            case 10:
                appearance->weaponItemId_e_ = 0x4fb3;
                break;
            case 4:
                appearance->weaponItemId_e_ = 0x5078;
                break;
            case 6:
            case 11:
                appearance->weaponItemId_e_ = 0x4e84;
                break;
            case 5:
                appearance->weaponItemId_e_ = 0x4a6a;
                break;
            case 12:
                appearance->weaponItemId_e_ = 0x50dc;
                break;
            }
            appearance->unknown_0_ = 0x32cd;
            appearance->unknown_16_ = 0x36b5;
            appearance->unknown_2_ = 0x3f55;
            appearance->unknown_a_ = 0x43fe;
        }
        if (menu->isCompanion_d95_ == 0)
        {
            appearance->unknown_0_ = 0x32cf;
            appearance->unknown_16_ = 0x36b7;
            appearance->unknown_2_ = 0x3f57;
            appearance->unknown_a_ = 0x42e0;
        }

        layers[0] = &menu->bgLayers_138_[0];
        layers[1] = &menu->bgLayers_138_[1];
        layers[2] = &menu->bgLayers_138_[2];
        layers[3] = &menu->bgLayers_138_[5];
        for (int i = 0; i < 4; i++)
        {
            Struct_ov003_021594c4* layer = layers[i];
            SafeAllocator* allocator = &menu->allocators_0_[0];
            if (i == 3)
                allocator = &menu->allocators_0_[2];
            ((BGLayer*)((BGLayer_02020cb8*)layer))->Reset();
            ((BGLayer*)((unsigned char*)layer))->ConfigureTextMode(0);
            unsigned char isSubScreen = data_ov009_0218a96c[i];
            layer->isSubScreen_1c_0_ = isSubScreen;
            layer->bgIndex_1c_4_ = data_ov009_0218a994[i];
            ((BGLayer*)(layer))->SetPriority(data_ov009_0218a998[i]);
            ((BGLayer*)((BGLayer_02020cb8_5*)layer))->SetOffset(0, 0);
            ((BGLayer*)((BGLayer_0204b12c*)layer))->AllocateIndexBuffer((SafeAllocator*)(allocator));
            if (data_ov009_0218a99c[i] > 0)
                ((BGLayer*)((BGLayer_0204af38*)layer))->AllocateSprites((unsigned char)data_ov009_0218a99c[i], (SafeAllocator*)(allocator));
        }

#if defined(jpn)
        menu->loadTaskId_d90_ = loader->QueueLoadFile(((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(menu->step_c58_), NULL);
#else
        signed char step = menu->step_c58_;
        const char* bgPacName = ((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString((short)(step + 0x32));
        menu->loadTaskId_d90_ = loader->QueueLoadFileInGP2(((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(step),
                                                 bgPacName, NULL);
#endif
        menu->subStep_c59_++;
    }
    else if (subStep == 1)
    {
        if (loader->GetTaskStatus(menu->loadTaskId_d90_) != 0)
        {
            char bgFileName[4];
            void* bgPac;
            unsigned int bgPacLength;
            int bgFileLength;
            loader->GetLoadedFileByID(menu->loadTaskId_d90_, &bgPac, &bgPacLength);
            int bgFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)bgPac));
            if (menu->isCompanion_d95_ == 1)
                bgFileCount--;
            for (int i = 0; i < bgFileCount; i++)
            {
                void* bgFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)bgPac), i, (const char**)((void**)bgFileName), (unsigned int*)(&bgFileLength));
                if (bgFile != NULL)
                {
                    if (i == 0)
                    {
                        ((BGLayer*)(&menu->bgLayers_138_[2]))->ProcessGraphicsFile((const void*)bgFile, (SafeAllocator*)(&menu->allocators_0_[0]), bgFileLength);
                        ((BGLayer*)(&menu->bgLayers_138_[5]))->ProcessGraphicsFile((const void*)bgFile, (SafeAllocator*)(&menu->allocators_0_[2]), bgFileLength);
                    }
                    else if (i <= 3)
                    {
                        ((BGLayer*)(&menu->bgLayers_138_[0]))->ProcessGraphicsFile((const void*)bgFile, (SafeAllocator*)(&menu->allocators_0_[0]), bgFileLength);
                    }
                    else
                    {
                        ((BGLayer*)(&menu->bgLayers_138_[1]))->ProcessGraphicsFile((const void*)bgFile, (SafeAllocator*)(&menu->allocators_0_[0]), bgFileLength);
                    }
                }
            }
            loader->RemoveTask(menu->loadTaskId_d90_);
            menu->loadTaskId_d90_ = -1;
            int isHero = 1;
            if (menu->isCompanion_d95_ == 1)
                isHero = 0;
            ((BGLayer*)((BGLayer_0204b8d0*)&menu->bgLayers_138_[0]))->BlitSpriteByIndex(isHero, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_138_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&menu->bgLayers_138_[1]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_138_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&menu->bgLayers_138_[2]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_138_[2]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&menu->bgLayers_138_[5]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_138_[5]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            menu->flags_d9c_ |= 0x1000;
            func_ov023_021da274(menu);
            ((BGLayer*)((BGLayer_02020cb8_2*)&menu->bgLayers_138_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            menu->flags_d9c_ &= ~0x1000;

            menu->pMainCharacterData_7d0_ = menu->allocators_0_[0].Allocate(0x1000);
            Struct_ov006_02158478* window;
            unsigned int screenDataSize = 0x200;
            for (int i = 0; i < 1; i++)
            {
                window = &menu->mainTextWindows_370_[i];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)window, &menu->allocators_0_[0], (int)menu->pMainCharacterData_7d0_, screenDataSize);
                window->pBGLayer_4_ = &menu->bgLayers_138_[2];
            }
            menu->mainWindowManager_1f8_.pBGLayers_98_ = &menu->bgLayers_138_[2];
            menu->mainWindowManager_1f8_.bgLayerCount_b2_ = 1;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)&menu->mainWindowManager_1f8_, (TextWindow_0205cf78_2*)menu->mainTextWindows_370_, 1);

            menu->pSubCharacterData_7d4_ = menu->allocators_0_[2].Allocate(0x400);
            for (int i = 0; i < 4; i++)
            {
                window = &menu->subTextWindows_450_[i];
                SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)window, &menu->allocators_0_[2], (int)menu->pSubCharacterData_7d4_,
                                       data_ov009_0218a9a4[i]);
                window->pBGLayer_4_ = &menu->bgLayers_138_[5];
            }
            menu->subWindowManager_2b4_.pBGLayers_98_ = &menu->bgLayers_138_[5];
            menu->subWindowManager_2b4_.bgLayerCount_b2_ = 1;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)&menu->subWindowManager_2b4_, (TextWindow_0205cf78_2*)menu->subTextWindows_450_, 4);

            int i;
#if !defined(jpn)
            Struct_ov009_02185634_5* mainSpriteSet = menu->pMainSpriteSet_7d8_;
#endif
            ((OBJSpriteSet*)((char*)TABLE_A))->Reset();
            TABLE_A->isSubScreen_50_ = 0;
#if defined(jpn)
            TABLE_A->inline_ov009_02185634_2(menu->pMainMetatiles_7dc_, 6);
#else
            TABLE_A->pMetatiles_40_ = menu->pMainMetatiles_7dc_;
            TABLE_A->metatileCount_4c_ = 6;
#endif
            TABLE_A->pSpriteList_3c_ = menu->pMainSpriteList_7e0_;
            for (i = 0; i < 6; i++)
                ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)&menu->pMainMetatiles_7dc_[i]))->Reset();
            ((OBJSpriteSet::List*)((SpriteAnimationList_02043368*)menu->pMainSpriteList_7e0_))->Reset();

#if !defined(jpn)
            Struct_ov009_02185634_5* subSpriteSet = menu->pSubSpriteSet_7e4_;
#endif
            ((OBJSpriteSet*)((char*)TABLE_B))->Reset();
#if defined(jpn)
            TABLE_B->inline_ov009_02185634(1);
#else
            TABLE_B->isSubScreen_50_ = 1;
#endif
#if defined(jpn)
            TABLE_B->inline_ov009_02185634_2(menu->pSubMetatiles_7e8_, 0x19);
#else
            TABLE_B->pMetatiles_40_ = menu->pSubMetatiles_7e8_;
            TABLE_B->metatileCount_4c_ = 0x19;
#endif
            TABLE_B->pSpriteList_3c_ = menu->pSubSpriteList_7ec_;
            for (int i = 0; i < 0x19; i++)
                ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)&menu->pSubMetatiles_7e8_[i]))->Reset();
            ((OBJSpriteSet::List*)((SpriteAnimationList_02043368*)menu->pSubSpriteList_7ec_))->Reset();

#if defined(jpn)
            menu->loadTaskId_d90_ = loader->QueueLoadFile(((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(1000), NULL);
#else
            const char* spritePacName = ((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(0x41a);
            menu->loadTaskId_d90_ = loader->QueueLoadFileInGP2(((StringList*)((Struct_0201099c_3*)menu->stringList_e0_))->GetString(1000),
                                                     spritePacName, NULL);
#endif
            menu->subStep_c59_++;
        }
    }
    else if (subStep == 2)
    {
        if (loader->GetTaskStatus(menu->loadTaskId_d90_) != 0)
        {
            char spriteFileName[4];
            void* spritePac;
            unsigned int spritePacLength;
            int spriteFileLength;
            loader->GetLoadedFileByID(menu->loadTaskId_d90_, &spritePac, &spritePacLength);
            int spriteFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)spritePac));
            menu->allocators_0_[6].Reset();
            for (int i = 0; i < spriteFileCount; i++)
            {
                void* spriteFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)spritePac), i, (const char**)((void**)spriteFileName), (unsigned int*)(&spriteFileLength));
                if (spriteFile != NULL)
                {
                    if (i < 4)
                        ((OBJSpriteSet*)(menu->pMainSpriteSet_7d8_))->LoadFromNitroFile((void*)(spriteFile), spriteFileLength, (SafeAllocator*)(&menu->allocators_0_[6]));
                    else
                        ((OBJSpriteSet*)(menu->pSubSpriteSet_7e4_))->LoadFromNitroFile((void*)(spriteFile), spriteFileLength, (SafeAllocator*)(&menu->allocators_0_[6]));
                }
            }
            loader->RemoveTask(menu->loadTaskId_d90_);
            menu->loadTaskId_d90_ = -1;
            menu->subStep_c59_++;
        }
    }
#if !defined(jpn)
    else if (subStep == 3)
    {
        if (menu->isCompanion_d95_ == 0)
            menu->loadTaskId_d90_ = loader->QueueLoadFile(data_ov009_0218acf4, NULL);
        else
            menu->loadTaskId_d90_ = loader->QueueLoadFile(data_ov009_0218ad0d, NULL);
        menu->subStep_c59_++;
    }
    else if (subStep == 4)
    {
        if (loader->GetTaskStatus(menu->loadTaskId_d90_) != 0)
        {
            void* keyboardFile;
            unsigned int keyboardFileLength;
            loader->GetLoadedFileByID(menu->loadTaskId_d90_, &keyboardFile, &keyboardFileLength);
            if (keyboardFile != NULL && keyboardFileLength != 0)
            {
                menu->allocators_0_[8].Reset();
                LoadKeyList_ov003_0215e6f8(menu->pKeyList_c4_, &menu->allocators_0_[8], keyboardFile, keyboardFileLength);
                menu->pKeyboard_c0_->pKeyList_4_ = menu->pKeyList_c4_;
                func_ov003_0215f41c(menu->pKeyboard_c0_, data_ov009_0218ad26);
                unsigned char* spaceKey = func_ov003_0215f4fc(menu->pKeyboard_c0_, data_ov009_0218ad28);
                if (spaceKey != NULL)
                    spaceKey[0xf] = 1;
            }
            loader->RemoveTask(menu->loadTaskId_d90_);
            menu->loadTaskId_d90_ = -1;
            menu->subStep_c59_++;
        }
    }
#endif
    else
    {
        SetCharacterModelFacing_ov023_021e60e0(menu->pModels_7f0_[0], 0x1eb);
        SetCharacterModelFacing_ov023_021e60e0(menu->pModels_7f0_[1], 0x1eb);
        StartCharacterModelLoad_ov023_021e5974(menu->pModels_7f0_[0], menu->pMemberData_d88_, menu->pMemberData_d88_->objectIndex_568_, 0, 0);
        StartCharacterModelLoad_ov023_021e5974(menu->pModels_7f0_[1], menu->pMemberData_d88_, menu->pMemberData_d88_->objectIndex_568_, 0, 0);
        menu->pShownModel_7f8_ = menu->pModels_7f0_[0];
        menu->pNextModel_7fc_ = menu->pModels_7f0_[1];
        func_ov023_021d99a4(menu);
        func_ov023_021d9c7c(menu);
        func_ov023_021d9da4(menu);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)&menu->subWindowManager_2b4_, 2, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)&menu->subWindowManager_2b4_, 3, 0);
#if defined(jpn)
        func_ov009_02185888(menu->unknown_dc_);
        func_ov009_02185850(menu->unknown_dc_);
        menu->unknown_f8_ = &menu->allocators_0_[7];
        menu->unknown_ee_ = 1;
        func_ov009_02185c58(menu->unknown_dc_);
#endif
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 1);
    }
}

struct Struct_ov009_021863d0 {
    char unknown_0_[0xc12];
    unsigned char isLoading_c12_;
};

extern "C" void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetStepCursorLayout_ov009_02188d9c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index);
extern "C" void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex);
extern "C" int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0);
extern "C" void ClearCharacterModelPartItemId_ov023_021e6158(Struct_ov009_021863d0* characterModel, int part);
#if defined(jpn)
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char*, int);
#else
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
#endif

// USA: func_ov009_021863d0
extern "C" ARM void func_ov009_021863d0(CompanionCreationMenu_ov009_021842a0* arg0)
{
    GameState* var0 = GameState::GetInstance();
    GameResources* var1 = (GameResources*)GetResources_0200fb8c((int*)var0);
    if (arg0->subStep_c59_ == 0)
    {
        if (GetBrightness((GameResources*)var1, false) == -16 &&
            GetBrightness((GameResources*)var1, true) == -16)
        {
            if (arg0->flags_d9c_ & 0x80)
                return;
            SetBrightness(var1, 0, 15);
        }
        ConfigureStepCursor_ov009_02188c2c(arg0);
        SetStepCursorLayout_ov009_02188d9c(arg0);
        SetCursorRectToItem_ov009_02188e70(arg0, arg0->gender_da3_);
        arg0->subStep_c59_++;
    }
    if (arg0->subStep_c59_ == 1)
    {
        if (IsBrightnessTransitionActive(var1))
            return;
        arg0->flags_d9c_ |= 1;
        arg0->subStep_c59_++;
    }
    else if (arg0->subStep_c59_ == 2)
    {
        if (arg0->flags_d9c_ & 0x80)
            return;
        ApplyCompanionCreationPick_ov009_02188944(arg0, arg0->gender_da3_);
        arg0->subStep_c59_++;
    }
    else if (arg0->subStep_c59_ == 3)
    {
        int var2 = func_ov009_02188ee8(arg0);
        if (var2 != arg0->step_c58_)
        {
            Struct_ov009_021863d0* var3 = (Struct_ov009_021863d0*)arg0->pNextModel_7fc_;
            if (var3->isLoading_c12_ == 0)
            {
#if defined(jpn)
                ClearCharacterModelPartItemId_ov023_021e6158((Struct_ov009_021863d0*)arg0->pNextModel_7fc_, 0);
                ClearCharacterModelPartItemId_ov023_021e6158((Struct_ov009_021863d0*)arg0->pNextModel_7fc_, 2);
                ClearCharacterModelPartItemId_ov023_021e6158((Struct_ov009_021863d0*)arg0->pNextModel_7fc_, 3);
                ClearCharacterModelPartItemId_ov023_021e6158((Struct_ov009_021863d0*)arg0->pNextModel_7fc_, 4);
#else
                ClearCharacterModelPartItemId_ov023_021e6158(var3, 0);
                ClearCharacterModelPartItemId_ov023_021e6158(var3, 2);
                ClearCharacterModelPartItemId_ov023_021e6158(var3, 3);
                ClearCharacterModelPartItemId_ov023_021e6158(var3, 4);
#endif
            }
        }
        if (var2 == -2)
        {
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 2);
            return;
        }
        if (var2 == -3)
        {
            if (arg0->unknown_d95_ == 1)
                arg0->flags_d9c_ &= ~0x400;
            else if (arg0->unknown_d95_ == 0)
                #if defined(jpn)
                *((unsigned char*)var0 + 0x6174) = 0;
#else
                *((unsigned char*)var0 + 0x63d4) = 0;
#endif
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 11);
            return;
        }
        if (var2 >= 101 && var2 <= 108)
        {
            int var4 = var2 - 100;
            if (var4 <= arg0->furthestSteps_da0_[arg0->gender_da3_] && var4 != arg0->step_c58_)
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, (unsigned char)var4);
        }
    }
}

extern "C" void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetStepCursorLayout_ov009_02188d9c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index);
extern "C" void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex);
extern "C" int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0);
#if defined(jpn)
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char *menu, int step);
#else
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char *menu, int step);
#endif

// USA: func_ov009_021865dc
extern "C" ARM void func_ov009_021865dc(CompanionCreationMenu_ov009_021842a0* arg0) {
	unsigned char var0 = arg0->subStep_c59_;
	if (var0 == 0) {
		ConfigureStepCursor_ov009_02188c2c(arg0);
		SetStepCursorLayout_ov009_02188d9c(arg0);
		int var1 = arg0->gender_da3_;
		unsigned char var2 = arg0->bodyTypes_da4_[var1];
		SetCursorRectToItem_ov009_02188e70(arg0, var2);
		arg0->flags_d9c_ |= 1;
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 == 1) {
		if (arg0->flags_d9c_ & 0x80) {
			return;
		}
		int var3 = arg0->gender_da3_;
		unsigned char var4 = arg0->bodyTypes_da4_[var3];
		ApplyCompanionCreationPick_ov009_02188944(arg0, var4);
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 != 2) {
		return;
	}
	int var5 = func_ov009_02188ee8(arg0);
	if (var5 == -2) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 3);
		return;
	}
	if (var5 == -3) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 1);
		return;
	}
	if (var5 < 0x65 || var5 > 0x6c) {
		return;
	}
	int var6 = arg0->gender_da3_;
	int var7 = var5 - 0x64;
	signed char *var8 = arg0->furthestSteps_da0_;
	if (var7 > var8[var6]) {
		return;
	}
	if (var7 == arg0->step_c58_) {
		return;
	}
	SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var7 & 0xff);
}

extern "C" void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetStepCursorLayout_ov009_02188d9c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index);
extern "C" void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex);
extern "C" int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0);
#if defined(jpn)
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
#else
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char* menu, int step);
#endif

extern "C" int EaseCameraEyeTo_0202ee38(char* camera, int destination, int stepDivisor);
extern "C" void EaseCameraTargetTo_0202ee58(char* camera, int destination, int stepDivisor);

#if defined(jpn)
#define data_ov009_0218a9c8 data_ov009_0218b9a4
#endif
extern Vector3fix data_ov009_0218a9c8;
#if defined(jpn)
#define data_ov009_0218a9d4 data_ov009_0218b9b0
#endif
extern Vector3fix data_ov009_0218a9d4;
#if defined(jpn)
#define data_ov009_0218a9e0 data_ov009_0218b9bc
#endif
extern Vector3fix data_ov009_0218a9e0;
#if defined(jpn)
#define data_ov009_0218a9ec data_ov009_0218b9c8
#endif
extern Vector3fix data_ov009_0218a9ec;

// USA: func_ov009_021866f0
extern "C" ARM void func_ov009_021866f0(CompanionCreationMenu_ov009_021842a0* arg0) {
    unsigned char var0 = arg0->subStep_c59_;
    if (var0 == 0) {
        ConfigureStepCursor_ov009_02188c2c(arg0);
        SetStepCursorLayout_ov009_02188d9c(arg0);
        int var1 = arg0->gender_da3_;
        unsigned char var2 = arg0->faces_da6_[var1];
        SetCursorRectToItem_ov009_02188e70(arg0, var2);

        Vector3fix var3 = data_ov009_0218a9c8;
        Vector3fix var4 = data_ov009_0218a9d4;
        EaseCameraEyeTo_0202ee38((char*)arg0->camera_924_, (int)&var3, 0x1e000);
        EaseCameraTargetTo_0202ee58((char*)arg0->camera_924_, (int)&var4, 0x1e000);

        arg0->flags_d9c_ |= 1;
        arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
        return;
    }
    if (var0 == 1) {
        if (arg0->flags_d9c_ & 0x80) {
            return;
        }
        int var5 = arg0->gender_da3_;
        unsigned char var6 = arg0->faces_da6_[var5];
        ApplyCompanionCreationPick_ov009_02188944(arg0, var6);
        arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
        return;
    }
    if (var0 != 2) {
        return;
    }

    int var7 = func_ov009_02188ee8(arg0);
    int var8 = 0;
    if (var7 == -2) {
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 6);
        var8 = 1;
    } else if (var7 == -3) {
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 4);
        var8 = 1;
    } else if (var7 >= 0x65 && var7 <= 0x6c) {
        int var9 = arg0->gender_da3_;
        int var10 = var7 - 0x64;
        signed char var11 = arg0->furthestSteps_da0_[var9];
        if (var10 <= var11) {
            signed char var12 = arg0->step_c58_;
            if (var10 != var12) {
                SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var10 & 0xff);
                var8 = 1;
            }
        }
    }

    if (var8 != 0) {
        Vector3fix var13 = data_ov009_0218a9e0;
        Vector3fix var14 = data_ov009_0218a9ec;
        EaseCameraEyeTo_0202ee38((char*)arg0->camera_924_, (int)&var13, 0x1e000);
        EaseCameraTargetTo_0202ee58((char*)arg0->camera_924_, (int)&var14, 0x1e000);
    }
}

extern "C" void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetStepCursorLayout_ov009_02188d9c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index);
extern "C" void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex);
extern "C" int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0);
#if defined(jpn)
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char *menu, int step);
#else
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char *menu, int step);
#endif

// USA: func_ov009_021868c4
extern "C" ARM void func_ov009_021868c4(CompanionCreationMenu_ov009_021842a0* arg0) {
	unsigned char var0 = arg0->subStep_c59_;
	if (var0 == 0) {
		ConfigureStepCursor_ov009_02188c2c(arg0);
		SetStepCursorLayout_ov009_02188d9c(arg0);
		int var1 = arg0->gender_da3_;
		unsigned char var2 = arg0->hairstyles_dac_[var1];
		SetCursorRectToItem_ov009_02188e70(arg0, var2);
		arg0->flags_d9c_ |= 1;
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 == 1) {
		if (arg0->flags_d9c_ & 0x80) {
			return;
		}
		int var3 = arg0->gender_da3_;
		unsigned char var4 = arg0->hairstyles_dac_[var3];
		ApplyCompanionCreationPick_ov009_02188944(arg0, var4);
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 != 2) {
		return;
	}
	int var5 = func_ov009_02188ee8(arg0);
	if (var5 == -2) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 4);
		return;
	}
	if (var5 == -3) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 2);
		return;
	}
	if (var5 < 0x65 || var5 > 0x6c) {
		return;
	}
	int var6 = arg0->gender_da3_;
	int var7 = var5 - 0x64;
	signed char *var8 = arg0->furthestSteps_da0_;
	if (var7 > var8[var6]) {
		return;
	}
	if (var7 == arg0->step_c58_) {
		return;
	}
	SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var7 & 0xff);
}

extern "C" void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetStepCursorLayout_ov009_02188d9c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index);
extern "C" void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex);
extern "C" int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0);
#if defined(jpn)
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char *menu, int step);
#else
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char *menu, int step);
#endif

// USA: func_ov009_021869d8
extern "C" ARM void func_ov009_021869d8(CompanionCreationMenu_ov009_021842a0* arg0) {
	unsigned char var0 = arg0->subStep_c59_;
	if (var0 == 0) {
		ConfigureStepCursor_ov009_02188c2c(arg0);
		SetStepCursorLayout_ov009_02188d9c(arg0);
		int var1 = arg0->gender_da3_;
		unsigned char var2 = arg0->hairColors_dae_[var1];
		SetCursorRectToItem_ov009_02188e70(arg0, var2);
		arg0->flags_d9c_ |= 1;
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 == 1) {
		if (arg0->flags_d9c_ & 0x80) {
			return;
		}
		int var3 = arg0->gender_da3_;
		unsigned char var4 = arg0->hairColors_dae_[var3];
		ApplyCompanionCreationPick_ov009_02188944(arg0, var4);
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 != 2) {
		return;
	}
	int var5 = func_ov009_02188ee8(arg0);
	if (var5 == -2) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 5);
		return;
	}
	if (var5 == -3) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 3);
		return;
	}
	if (var5 < 0x65 || var5 > 0x6c) {
		return;
	}
	int var6 = arg0->gender_da3_;
	int var7 = var5 - 0x64;
	signed char *var8 = arg0->furthestSteps_da0_;
	if (var7 > var8[var6]) {
		return;
	}
	if (var7 == arg0->step_c58_) {
		return;
	}
	SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var7 & 0xff);
}

extern "C" void ConfigureStepCursor_ov009_02188c2c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetStepCursorLayout_ov009_02188d9c(CompanionCreationMenu_ov009_021842a0* menu);
extern "C" void SetCursorRectToItem_ov009_02188e70(CompanionCreationMenu_ov009_021842a0* menu, int index);
extern "C" void ApplyCompanionCreationPick_ov009_02188944(CompanionCreationMenu_ov009_021842a0* menu, int pickIndex);
extern "C" int func_ov009_02188ee8(CompanionCreationMenu_ov009_021842a0* arg0);
#if defined(jpn)
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char *menu, int step);
#else
extern "C" ARM void SetCompanionCreationStep_ov009_021855dc(unsigned char *menu, int step);
#endif

// USA: func_ov009_02186aec
extern "C" ARM void func_ov009_02186aec(CompanionCreationMenu_ov009_021842a0* arg0) {
	unsigned char var0 = arg0->subStep_c59_;
	if (var0 == 0) {
		ConfigureStepCursor_ov009_02188c2c(arg0);
		SetStepCursorLayout_ov009_02188d9c(arg0);
		int var1 = arg0->gender_da3_;
		unsigned char var2 = arg0->skinColors_daa_[var1];
		SetCursorRectToItem_ov009_02188e70(arg0, var2);
		arg0->flags_d9c_ |= 1;
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 == 1) {
		if (arg0->flags_d9c_ & 0x80) {
			return;
		}
		int var3 = arg0->gender_da3_;
		unsigned char var4 = arg0->skinColors_daa_[var3];
		ApplyCompanionCreationPick_ov009_02188944(arg0, var4);
		arg0->subStep_c59_ = arg0->subStep_c59_ + 1;
		return;
	}
	if (var0 != 2) {
		return;
	}
	int var5 = func_ov009_02188ee8(arg0);
	if (var5 == -2) {
		const unsigned char var9 = 7;
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var9);
		return;
	}
	if (var5 == -3) {
		SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, 5);
		return;
	}
	if (var5 < 0x65 || var5 > 0x6c) {
		return;
	}
	int var6 = arg0->gender_da3_;
	int var7 = var5 - 0x64;
	signed char *var8 = arg0->furthestSteps_da0_;
	if (var7 > var8[var6]) {
		return;
	}
	if (var7 == arg0->step_c58_) {
		return;
	}
	SetCompanionCreationStep_ov009_021855dc((unsigned char*)arg0, var7 & 0xff);
}

#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Graphics/BGLayer.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/GameStrings.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

extern "C" void* func_0203bd08(void);
extern "C" unsigned short GetSubBGVRAMBanks(void);
extern "C" void MapVRAMBanksToSubBG(int banks);
extern "C" char* GetSpriteTextManager_0203bd14();
struct StringTable_0201099c_14;
extern "C" void func_020de848(void* arg0);
extern "C" void LoadItemTableByCategories_020dea64(void* itemTable, void* allocator, void* fileData, unsigned int fileSize, const void* categories, int categoryCount);
extern "C" void __clear(void* arg0, unsigned int arg1);
extern "C" char* func_ov017_021b8478(void* arg0);
struct Struct_02070f98_2;
extern "C" struct Struct_ov000_021729ac* GetMonsterBattleDataByIndex_02070f98(Struct_02070f98_2*, int);
struct Struct_02070fe4;
extern "C" int GetMonsterBattleDataCount_02070fe4(Struct_02070fe4*);
extern "C" int LoadItemTableByIds_020de9a4(void* itemTable, void* allocator, void* fileData, unsigned int fileSize, void* itemIds, unsigned short itemIdCount);
struct Struct_0201099c_3;
struct Struct_0203c108_3;
extern "C" void SetSpriteText_0203c108(Struct_0203c108_3*, char*);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void func_02046608(void* arg0, int arg1, char* arg2, void* arg3, int arg4, int arg5, unsigned char arg6);
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
extern "C" int* GetBGVRAMManager_0203b628();
extern "C" void ReserveFirstBGTile_0203b678(int* bgVRAMManager, int isSubScreen, int bgIndex);
extern "C" void ResetBGVRAMManager_0203b66c(char*);
extern "C" void ResetBGVRAMManager_0203b634(char*);
extern "C" void SetBG0SubControl_ov000_02172944(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot);
extern "C" void SetBG1SubControl_ov000_02172978(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot);
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
extern "C" void InitTextWindow_0204c684(void* textWindow);
extern "C" void FillTextWindowRect_0204f914(void* textWindow, int colorIndex, short left, short top, short right, short bottom);
extern "C" void func_0204f41c(void* arg0, short arg1, short arg2, void* arg3, int arg4, int arg5, short* arg6, short* arg7, int arg8);
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;
struct TextWindow_0204c7a8;
extern "C" void SetTextWindowBuffers_0204c7a8(TextWindow_0204c7a8*, SafeAllocator*, int, unsigned int);
struct TextWindow_0205cf78_2;
struct TextWindowManager_0205cf78;
extern "C" void SetTextWindowArray_0205cf78(TextWindowManager_0205cf78*, TextWindow_0205cf78_2*, unsigned char);
extern "C" void LoadPartyMemberColors_020dc7e8(int destination, int partyMemberIndex);
struct Struct_0204c87c;
extern "C" void UpdateTextWindowAndScreenData_0204c964(Struct_0204c87c*);

struct Struct_ov000_021833ba {
    short coordinate_0_;
    short unknown_2_[2];
};

extern char data_ov000_02183ff5[];
extern char data_ov000_0218400f[];
extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern char data_ov000_02183302[];
extern const short data_ov000_02183418[];
extern char data_ov000_02184035[];
extern char data_ov000_02184020[];
extern char data_ov000_02184046[];
extern Struct_ov000_021833ba data_ov000_021833ba[];
extern Struct_ov000_021833ba data_ov000_021833bc[];
extern Struct_ov000_021833ba data_ov000_021833be[];

struct Struct_ov000_021729ac {
    char unknown_0_[4];
    unsigned short dropItemId_4_;
    unsigned short dropItemId_6_;
};

struct Struct_ov000_021729ac_2 {
    char unknown_0_[0x684];
    char monsterBattleDataTable_684_[4];
};

struct Struct_ov000_021729ac_3 {
    int unknown_0_;
    int unknown_4_;
    unsigned int unknown_8_0_ : 24;
    unsigned int gender_b_0_ : 2;
    unsigned int unknown_b_2_ : 6;
};

struct Struct_ov000_021729ac_4 {
    unsigned short unknown_0_0_ : 2;
    unsigned short characterBase_0_2_ : 4;
    unsigned short unknown_0_6_ : 1;
    unsigned short colorMode_0_7_ : 1;
    unsigned short unknown_1_0_ : 5;
    unsigned short extPaletteSlot_1_5_ : 1;
    unsigned short unknown_1_6_ : 2;
};

struct Struct_ov000_021729ac_5 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    char unknown_1d_[3];
};

struct Struct_ov000_021729ac_6 {
    char unknown_0_[8];
    char* pCharacterData_8_;
    char unknown_c_[0xa8 - 0xc];
    short width_a8_;
    short height_aa_;
    char unknown_ac_[0xe0 - 0xac];
};

struct Struct_ov000_021729ac_7 {
    char unknown_0_[4];
    Struct_ov000_021729ac_5* pBGLayer_4_;
    char unknown_8_[0xe0 - 8];
};

struct Struct_ov000_021729ac_8 {
    char unknown_0_[0xb8];
    char stringList_b8_[0x18];
    char itemTables_d0_[2][0x18];
    char unknown_100_[0x11c - 0x100];
    char spriteSet_11c_[0x158 - 0x11c];
    char* pSpriteSetSpriteList_158_;
    char* pSpriteSetMetatiles_15c_;
    char unknown_160_[0x168 - 0x160];
    short metatileCount_168_;
    char unknown_16a_[2];
    unsigned char isSubScreen_16c_;
    char unknown_16d_[3];
    char* pMetatiles_170_;
    char* pSpriteList_174_;
    void* pCharacterData_178_;
    char unknown_17c_[4];
    Struct_ov000_021729ac_4 savedSubBG0Control_180_;
    Struct_ov000_021729ac_4 savedSubBG1Control_182_;
    int savedSubBGVRAMBanks_184_;
    char windowManager_188_[0x220 - 0x188];
    Struct_ov000_021729ac_5* pBGLayers_220_;
    char unknown_224_[0x23a - 0x224];
    unsigned char bgLayerCount_23a_;
    char unknown_23b_[0x284 - 0x23b];
    Struct_ov000_021729ac_7 textWindows_284_[7];
    Struct_ov000_021729ac_5 bgLayers_8a4_[3];
    int savedSubScreenLayers_904_;
    int step_908_;
    int loadTaskId_90c_;

#if defined(jpn)
    char unknown_910_[0x1b78 - 0x910];
#else
    char unknown1_910_[0x1a78 - 0x910];
#endif

    SafeAllocator allocators_1a78_[6];

#if defined(jpn)
    char unknown_1bf0_[0x1c0c - 0x1bf0];
#else
    char unknown_1af0_[0x1b54 - 0x1af0];
#endif

#if defined(jpn)
    char panelTexts_1b54_[2][0x38];
#else
    char panelTexts_1b54_[2][0x18];
#endif

#if defined(jpn)
    char unknown_1c7c_[5][0x38];
#else
    char labelTexts_1b84_[9][0x18];
#endif

#if defined(jpn)
    char unknown_1d94_[0x1faa - 0x1d94];
#else
    char unknown_1c5c_[0x1d72 - 0x1c5c];
#endif

    unsigned short flags_1d72_;
};

// USA: LoadBattleUI_ov000_021729ac
extern "C" ARM int LoadBattleUI_ov000_021729ac(Struct_ov000_021729ac_8* battleUI) {
    unsigned short itemIds[0x28];
    char text[0x80];
    Struct_ov000_021729ac_6 textWindow;
    Struct_ov000_021729ac_3 noun;
    void* stringFile;
    unsigned int stringFileSize;
    void* fileData;
    unsigned int fileSize;
    void* innerName;
    void* spritePac;
    unsigned int spritePacSize;
    int innerLength;
    void* graphicsFileName;
    void* graphicsPac;
    unsigned int graphicsPacSize;
    int graphicsFileSize;
    short textHeight;
    short textWidth;

    GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    func_0203bd08();

    if (battleUI->step_908_ == 0) {
        battleUI->savedSubScreenLayers_904_ = (*(volatile unsigned int*)0x4001000 & 0x1f00) >> 8;
        battleUI->savedSubBGVRAMBanks_184_ = GetSubBGVRAMBanks();
        MapVRAMBanksToSubBG(0x180);
        *(int*)func_0203bd08() = 0;

#if defined(jpn)
        *(int*)(GetSpriteTextManager_0203bd14() + 0x608) = 0x1d000;
#else
        *(int*)(GetSpriteTextManager_0203bd14() + 0x508) = 0x18000;
#endif

#if defined(jpn)
        battleUI->loadTaskId_90c_ = loader->QueueLoadFile(data_ov000_02183ff5, 0);
#else
        battleUI->loadTaskId_90c_ = loader->QueueLoadFileInGP2(data_ov000_02183ff5, data_ov000_0218400f, 0);
#endif

        battleUI->step_908_++;
    } else if (battleUI->step_908_ == 1) {
        if (loader->GetTaskStatus(battleUI->loadTaskId_90c_) != 0) {
            loader->GetLoadedFileByID(battleUI->loadTaskId_90c_, &stringFile, &stringFileSize);
            if (stringFile != 0) {
                battleUI->allocators_1a78_[1].Reset();
                ((StringList*)((StringTable_0201099c_14*)battleUI->stringList_b8_))->Reset();
                ((StringList*)(battleUI->stringList_b8_))->LoadFromMemory((SafeAllocator*)(&battleUI->allocators_1a78_[1]), (const void*)(stringFile), stringFileSize);
            }
            loader->RemoveTask(battleUI->loadTaskId_90c_);
            battleUI->loadTaskId_90c_ = -1;

#if defined(jpn)
            battleUI->loadTaskId_90c_ = loader->QueueLoadGP1(gItemDataPath_020f2a38, 0);
#else
            battleUI->loadTaskId_90c_ = loader->QueueLoadFileInGP2(gItemDataPath_020f2a38, data_020f2a30, 0);
#endif

            battleUI->step_908_++;
        }
    } else if (battleUI->step_908_ == 2) {
        if (loader->GetTaskStatus(battleUI->loadTaskId_90c_) != 0) {
            loader->GetLoadedFileByID(battleUI->loadTaskId_90c_, &fileData, &fileSize);
            if (fileData != 0) {
                battleUI->allocators_1a78_[4].Reset();
                func_020de848(battleUI->itemTables_d0_[0]);
                LoadItemTableByCategories_020dea64(battleUI->itemTables_d0_[0], &battleUI->allocators_1a78_[4], fileData, fileSize, data_ov000_02183302, 3);
                battleUI->allocators_1a78_[5].Reset();
                func_020de848(battleUI->itemTables_d0_[1]);
                __clear(itemIds, sizeof(itemIds));
                unsigned short itemIdCount = 0;

#if defined(jpn)
                Struct_ov000_021729ac_2* battleSetup = (Struct_ov000_021729ac_2*)func_ov017_021b8478(*(void**)((char*)GetGameResources() + 0x3000 + 0x508));
#else
                Struct_ov000_021729ac_2* battleSetup = (Struct_ov000_021729ac_2*)func_ov017_021b8478(*(void**)((char*)GetGameResources() + 0x3000 + 0x718));
#endif

                if (battleSetup != 0) {
                    void* table = battleSetup->monsterBattleDataTable_684_;
                    for (int i = 0; i < GetMonsterBattleDataCount_02070fe4((Struct_02070fe4*)table); i++) {
                        if (itemIdCount > sizeof(itemIds) / sizeof(itemIds[0])) {
                            break;
                        }
                        Struct_ov000_021729ac* battleData = GetMonsterBattleDataByIndex_02070f98((Struct_02070f98_2*)table, i);
                        if (battleData != 0) {
                            itemIds[itemIdCount++] = battleData->dropItemId_4_;
                            itemIds[itemIdCount++] = battleData->dropItemId_6_;
                        }
                    }
                }
                LoadItemTableByIds_020de9a4(battleUI->itemTables_d0_[1], &battleUI->allocators_1a78_[5], fileData, fileSize, itemIds, itemIdCount);
            }
            loader->RemoveTask(battleUI->loadTaskId_90c_);
            battleUI->loadTaskId_90c_ = -1;
            SetSpriteText_0203c108((Struct_0203c108_3*)battleUI->panelTexts_1b54_[0], ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x754e)));
            SetSpriteText_0203c108((Struct_0203c108_3*)battleUI->panelTexts_1b54_[1], ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0x7550)));

#if defined(jpn)
            for (int i = 0; i < 5; i++) {
                SetSpriteText_0203c108((Struct_0203c108_3*)battleUI->unknown_1c7c_[i], ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(data_ov000_02183418[i])));
            }
#else
            void* messageWindow = GetMessageWindow_020421a0();
            for (int i = 0; i < 9; i++) {
                __clear(text, sizeof(text));
                InitNoun_020e46c4(&noun);
                if (i >= 5) {
                    noun.gender_b_0_ = 1;
                }
                ClearMessageParams_02046380(messageWindow);
                int stringId = data_ov000_02183418[i];
                *(void**)messageWindow = &noun;
                func_02046608(messageWindow, 0xa, ((char*)((StringList*)((Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(stringId)), text, 0x100, 0, 0);
                SetSpriteText_0203c108((Struct_0203c108_3*)battleUI->labelTexts_1b84_[i], text);
            }

#endif
            battleUI->step_908_++;
        }
    } else if (battleUI->step_908_ == 3) {
        if (battleUI->pSpriteList_174_ == 0 || battleUI->pMetatiles_170_ == 0) {
            battleUI->step_908_ = 3;
        }

#if defined(jpn)

#else
        battleUI->isSubScreen_16c_ = 1;
#endif

        battleUI->pSpriteSetMetatiles_15c_ = battleUI->pMetatiles_170_;

#if defined(jpn)
        battleUI->metatileCount_168_ = 0x20;
#else
        battleUI->metatileCount_168_ = 0x28;
#endif

        battleUI->pSpriteSetSpriteList_158_ = battleUI->pSpriteList_174_;

#if defined(jpn)
        battleUI->loadTaskId_90c_ = loader->QueueLoadFile(data_ov000_02184020, 0);
#else
        battleUI->loadTaskId_90c_ = loader->QueueLoadFileInGP2(data_ov000_02184020, data_ov000_02184035, 0);
#endif

        battleUI->step_908_++;
    } else if (battleUI->step_908_ == 4) {
        if (loader->GetTaskStatus(battleUI->loadTaskId_90c_) != 0) {
            loader->GetLoadedFileByID(battleUI->loadTaskId_90c_, &spritePac, &spritePacSize);
            int spriteFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)spritePac));
            battleUI->allocators_1a78_[0].Reset();
            for (int i = 0; i < spriteFileCount; i++) {
                void* innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)spritePac), i, (const char**)(&innerName), (unsigned int*)(&innerLength));
                if (innerFile != 0) {
                    ((OBJSpriteSet*)(battleUI->spriteSet_11c_))->LoadFromNitroFile((void*)(innerFile), innerLength, (SafeAllocator*)(&battleUI->allocators_1a78_[0]));
                }
            }

#if defined(jpn)
            ((OBJSpriteSet*)(battleUI->spriteSet_11c_))->AssignOBJIndices((OBJSpriteSet::Metatile*)(battleUI->pMetatiles_170_), (unsigned short)spriteFileCount, 0x40);
#else
            ((OBJSpriteSet*)(battleUI->spriteSet_11c_))->AssignOBJIndices((OBJSpriteSet::Metatile*)(battleUI->pMetatiles_170_), (unsigned short)spriteFileCount, 0x44);
#endif

            ((OBJSpriteSet*)((int)battleUI->spriteSet_11c_))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)(battleUI->pMetatiles_170_ + 0x2a8), 1, 1);
            ((OBJSpriteSet*)((int)battleUI->spriteSet_11c_))->SetMetatileTransformFlags((OBJSpriteSet::Metatile*)(battleUI->pMetatiles_170_ + 0x2d0), 1, 1);
            loader->RemoveTask(battleUI->loadTaskId_90c_);
            battleUI->loadTaskId_90c_ = -1;
            battleUI->step_908_++;
        }
    } else if (battleUI->step_908_ == 5) {
        int* bgVRAMManager = GetBGVRAMManager_0203b628();
        ReserveFirstBGTile_0203b678(bgVRAMManager, 1, 0);
        ReserveFirstBGTile_0203b678(bgVRAMManager, 1, 1);
        ResetBGVRAMManager_0203b66c((char*)bgVRAMManager);
        ResetBGVRAMManager_0203b634((char*)bgVRAMManager);
        SetBG0SubControl_ov000_02172944(0, battleUI->savedSubBG0Control_180_.colorMode_0_7_, 5, battleUI->savedSubBG0Control_180_.characterBase_0_2_, battleUI->savedSubBG1Control_182_.extPaletteSlot_1_5_);
        SetBG1SubControl_ov000_02172978(0, battleUI->savedSubBG1Control_182_.colorMode_0_7_, 6, battleUI->savedSubBG1Control_182_.characterBase_0_2_, battleUI->savedSubBG1Control_182_.extPaletteSlot_1_5_);
        *(volatile unsigned short*)0x400100c = (*(volatile unsigned short*)0x400100c & 0x43) | 0x704;
        battleUI->allocators_1a78_[3].Reset();

        Struct_ov000_021729ac_5* bgLayer = &battleUI->bgLayers_8a4_[0];
        ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
        bgLayer->isSubScreen_1c_0_ = 1;
        bgLayer->bgIndex_1c_4_ = 0;
        ((BGLayer*)(bgLayer))->SetPriority(2);
        ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(&battleUI->allocators_1a78_[3]));

        bgLayer = &battleUI->bgLayers_8a4_[1];
        ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
        bgLayer->isSubScreen_1c_0_ = 1;
        bgLayer->bgIndex_1c_4_ = 1;
        ((BGLayer*)(bgLayer))->SetPriority(3);
        ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(&battleUI->allocators_1a78_[3]));

#if defined(jpn)
        ((BGLayer*)((BGLayer_0204af38*)bgLayer))->AllocateSprites(29, (SafeAllocator*)(&battleUI->allocators_1a78_[3]));
#else
        ((BGLayer*)((BGLayer_0204af38*)bgLayer))->AllocateSprites(10, (SafeAllocator*)(&battleUI->allocators_1a78_[3]));
#endif

        bgLayer = &battleUI->bgLayers_8a4_[2];
        ((BGLayer*)((unsigned char*)bgLayer))->ConfigureTextMode(0);
        bgLayer->isSubScreen_1c_0_ = 1;
        bgLayer->bgIndex_1c_4_ = 2;
        ((BGLayer*)(bgLayer))->SetPriority(0);
        ((BGLayer*)((BGLayer_0204b12c*)bgLayer))->AllocateIndexBuffer((SafeAllocator*)(&battleUI->allocators_1a78_[3]));

        battleUI->loadTaskId_90c_ = loader->QueueLoadFile(data_ov000_02184046, 0);
        battleUI->step_908_++;
    } else if (battleUI->step_908_ == 6) {
        if (loader->GetTaskStatus(battleUI->loadTaskId_90c_) != 0) {
            loader->GetLoadedFileByID(battleUI->loadTaskId_90c_, &graphicsPac, &graphicsPacSize);
            int graphicsFileCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)graphicsPac));
            for (int i = 0; i < graphicsFileCount; i++) {
                void* graphicsFileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)graphicsPac), i, (const char**)(&graphicsFileName), (unsigned int*)(&graphicsFileSize));
                if (graphicsFileData != 0) {
#if !defined(jpn)
                    if (i == 0) {
                        InitTextWindow_0204c684(&textWindow);
                        textWindow.width_a8_ = 0x20;
                        textWindow.height_aa_ = 0x20;
                        textWindow.pCharacterData_8_ = (char*)graphicsFileData + 0x10;
                        char* mpLabel;
                        char* hpLabel = ((char*)GetGameString((eGameString)(0xc9)));
                        mpLabel = ((char*)GetGameString((eGameString)(0xca)));
                        short left;
                        short hpTop;
                        short mpTop;
                        for (int j = 0; j < 2; j++) {
                            left = data_ov000_021833ba[j].coordinate_0_;
                            hpTop = data_ov000_021833bc[j].coordinate_0_;
                            mpTop = data_ov000_021833be[j].coordinate_0_;
                            FillTextWindowRect_0204f914(&textWindow, 3, left, hpTop, left + 0x10, hpTop + 8);
                            func_0204f41c(&textWindow, left + 1, hpTop - 2, hpLabel, 8, 2, &textWidth, &textHeight, 0);
                            func_0204f41c(&textWindow, left, hpTop - 2, hpLabel, 8, 0xa, &textWidth, &textHeight, 0);
                            FillTextWindowRect_0204f914(&textWindow, 3, left, mpTop, left + 0x10, mpTop + 8);
                            func_0204f41c(&textWindow, left + 1, mpTop - 2, mpLabel, 8, 2, &textWidth, &textHeight, 0);
                            func_0204f41c(&textWindow, left, mpTop - 2, mpLabel, 8, 0xa, &textWidth, &textHeight, 0);
                        }
                    }
#endif
                    Struct_ov000_021729ac_5* graphicsLayer = &battleUI->bgLayers_8a4_[1];
                    if (i == graphicsFileCount - 1) {
                        graphicsLayer = &battleUI->bgLayers_8a4_[2];
                    }
                    ((BGLayer*)graphicsLayer)->ProcessGraphicsFile((const void*)graphicsFileData, (SafeAllocator*)(&battleUI->allocators_1a78_[3]), graphicsFileSize);
                }
            }
            ((BGLayer*)((BGLayer_0204b8d0*)&battleUI->bgLayers_8a4_[1]))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x19, 0xffff);
            ((BGLayer*)((BGLayer_02020cb8_2*)&battleUI->bgLayers_8a4_[1]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)(&battleUI->bgLayers_8a4_[0]))->SetTileInRectangle(0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((BGLayer_02020cb8_2*)&battleUI->bgLayers_8a4_[0]))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)((BGLayer_0204b8d0*)&battleUI->bgLayers_8a4_[2]))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x19, 0xffff);
            ((BGLayer*)((BGLayer_02020cb8_2*)&battleUI->bgLayers_8a4_[2]))->CleanCacheAndUploadIndexBuffer((const void*)(0));

            battleUI->allocators_1a78_[2].Reset();
            battleUI->pCharacterData_178_ = battleUI->allocators_1a78_[2].Allocate(0x5c00);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)&battleUI->textWindows_284_[0], &battleUI->allocators_1a78_[2], (int)battleUI->pCharacterData_178_, 0x30c);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)&battleUI->textWindows_284_[1], &battleUI->allocators_1a78_[2], (int)battleUI->pCharacterData_178_, 0x240);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)&battleUI->textWindows_284_[2], &battleUI->allocators_1a78_[2], (int)battleUI->pCharacterData_178_, 0x240);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)&battleUI->textWindows_284_[3], &battleUI->allocators_1a78_[2], (int)battleUI->pCharacterData_178_, 0x200);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)&battleUI->textWindows_284_[4], &battleUI->allocators_1a78_[2], (int)battleUI->pCharacterData_178_, 0x200);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)&battleUI->textWindows_284_[5], &battleUI->allocators_1a78_[2], (int)battleUI->pCharacterData_178_, 0x200);
            SetTextWindowBuffers_0204c7a8((TextWindow_0204c7a8*)&battleUI->textWindows_284_[6], &battleUI->allocators_1a78_[2], (int)battleUI->pCharacterData_178_, 0x200);
            for (int i = 0; i < 7; i++) {
                battleUI->textWindows_284_[i].pBGLayer_4_ = &battleUI->bgLayers_8a4_[2];
            }
            loader->RemoveTask(battleUI->loadTaskId_90c_);
            battleUI->loadTaskId_90c_ = -1;
            battleUI->pBGLayers_220_ = &battleUI->bgLayers_8a4_[2];
            battleUI->bgLayerCount_23a_ = 1;
            SetTextWindowArray_0205cf78((TextWindowManager_0205cf78*)battleUI->windowManager_188_, (TextWindow_0205cf78_2*)battleUI->textWindows_284_, 7);
            battleUI->step_908_++;
            battleUI->flags_1d72_ |= 0x40;
        }
    } else if (battleUI->step_908_ == 7) {
        LoadPartyMemberColors_020dc7e8(0, -1);
        *(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & ~0x1f00) | 0x1700;
        *(volatile unsigned short*)0x4001050 = 0;
        UpdateTextWindowAndScreenData_0204c964((Struct_0204c87c*)&battleUI->textWindows_284_[0]);
        return 1;
    }
    return 0;
}

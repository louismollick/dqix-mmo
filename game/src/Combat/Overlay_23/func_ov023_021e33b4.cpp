#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/Field3b0.h"
#include <Filesystem/BackgroundLoader.h>
#include <Memory/SafeAllocator.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Graphics/OBJSpriteSet.h"
#include "Graphics/TextureArena.h"
#include "Resource/PAC.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
#define func_020c555c func_020c7028
#endif

#if defined(jpn)
#define func_020c54a4 func_020c6f70
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct GameResources;
struct ItemTable_020deb08;
struct Struct_0205faf4_9;
struct Struct_ov005_02159c24;
struct TextureVRAMArea_0203d028;
struct Camera_0202e5c0;
struct Sprite_02043368_2;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct Struct_0201099c_3;

struct Struct_ov023_021e33b4_2 {
    char unknown_0_[0xc20];
};

struct Struct_ov023_021e33b4_3 {
    char unknown_0_[0x3c];
    void* pSpriteList_3c_;
    void* unknown_40_;
    char unknown_44_[0x4c - 0x44];
    unsigned short unknown_4c_;
    char unknown_4e_[0x50 - 0x4e];
    unsigned char isSubScreen_50_;

    void inline_ov023_021e33b4(void* arg0, int arg1)
    {
        unknown_40_ = arg0;
        unknown_4c_ = arg1;
    }
};

struct Struct_ov023_021e33b4_4 {
    int unknown_0_;
    int unknown_4_;
    unsigned int unknown_8_0_ : 24;
    unsigned int gender_b_0_ : 2;
    unsigned int unknown_b_2_ : 6;
};

struct Struct_ov023_021e33b4 {
    void* pEquipMenuUI_0_;
    SafeAllocator* pZoneAllocator_4_;
    char* pTextureArena_8_;
    void* pFieldIconAllocator_c_;
    SafeAllocator* pMenuAllocator_10_;
    SafeAllocator* pTaskAllocator_14_;
    char unknown_18_[0x2c - 0x18];
    SafeAllocator unknown_2c_;
    SafeAllocator unknown_40_;
#if defined(jpn)
    SafeAllocator unknown_54_;
#else
    char unknown1_54_[0x68 - 0x54];
#endif
    SafeAllocator spriteSetAllocator_68_;
    SafeAllocator layoutAllocator_7c_;
    SafeAllocator itemFileNamesAllocator_90_;
    char itemTable_a4_[0xbc - 0xa4];
    unsigned short unknown_bc_;
    unsigned short slotCount_be_;
    void* pItemFileNames_c0_;
    unsigned int itemFileNamesSize_c4_;
    Struct_ov023_021e33b4_3* pSpriteSet_c8_;
    char* pMetatiles_cc_;
    void* pSpriteList_d0_;
#if defined(jpn)
    char layout_d4_[0x11c - 0xd4];
#else
    char layout_d4_[0x120 - 0xd4];
#endif
    Struct_ov023_021e33b4_2* pCharacterModels_120_[2];
    Struct_ov023_021e33b4_2* pSwapModels_128_[2];
    char unknown_130_[0x138 - 0x130];
    void* pPreviousCamera_138_;
    char camera_13c_[0x404 - 0x13c];
    char unknown_404_[0x474 - 0x404];
    char messageTextureArena_474_[0x4e4 - 0x474];
    unsigned char step_4e4_;
    signed char mode_4e5_;
    char unknown_4e6_[0x4fc - 0x4e6];
    int memberIndex_4fc_;
#if defined(jpn)
    char unknown1_4fc_[0x568 - 0x4fc];
#else
    char unknown_500_[0x630 - 0x500];
#endif
    int loadTaskId_630_;
    unsigned short flags_634_;
    void* unknown_638_;
    void* unknown_63c_;
    void* pConditionNames_640_[2];
};

extern const char* gItemDataPath_020f2a38;
extern const char* data_020f2a30;
extern const char* data_020f2a40;
extern const char data_ov023_021fd66c[];
extern const char data_ov023_021fdca4[];
extern const char data_ov023_021fdcb6[];
extern const char data_ov023_021fdcc4[];
extern const char data_ov023_021fdc94[];

#if defined(jpn)
#define data_020f2a40 data_020f2bcc
#define data_ov023_021fd66c data_ov023_021fc936
#define data_ov023_021fdca4 data_ov023_021fcf60
#define data_ov023_021fdcc4 data_ov023_021fcf75
#define data_ov023_021fdc94 data_ov023_021fcf50
#define func_ov005_0215ae7c func_ov005_0215c33c
struct Struct_ov005_02154da8_2;
extern "C" void func_ov005_02154da8(Struct_ov005_02154da8_2*, int, int);
extern const char* data_020f2bcc;
extern const char data_ov023_021fc936[];
extern const char data_ov023_021fcf60[];
extern const char data_ov023_021fcf75[];
extern const char data_ov023_021fcf50[];
#define BATTLE_SIZE_021e33b4 0x3e9c
#define SPRITE_COUNT_021e33b4 0xf
#else
#define BATTLE_SIZE_021e33b4 0x428c
#define SPRITE_COUNT_021e33b4 0x10
#endif

extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" void* memcpy(void* arg0, const void* arg1, unsigned int arg2);

int IsMainBrightnessTransitionActive(GameResources* resources);
extern "C" void func_020de848(void* arg0);
extern "C" void LoadItemTableByCategory_020dea40(void* itemTable, void* allocator, void* fileData, int fileSize, int category);
extern "C" int GetItemTableSlotCount_020deb08(ItemTable_020deb08* itemTable);
extern "C" void GetItemTableEntry_020deb24(Struct_0205faf4_9* itemTable, int index);
extern "C" void InitCharacterModel_ov023_021e4e8c(void* characterModel);
extern "C" void CreateCharacterModelAllocators_ov023_021e4f64(void* characterModel, SafeAllocator* allocator);
extern "C" void InitCharacterModelTextureArenas_ov023_021e4fd8(void* model);
extern "C" void SetCharacterModelItemTable_ov023_021e6198(void* model, int itemTable);
extern "C" void func_ov023_021e6150(void* arg0, unsigned char arg1);
extern "C" void SetCharacterModelFacing_ov023_021e60e0(void* characterModel, unsigned int angle);
extern "C" void* GetMessageWindow_020421a0();
extern "C" void SetMessageWindowTextureArena_02042b30(void* window, void* textureArena);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void InitFollowCamera_020a2010(void* storage);
extern "C" void SetCameraEye_0202e5c0(Camera_0202e5c0* camera, int x, int y, int z);
extern "C" void SetCameraTarget_0202e5c8(unsigned char* camera, int x, int y, int z);
extern "C" void DisableCameraFollow_020a27a0(void* camera);
extern "C" void func_020c54a4(int arg0, unsigned int arg1, unsigned int arg2, unsigned short arg3);
extern "C" void InitNoun_020e46c4(void* noun);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
extern "C" void ResetLayout_ov023_021e20c0(void* layout);
extern "C" void* func_02053c6c(unsigned char* arg0);
extern "C" void func_020c555c(int arg0);
extern "C" void SetEquipMenuState_ov023_021e33a0(char* equipMenu, signed char state);
extern "C" void InitEquipMenuYesNoWindow_ov005_02159c24(Struct_ov005_02159c24*, void*, void*);

extern "C" {
void LoadCommonFieldResources_ov017_0219ba0c(GameResources* gameResources, int isIconsOnly);
void func_ov005_02153ba4(void* arg0);
void func_ov005_02153954(void* arg0, SafeAllocator* arg1, void* arg2);
void func_ov004_02154da8(void* arg0, void* arg1, unsigned int arg2);
void InitEquipMenuUITextureArenas_ov005_02153b20(void* equipMenuUI);
int LoadEquipMenuUI_ov005_0215436c(void* equipMenuUI);
void BuildEquipMenuDigitGlyphs_ov005_0215a960(void* equipMenuUI);
void func_ov005_0215ae7c(void* arg0);
void LoadItemTableByCategories_020dea64(void* itemTable, SafeAllocator* allocator, void* fileData, unsigned int fileSize, const void* categories, int categoryCount);
void InitMessageGlyphs_020432c4(void* window);
void ClearMessageParams_02046380(void* window);
void func_02046608(void* arg0, int arg1, void* arg2, void* arg3, int arg4, int arg5, int arg6);
void LoadLayout_ov023_021e20f0(void* layout, void* allocator, void* fileData, unsigned int fileSize);
void func_ov023_021e3d3c(void* arg0, int arg1, int arg2);
int StartCharacterModelLoad_ov023_021e5974(void* characterModel, void* memberData, int memberIndex, int arg3, int isReloadForced);
void ConvertEquipMenuMemberTexts_ov023_021e49a4(Struct_ov023_021e33b4* equipMenu);
void func_ov023_021e2ce8(int arg0, void* arg1);
}

// USA: LoadEquipMenu_ov023_021e33b4
extern "C" ARM void LoadEquipMenu_ov023_021e33b4(Struct_ov023_021e33b4* equipMenu)
{
    GameState* gameState = GameState::GetInstance();
    GameResources* resources = GetGameResources();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();

    if (equipMenu->step_4e4_ == 0)
        equipMenu->step_4e4_++;

    if (IsMainBrightnessTransitionActive(resources))
        return;

    if (equipMenu->step_4e4_ == 1)
    {
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        ClearLoadedFontSets_02094b40(fontLoader);
        RequestFontLoad_02094b34(fontLoader, 0x79, 0x1fa, 0, 0);
        equipMenu->step_4e4_++;
    }
    else if (equipMenu->step_4e4_ == 2)
    {
        if (UpdateFontLoad_02094b4c(GetFontLoader_02094a00()))
        {
            LoadCommonFieldResources_ov017_0219ba0c(resources, 1);
#if defined(jpn)
            equipMenu->loadTaskId_630_ = loader->QueueLoadGP1(gItemDataPath_020f2a38, NULL);
#else
            equipMenu->loadTaskId_630_ = loader->QueueLoadFileInGP2(gItemDataPath_020f2a38, data_020f2a30, NULL);
#endif
            equipMenu->step_4e4_++;
        }
    }
    else if (equipMenu->step_4e4_ == 3)
    {
        if (loader->GetTaskStatus(equipMenu->loadTaskId_630_))
        {
            void* fileData;
            unsigned int fileSize;
            loader->GetLoadedFileByID(equipMenu->loadTaskId_630_, &fileData, &fileSize);
            SetFlags04(resources, 0x601fe);
            ((TextureArena*)(equipMenu->pTextureArena_8_))->Restore();
            equipMenu->pTaskAllocator_14_->Reset();
            func_020de848(equipMenu->itemTable_a4_);
            LoadItemTableByCategory_020dea40(equipMenu->itemTable_a4_, equipMenu->pTaskAllocator_14_, fileData, fileSize, 0xb);
            equipMenu->slotCount_be_ = GetItemTableSlotCount_020deb08((ItemTable_020deb08*)equipMenu->itemTable_a4_);
            equipMenu->unknown_bc_ = equipMenu->slotCount_be_ + 0x31;
            for (int i = 0; i < equipMenu->unknown_bc_; i++)
                GetItemTableEntry_020deb24((Struct_0205faf4_9*)equipMenu->itemTable_a4_, (short)i);
            equipMenu->pTaskAllocator_14_->Reset();

            if (equipMenu->mode_4e5_ == 3)
            {
                equipMenu->pEquipMenuUI_0_ = equipMenu->pMenuAllocator_10_->Allocate(BATTLE_SIZE_021e33b4);
                func_ov005_02153ba4(equipMenu->pEquipMenuUI_0_);
                func_ov005_02153954(equipMenu->pEquipMenuUI_0_, equipMenu->pMenuAllocator_10_, equipMenu->pFieldIconAllocator_c_);
#if defined(jpn)
                func_ov005_02154da8((Struct_ov005_02154da8_2*)equipMenu->pEquipMenuUI_0_, (int)fileData, fileSize);
#else
                func_ov004_02154da8(equipMenu->pEquipMenuUI_0_, fileData, fileSize);
#endif
            }

            equipMenu->unknown_2c_.CreateTypeA(equipMenu->pMenuAllocator_10_->Allocate(0x800), 0x800);
            equipMenu->unknown_40_.CreateTypeA(equipMenu->pMenuAllocator_10_->Allocate(0x100), 0x100);
#if defined(jpn)
            equipMenu->unknown_54_.CreateTypeA(equipMenu->pMenuAllocator_10_->Allocate(0xc00), 0xc00);
#else
            for (int i = 0; i < 2; i++)
            {
                equipMenu->pConditionNames_640_[i] = equipMenu->unknown_2c_.Allocate(0x40);
                memset(equipMenu->pConditionNames_640_[i], 0, 0x40);
            }
#endif

            equipMenu->spriteSetAllocator_68_.CreateTypeA(equipMenu->pZoneAllocator_4_->Allocate(0x100), 0x100);
            equipMenu->pSpriteSet_c8_ = (Struct_ov023_021e33b4_3*)equipMenu->pZoneAllocator_4_->Allocate(0x54);
            equipMenu->pMetatiles_cc_ = (char*)equipMenu->pZoneAllocator_4_->Allocate(SPRITE_COUNT_021e33b4 * 0x28);
            equipMenu->pSpriteList_d0_ = equipMenu->pZoneAllocator_4_->Allocate(8);
            if (equipMenu->pEquipMenuUI_0_ != NULL && equipMenu->pSpriteList_d0_ != NULL && equipMenu->pSpriteSet_c8_ != NULL)
                InitEquipMenuYesNoWindow_ov005_02159c24((Struct_ov005_02159c24*)equipMenu->pEquipMenuUI_0_, equipMenu->pSpriteList_d0_, equipMenu->pSpriteSet_c8_);

            equipMenu->layoutAllocator_7c_.CreateTypeA(equipMenu->pZoneAllocator_4_->Allocate(0x300), 0x300);
            equipMenu->itemFileNamesAllocator_90_.CreateTypeA(equipMenu->pZoneAllocator_4_->Allocate(0x200), 0x200);

            equipMenu->pCharacterModels_120_[0] = (Struct_ov023_021e33b4_2*)equipMenu->pZoneAllocator_4_->Allocate(0xc20);
            InitCharacterModel_ov023_021e4e8c(equipMenu->pCharacterModels_120_[0]);
            CreateCharacterModelAllocators_ov023_021e4f64(equipMenu->pCharacterModels_120_[0], equipMenu->pZoneAllocator_4_);
            InitCharacterModelTextureArenas_ov023_021e4fd8(equipMenu->pCharacterModels_120_[0]);
            SetCharacterModelItemTable_ov023_021e6198(equipMenu->pCharacterModels_120_[0], (int)equipMenu->itemTable_a4_);
            func_ov023_021e6150(equipMenu->pCharacterModels_120_[0], 1);

            equipMenu->pCharacterModels_120_[1] = (Struct_ov023_021e33b4_2*)equipMenu->pZoneAllocator_4_->Allocate(0xc20);
            InitCharacterModel_ov023_021e4e8c(equipMenu->pCharacterModels_120_[1]);
            CreateCharacterModelAllocators_ov023_021e4f64(equipMenu->pCharacterModels_120_[1], equipMenu->pZoneAllocator_4_);
            InitCharacterModelTextureArenas_ov023_021e4fd8(equipMenu->pCharacterModels_120_[1]);
            SetCharacterModelItemTable_ov023_021e6198(equipMenu->pCharacterModels_120_[1], (int)equipMenu->itemTable_a4_);
            func_ov023_021e6150(equipMenu->pCharacterModels_120_[1], 1);

            equipMenu->pTaskAllocator_14_->Reset();
            func_020de848(equipMenu->itemTable_a4_);
            LoadItemTableByCategories_020dea64(equipMenu->itemTable_a4_, equipMenu->pTaskAllocator_14_, fileData, fileSize, data_ov023_021fd66c, 9);

            equipMenu->unknown_638_ = equipMenu->unknown_2c_.Allocate(0x2a0);
            memset(equipMenu->unknown_638_, 0, 0x2a0);
            equipMenu->unknown_63c_ = equipMenu->unknown_2c_.Allocate(0x400);
            memset(equipMenu->unknown_63c_, 0, 0x400);

            if (equipMenu->pEquipMenuUI_0_ != NULL)
                *(void**)((char*)equipMenu->pEquipMenuUI_0_ + 0xdf4) = equipMenu->itemTable_a4_;

            ((TextureArena*)(equipMenu->messageTextureArena_474_))->Initialize(0x4000, 0x40);
            ((TextureArena*)((TextureVRAMArea_0203d028*)equipMenu->messageTextureArena_474_))->Reset();
            if (equipMenu->mode_4e5_ == 3 && equipMenu->pEquipMenuUI_0_ != NULL)
                InitEquipMenuUITextureArenas_ov005_02153b20(equipMenu->pEquipMenuUI_0_);

            ((TextureArena*)(equipMenu->unknown_404_))->Initialize(0, 0);
            ((TextureArena*)((TextureVRAMArea_0203d028*)equipMenu->unknown_404_))->Reset();

            void* messageWindow = GetMessageWindow_020421a0();
            SetMessageWindowTextureArena_02042b30(messageWindow, equipMenu->messageTextureArena_474_);
            ((TextureArena*)(equipMenu->messageTextureArena_474_))->Restore();
            InitMessageGlyphs_020432c4(messageWindow);
            ((TextureArena*)(equipMenu->messageTextureArena_474_))->Save();

            equipMenu->pPreviousCamera_138_ = func_020100bc(gameState);
            InitFollowCamera_020a2010(equipMenu->camera_13c_);
            SetCameraEye_0202e5c0((Camera_0202e5c0*)equipMenu->camera_13c_, 0xb666, 0xa800, 0x42ccc);
            SetCameraTarget_0202e5c8((unsigned char*)equipMenu->camera_13c_, 0xb666, 0xa800, 0);
            DisableCameraFollow_020a27a0(equipMenu->camera_13c_);
            SetCamera_020100c4(gameState, (int)equipMenu->camera_13c_);
            func_020c54a4(0, 0, 0, 0);

            loader->RemoveTask(equipMenu->loadTaskId_630_);
            equipMenu->loadTaskId_630_ = -1;
            equipMenu->loadTaskId_630_ = loader->QueueLoadFile(data_020f2a40, NULL);
            equipMenu->step_4e4_++;
        }
    }
    else if (equipMenu->step_4e4_ == 4)
    {
        if (loader->GetTaskStatus(equipMenu->loadTaskId_630_))
        {
            void* itemFileNames;
            unsigned int len;
            loader->GetLoadedFileByID(equipMenu->loadTaskId_630_, &itemFileNames, &len);
            equipMenu->pItemFileNames_c0_ = equipMenu->itemFileNamesAllocator_90_.Allocate(len);
            memcpy(equipMenu->pItemFileNames_c0_, itemFileNames, len);
            equipMenu->itemFileNamesSize_c4_ = len;
            loader->RemoveTask(equipMenu->loadTaskId_630_);
            equipMenu->loadTaskId_630_ = -1;

            ((OBJSpriteSet*)((char*)equipMenu->pSpriteSet_c8_))->Reset();
            equipMenu->pSpriteSet_c8_->isSubScreen_50_ = 0;
            equipMenu->pSpriteSet_c8_->inline_ov023_021e33b4(equipMenu->pMetatiles_cc_, SPRITE_COUNT_021e33b4);
            equipMenu->pSpriteSet_c8_->pSpriteList_3c_ = equipMenu->pSpriteList_d0_;
            for (int i = 0; i < SPRITE_COUNT_021e33b4; i++)
                ((OBJSpriteSet::Metatile*)((Sprite_02043368_2*)(equipMenu->pMetatiles_cc_ + i * 0x28)))->Reset();

#if defined(jpn)
            equipMenu->loadTaskId_630_ = loader->QueueLoadFile(data_ov023_021fdca4, NULL);
#else
            equipMenu->loadTaskId_630_ = loader->QueueLoadFileInGP2(data_ov023_021fdca4, data_ov023_021fdcb6, NULL);
#endif
            equipMenu->step_4e4_++;
        }
    }
    else if (equipMenu->step_4e4_ == 5)
    {
        if (loader->GetTaskStatus(equipMenu->loadTaskId_630_))
        {
            equipMenu->spriteSetAllocator_68_.Reset();
            void* innerName;
            void* pac;
            unsigned int pacLength;
            loader->GetLoadedFileByID(equipMenu->loadTaskId_630_, &pac, &pacLength);
            int numFiles = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pac));
            for (int i = 0; i < numFiles; i++)
            {
                int length;
                void* innerFile = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pac), i, (const char**)(&innerName), (unsigned int*)(&length));
                if (innerFile != NULL)
                    ((OBJSpriteSet*)(equipMenu->pSpriteSet_c8_))->LoadFromNitroFile((void*)(innerFile), length, (SafeAllocator*)(&equipMenu->spriteSetAllocator_68_));
            }
            loader->RemoveTask(equipMenu->loadTaskId_630_);
            equipMenu->loadTaskId_630_ = -1;
            equipMenu->step_4e4_++;
        }
    }
    else if (equipMenu->step_4e4_ == 6)
    {
        if (equipMenu->pEquipMenuUI_0_ != NULL)
        {
            if (LoadEquipMenuUI_ov005_0215436c(equipMenu->pEquipMenuUI_0_))
                equipMenu->step_4e4_++;
        }
    }
    else if (equipMenu->step_4e4_ == 7)
    {
#if !defined(jpn)
        Struct_ov023_021e33b4_4 noun;
        InitNoun_020e46c4(&noun);
        InitPartyMemberNoun_020e4bf4(&noun, GetProtagonistObjectIndex_020100a8(gameState));
        void* messageWindow = GetMessageWindow_020421a0();
        Struct_0201099c_3* stringList = (Struct_0201099c_3*)((char*)equipMenu->pEquipMenuUI_0_ + 0xdf8);
        for (int i = 0; i < 2; i++)
        {
            noun.gender_b_0_ = i;
            ClearMessageParams_02046380(messageWindow);
            *(Struct_ov023_021e33b4_4**)messageWindow = &noun;
            func_02046608(messageWindow, 8, ((void*)((StringList*)(stringList))->GetString(0x226)), equipMenu->pConditionNames_640_[i], 0x100, 0, 0);
        }
#endif
        equipMenu->loadTaskId_630_ = loader->QueueLoadFile(data_ov023_021fdcc4, NULL);
        equipMenu->step_4e4_++;
    }
    else if (equipMenu->step_4e4_ == 8)
    {
        if (loader->GetTaskStatus(equipMenu->loadTaskId_630_))
        {
            void* layoutFileData;
            unsigned int layoutFileSize;
            loader->GetLoadedFileByID(equipMenu->loadTaskId_630_, &layoutFileData, &layoutFileSize);
            if (layoutFileData != NULL)
            {
                equipMenu->layoutAllocator_7c_.Reset();
                ResetLayout_ov023_021e20c0(equipMenu->layout_d4_);
                LoadLayout_ov023_021e20f0(equipMenu->layout_d4_, &equipMenu->layoutAllocator_7c_, layoutFileData, layoutFileSize);
                func_ov023_021e3d3c(equipMenu->layout_d4_, 1, 1);
            }
            loader->RemoveTask(equipMenu->loadTaskId_630_);
            equipMenu->loadTaskId_630_ = -1;
            equipMenu->step_4e4_++;
        }
    }
    else
    {
        void* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), equipMenu->memberIndex_4fc_);
        if (partyMemberBase != NULL)
        {
            SetCharacterModelFacing_ov023_021e60e0(equipMenu->pCharacterModels_120_[0], 0x1eb);
            StartCharacterModelLoad_ov023_021e5974(equipMenu->pCharacterModels_120_[0], func_02053c6c((unsigned char*)partyMemberBase), equipMenu->memberIndex_4fc_, 0, 0);
        }
        equipMenu->pSwapModels_128_[0] = equipMenu->pCharacterModels_120_[0];
        equipMenu->pSwapModels_128_[1] = equipMenu->pCharacterModels_120_[1];
        equipMenu->flags_634_ |= 0xa1;
        ConvertEquipMenuMemberTexts_ov023_021e49a4(equipMenu);
        if (equipMenu->mode_4e5_ == 3 && equipMenu->pEquipMenuUI_0_ != NULL)
        {
            BuildEquipMenuDigitGlyphs_ov005_0215a960(equipMenu->pEquipMenuUI_0_);
            func_ov005_0215ae7c(equipMenu->pEquipMenuUI_0_);
        }
        func_020c555c((int)data_ov023_021fdc94);
        func_ov023_021e3d3c(equipMenu->layout_d4_, 0x11, 1);
        func_ov023_021e3d3c(equipMenu->layout_d4_, 0x12, 1);
        func_ov023_021e3d3c(equipMenu->layout_d4_, 0x1b, 1);
        func_ov023_021e3d3c(equipMenu->layout_d4_, 0x20, 1);
#if !defined(jpn)
        func_ov023_021e2ce8(equipMenu->memberIndex_4fc_, equipMenu->pSpriteSet_c8_);
#endif
        SetEquipMenuState_ov023_021e33a0((char*)equipMenu, equipMenu->mode_4e5_);
        equipMenu->step_4e4_ = 0;
        equipMenu->flags_634_ &= ~0x2000;
    }
}

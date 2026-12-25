#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov006_0215cc70 {
    short recipeId_0_;
    char unknown_2_[0x14 - 0x2];
    short alchemiracleRecipeId_14_;
};

struct Struct_ov006_0215cc70_2 {
#if defined(jpn)
    char unknown_0_[0x962];
#else
    char unknown1_0_[0xae2];
#endif
    unsigned short flags_ae2_;
};

struct Struct_ov006_0215cc70_3 {
#if defined(jpn)
    char unknown_0_[0x8];
#else
    char unknown1_0_[0x4];
    void** pRowNames_4_;
    char unknown_8_[0x10 - 0x8];
#endif
    Struct_ov006_0215cc70_2* pKrakPotMainScreen_10_;
    void* pMenuLayout_14_;
    char unknown_18_[0x34 - 0x18];
    Struct_ov006_0215cc70* pRecipe_34_;
    char unknown_38_[0x3c - 0x38];
    char progress_3c_[0x74 - 0x3c];
#if defined(jpn)
    char recipeBook_74_[0x140 - 0x6c];
    char recipeList_14c_[0x164 - 0x140];
    char itemNames_164_[0x17c - 0x164];
#else
    char recipeBook_74_[0x14c - 0x74];
    char recipeList_14c_[0x170 - 0x14c];
    char itemNames_170_[0x17c - 0x170];
#endif
    char resultItem_17c_[0x1ec - 0x17c];
    short itemId_1ec_;
    char unknown_1ee_[0x364 - 0x1ee];
    short itemListTextId_364_;
    char unknown_366_[0x378 - 0x366];
    short ingredientIds_378_[3];
    short messageId_37e_;
    char unknown_380_[0x382 - 0x380];
    short recipeChance_382_;
    char unknown_384_[0x387 - 0x384];
    unsigned char batchCount_387_;
    char unknown_388_[0x38c - 0x388];
    unsigned char ingredientCounts_38c_[3];
    unsigned char state_38f_;
    unsigned char step_390_;
    char unknown_391_;
    unsigned char messageStep_392_;
    char unknown_393_;
    unsigned short flags_394_;
    unsigned char protagonistGender_396_;
    char unknown_397_[0x3b4 - 0x397];
    int isResultShown_3b4_;
    char unknown_3b8_[0x428 - 0x3b8];
    int spriteLoadTaskId_428_;
    unsigned char blinkTimer_42c_;
    unsigned char waitCount_42d_;
    unsigned char nextStep_42e_;
    unsigned char isJinglePlaying_42f_;
    char unknown_430_[0x432 - 0x430];
    unsigned char isItemInfoPanelHideRequested_432_;

    int inline_ov006_0215cc70() { return (flags_394_ & 0x40) != 0; }
};

extern "C" Struct_ov006_0215cc70* func_ov006_0215fd60(void*, short*, unsigned char*, int);
extern "C" int func_ov006_02153f24(void* arg0, int arg1);
struct Struct_ov006_02159094;
extern "C" void func_ov006_02159094(Struct_ov006_02159094*);
struct Struct_ov006_0215a33c;
extern "C" void func_ov006_0215a33c(Struct_ov006_0215a33c*, int);
extern "C" int FinishKrakPotItemDataLoad_ov006_0215a384(Struct_ov006_0215cc70_3* menu, int isAlchemiracle);
extern "C" void func_ov006_0215fe34(Struct_ov006_0215cc70_3* arg0, void* arg1);
extern "C" int func_ov006_0215fecc(Struct_ov006_0215cc70_3* arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int GetEquipRestrictions_020dd4c4(signed char memberIndex, void* item);
extern "C" void func_ov006_02159db0(Struct_ov006_0215cc70_3* arg0);
extern "C" int func_ov006_02159e50(Struct_ov006_0215cc70_3* arg0);
extern "C" int func_ov006_021570b4(char*);
void* GetBTRandom(void);
struct Random;
unsigned int NextRandomMax(Random*, int);
struct MenuLayout_0207fdcc_2;
extern "C" void HideMenuLayoutWindow_02080c04(MenuLayout_0207fdcc_2*, int);
extern "C" void ShowMenuLayoutWindow_02080c20(MenuLayout_0207fdcc_2*, int);
extern "C" int IsKrakPotAnyInputPressed_ov006_02158c70(Struct_ov006_0215cc70_3* arg0);
extern "C" void RecordAlchemyRecipeMade_ov006_02153cbc(void* recipeBook, int madeRecipeId, int baseRecipeId, void* recipeList);
extern "C" void func_ov006_0215759c(void* arg0, Struct_ov006_0215cc70* arg1, int arg2);
extern "C" void BuildKrakPotItemLists_ov006_02158de0(Struct_ov006_0215cc70_3* menu);
extern "C" unsigned int* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
struct SaveProgress_020a9ea4;
extern "C" void ResetSaveProgress_020a9ea4(SaveProgress_020a9ea4*);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int UpdateSaveProgress_020aad1c(void* progress, void* scratchBuffer, int saveOptions, int isQuickSave);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
#if defined(jpn)
struct Struct_0201099c_3;
#else
extern "C" void** FindNounInTable_020e5294(void* nounTable, int nounId);
#endif
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" void ExpandInflectionTags_020e4864(void* text, void* buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);
struct MenuLayout_02080f8c;
extern "C" void SetMenuLayoutTextString_02080f8c(MenuLayout_02080f8c*, int, int);
extern "C" void CapitalizeMenuLayoutText_020805f4(void* menuLayout, int textId);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void func_ov006_021571fc(char*);
struct MusicManager_02109bf4_2;
extern "C" void QueueJingle_0209c830(MusicManager_02109bf4_2*, int);
extern "C" void CloseMenuLayoutWindow_0207fdcc(MenuLayout_0207fdcc_2*, int);
extern "C" void func_ov006_0215728c(void*);

static inline short* inline_ov006_0215cc70_2(Struct_ov006_0215cc70_3* arg0) { return (short*)((char*)arg0 + 0x382); }
static inline short* inline_ov006_0215cc70_3(Struct_ov006_0215cc70_3* arg0) { return (short*)arg0; }
#if defined(jpn)
static inline Struct_ov006_0215cc70* inline_ov006_0215cc70_4(Struct_ov006_0215cc70_3* arg0) { return *(Struct_ov006_0215cc70**)((char*)arg0 + 0x2c); }
#else
static inline Struct_ov006_0215cc70* inline_ov006_0215cc70_4(Struct_ov006_0215cc70_3* arg0) { return *(Struct_ov006_0215cc70**)((char*)arg0 + 0x34); }
#endif

extern int gMusicManager_02109bf4;

// USA: UpdateKrakPotAlchemise_ov006_0215cc70
extern "C" ARM void UpdateKrakPotAlchemise_ov006_0215cc70(Struct_ov006_0215cc70_3* menu) {
    Struct_ov006_0215cc70_2* krakPotMainScreen = menu->pKrakPotMainScreen_10_;
    BackgroundLoader::GetInstance();

    if (menu->step_390_ == 0) {
        Struct_ov006_0215cc70* recipe;
        menu->isResultShown_3b4_ = 0;
        menu->batchCount_387_ = 0;
        recipe = func_ov006_0215fd60(menu, menu->ingredientIds_378_, menu->ingredientCounts_38c_, (int)&menu->batchCount_387_);
        menu->pRecipe_34_ = recipe;
        if (recipe != 0) {
            menu->recipeChance_382_ = func_ov006_02153f24(menu->recipeBook_74_, recipe->recipeId_0_);
            menu->step_390_++;
        } else {
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            menu->step_390_ = 0x78;
            menu->flags_394_ |= 0x20;
            menu->messageId_37e_ = 0xb;
            menu->messageStep_392_ = 0;
        }
    } else if (menu->step_390_ == 1) {
        func_ov006_0215a33c((Struct_ov006_0215a33c*)menu, 0);
        menu->step_390_++;
    } else if (menu->step_390_ == 2) {
        if (menu->spriteLoadTaskId_428_ == -1) {
            if (FinishKrakPotItemDataLoad_ov006_0215a384(menu, 0)) {
                func_ov006_0215fe34(menu, menu->resultItem_17c_);
            }
        } else if (func_ov006_0215fecc(menu)) {
            int equipRestrictions = GetEquipRestrictions_020dd4c4(GetProtagonistObjectIndex_020100a8(GameState::GetInstance()), menu->resultItem_17c_);
            menu->step_390_ = 5;
            if (equipRestrictions & 0x10) {
                menu->flags_394_ |= 0x20;
                menu->messageId_37e_ = menu->protagonistGender_396_ + 4;
                menu->messageStep_392_ = 0;
                menu->step_390_++;
            }
        }
    } else if (menu->step_390_ == 3) {
        func_ov006_02159db0(menu);
        menu->step_390_++;
    } else if (menu->step_390_ == 4) {
        int choice = func_ov006_02159e50(menu);
        if (choice != -1) {
            if (choice == 1) {
                menu->step_390_++;
            }
        } else {
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            menu->step_390_ = 0x78;
        }
    } else if (menu->step_390_ == 5) {
        if (func_ov006_021570b4((char*)krakPotMainScreen) == 0) {
            menu->flags_394_ &= ~0x40;
            bool hasAlchemiracleRecipe = false;
            if (menu->pRecipe_34_ != 0 && menu->pRecipe_34_->alchemiracleRecipeId_14_ > 0) {
                hasAlchemiracleRecipe = true;
            }
            if (hasAlchemiracleRecipe) {
                menu->recipeChance_382_ = func_ov006_02153f24(menu->recipeBook_74_, inline_ov006_0215cc70_4(menu)->alchemiracleRecipeId_14_);
                menu->messageId_37e_ = 0xd;
                menu->messageStep_392_ = 0;
                menu->flags_394_ |= 0x20;
                menu->step_390_++;
                if (NextRandomMax((Random*)GetBTRandom(), 10000) / 100 < menu->recipeChance_382_) {
                    menu->flags_394_ |= 0x40;
                }
                func_ov006_0215a33c((Struct_ov006_0215a33c*)menu, menu->inline_ov006_0215cc70());
            } else {
                HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0x10);
                HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0x11);
                HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 1);
                HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0);
                menu->pKrakPotMainScreen_10_->flags_ae2_ |= 0x10;
                menu->isItemInfoPanelHideRequested_432_ = 1;
                menu->waitCount_42d_ = 0;
                menu->nextStep_42e_ = 100;
                menu->step_390_ = 0x96;
            }
        }
    } else if (menu->step_390_ == 6) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu) && menu->spriteLoadTaskId_428_ == -1) {
            if (FinishKrakPotItemDataLoad_ov006_0215a384(menu, menu->inline_ov006_0215cc70())) {
                func_ov006_0215fe34(menu, menu->resultItem_17c_);
            }
        } else if (menu->spriteLoadTaskId_428_ != -1) {
            if (func_ov006_0215fecc(menu)) {
                menu->flags_394_ |= 0x20;
                menu->messageId_37e_ = menu->protagonistGender_396_ + 0xe;
                menu->messageStep_392_ = 0;
                menu->step_390_++;
            }
        }
    } else if (menu->step_390_ == 7) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            short messageId = 0x10;
            if (menu->recipeChance_382_ >= 3 && menu->recipeChance_382_ < 10) {
                messageId = 0x11;
            } else if (*inline_ov006_0215cc70_2(menu) >= 10 && *inline_ov006_0215cc70_2(menu) <= 99) {
                messageId = 0x12;
            } else if (inline_ov006_0215cc70_3(menu)[0x382 / 2] == 100) {
                messageId = menu->protagonistGender_396_ + 0x16;
            }
            menu->flags_394_ |= 0x20;
            menu->messageId_37e_ = messageId;
            menu->messageStep_392_ = 0;
            menu->step_390_++;
        }
    } else if (menu->step_390_ == 8) {
        if (func_ov006_021570b4((char*)krakPotMainScreen) == 0) {
            if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
                short messageId = 0x13;
                menu->step_390_++;
                if (menu->recipeChance_382_ == 100) {
                    menu->step_390_ = 0xb;
                    messageId = 0x18;
                }
                menu->flags_394_ |= 0x20;
                menu->messageId_37e_ = messageId;
                menu->messageStep_392_ = 0;
            }
        }
    } else if (menu->step_390_ == 9) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            menu->flags_394_ |= 0x20;
            menu->messageId_37e_ = 0x14;
            menu->messageStep_392_ = 0;
            menu->step_390_++;
        }
    } else if (menu->step_390_ == 10) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            menu->flags_394_ |= 0x20;
            menu->messageId_37e_ = 0x15;
            menu->messageStep_392_ = 0;
            menu->step_390_++;
        }
    } else if (menu->step_390_ == 0xb) {
        func_ov006_02159db0(menu);
        menu->step_390_++;
    } else if (menu->step_390_ == 0xc) {
        int choice = func_ov006_02159e50(menu);
        if (choice != -1) {
            if (choice == 1) {
                if (menu->inline_ov006_0215cc70()) {
                    RecordAlchemyRecipeMade_ov006_02153cbc(menu->recipeBook_74_, menu->pRecipe_34_->alchemiracleRecipeId_14_, menu->pRecipe_34_->recipeId_0_, menu->recipeList_14c_);
                } else {
                    RecordAlchemyRecipeMade_ov006_02153cbc(menu->recipeBook_74_, menu->pRecipe_34_->recipeId_0_, -1, menu->recipeList_14c_);
                }
                func_ov006_0215759c(menu->resultItem_17c_, menu->pRecipe_34_, menu->batchCount_387_);
                BuildKrakPotItemLists_ov006_02158de0(menu);
                menu->itemListTextId_364_ = -1;
                menu->step_390_++;
            }
        } else {
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            menu->flags_394_ = (menu->flags_394_ | 0x20) & ~0x40;
            ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0);
            menu->messageId_37e_ = 0x19;
            menu->messageStep_392_ = 0;
            menu->flags_394_ |= 0x20;
            menu->step_390_ = 0x5a;
        }
    } else if (menu->step_390_ == 0x5a) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0);
            menu->messageId_37e_ = 0x24;
            menu->messageStep_392_ = 0;
            menu->flags_394_ |= 0x20;
            menu->flags_394_ |= 0x100;
            menu->state_38f_ = 5;
            menu->step_390_ = 0;
        }
    } else if (menu->step_390_ == 0xd) {
        menu->messageId_37e_ = 0x36;
        menu->messageStep_392_ = 0;
        HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0);
        menu->step_390_++;
    } else if (menu->step_390_ == 0xe) {
        menu->flags_394_ |= 0x200;
        if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() <= 0) {
            SetGlobalFlags_020466e4(func_020d6c00(), 0x80);
            ResetSaveProgress_020a9ea4((SaveProgress_020a9ea4*)menu->progress_3c_);
            menu->step_390_++;
        }
    } else if (menu->step_390_ == 0xf) {
        int saveOptions;
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
        saveOptions = 8;
        if (IsLocalWirelessGuest_0202c540(func_0202ae18())) {
            saveOptions = 0x14;
        }
        if (UpdateSaveProgress_020aad1c(menu->progress_3c_, &g_fileScratchSpace, saveOptions, 0) == 1) {
            ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x80);
            menu->step_390_++;
            menu->flags_394_ &= ~0x200;
        }
        BackgroundLoader::RemoveLockGlobal();
    } else if (menu->step_390_ == 0x10) {
        menu->messageId_37e_ = 0x37;
        menu->messageStep_392_ = 0;
        menu->step_390_++;
    } else if (menu->step_390_ == 0x11) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            menu->messageId_37e_ = 0x1a;
            menu->messageStep_392_ = 0;
            menu->flags_394_ |= 0x20;
            ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0);
            menu->step_390_++;
        }
    } else if (menu->step_390_ == 0x12) {
        menu->blinkTimer_42c_ = 0;
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0x10);
            HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0x11);
            HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 1);
            HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0);
            menu->pKrakPotMainScreen_10_->flags_ae2_ |= 0x10;
            menu->isItemInfoPanelHideRequested_432_ = 1;
            menu->waitCount_42d_ = 0;
            menu->nextStep_42e_ = 0x13;
            menu->step_390_ = 0x96;
        }
    } else if (menu->step_390_ == 0x13) {
        krakPotMainScreen->flags_ae2_ |= 0x100;
        menu->step_390_++;
    } else if (menu->step_390_ == 0x14) {
        krakPotMainScreen->flags_ae2_ |= 0x200;
        menu->step_390_++;
    } else if (menu->step_390_ == 0x15) {
        void** noun;
        int jingleIndex;
        menu->isResultShown_3b4_ = 1;
#if defined(jpn)
        SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menu->pMenuLayout_14_, 0x7f,
                                   ((int)((StringList*)((Struct_0201099c_3*)menu->itemNames_164_))->GetString(menu->itemId_1ec_)));
#else
        noun = FindNounInTable_020e5294(menu->itemNames_170_, menu->itemId_1ec_);
        if (noun != 0) {
            memset(*menu->pRowNames_4_, 0, 0x80);
            ExpandInflectionTags_020e4864(*noun, *menu->pRowNames_4_, 1, 0, 0, 0);
            SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menu->pMenuLayout_14_, 0x7f, (int)(*menu->pRowNames_4_));
        }
        CapitalizeMenuLayoutText_020805f4(menu->pMenuLayout_14_, 0x7f);
#endif
        OpenMenuLayoutWindow_020813ec(menu->pMenuLayout_14_, 0x12);
        krakPotMainScreen->flags_ae2_ |= 0x400;
        menu->isJinglePlaying_42f_ = 1;
        jingleIndex = 0x3e;
        if (menu->inline_ov006_0215cc70()) {
            jingleIndex = 0x3f;
            func_ov006_021571fc((char*)menu->pKrakPotMainScreen_10_);
        }
        QueueJingle_0209c830((MusicManager_02109bf4_2*)&gMusicManager_02109bf4, jingleIndex);
        menu->messageId_37e_ = 0xc;
        menu->messageStep_392_ = 0;
        menu->step_390_++;
    } else if (menu->step_390_ == 0x16) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            menu->messageId_37e_ = 0x38;
            menu->messageStep_392_ = 0;
            menu->step_390_++;
        }
    } else if (menu->step_390_ == 0x17) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            short messageId;
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0x12);
            menu->isResultShown_3b4_ = 0;
            krakPotMainScreen->flags_ae2_ &= ~0x800;
            messageId = 0x1f;
            if (menu->inline_ov006_0215cc70()) {
                func_ov006_0215728c(menu->pKrakPotMainScreen_10_);
                messageId = menu->protagonistGender_396_ + 0x1b;
            }
            menu->flags_394_ |= 0x20;
            menu->messageId_37e_ = messageId;
            menu->messageStep_392_ = 0;
            menu->step_390_++;
        }
    } else if (menu->step_390_ == 0x18) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            short messageId = 0x20;
            if (menu->inline_ov006_0215cc70()) {
                messageId = menu->protagonistGender_396_ + 0x1d;
            }
            menu->flags_394_ |= 0x20;
            menu->messageId_37e_ = messageId;
            menu->messageStep_392_ = 0;
            menu->step_390_ = 0x78;
            menu->flags_394_ &= ~0x40;
        }
    } else if (menu->step_390_ == 100) {
        krakPotMainScreen->flags_ae2_ |= 0x100;
        menu->step_390_++;
    } else if (menu->step_390_ == 0x65) {
        krakPotMainScreen->flags_ae2_ |= 0x200;
        menu->step_390_++;
    } else if (menu->step_390_ == 0x66) {
        if (menu->pRecipe_34_ != 0) {
            void** noun;
            menu->isResultShown_3b4_ = 1;
#if defined(jpn)
            SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menu->pMenuLayout_14_, 0x7f,
                                       ((int)((StringList*)((Struct_0201099c_3*)menu->itemNames_164_))->GetString(menu->itemId_1ec_)));
#else
            noun = FindNounInTable_020e5294(menu->itemNames_170_, menu->itemId_1ec_);
            if (noun != 0) {
                memset(*menu->pRowNames_4_, 0, 0x80);
                ExpandInflectionTags_020e4864(*noun, *menu->pRowNames_4_, 1, 0, 0, 0);
                SetMenuLayoutTextString_02080f8c((MenuLayout_02080f8c*)menu->pMenuLayout_14_, 0x7f, (int)(*menu->pRowNames_4_));
            }
            CapitalizeMenuLayoutText_020805f4(menu->pMenuLayout_14_, 0x7f);
#endif
            OpenMenuLayoutWindow_020813ec(menu->pMenuLayout_14_, 0x12);
            RecordAlchemyRecipeMade_ov006_02153cbc(menu->recipeBook_74_, menu->pRecipe_34_->recipeId_0_, -1, menu->recipeList_14c_);
            func_ov006_0215759c(menu->resultItem_17c_, menu->pRecipe_34_, menu->batchCount_387_);
            BuildKrakPotItemLists_ov006_02158de0(menu);
            menu->itemListTextId_364_ = -1;
            menu->isJinglePlaying_42f_ = 1;
            QueueJingle_0209c830((MusicManager_02109bf4_2*)&gMusicManager_02109bf4, 0x3e);
            krakPotMainScreen->flags_ae2_ |= 0x400;
            HideMenuLayoutWindow_02080c04((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0);
            menu->messageId_37e_ = 0xc;
            menu->messageStep_392_ = 0;
            menu->step_390_++;
        } else {
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            func_ov006_02159094((Struct_ov006_02159094*)menu);
            menu->flags_394_ |= 0x20;
            menu->messageId_37e_ = 0xb;
            menu->messageStep_392_ = 0;
            menu->step_390_ = 0x78;
        }
    } else if (menu->step_390_ == 0x67) {
        if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            menu->messageId_37e_ = 0x38;
            menu->messageStep_392_ = 0;
            menu->step_390_ = 0x78;
        }
    } else if (menu->step_390_ == 0x78) {
        if (menu->isJinglePlaying_42f_ != 0) {
            menu->blinkTimer_42c_ = 0;
        } else if (IsKrakPotAnyInputPressed_ov006_02158c70(menu)) {
            CloseMenuLayoutWindow_0207fdcc((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0x12);
            krakPotMainScreen->flags_ae2_ &= ~0x800;
            ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)menu->pMenuLayout_14_, 0);
            menu->flags_394_ |= 0x20;
            menu->messageId_37e_ = 0x24;
            menu->messageStep_392_ = 0;
            menu->flags_394_ |= 0x100;
            menu->state_38f_ = 5;
            menu->step_390_ = 0;
        }
    } else if (menu->step_390_ == 0x96) {
        unsigned short* krakPotMainScreenFlags = &krakPotMainScreen->flags_ae2_;
        krakPotMainScreen->flags_ae2_ |= 0x2000;
        menu->waitCount_42d_++;
        if (menu->waitCount_42d_ >= 10) {
            menu->waitCount_42d_ = 0;
            *krakPotMainScreenFlags &= ~0x2000;
            *krakPotMainScreenFlags |= 0x80;
            menu->step_390_ = menu->nextStep_42e_;
        }
    }
}

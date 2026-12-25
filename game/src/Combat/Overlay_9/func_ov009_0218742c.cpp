#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "NitroSDK/ColorEffects.h"
#include "Util/Random.h"
#include "std_library_functions.h"
#include "Input/Input.h"
#include "Graphics/BGLayer.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct Struct_ov009_0218742c_7 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
    void inline_ov009_0218742c_3(int arg0) { unknown_0_0_ = arg0; }
};
struct Struct_01ff8b48_28 { char unknown_0_[32]; };
struct Struct_ov009_0218742c_9 {
    Struct_ov009_0218742c_7 stats_0_[4];
    char unknown_10_[0x5c];
    unsigned short maxHP_6c_;
    unsigned short maxMP_6e_;
    unsigned short attack_70_;
    unsigned short defense_72_;
    char unknown_74_[0xc4];
    int experience_138_[13];
    unsigned short levels_16c_[20];
    Struct_01ff8b48_28 equipment_194_[7];
    char unknown_274_[0x214];
    short equippedItems_488_[0x71];
    unsigned char color_56a_;
#if defined(jpn)
    char unknown_56b_[0x34d];
#else
    char unknown1_56b_[0x3e5];
#endif
    int vocation_950_;
};
struct Struct_ov009_0218742c { char unknown_0_[0x14c]; Struct_ov009_0218742c_7 unknown_14c_[5]; char unknown_160_[0xdc]; };
struct Struct_ov009_0218742c_2 { char unknown_0_[0x3c]; char unknown_3c_[0x18]; };
struct Struct_ov009_0218742c_3 { unsigned short spellId_0_; unsigned short level_2_; };
struct Struct_ov009_0218742c_4 { char unknown_0_[0x10c]; Struct_ov009_0218742c_3 spellsByVocation_10c_[13][20]; char unknown_51c_[0x34]; };
struct Struct_ov009_0218742c_5 {
    void* pSelectedKey_0_;
    char unknown_4_[0x1a];
    unsigned char unknown_1e_;
    char unknown_1f_;
    unsigned char unknown_20_;
    void inline_ov009_0218742c(unsigned char arg0) { unknown_1e_ = arg0; }
    void inline_ov009_0218742c_2(unsigned char arg0) { unknown_20_ = arg0; }
};
struct Struct_ov009_0218742c_6 {
#if defined(jpn)
    char unknown_0_[0xa0]; Struct_ov009_0218742c_5* unknown_a0_;
    char unknown_a4_[4]; char unknown_a8_[0xd4];
    char subScreenBGLayer_1b8_[0xfc]; char subWindowManager_2b4_[0x9a5];
    unsigned char subStep_c59_;
    char unknown_c1e_[0x12a];
#else
    char unknown1_0_[0xc0]; Struct_ov009_0218742c_5* pKeyboard_c0_;
    char unknown_c4_[4]; char itemTable_c8_[0xf0];
    char subScreenBGLayer_1b8_[0xfc]; char subWindowManager_2b4_[0x9a5];
    unsigned char subStep_c59_;
    char unknown_c5a_[0x12a];
#endif
    signed char choiceIndex_d84_;
    char unknown_d85_[3]; Struct_ov009_0218742c_9* pMemberData_d88_;
    char unknown_d8c_[9]; unsigned char isCompanion_d95_;
    char unknown_d96_[6]; unsigned int flags_d9c_;
    char unknown_da0_[2]; unsigned char vocation_da2_; unsigned char gender_da3_;
    char unknown_da4_[4]; unsigned char eyeColors_da8_[1];
};
#if defined(jpn)
struct Struct_ov009_0218742c_8 { char unknown_0_[0x6174]; unsigned char isHeroCreated_63d4_; };
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char*, int);
#else
struct Struct_ov009_0218742c_8 { char unknown_0_[0x63d4]; unsigned char isHeroCreated_63d4_; };
#endif
struct Struct_ov009_0218aac8 { unsigned char itemSlot_0_; unsigned char equipmentSlot_1_; unsigned char unknown_2_[5]; };
struct TextWindowManager_0205d81c; struct SoundEffectManager_02108760; struct Struct_0205c570; struct TextWindowManager_0205da38;
struct TextWindowManager_0205d6a0; struct BGLayer_0204b010; struct TextWindowManager_0205d1e0; struct TextWindowManager_0205d228;
struct TextWindowManager_0205d274; struct TextWindowManager_0205d2bc; struct ItemTable_0201099c_10; struct SpellTable_0201099c_18;
extern "C" void* func_020d6c00();
extern "C" void func_ov023_021d9f88(Struct_ov009_0218742c_6*);
extern "C" void SetTextWindowPalette_0205deb4(TextWindowManager_0205d81c*, int, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" int IsEntryTouchedAgain_0205da38(TextWindowManager_0205da38*, int);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(TextWindowManager_0205d1e0*);
extern "C" void DrawTextWindows_0205d228(TextWindowManager_0205d228*);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274*);
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc*);
extern "C" void SetCompanionCreationStep_ov009_021855dc(unsigned char*, int);
extern "C" void InitPattyMember_02086404(Struct_ov009_0218742c*);
extern "C" void SetVocation_02083ca0(unsigned char*, int);
extern "C" int sprintf(char*, const char*, ...);
extern "C" void ClearLevelEntries_0208247c(void*);
void* LoadFileIntoMemory(const char*, void*, unsigned int*);
extern "C" void ReadLevelEntries_02082490(void*, void*, unsigned int, int, int);
extern "C" void SetLevelStats_02083cbc(void*, void*, void*);
extern "C" void* FindItemData_020dedd0(ItemTable_0201099c_10*, int);
extern "C" void CalculatePartyMemberStats_02083e28(void*, int);
extern "C" void ClearPartyMemberFlagsAndRefillHPAndMP_020863c4(unsigned char*);
extern "C" void ClearSpellTable_0209a804(int*);
extern "C" void LoadSpellTable_0209a810(SpellTable_0201099c_18*, void*);
extern "C" void LearnSpell_02083b60(unsigned char*, int);
extern "C" void BuildPattyMember_020830cc(void*, Struct_ov009_0218742c*);
extern "C" void AddPattyMember_02086778(void*, Struct_ov009_0218742c*, unsigned char, unsigned char);
extern "C" void* func_ov003_0215f4fc(void*, const char*);
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern unsigned char data_ov009_0218a9b4[];
extern char data_ov009_0218ad2c[];
extern Struct_ov009_0218aac8 data_ov009_0218aac8[];
extern char data_ov009_0218ad26[];

inline Struct_ov009_0218742c_7* inline_ov009_0218742c_4(Struct_ov009_0218742c* arg0) { return arg0->unknown_14c_; }

// USA: UpdateCompanionCreationConfirmation_ov009_0218742c
extern "C" ARM void UpdateCompanionCreationConfirmation_ov009_0218742c(Struct_ov009_0218742c_6* menu) {
    GameState* gameState = GameState::GetInstance();
    func_020d6c00();
    unsigned int subStep = menu->subStep_c59_;
    if (subStep == 0) {
        func_ov023_021d9f88(menu);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 3, 2);
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 5, 0);
        ++menu->subStep_c59_;
    } else if (subStep == 1) {
        menu->flags_d9c_ |= 0x2000;
        ColorEffect_ConfigureBrightnessAdjust(0x04001050, 1, -8);
        menu->flags_d9c_ &= ~0x1000000;
        ++menu->subStep_c59_;
    } else if (subStep == 2) {
        menu->choiceIndex_d84_ = GetCursorIndex_0205d794((Struct_0205c570*)menu->subWindowManager_2b4_);
        int isCancelled = 0;
        int isEntryTouchedAgain = IsEntryTouchedAgain_0205da38((TextWindowManager_0205da38*)menu->subWindowManager_2b4_, 0x14);
        int isAPressed = g_keyManager.TestKeysPressed(1);
        int isXPressed = g_keyManager.TestKeysPressed(0x400);
        if (isEntryTouchedAgain | (isAPressed | isXPressed)) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            switch (menu->choiceIndex_d84_) {
            case 0: ++menu->subStep_c59_; break;
            case 1: isCancelled = 1; break;
            }
        } else if (g_keyManager.TestKeysPressed(2)) isCancelled = 1;
        if (menu->subStep_c59_ == 3) {
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)menu->subWindowManager_2b4_, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 3, 2);
#if defined(jpn)
            menu->flags_d9c_ &= ~0x20;
            menu->flags_d9c_ &= ~0x40;
#else
            menu->flags_d9c_ &= ~0x60;
#endif
        } else if (isCancelled) {
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)menu->subWindowManager_2b4_, 0);
#if defined(jpn)
            menu->flags_d9c_ &= ~0x20;
            menu->flags_d9c_ &= ~0x40;
#else
            menu->flags_d9c_ &= ~0x60;
#endif
            menu->subStep_c59_ = 255;
        }
    } else if (subStep == 3) {
        ((BGLayer*)((BGLayer_0204b010*)menu->subScreenBGLayer_1b8_))->PrepareIndexBuffer((void*)(0));
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->SetTileInRectangle(0, 0, 0, 32, 25, 0);
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->CleanIndexBufferCache((const void*)(0));
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->UploadIndexBuffer((const void*)(0));
        if (menu->isCompanion_d95_ == 0) {
            Struct_ov009_0218742c_9* heroData = menu->pMemberData_d88_;
            heroData->color_56a_ = data_ov009_0218a9b4[menu->eyeColors_da8_[menu->gender_da3_]];
            ((Struct_ov009_0218742c_8*)gameState)->isHeroCreated_63d4_ = 1;
            ColorEffect_ConfigureBrightnessAdjust(0x04001050, 1, 0);
            SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 3, 0);
            ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)menu->subWindowManager_2b4_);
            DrawTextWindows_0205d228((TextWindowManager_0205d228*)menu->subWindowManager_2b4_);
            FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)menu->subWindowManager_2b4_);
            CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)menu->subWindowManager_2b4_);
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 10);
#if defined(jpn)
        } else if (menu->isCompanion_d95_ == 1) {
            void* var7 = GetParty_02010828(gameState);
            Struct_ov009_0218742c var8;
            InitPattyMember_02086404(&var8);
            SetVocation_02083ca0((unsigned char*)menu->pMemberData_d88_, menu->vocation_da2_);
            menu->pMemberData_d88_->experience_138_[menu->vocation_da2_] = 0;
            menu->pMemberData_d88_->levels_16c_[menu->vocation_da2_] = 1;
            menu->pMemberData_d88_->color_56a_ = NextRandomMax(GetBTRandom(), 16);
            char var9[32];
            int var10 = menu->pMemberData_d88_->vocation_950_;
            sprintf(var9, data_ov009_0218ad2c, var10);
            Struct_ov009_0218742c_2 var11;
            ClearLevelEntries_0208247c(&var11);
            BackgroundLoader::AddLockGlobal();
            unsigned int var12;
            void* var13 = LoadFileIntoMemory(var9, g_fileScratchSpace, &var12);
            if (var13) ReadLevelEntries_02082490(&var11, var13, var12, menu->pMemberData_d88_->levels_16c_[menu->vocation_da2_], 0);
            SetLevelStats_02083cbc(menu->pMemberData_d88_, &var11, var11.unknown_3c_);
            BackgroundLoader::RemoveLockGlobal();
            short* var14 = menu->pMemberData_d88_->equippedItems_488_;
            for (int var15 = 0; var15 < 7; ++var15) {
                void* var16 = FindItemData_020dedd0((ItemTable_0201099c_10*)menu->unknown_a8_, var14[data_ov009_0218aac8[var15].itemSlot_0_]);
                if (var16) memcpy(&menu->pMemberData_d88_->equipment_194_[data_ov009_0218aac8[var15].equipmentSlot_1_], var16, 32);
            }
            CalculatePartyMemberStats_02083e28(menu->pMemberData_d88_, 0);
            ClearPartyMemberFlagsAndRefillHPAndMP_020863c4((unsigned char*)menu->pMemberData_d88_);
            Struct_ov009_0218742c_7* var17 = inline_ov009_0218742c_4(&var8);
            Struct_ov009_0218742c_9* var18 = menu->pMemberData_d88_;
            var17[0].unknown_0_0_ = var18->stats_0_[0].unknown_0_0_;
            var17[0].unknown_1_2_ = var18->stats_0_[0].unknown_1_2_;
            var17[0].unknown_2_4_ = var18->stats_0_[0].unknown_2_4_;
            var17[1].unknown_0_0_ = var18->stats_0_[1].unknown_0_0_;
            var17[1].unknown_1_2_ = var18->stats_0_[1].unknown_1_2_;
            var17[1].unknown_2_4_ = var18->stats_0_[1].unknown_2_4_;
            var17[2].unknown_0_0_ = var18->stats_0_[2].unknown_0_0_;
            var17[2].unknown_1_2_ = var18->maxHP_6c_;
            var17[2].unknown_2_4_ = var18->maxMP_6e_;
            var17[3].inline_ov009_0218742c_3(var18->maxHP_6c_);
            var17[3].unknown_1_2_ = var18->maxMP_6e_;
            var17[3].unknown_2_4_ = var18->attack_70_;
            var17[4].unknown_0_0_ = var18->defense_72_;
            var17[4].unknown_1_2_ = var18->stats_0_[3].unknown_0_0_;
            int var19;
            ClearSpellTable_0209a804(&var19);
            Struct_ov009_0218742c_4 var20;
            LoadSpellTable_0209a810((SpellTable_0201099c_18*)&var19, &var20);
            unsigned char var21 = menu->pMemberData_d88_->vocation_950_;
            unsigned char var22 = menu->pMemberData_d88_->levels_16c_[menu->pMemberData_d88_->vocation_950_];
            Struct_ov009_0218742c_3* var23 = var20.spellsByVocation_10c_[var21];
            for (int var24 = 0; var24 < 20; ++var24) {
                if (var22 >= var23[var24].level_2_ && var23[var24].level_2_ != 0)
                    LearnSpell_02083b60((unsigned char*)menu->pMemberData_d88_, var23[var24].spellId_0_);
            }
            BuildPattyMember_020830cc(menu->pMemberData_d88_, &var8);
            AddPattyMember_02086778(var7, &var8, 0, 0);
            menu->flags_d9c_ |= 0x400;
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 11);
        }
#else
        } else if (menu->isCompanion_d95_ == 1) {
            Struct_ov009_0218742c_9* memberData = menu->pMemberData_d88_;
            void* party = GetParty_02010828(gameState);
            Struct_ov009_0218742c pattyMember;
            InitPattyMember_02086404(&pattyMember);
            SetVocation_02083ca0((unsigned char*)memberData, menu->vocation_da2_);
            memberData->experience_138_[menu->vocation_da2_] = 0;
            memberData->levels_16c_[menu->vocation_da2_] = 1;
            memberData->color_56a_ = NextRandomMax(GetBTRandom(), 16);
            char levelFileName[32];
            int vocation = memberData->vocation_950_;
            sprintf(levelFileName, data_ov009_0218ad2c, vocation);
            Struct_ov009_0218742c_2 levelEntries;
            ClearLevelEntries_0208247c(&levelEntries);
            BackgroundLoader::AddLockGlobal();
            unsigned int levelFileSize;
            void* levelFile = LoadFileIntoMemory(levelFileName, g_fileScratchSpace, &levelFileSize);
            if (levelFile) ReadLevelEntries_02082490(&levelEntries, levelFile, levelFileSize, memberData->levels_16c_[menu->vocation_da2_], 0);
            SetLevelStats_02083cbc(memberData, &levelEntries, levelEntries.unknown_3c_);
            BackgroundLoader::RemoveLockGlobal();
            short* equippedItems = memberData->equippedItems_488_;
            for (int i = 0; i < 7; ++i) {
                void* itemData = FindItemData_020dedd0((ItemTable_0201099c_10*)menu->itemTable_c8_, equippedItems[data_ov009_0218aac8[i].itemSlot_0_]);
                if (itemData) memcpy(&memberData->equipment_194_[data_ov009_0218aac8[i].equipmentSlot_1_], itemData, 32);
            }
            CalculatePartyMemberStats_02083e28(memberData, 0);
            ClearPartyMemberFlagsAndRefillHPAndMP_020863c4((unsigned char*)memberData);
            Struct_ov009_0218742c_7* packedStats = inline_ov009_0218742c_4(&pattyMember);
            packedStats[0].unknown_0_0_ = memberData->stats_0_[0].unknown_0_0_;
            packedStats[0].unknown_1_2_ = memberData->stats_0_[0].unknown_1_2_;
            packedStats[0].unknown_2_4_ = memberData->stats_0_[0].unknown_2_4_;
            packedStats[1].unknown_0_0_ = memberData->stats_0_[1].unknown_0_0_;
            packedStats[1].unknown_1_2_ = memberData->stats_0_[1].unknown_1_2_;
            packedStats[1].unknown_2_4_ = memberData->stats_0_[1].unknown_2_4_;
            packedStats[2].unknown_0_0_ = memberData->stats_0_[2].unknown_0_0_;
            packedStats[2].unknown_1_2_ = memberData->maxHP_6c_;
            packedStats[2].unknown_2_4_ = memberData->maxMP_6e_;
            packedStats[3].inline_ov009_0218742c_3(memberData->maxHP_6c_);
            packedStats[3].unknown_1_2_ = memberData->maxMP_6e_;
            packedStats[3].unknown_2_4_ = memberData->attack_70_;
            packedStats[4].unknown_0_0_ = memberData->defense_72_;
            packedStats[4].unknown_1_2_ = memberData->stats_0_[3].unknown_0_0_;
            int spellTable;
            ClearSpellTable_0209a804(&spellTable);
            Struct_ov009_0218742c_4 spellTableData;
            LoadSpellTable_0209a810((SpellTable_0201099c_18*)&spellTable, &spellTableData);
            unsigned char spellVocation = memberData->vocation_950_;
            unsigned char level = memberData->levels_16c_[memberData->vocation_950_];
            Struct_ov009_0218742c_3* vocationSpells = spellTableData.spellsByVocation_10c_[spellVocation];
            for (int i = 0; i < 20; ++i) {
                if (level >= vocationSpells[i].level_2_ && vocationSpells[i].level_2_ != 0)
                    LearnSpell_02083b60((unsigned char*)memberData, vocationSpells[i].spellId_0_);
            }
            BuildPattyMember_020830cc(memberData, &pattyMember);
            AddPattyMember_02086778(party, &pattyMember, 0, 0);
            menu->flags_d9c_ |= 0x400;
            SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 11);
        }
#endif
    } else if (subStep == 255) {
        ((BGLayer*)((BGLayer_0204b010*)menu->subScreenBGLayer_1b8_))->PrepareIndexBuffer((void*)(0));
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->SetTileInRectangle(0, 0, 0, 32, 25, 0);
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->CleanIndexBufferCache((const void*)(0));
        ((BGLayer*)(menu->subScreenBGLayer_1b8_))->UploadIndexBuffer((const void*)(0));
        ColorEffect_ConfigureBrightnessAdjust(0x04001050, 1, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 3, 0);
        SetTextWindowPalette_0205deb4((TextWindowManager_0205d81c*)menu->subWindowManager_2b4_, 2, 0);
#if defined(jpn)
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 8);
#else
        void* firstKey = func_ov003_0215f4fc(menu->pKeyboard_c0_, data_ov009_0218ad26);
        if (firstKey) menu->pKeyboard_c0_->pSelectedKey_0_ = firstKey;
        menu->pKeyboard_c0_->inline_ov009_0218742c(1);
        menu->pKeyboard_c0_->inline_ov009_0218742c_2(0);
        SetCompanionCreationStep_ov009_021855dc((unsigned char*)menu, 8);
        menu->subStep_c59_ = 1;
#endif
    }
}

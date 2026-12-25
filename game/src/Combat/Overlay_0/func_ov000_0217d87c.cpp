#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

#if defined(jpn)
extern "C" void* func_020e08f0(int arg0, unsigned int* arg1);
#endif

struct Struct_0205c570;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205d6a0;
struct TextWindowManager_0205d81c;
struct TextWindowManager_0205def8;
struct Struct_ov000_021735d0_2;
struct Struct_ov000_021735d0_3;

struct Struct_ov000_0217d674 {
    char unknown_0_[0x10];
    unsigned char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[0x24 - 0x19];
    unsigned char flags_24_;
#if defined(jpn)
    char unknown_25_[0xc7 - 0x25];
#else
    char unknown1_25_[0x87 - 0x25];
#endif
    unsigned char isInParty_87_;
};

struct Struct_ov000_02178d28_2 {
    char unknown_0_[0x26];
    char itemIds_26_[0x66 - 0x26];
    short itemCount_66_;
    char unknown_68_[0x70 - 0x68];
    signed char partyOrder_70_[0x17c - 0x70];
    int selectedMemberIndex_17c_;
    char unknown_180_[0x188 - 0x180];
    char unknown_188_[0x240 - 0x188];
    unsigned char cursorMarkWindowId_240_;
    char unknown_241_[0x956 - 0x241];
    unsigned char confirmDelayCount_956_;
#if defined(jpn)
    char unknown_957_[0x1f98 - 0x957];
#else
    char unknown1_957_[0x1d60 - 0x957];
#endif
    unsigned char windowStack_1d60_[8];
    signed char windowStackTop_1d68_;
    char unknown_1d69_[2];
    signed char memberListRow_1d6b_;
    char unknown_1d6c_[2];
    signed char weaponTypeRow_1d6e_;
    unsigned char unknown_1d6f_;
    char unknown_1d70_[2];
    unsigned short flags_1d72_;
};

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern const char* data_020f2a34;
extern const char* data_020f2a2c;

extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" struct Struct_ov000_021735d0_2* GetSelectedMemberPanel_ov000_0217f8c0(Struct_ov000_021735d0_3*);
extern "C" int IsBattleMenuCancelPressed_ov000_0217c5f4(void*);
extern "C" void UpdateTextWindowPageNumberShown_ov000_0217a9d0(int, int, int, TextWindowManager_0205d81c*);
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8*, int, int);
extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int*);
extern "C" int func_ov000_0218158c(void* arg0, int arg1);
extern "C" void func_020de848(void* arg0);
extern "C" int LoadItemTableByIds_020de9a4(void* itemTable, void* allocator, void* fileData, unsigned int fileSize, void* itemIds, unsigned short itemIdCount);
extern "C" int func_0207c984(void* arg0, int arg1, int arg2, void* arg3, void* arg4);
extern "C" int IsBattleMenuConfirmPressed_ov000_0217c594(Struct_ov000_02178d28_2* battleUI, int delay);
extern "C" Struct_ov000_0217d674* FindPartyMemberPanel_ov000_02161318(Struct_ov000_02178d28_2* battleUI, int memberIndex);
extern "C" void ExpandSelectedMemberPanel_ov000_02175258(Struct_ov000_02178d28_2* battleUI);
extern "C" void OpenPanelMenu_ov000_02176634(Struct_ov000_02178d28_2* battleUI, void* panel, int windowId, int panelCount, int enemyTargetCount);
extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(Struct_ov000_02178d28_2* battleUI, int panelCount, int enemyTargetCount);

// USA: UpdateBattleWeaponTypeMenu_ov000_0217d87c
extern "C" ARM void UpdateBattleWeaponTypeMenu_ov000_0217d87c(Struct_ov000_02178d28_2* battleUI, int panelCount, int enemyTargetCount) {
    battleUI->flags_1d72_ |= 0x100;
    signed char previousRow = battleUI->weaponTypeRow_1d6e_;
    int row = GetCursorIndex_0205d794((Struct_0205c570*)battleUI->unknown_188_);
    battleUI->weaponTypeRow_1d6e_ = row;
    int memberIndex = battleUI->partyOrder_70_[battleUI->memberListRow_1d6b_];
    if (previousRow != row) {
        return;
    }
    if (IsBattleMenuConfirmPressed_ov000_0217c594(battleUI, 5) != 0) {
        battleUI->confirmDelayCount_956_ = 0;
        GameState* gameState = GameState::GetInstance();
        unsigned char* party = (unsigned char*)GetParty_02010828(gameState);
        int weaponType = func_ov000_0218158c(battleUI, battleUI->weaponTypeRow_1d6e_);
        if (func_0207c984(party + 0x1d4, memberIndex, weaponType & 0xff, battleUI->itemIds_26_, &battleUI->itemCount_66_) != 0) {
            return;
        }
        battleUI->cursorMarkWindowId_240_ = 6;
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        BackgroundLoader::AddLockGlobal();
#if defined(jpn)
        ((SafeAllocator*)((char*)battleUI + 0x1bf8))->Reset();
#else
        ((SafeAllocator*)((char*)battleUI + 0x1af8))->Reset();
#endif
        func_020de848((char*)battleUI + 0x100);
        unsigned int fileSize;
#if defined(jpn)
        void* fileData = func_020e08f0(0, &fileSize);
#else
        void* fileData = ExtractFileFromGP2((const char*)(data_020f2a34), (const char*)(data_020f2a2c), (unsigned int*)(&fileSize));
#endif
        if (fileData != NULL) {
#if defined(jpn)
            LoadItemTableByIds_020de9a4((char*)battleUI + 0x100, battleUI->itemIds_26_ + 0x1bd2, fileData, fileSize, battleUI->itemIds_26_, battleUI->itemCount_66_);
#else
            LoadItemTableByIds_020de9a4((char*)battleUI + 0x100, battleUI->itemIds_26_ + 0x1ad2, fileData, fileSize, battleUI->itemIds_26_, battleUI->itemCount_66_);
#endif
        }
        BackgroundLoader::RemoveLockGlobal();
        battleUI->unknown_1d6f_ = 0;
        battleUI->windowStackTop_1d68_ = battleUI->windowStackTop_1d68_ + 1;
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 7;
        OpenPanelMenu_ov000_02176634(battleUI, GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)battleUI), 7, panelCount, enemyTargetCount);
        UpdateTextWindowPageNumberShown_ov000_0217a9d0(7, battleUI->itemCount_66_, 4, (TextWindowManager_0205d81c*)battleUI->unknown_188_);
    } else if (IsBattleMenuCancelPressed_ov000_0217c5f4(battleUI) != 0) {
        battleUI->confirmDelayCount_956_ = 0;
        Struct_ov000_0217d674* memberPanel = FindPartyMemberPanel_ov000_02161318(battleUI, memberIndex);
        if (memberPanel == NULL) {
            return;
        }
        if (IsPanelMemberIncapacitated_ov000_021719f8((int*)memberPanel) != 0) {
            memberPanel->windowStack_10_[memberPanel->windowStackTop_18_] = 100;
            memberPanel->flags_24_ &= ~4;
        }
        GameState* gameState = GameState::GetInstance();
        unsigned char memberCount = ((unsigned char*)GetParty_02010828(gameState))[0xf7c];
        for (unsigned char i = 0; i < memberCount; i++) {
            int orderedMemberIndex = battleUI->partyOrder_70_[i];
            Struct_ov000_0217d674* panel = FindPartyMemberPanel_ov000_02161318(battleUI, orderedMemberIndex);
            if (panel == NULL) {
                continue;
            }
            if (IsPanelMemberIncapacitated_ov000_021719f8((int*)panel) != 0) {
                continue;
            }
            if (panel->isInParty_87_ != 0) {
                battleUI->selectedMemberIndex_17c_ = orderedMemberIndex;
                break;
            }
        }
        ExpandSelectedMemberPanel_ov000_02175258(battleUI);
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)battleUI->unknown_188_, 0);
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0;
        battleUI->windowStackTop_1d68_ = battleUI->windowStackTop_1d68_ - 1;
        ConfigureBattleMenuCursors_ov000_0217c638(battleUI, panelCount, enemyTargetCount);
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->unknown_188_, 1, 1);
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->unknown_188_, 1, 2);
        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)battleUI->unknown_188_, 1, 5);
    }
}

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_0205c570;
struct TextWindowManager_0205def8;
struct SoundEffectManager_02108760;

extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
extern "C" void SetTextWindowVisible_0205def8(struct TextWindowManager_0205def8* windowManager, int isVisible, int windowId);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" int func_ov000_0217c4e8(void* arg0, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void ChoosePanelAbility_ov000_021716d0(void* panel);
extern "C" void* func_02053c6c(unsigned char* arg0);
extern "C" int IsPanelMenuCancelPressed_ov000_0217ab48(void* panel);
extern "C" void ClosePanelMenuWindow_ov000_0217629c(void* panel);
extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(void* panel, int panelCount, int enemyTargetCount);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(void* battleUI, void* panel, int windowId, int panelCount, int enemyTargetCount, int hasCursorMark);

struct Struct_ov000_0217b6d0_4 {
    char unknown_0_[0x188];
#if defined(jpn)
    char windowManager_188_[0x1faa - 0x188];
#else
    char windowManager_188_[0x1d72 - 0x188];
#endif
    unsigned short flags_1d72_;
};

struct Struct_ov000_02184294_5 {
#if defined(jpn)
    Struct_ov000_0217b6d0_4* pBattleUI_0_;
    int enemyTargetCount_4_;
    int panelCount_8_;
    Struct_ov000_0217b6d0_4* const& inline_ov000_0217b6d0() const {
        return pBattleUI_0_;
    }
#else
    int enemyTargetCount_0_;
    int panelCount_4_;
    Struct_ov000_0217b6d0_4* pBattleUI_8_;
#endif
    short unknown_c_;
};

struct Struct_ov000_0217b6d0 {
#if defined(jpn)
    char unknown_0_[0x8ca];
#else
    char unknown1_0_[0x962];
#endif
    unsigned short savedAbilityId_962_;
};

struct Struct_ov000_0217b6d0_2 {
    char unknown_0_[0xb8];
    unsigned char cursorMarkWindowId_b8_;
};

struct Struct_ov000_0217b6d0_3 {
    char unknown_0_[0x10];
    signed char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[0x1e - 0x19];
    short abilityIndex_1e_;
    char unknown_20_[0x26 - 0x20];
    unsigned short actionId_26_;
    char unknown_28_[0x38 - 0x28];
    Struct_ov000_0217b6d0_2* pWindowManager_38_;
    char unknown_3c_[0x4c - 0x3c];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x484 - 0x50];
#else
    char unknown1_50_[0x444 - 0x50];
#endif
    unsigned char isTargetListReopening_444_;
#if defined(jpn)
    const short& inline_ov000_0217b6d0_2() const {
        return abilityIndex_1e_;
    }
#endif
};

extern Struct_ov000_02184294_5 data_ov000_02184294;
extern char gSoundEffectManager_02108760;

#if defined(jpn)
// USA: UpdatePanelAbilityMenu_ov000_0217b6d0
extern "C" ARM int UpdatePanelAbilityMenu_ov000_0217b6d0(Struct_ov000_0217b6d0_3* panel, int panelCount, int enemyTargetCount) {
    Struct_ov000_0217b6d0_4* battleUI;
    enum Enum_ov000_0217b518 { Enum_ov000_0217b518_m32768 = -32768, Enum_ov000_0217b518_32767 = 32767 };
    Enum_ov000_0217b518 abilityIndex;
    data_ov000_02184294.pBattleUI_0_->flags_1d72_ |= 0x100;
    const short previousIndex = panel->inline_ov000_0217b6d0_2();
    abilityIndex = (Enum_ov000_0217b518)(short)GetCursorIndex_0205d794((struct Struct_0205c570*)panel->pWindowManager_38_);
    panel->abilityIndex_1e_ = abilityIndex;
    {
    battleUI = data_ov000_02184294.inline_ov000_0217b6d0();
    SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 1, 0x23);
    if (previousIndex != abilityIndex) {
        return -1;
    }
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    bool isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)panel->pWindowManager_38_, 0x14)) != 0;
    if (isConfirmed || panel->isTargetListReopening_444_ != 0) {
        if (!func_ov000_0217c4e8(panel, abilityIndex)) {
            return panel->windowStack_10_[panel->windowStackTop_18_];
        }
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 0, 0x23);
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        ChoosePanelAbility_ov000_021716d0(panel);
        GameObject* partyMember = GameState::GetInstance()->GetPartyMemberByIndex(panel->memberIndex_4c_);
        if (partyMember != NULL) {
            Struct_ov000_0217b6d0* memberData = (Struct_ov000_0217b6d0*)func_02053c6c((unsigned char*)partyMember);
            if (memberData != NULL) {
                memberData->savedAbilityId_962_ = panel->actionId_26_;
            }
        }
        if (panel->windowStack_10_[panel->windowStackTop_18_] != 0x64) {
            panel->pWindowManager_38_->cursorMarkWindowId_b8_ = 0x10;
        }
        return panel->windowStack_10_[panel->windowStackTop_18_];
    }
    if (IsPanelMenuCancelPressed_ov000_0217ab48(panel)) {
        ClosePanelMenuWindow_ov000_0217629c(panel);
        panel->windowStack_10_[panel->windowStackTop_18_] = 0;
        panel->windowStackTop_18_--;
        panel->abilityIndex_1e_ = -1;
        panel->actionId_26_ = 0;
        ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
        RebuildBattleMenuWindowText_ov000_02176e3c(data_ov000_02184294.pBattleUI_0_, panel, panel->windowStack_10_[panel->windowStackTop_18_], data_ov000_02184294.panelCount_8_, data_ov000_02184294.enemyTargetCount_4_, 0);
    }
    return -1;
    }
}
#else
// USA: UpdatePanelAbilityMenu_ov000_0217b6d0
extern "C" ARM int UpdatePanelAbilityMenu_ov000_0217b6d0(Struct_ov000_0217b6d0_3* panel, int panelCount, int enemyTargetCount) {
    Struct_ov000_0217b6d0_4* battleUI;
    short abilityIndex;
    data_ov000_02184294.pBattleUI_8_->flags_1d72_ |= 0x100;
    short previousIndex = panel->abilityIndex_1e_;
    abilityIndex = GetCursorIndex_0205d794((struct Struct_0205c570*)panel->pWindowManager_38_);
    panel->abilityIndex_1e_ = abilityIndex;
    battleUI = data_ov000_02184294.pBattleUI_8_;
    SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 1, 0x23);
    if (previousIndex != abilityIndex) {
        return -1;
    }
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)panel->pWindowManager_38_, 0x14)) != 0;
    if (isConfirmed || panel->isTargetListReopening_444_ != 0) {
        if (!func_ov000_0217c4e8(panel, abilityIndex)) {
            return panel->windowStack_10_[panel->windowStackTop_18_];
        }
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 0, 0x23);
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        ChoosePanelAbility_ov000_021716d0(panel);
        GameObject* partyMember = GameState::GetInstance()->GetPartyMemberByIndex(panel->memberIndex_4c_);
        if (partyMember != NULL) {
            Struct_ov000_0217b6d0* memberData = (Struct_ov000_0217b6d0*)func_02053c6c((unsigned char*)partyMember);
            if (memberData != NULL) {
                memberData->savedAbilityId_962_ = panel->actionId_26_;
            }
        }
        if (panel->windowStack_10_[panel->windowStackTop_18_] != 0x64) {
            panel->pWindowManager_38_->cursorMarkWindowId_b8_ = 0x10;
        }
        return panel->windowStack_10_[panel->windowStackTop_18_];
    }
    if (IsPanelMenuCancelPressed_ov000_0217ab48(panel)) {
        ClosePanelMenuWindow_ov000_0217629c(panel);
        panel->windowStack_10_[panel->windowStackTop_18_] = 0;
        panel->windowStackTop_18_--;
        panel->abilityIndex_1e_ = -1;
        panel->actionId_26_ = 0;
        ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
        RebuildBattleMenuWindowText_ov000_02176e3c(data_ov000_02184294.pBattleUI_8_, panel, panel->windowStack_10_[panel->windowStackTop_18_], data_ov000_02184294.panelCount_4_, data_ov000_02184294.enemyTargetCount_0_, 0);
    }
    return -1;
}
#endif

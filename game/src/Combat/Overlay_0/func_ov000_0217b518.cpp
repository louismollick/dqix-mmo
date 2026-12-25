#include <globaldefs.h>
#include <GameState/GameState.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_0205c570;
struct TextWindowManager_0205def8;
struct SoundEffectManager_02108760;

struct Struct_ov000_0217b518 {
    unsigned char unknown_0_[0x188];
#if defined(jpn)
    unsigned char windowManager_188_[0x1faa - 0x188];
#else
    unsigned char windowManager_188_[0x1bea];
#endif
    unsigned short flags_1d72_;
};

struct Struct_ov000_02184294_4 {
#if defined(jpn)
    Struct_ov000_0217b518* pBattleUI_0_;
    int enemyTargetCount_4_;
    int panelCount_8_;
    Struct_ov000_0217b518* const& inline_ov000_0217b518_2() const {
        return pBattleUI_0_;
    }
#else
    int enemyTargetCount_0_;
    int panelCount_4_;
    Struct_ov000_0217b518* pBattleUI_8_;
#endif
};

struct Struct_ov000_0217b518_2 {
    unsigned char unknown_0_[0xb8];
    unsigned char cursorMarkWindowId_b8_;
};

struct Struct_ov000_0217b518_3 {
    unsigned char unknown_0_[0x10];
    signed char windowStack_10_[8];
    signed char windowStackTop_18_;
    unsigned char unknown_19_[7];
    signed char spellIndex_20_;
    unsigned char unknown_21_[5];
    unsigned short actionId_26_;
    unsigned char unknown_28_[0x10];
    Struct_ov000_0217b518_2* pWindowManager_38_;
    unsigned char unknown_3c_[0x10];
    int memberIndex_4c_;
#if defined(jpn)
    unsigned char unknown_50_[0x434];
#else
    unsigned char unknown1_50_[0x3f4];
#endif
    unsigned char isTargetListReopening_444_;
#if defined(jpn)
    const signed char& inline_ov000_0217b518() const {
        return spellIndex_20_;
    }
#endif
};

extern Struct_ov000_02184294_4 data_ov000_02184294;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;

extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
extern "C" void SetTextWindowVisible_0205def8(struct TextWindowManager_0205def8* windowManager, int isVisible, int windowId);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" unsigned char* func_02053c6c(unsigned char* arg0);
extern "C" int IsPanelMenuCancelPressed_ov000_0217ab48(void* panel);
extern "C" void ChoosePanelSpell_ov000_02171458(Struct_ov000_0217b518_3* panel);
extern "C" void ClosePanelMenuWindow_ov000_0217629c(Struct_ov000_0217b518_3* panel);
extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(Struct_ov000_0217b518_3* panel, int panelCount, int enemyTargetCount);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(Struct_ov000_0217b518* battleUI, Struct_ov000_0217b518_3* panel, int windowId, int panelCount, int enemyTargetCount, int hasCursorMark);

#if defined(jpn)
// USA: UpdatePanelSpellMenu_ov000_0217b518
extern "C" ARM int UpdatePanelSpellMenu_ov000_0217b518(Struct_ov000_0217b518_3* panel, int panelCount, int enemyTargetCount)
{
    Struct_ov000_0217b518* battleUI;
    enum Enum_ov000_0217b518 { Enum_ov000_0217b518_m128 = -128, Enum_ov000_0217b518_127 = 127 };
    Enum_ov000_0217b518 spellIndex;
    data_ov000_02184294.pBattleUI_0_->flags_1d72_ |= 0x100;
    const signed char previousIndex = panel->inline_ov000_0217b518();
    spellIndex = (Enum_ov000_0217b518)(signed char)GetCursorIndex_0205d794((struct Struct_0205c570*)panel->pWindowManager_38_);
    panel->spellIndex_20_ = spellIndex;
    {
    battleUI = data_ov000_02184294.inline_ov000_0217b518_2();
    SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 1, 0x22);
    if (previousIndex != spellIndex) {
        return -1;
    }
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    bool isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)panel->pWindowManager_38_, 0x14)) ? 1 : 0;
    if (isConfirmed || panel->isTargetListReopening_444_) {
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 0, 0x22);
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        ChoosePanelSpell_ov000_02171458(panel);
        GameObject* partyMember = GameState::GetInstance()->GetPartyMemberByIndex(panel->memberIndex_4c_);
        if (partyMember != NULL) {
            unsigned char* memberData = func_02053c6c((unsigned char*)partyMember);
            if (memberData != NULL) {
                *(unsigned short*)(memberData + 0x8c8) = panel->actionId_26_;
            }
        }
        if (panel->windowStack_10_[panel->windowStackTop_18_] != 100) {
            panel->pWindowManager_38_->cursorMarkWindowId_b8_ = 15;
        }
        return panel->windowStack_10_[panel->windowStackTop_18_];
    }
    if (IsPanelMenuCancelPressed_ov000_0217ab48(panel)) {
        ClosePanelMenuWindow_ov000_0217629c(panel);
        panel->windowStack_10_[panel->windowStackTop_18_] = 0;
        panel->windowStackTop_18_ = panel->windowStackTop_18_ - 1;
        panel->spellIndex_20_ = -1;
        panel->actionId_26_ = 0;
        ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
        RebuildBattleMenuWindowText_ov000_02176e3c(data_ov000_02184294.pBattleUI_0_, panel, panel->windowStack_10_[panel->windowStackTop_18_],
                            data_ov000_02184294.panelCount_8_, data_ov000_02184294.enemyTargetCount_4_, 0);
    }
    return -1;
    }
}
#else
// USA: UpdatePanelSpellMenu_ov000_0217b518
extern "C" ARM int UpdatePanelSpellMenu_ov000_0217b518(Struct_ov000_0217b518_3* panel, int panelCount, int enemyTargetCount)
{
    signed char spellIndex;
    Struct_ov000_0217b518* battleUI;
    signed char previousIndex;
    data_ov000_02184294.pBattleUI_8_->flags_1d72_ |= 0x100;
    previousIndex = panel->spellIndex_20_;
    spellIndex = GetCursorIndex_0205d794((struct Struct_0205c570*)panel->pWindowManager_38_);
    panel->spellIndex_20_ = spellIndex;
    battleUI = data_ov000_02184294.pBattleUI_8_;
    SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 1, 0x22);
    if (previousIndex != spellIndex) {
        return -1;
    }
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)panel->pWindowManager_38_, 0x14)) ? 1 : 0;
    if (isConfirmed || panel->isTargetListReopening_444_) {
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 0, 0x22);
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        ChoosePanelSpell_ov000_02171458(panel);
        GameObject* partyMember = GameState::GetInstance()->GetPartyMemberByIndex(panel->memberIndex_4c_);
        if (partyMember != NULL) {
            unsigned char* memberData = func_02053c6c((unsigned char*)partyMember);
            if (memberData != NULL) {
                *(unsigned short*)(memberData + 0x960) = panel->actionId_26_;
            }
        }
        if (panel->windowStack_10_[panel->windowStackTop_18_] != 100) {
            panel->pWindowManager_38_->cursorMarkWindowId_b8_ = 15;
        }
        return panel->windowStack_10_[panel->windowStackTop_18_];
    }
    if (IsPanelMenuCancelPressed_ov000_0217ab48(panel)) {
        ClosePanelMenuWindow_ov000_0217629c(panel);
        panel->windowStack_10_[panel->windowStackTop_18_] = 0;
        panel->windowStackTop_18_ = panel->windowStackTop_18_ - 1;
        panel->spellIndex_20_ = -1;
        panel->actionId_26_ = 0;
        ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
        RebuildBattleMenuWindowText_ov000_02176e3c(data_ov000_02184294.pBattleUI_8_, panel, panel->windowStack_10_[panel->windowStackTop_18_],
                            data_ov000_02184294.panelCount_4_, data_ov000_02184294.enemyTargetCount_0_, 0);
    }
    return -1;
}
#endif

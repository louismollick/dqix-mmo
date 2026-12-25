#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_0205c570;
struct TextWindowManager_0205d6a0;
struct SoundEffectManager_02108760;
struct Struct_ov000_0217e870 {
    char unknown_0_[0x10];
    signed char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[4];
    signed char enemyTargetSlot_1d_;
    char unknown_1e_[8];
    unsigned short actionId_26_;
    char unknown_28_[6];
    signed char targetMemberIndex_2e_;
};
struct Struct_ov004_021707e8 {
    char unknown_0_[0x1c];
    signed char selectedEnemyIndex_1c_;
    char unknown_1d_[0x16b];
#if defined(jpn)
    char unknown_188_[0x1e10];
#else
    char unknown_188_[0x1bd8];
#endif
    signed char windowStack_1d60_[8];
    signed char windowStackTop_1d68_;
    char unknown_1d69_[9];
    unsigned short flags_1d72_;
    char unknown_1d74_[5];
    unsigned char isDescriptionRewriteEnabled_1d79_;
};
struct Struct_ov000_0217e870_2 {
    char unknown_0_[0xf78];
    signed char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
#if defined(jpn)
extern int data_ov000_02184294[3];
#define G02184294(i) data_ov000_02184294[(i) + 1]
#else
extern int data_ov000_02184294[2];
#define G02184294(i) data_ov000_02184294[i]
#endif
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" Struct_ov000_0217e870* FindPartyMemberPanel_ov000_02161318(Struct_ov004_021707e8*, int);
extern "C" int IsBattleMenuConfirmPressed_ov000_0217c594(Struct_ov004_021707e8*, int);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(Struct_ov004_021707e8*, Struct_ov000_0217e870*, int, int, int, int);
extern "C" void RefreshPartyMemberPanelCommandText_ov000_02170db0(Struct_ov000_0217e870*);
extern "C" int IsBattleMenuCancelPressed_ov000_0217c5f4(void*);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" void ConfigureBattleMenuCursors_ov000_0217c638(Struct_ov004_021707e8*, int, int);
extern "C" void UpdateBattleMenuWindowText_ov000_02177038(Struct_ov004_021707e8*, Struct_ov000_0217e870*, int, int, int);

// USA: UpdateCoOpDeGraceTargetMenu_ov000_0217e870
extern "C" ARM void UpdateCoOpDeGraceTargetMenu_ov000_0217e870(Struct_ov004_021707e8* battleUI, int panelCount, int enemyTargetCount) {
    battleUI->flags_1d72_ |= 0x100;
    battleUI->selectedEnemyIndex_1c_ = GetCursorIndex_0205d794((Struct_0205c570*)battleUI->unknown_188_);
    GameState* gameState = GameState::GetInstance();
    Struct_ov000_0217e870_2* party = (Struct_ov000_0217e870_2*)GetParty_02010828(gameState);
    Struct_ov000_0217e870* protagonistPanel = FindPartyMemberPanel_ov000_02161318(battleUI, GetProtagonistObjectIndex_020100a8(gameState));
    if (IsBattleMenuConfirmPressed_ov000_0217c594(battleUI, 0)) {
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        if (!protagonistPanel) return;
        RebuildBattleMenuWindowText_ov000_02176e3c(battleUI, protagonistPanel, battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_], G02184294(1), G02184294(0), 1);
        battleUI->flags_1d72_ &= ~0x100;
        battleUI->windowStackTop_1d68_++;
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0x64;
        unsigned char memberCount = party->memberCount_f7c_;
        for (unsigned char i = 0; i < memberCount; i++) {
            Struct_ov000_0217e870* memberPanel = FindPartyMemberPanel_ov000_02161318(battleUI, party->memberObjectIndices_f78_[i]);
            if (memberPanel) {
                memberPanel->enemyTargetSlot_1d_ = battleUI->selectedEnemyIndex_1c_;
                memberPanel->actionId_26_ = protagonistPanel->actionId_26_;
                memberPanel->targetMemberIndex_2e_ = -1;
                memberPanel->windowStack_10_[memberPanel->windowStackTop_18_] = 0x64;
                RefreshPartyMemberPanelCommandText_ov000_02170db0(memberPanel);
            }
        }
    } else if (IsBattleMenuCancelPressed_ov000_0217c5f4(battleUI)) {
        battleUI->flags_1d72_ &= ~0x100;
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)battleUI->unknown_188_, 0);
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 0;
        battleUI->windowStackTop_1d68_--;
        battleUI->selectedEnemyIndex_1c_ = -1;
        ConfigureBattleMenuCursors_ov000_0217c638(battleUI, panelCount, enemyTargetCount);
        GameState* currentGameState = GameState::GetInstance();
        Struct_ov000_0217e870_2* currentParty = (Struct_ov000_0217e870_2*)GetParty_02010828(currentGameState);
        Struct_ov000_0217e870* currentProtagonistPanel = FindPartyMemberPanel_ov000_02161318(battleUI, GetProtagonistObjectIndex_020100a8(currentGameState));
        if (!currentProtagonistPanel) return;
        currentProtagonistPanel->windowStack_10_[currentProtagonistPanel->windowStackTop_18_] = 0x17;
        unsigned char memberCount = currentParty->memberCount_f7c_;
        Struct_ov000_0217e870* memberPanel;
        for (unsigned char i = 0; i < memberCount; i++) {
            memberPanel = FindPartyMemberPanel_ov000_02161318(battleUI, currentParty->memberObjectIndices_f78_[i]);
            if (memberPanel) {
                memberPanel->enemyTargetSlot_1d_ = -1;
                memberPanel->actionId_26_ = currentProtagonistPanel->actionId_26_;
                memberPanel->targetMemberIndex_2e_ = -1;
                memberPanel->windowStack_10_[memberPanel->windowStackTop_18_] = 0x17;
            }
        }
        battleUI->isDescriptionRewriteEnabled_1d79_ = 0;
        RebuildBattleMenuWindowText_ov000_02176e3c(battleUI, memberPanel, 0x17, G02184294(1), G02184294(0), 0);
    }
    UpdateBattleMenuWindowText_ov000_02177038(battleUI, protagonistPanel, 0x19, panelCount, enemyTargetCount);
}

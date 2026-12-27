#include <globaldefs.h>
#include "GameState/GameState.h"

enum { Enum_ov000_0217cb5c_7520 = 0x1d60 };

struct Struct_0205c570;
struct SoundEffectManager_02108760;
struct TextWindowManager_0205d6a0;
struct Struct_ov000_021735d0_3;
struct Struct_ov000_021735d0_2;

struct Struct_ov000_0215767c_2 {
    char unknown_0_[0x17c];
    int selectedMemberIndex_17c_;
    char unknown_180_[0x188 - 0x180];
    char windowManager_188_[Enum_ov000_0217cb5c_7520 - 0x188];
    signed char windowStack_1d60_[8];
    signed char windowStackTop_1d68_;
    signed char partyCommandRow_1d69_;
    unsigned char miscMenuRow_1d6a_;
    char unknown_1d6b_[5];
    unsigned char messageStep_1d70_;
    char unknown_1d71_;
    unsigned short flags_1d72_;
};

struct Struct_ov000_02182a74 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov000_0215ab88 {
    char unknown_0_[0x10];
    char windowStack_10_[8];
    signed char windowStackTop_18_;
};

extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void* GetParty_02010828(GameState*);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
extern "C" Struct_ov000_021735d0_2* GetSelectedMemberPanel_ov000_0217f8c0(Struct_ov000_021735d0_3*);
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" {
void GetZone3D_02012fe4();
int IsBattleMenuConfirmPressed_ov000_0217c594(void*, int);
void CopyPartyCommandMenuOrder_ov000_02174da4(void*, void*);
void UpdateBattleMenuWindowText_ov000_02177038(void*, int, int, int, int);
int func_ov000_0217f990(void*);
Struct_ov000_0215ab88* FindPartyMemberPanel_ov000_02161318(void*, int);
void OpenPanelMenu_ov000_02176634(void*, void*, int, int, int);
void RebuildBattleMenuWindowText_ov000_02176e3c(void*, int, int, int, int, int);
void func_ov000_02180394(void*);
}

// End both input paths in the same state. Back must reopen the party
// command, even when AI members have no individual command to enter.
extern "C" void FinishPartyCommands(Struct_ov000_0215767c_2* battleUI)
{
    battleUI->flags_1d72_ &= ~4;
    battleUI->selectedMemberIndex_17c_ = -1;
    GameState* gameState = GameState::GetInstance();
    Struct_ov000_02182a74* party = (Struct_ov000_02182a74*)GetParty_02010828(gameState);
    // Use the same local roster as IsAnyPartyMemberCommandPending. The
    // command order omits story companions, who still have a panel.
    unsigned char memberCount = party->memberCount_f7c_;
    for (unsigned char i = 0; i < memberCount; i++) {
        Struct_ov000_0215ab88* panel = FindPartyMemberPanel_ov000_02161318(battleUI, party->memberObjectIndices_f78_[i]);
        if (panel) {
            panel->windowStack_10_[panel->windowStackTop_18_] = 100;
        }
    }
}

extern "C" void ChoosePartyCommand(Struct_ov000_0215767c_2* battleUI, int panelCount, int enemyTargetCount, int selected)
{
    GetZone3D_02012fe4();
    battleUI->flags_1d72_ |= 0x100;
    int row = selected >= 0 ? selected : GetCursorIndex_0205d794((Struct_0205c570*)battleUI->windowManager_188_);
    if (row < 0) row = 0;
    battleUI->partyCommandRow_1d69_ = row;
    if (selected >= 0 || IsBattleMenuConfirmPressed_ov000_0217c594(battleUI, 0)) {
        // A button can take a different path and return to the same window.
        extern void ResetBattleOffer();
        if (selected < 0) ResetBattleOffer();
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        int commandOrder[4];
        CopyPartyCommandMenuOrder_ov000_02174da4(battleUI, commandOrder);
        switch (commandOrder[battleUI->partyCommandRow_1d69_]) {
        case 0:
            UpdateBattleMenuWindowText_ov000_02177038(battleUI, 0, battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_], panelCount, enemyTargetCount);
            battleUI->windowStackTop_1d68_++;
            battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 13;
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)battleUI->windowManager_188_, 1);
            // A complete plan already supplies all panels. Opening the first
            // cursor on the next tick would clear its selected command.
            if (selected < 0) battleUI->flags_1d72_ |= 4;
            if (selected < 0 && func_ov000_0217f990(battleUI) == 0) {
                FinishPartyCommands(battleUI);
            }
            break;
        case 1:
            UpdateBattleMenuWindowText_ov000_02177038(battleUI, 0, battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_], panelCount, enemyTargetCount);
            battleUI->miscMenuRow_1d6a_ = 0;
            battleUI->windowStackTop_1d68_++;
            battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 2;
            OpenPanelMenu_ov000_02176634(battleUI, GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)battleUI), 2, panelCount, enemyTargetCount);
            break;
        case 2:
            battleUI->flags_1d72_ &= ~0x100;
            RebuildBattleMenuWindowText_ov000_02176e3c(battleUI, 0, battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_], panelCount, enemyTargetCount, 1);
            battleUI->messageStep_1d70_ = 0;
            battleUI->windowStackTop_1d68_++;
            battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 10;
            break;
        case 3:
            UpdateBattleMenuWindowText_ov000_02177038(battleUI, 0, battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_], panelCount, enemyTargetCount);
            battleUI->windowStackTop_1d68_++;
            battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 11;
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)battleUI->windowManager_188_, 1);
            func_ov000_02180394(battleUI);
            break;
        }
    }
}

extern void OfferBattleCommands(void*, int, int);

// USA: UpdatePartyCommandMenu_ov000_0217cb5c
extern "C" ARM void UpdatePartyCommandMenu_ov000_0217cb5c(Struct_ov000_0215767c_2* battleUI, int panelCount, int enemyTargetCount) {
    OfferBattleCommands(battleUI, panelCount, enemyTargetCount);
    ChoosePartyCommand(battleUI, panelCount, enemyTargetCount, -1);
}

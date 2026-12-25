#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define data_ov000_02183658 data_ov000_02184714
#endif
struct Struct_0205c570;
struct TextWindowManager_0205def8;
struct SoundEffectManager_02108760;

extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
extern "C" void SetTextWindowVisible_0205def8(struct TextWindowManager_0205def8* windowManager, int isVisible, int windowId);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void* func_02053c6c(unsigned char* arg0);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

extern "C" void* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" int IsPanelMenuCancelPressed_ov000_0217ab48(void* panel);
extern "C" void func_ov000_021718a4(void* arg0);
extern "C" void ClosePanelMenuWindow_ov000_0217629c(void* panel);
extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(void* panel, int panelCount, int enemyTargetCount);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(void* battleUI, void* panel, int windowId, int panelCount, int enemyTargetCount, int hasCursorMark);

struct Struct_ov000_0217bdf4_4 {
    char unknown_0_[0x188];
#if defined(jpn)
    char windowManager_188_[0x1faa - 0x188];
#else
    char windowManager_188_[0x1d72 - 0x188];
#endif
    unsigned short flags_1d72_;
};

struct Struct_ov000_02184294_8 {
#if defined(jpn)
    Struct_ov000_0217bdf4_4* pBattleUI_8_;
    int enemyTargetCount_0_;
    int panelCount_4_;
#else
    int enemyTargetCount_0_;
    int panelCount_4_;
    Struct_ov000_0217bdf4_4* pBattleUI_8_;
#endif
};

struct Struct_ov000_0217bdf4 {
    int unknown_0_;
    unsigned int id_4_0_ : 12;
};

struct Struct_ov000_0217bdf4_2 {
#if defined(jpn)
    char unknown_0_[0x8b8];
#else
    char unknown1_0_[0x950];
#endif
    int vocation_950_;
};

struct Struct_ov000_0217bdf4_3 {
    char unknown_0_[0x10];
    signed char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[0x1d - 0x19];
    signed char enemyTargetSlot_1d_;
    char unknown_1e_[0x23 - 0x1e];
    signed char coupDeGraceRow_23_;
    char unknown_24_[0x26 - 0x24];
    unsigned short actionId_26_;
    char unknown_28_[0x38 - 0x28];
    void* pWindowManager_38_;
    char unknown_3c_[0x4c - 0x3c];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0x484 - 0x50];
#else
    char unknown1_50_[0x444 - 0x50];
#endif
    unsigned char isTargetListReopening_444_;
};

extern Struct_ov000_02184294_8 data_ov000_02184294;
extern char gSoundEffectManager_02108760;
extern short data_ov000_02183658[];

// USA: UpdatePanelCoupDeGraceMenu_ov000_0217bdf4
extern "C" ARM int UpdatePanelCoupDeGraceMenu_ov000_0217bdf4(Struct_ov000_0217bdf4_3* panel, int panelCount, int enemyTargetCount) {
    data_ov000_02184294.pBattleUI_8_->flags_1d72_ |= 0x100;
    panel->coupDeGraceRow_23_ = GetCursorIndex_0205d794((struct Struct_0205c570*)panel->pWindowManager_38_);
    Struct_ov000_0217bdf4_4* battleUI = data_ov000_02184294.pBattleUI_8_;
    SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 1, 0x16);
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)panel->pWindowManager_38_, 0x14)) != 0;
    if (isConfirmed || panel->isTargetListReopening_444_ != 0) {
        GameObject* partyMember = GameState::GetInstance()->GetPartyMemberByIndex(panel->memberIndex_4c_);
        if (partyMember == NULL) {
            return -1;
        }
        int vocation = ((Struct_ov000_0217bdf4_2*)func_02053c6c((unsigned char*)partyMember))->vocation_950_;
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        panel->enemyTargetSlot_1d_ = 0;
        ActionTables_02108e10* actionTables = GetActionTables_020797dc();
        if (actionTables == NULL) {
            return -1;
        }
        Struct_ov000_0217bdf4* action = (Struct_ov000_0217bdf4*)FindActionData_02079e2c((char*)actionTables, data_ov000_02183658[vocation]);
        if (action == NULL) {
            return -1;
        }
        panel->actionId_26_ = action->id_4_0_;
        func_ov000_021718a4(panel);
        SetTextWindowVisible_0205def8((struct TextWindowManager_0205def8*)battleUI->windowManager_188_, 0, 0x16);
        return panel->windowStack_10_[panel->windowStackTop_18_];
    }
    if (IsPanelMenuCancelPressed_ov000_0217ab48(panel)) {
        ClosePanelMenuWindow_ov000_0217629c(panel);
        panel->windowStack_10_[panel->windowStackTop_18_] = 0;
        panel->windowStackTop_18_--;
        panel->coupDeGraceRow_23_ = -1;
        panel->enemyTargetSlot_1d_ = -1;
        panel->actionId_26_ = 0;
        ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
        RebuildBattleMenuWindowText_ov000_02176e3c(data_ov000_02184294.pBattleUI_8_, panel, panel->windowStack_10_[panel->windowStackTop_18_], data_ov000_02184294.panelCount_4_, data_ov000_02184294.enemyTargetCount_0_, 0);
    }
    return -1;
}

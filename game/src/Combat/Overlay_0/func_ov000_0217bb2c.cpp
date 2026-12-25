#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

struct Struct_0205c570;
struct SoundEffectManager_02108760;
struct Struct_02010088;

extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int IsPanelMenuCancelPressed_ov000_0217ab48(void* panel);
extern "C" int IsDead_02010088(struct Struct_02010088* object);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);

struct Struct_ov000_0217bb2c_3 {
    char unknown_0_[4];
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    char unknown_8_[0x10];
    unsigned int unknown_18_0_ : 5;
    unsigned int effectType_18_5_ : 7;
    unsigned int unknown_19_4_ : 20;
};

extern "C" int UpdatePanelSpellMenu_ov000_0217b518(void* panel, int panelCount, int enemyTargetCount);
extern "C" int UpdatePanelAbilityMenu_ov000_0217b6d0(void* panel, int panelCount, int enemyTargetCount);
extern "C" int UpdatePanelItemMenu_ov000_0217b8a4(void* panel, int panelCount, int enemyTargetCount);
extern "C" void ClosePanelMenuWindow_ov000_0217629c(void* panel);
extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(void* panel, int panelCount, int enemyTargetCount);
extern "C" Struct_ov000_0217bb2c_3* FindPanelActionData_ov000_02170cf8(void* panel, int actionId);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(void* battleUI, void* panel, int windowId, int panelCount, int enemyTargetCount, int hasCursorMark);

struct Struct_ov000_0217bb2c {
    char unknown_0_[0x188];
#if defined(jpn)
    char unknown_188_[0x1faa - 0x188];
#else
    char unknown1_188_[0x1d72 - 0x188];
#endif
    unsigned short flags_1d72_;
};

struct Struct_ov000_02184294_7 {
#if defined(jpn)
    Struct_ov000_0217bb2c* pBattleUI_8_;
    int enemyTargetCount_0_;
    int panelCount_4_;
#else
    int enemyTargetCount_0_;
    int panelCount_4_;
    Struct_ov000_0217bb2c* pBattleUI_8_;
#endif
};

struct Struct_ov000_0217bb2c_2 {
    char unknown_0_[0x10];
    signed char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[0x21 - 0x19];
    signed char allyTargetRow_21_;
    char unknown_22_[0x26 - 0x22];
    unsigned short actionId_26_;
    char unknown_28_[0x2e - 0x28];
    signed char targetMemberIndex_2e_;
    char unknown_2f_[0x30 - 0x2f];
    signed char* pAllyTargetIndices_30_;
    char unknown_34_[0x38 - 0x34];
    void* pWindowManager_38_;
#if defined(jpn)
    char unknown_3c_[0x47d - 0x3c];
#else
    char unknown1_3c_[0x43d - 0x3c];
#endif
    signed char cursorMarkRebuildWindowId_43d_;
    char unknown_43e_[0x441 - 0x43e];
    signed char targetListPanelCount_441_;
    signed char savedTargetMemberIndex_442_;
    char unknown_443_;
    unsigned char isTargetListReopening_444_;
};

extern Struct_ov000_02184294_7 data_ov000_02184294;
extern char gSoundEffectManager_02108760;

// USA: UpdatePanelAllyTargetMenu_ov000_0217bb2c
extern "C" ARM int UpdatePanelAllyTargetMenu_ov000_0217bb2c(Struct_ov000_0217bb2c_2* panel, int panelCount, int enemyTargetCount) {
    data_ov000_02184294.pBattleUI_8_->flags_1d72_ |= 0x100;
    panel->allyTargetRow_21_ = GetCursorIndex_0205d794((struct Struct_0205c570*)panel->pWindowManager_38_);
    panel->targetMemberIndex_2e_ = -1;
    if (panel->targetListPanelCount_441_ != panelCount) {
        panel->targetListPanelCount_441_ = panelCount;
        panel->savedTargetMemberIndex_442_ = panel->pAllyTargetIndices_30_[panel->allyTargetRow_21_];
        panel->isTargetListReopening_444_ = 1;
        ClosePanelMenuWindow_ov000_0217629c(panel);
        panel->windowStack_10_[panel->windowStackTop_18_] = 0;
        panel->windowStackTop_18_--;
        panel->allyTargetRow_21_ = -1;
        panel->targetMemberIndex_2e_ = -1;
        ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
        int nextWindowId = -1;
        switch (panel->windowStack_10_[panel->windowStackTop_18_]) {
        case 0xf:
            nextWindowId = UpdatePanelSpellMenu_ov000_0217b518(panel, data_ov000_02184294.panelCount_4_, data_ov000_02184294.enemyTargetCount_0_);
            break;
        case 0x10:
            nextWindowId = UpdatePanelAbilityMenu_ov000_0217b6d0(panel, data_ov000_02184294.panelCount_4_, data_ov000_02184294.enemyTargetCount_0_);
            break;
        case 0x11:
            nextWindowId = UpdatePanelItemMenu_ov000_0217b8a4(panel, data_ov000_02184294.panelCount_4_, data_ov000_02184294.enemyTargetCount_0_);
            break;
        }
        return nextWindowId;
    }
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)panel->pWindowManager_38_, 0x14)) != 0;
    if (isConfirmed) {
        GameObject* targetMember = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), panel->pAllyTargetIndices_30_[panel->allyTargetRow_21_]);
        if (targetMember == NULL) {
            return -1;
        }
        int isTargetValid = !IsDead_02010088((struct Struct_02010088*)targetMember);
        Struct_ov000_0217bb2c_3* action = FindPanelActionData_ov000_02170cf8(panel, panel->actionId_26_);
        if (action != NULL) {
            if (action->effectType_18_5_ == 0x12) {
                isTargetValid = IsDead_02010088((struct Struct_02010088*)targetMember);
            }
            if (action->id_4_0_ == 0x26 || action->id_4_0_ == 0x27 || action->id_4_0_ == 0x54) {
                isTargetValid = 1;
            }
        } else {
            isTargetValid = 1;
        }
        if (isTargetValid) {
            panel->cursorMarkRebuildWindowId_43d_ = panel->windowStack_10_[panel->windowStackTop_18_];
            panel->targetMemberIndex_2e_ = panel->pAllyTargetIndices_30_[panel->allyTargetRow_21_];
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
            panel->windowStackTop_18_++;
            panel->windowStack_10_[panel->windowStackTop_18_] = 100;
        }
    } else if (IsPanelMenuCancelPressed_ov000_0217ab48(panel)) {
        ClosePanelMenuWindow_ov000_0217629c(panel);
        panel->windowStack_10_[panel->windowStackTop_18_] = 0;
        panel->windowStackTop_18_--;
        panel->allyTargetRow_21_ = -1;
        panel->targetMemberIndex_2e_ = -1;
        ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
        RebuildBattleMenuWindowText_ov000_02176e3c(data_ov000_02184294.pBattleUI_8_, panel, panel->windowStack_10_[panel->windowStackTop_18_], data_ov000_02184294.panelCount_4_, data_ov000_02184294.enemyTargetCount_0_, 0);
    }
    return -1;
}

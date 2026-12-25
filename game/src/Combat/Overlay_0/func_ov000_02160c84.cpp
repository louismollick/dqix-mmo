#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov023_021d8c60;
struct Struct_0203a588_2;

struct MessageWindow_020444e0 {
    char unknown_0_[0x38];
    void* unknown_38_;
#if defined(jpn)
    char unknown_3c_[0x868 - 0x3c];
#else
    char unknown1_3c_[0x998 - 0x3c];
#endif
    void* unknown_998_;
};

struct Struct_ov000_02160c84 {
#if defined(jpn)
    char unknown_0_[0xe24];
    int unknown_ea8_;
    char unknown_e28_[0x371c - 0xe28];
    char unknown_3760_[0x5768 - 0x371c];
    void* pAllocationWindows_5574_;
    void* unknown_576c_;
    char unknown_5770_[0x5778 - 0x5770];
    struct Struct_ov023_021d8c60* pResultPanel_5588_;
    char unknown_577c_[0x57bc - 0x577c];
    void* pAccoladeDisplay_55cc_;
    char unknown_57c0_[0x57e4 - 0x57c0];
    unsigned int flags_55f4_;
    char unknown_57e8_[0x71ec - 0x57e8];
#else
    char unknown1_0_[0xea8];
    int unknown_ea8_;
    char unknown_eac_[0x3760 - 0xeac];
    char unknown_3760_[0x5574 - 0x3760];
    void* pAllocationWindows_5574_;
    void* pSkillEntriesPanel_5578_;
    char unknown_557c_[0x5588 - 0x557c];
    struct Struct_ov023_021d8c60* pResultPanel_5588_;
    char unknown_558c_[0x55cc - 0x558c];
    void* pAccoladeDisplay_55cc_;
    char unknown_55d0_[0x55f4 - 0x55d0];
    unsigned int flags_55f4_;
    char unknown_55f8_[0x6ffc - 0x55f8];
#endif
    char unknown_6ffc_[1];
};

extern "C" void DrawAccoladeDisplay_ov023_021eb4b8(void* display);
extern "C" void DrawBattleUIBackground_ov000_02175480(void* battleUI);
extern "C" void DrawSkillPointAllocationWindows_ov013_02184a58(void* allocationWindows);
extern "C" void RedrawTextWindows_ov023_021d8c60(struct Struct_ov023_021d8c60* panel);
extern "C" struct Struct_0203a588_2* GetBattleNumberPopups_02039e70(void);
extern "C" int GetCurrentSubOverlay_020a1fa8(void);
extern "C" struct MessageWindow_020444e0* GetMessageWindow_020421a0();
extern "C" void DrawMessageWindow_020444e0(struct MessageWindow_020444e0* window);
extern "C" void DrawSkillEntriesPanelSkillIcons_ov013_02187784(void* panel);
extern "C" void DrawBattleUI_ov000_02173954(char* battleUI);
extern "C" void DrawBattleNumberPopups_0203a0b4(struct Struct_0203a588_2* popups);
extern "C" void func_ov000_0218251c(void* arg0);
extern "C" void DrawEnemyTargetCursors_ov026_021dddcc(struct Struct_ov000_02160c84* battleScene);

// USA: DrawBattleScene2D_ov000_02160c84
extern "C" ARM void DrawBattleScene2D_ov000_02160c84(struct Struct_ov000_02160c84* battleScene) {
    if (battleScene->flags_55f4_ & 0x200) {
        if (battleScene->pAccoladeDisplay_55cc_) {
            DrawAccoladeDisplay_ov023_021eb4b8(battleScene->pAccoladeDisplay_55cc_);
        }
        if (battleScene->pAllocationWindows_5574_) {
            DrawBattleUIBackground_ov000_02175480(battleScene->unknown_3760_);
            DrawSkillPointAllocationWindows_ov013_02184a58(battleScene->pAllocationWindows_5574_);
#if !defined(jpn)
            if (battleScene->pSkillEntriesPanel_5578_) {
                DrawSkillEntriesPanelSkillIcons_ov013_02187784(battleScene->pSkillEntriesPanel_5578_);
            }
#endif
        } else if (battleScene->pResultPanel_5588_) {
            DrawBattleUIBackground_ov000_02175480(battleScene->unknown_3760_);
            RedrawTextWindows_ov023_021d8c60(battleScene->pResultPanel_5588_);
        } else if (!(battleScene->flags_55f4_ & 0x40000)) {
            DrawBattleUI_ov000_02173954(battleScene->unknown_3760_);
        }
        DrawBattleNumberPopups_0203a0b4(GetBattleNumberPopups_02039e70());
        func_ov000_0218251c(battleScene->unknown_6ffc_);
        if (battleScene->unknown_ea8_ == 7 && GetCurrentSubOverlay_020a1fa8() == 3) {
            DrawEnemyTargetCursors_ov026_021dddcc(battleScene);
        }
    }
    GameState::GetInstance()->GetTickCount();
    struct MessageWindow_020444e0* messageWindow = GetMessageWindow_020421a0();
    if (messageWindow->unknown_998_) {
        DrawMessageWindow_020444e0(messageWindow);
    }
}

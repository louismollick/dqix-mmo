#include <globaldefs.h>
#include "Util/Random.h"
#include "Input/Input.h"

struct Struct_ov000_0217b380_2 {
#if defined(jpn)
    char unknown_0_[0x1faa];
#else
    char unknown1_0_[0x1d72];
#endif
    unsigned short flags_1d72_;
};

struct Struct_ov000_02184294_3 {
#if defined(jpn)
    struct Struct_ov000_0217b380_2* pBattleUI_8_;
    int enemyTargetCount_0_;
    int panelCount_4_;
#else
    int enemyTargetCount_0_;
    int panelCount_4_;
    struct Struct_ov000_0217b380_2* pBattleUI_8_;
#endif
};
extern struct Struct_ov000_02184294_3 data_ov000_02184294;

struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
struct TextWindowManager_0205da38;
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" int GetEnemyTargetGroupIndex_ov000_021761c8(char* battleUI, int enemyTargetSlot);
extern "C" int func_ov000_02175348(void* arg0, int arg1);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int IsPanelMenuCancelPressed_ov000_0217ab48(void* panel);
extern "C" void RefreshPartyMemberPanelCommandText_ov000_02170db0(void* panel);
extern "C" void ClosePanelMenuWindow_ov000_0217629c(void* panel);
extern "C" void ConfigurePanelMenuCursors_ov000_0217ab8c(void* panel, int panelCount, int enemyTargetCount);
extern "C" void RebuildBattleMenuWindowText_ov000_02176e3c(void* battleUI, void* panel, int windowId, int panelCount, int enemyTargetCount, int hasCursorMark);

extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

struct Struct_ov000_0217b380 {
    char unknown_0_[0x10];
    signed char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[4];
    signed char enemyTargetSlot_1d_;
    char unknown_1e_[0x1a];
    struct Struct_0205c570* pWindowManager_38_;
};

// USA: UpdatePanelEnemyTargetMenu_ov000_0217b380
extern "C" ARM int UpdatePanelEnemyTargetMenu_ov000_0217b380(struct Struct_ov000_0217b380* panel, int panelCount, int enemyTargetCount) {
    data_ov000_02184294.pBattleUI_8_->flags_1d72_ |= 0x100;
    int cursorIndex = GetCursorIndex_0205d794(panel->pWindowManager_38_);
    panel->enemyTargetSlot_1d_ = cursorIndex;
    int isConfirmKeyPressed = g_keyManager.TestKeysPressed(0x601);
    int isConfirmed = (isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)panel->pWindowManager_38_, 0x14)) != 0;
    if (isConfirmed) {
        if (IsEntryTouchedAgain_0205da38((struct TextWindowManager_0205da38*)panel->pWindowManager_38_, 0x14)) {
            int groupIndex = GetEnemyTargetGroupIndex_ov000_021761c8((char*)data_ov000_02184294.pBattleUI_8_, cursorIndex);
            int enemyCount = func_ov000_02175348(data_ov000_02184294.pBattleUI_8_, groupIndex);
            panel->enemyTargetSlot_1d_ = NextRandomMax(GetBTRandom(), enemyCount * 100) / 100 + (signed char)cursorIndex;
        }
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
        panel->windowStackTop_18_++;
        panel->windowStack_10_[panel->windowStackTop_18_] = 100;
        RefreshPartyMemberPanelCommandText_ov000_02170db0(panel);
    } else if (IsPanelMenuCancelPressed_ov000_0217ab48(panel)) {
        ClosePanelMenuWindow_ov000_0217629c(panel);
        panel->windowStack_10_[panel->windowStackTop_18_] = 0;
        panel->windowStackTop_18_--;
        panel->enemyTargetSlot_1d_ = -1;
        ConfigurePanelMenuCursors_ov000_0217ab8c(panel, panelCount, enemyTargetCount);
        RebuildBattleMenuWindowText_ov000_02176e3c(data_ov000_02184294.pBattleUI_8_, panel, panel->windowStack_10_[panel->windowStackTop_18_],
                            data_ov000_02184294.panelCount_4_, data_ov000_02184294.enemyTargetCount_0_, 0);
    }
    return -1;
}

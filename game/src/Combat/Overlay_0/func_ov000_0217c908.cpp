#include <globaldefs.h>
#include "Input/Input.h"
#if defined(jpn)
#include "std_library_functions.h"
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(void*);
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(void*);
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(void*);
#define KINDS_OFFSET 0x1f98
#else
#define KINDS_OFFSET 0x1d60
#endif

struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);

struct Struct_ov000_0217c908;
extern "C" int func_ov000_0217f910(struct Struct_ov000_0217c908* arg0);
extern "C" int func_ov000_0217f3e4(struct Struct_ov000_0217c908* arg0);
extern "C" void UpdatePartyCommandMenu_ov000_0217cb5c(struct Struct_ov000_0217c908* battleUI, int panelCount, int enemyTargetCount);
extern "C" void UpdateBattleMiscMenu_ov000_0217ce24(struct Struct_ov000_0217c908* battleUI, int panelCount, int enemyTargetCount);
extern "C" void UpdateBattleTacticsMemberList_ov000_0217d324(struct Struct_ov000_0217c908* battleUI, int panelCount, int enemyTargetCount);
extern "C" void func_ov000_0217d438(struct Struct_ov000_0217c908* arg0, int arg1, int arg2);
extern "C" void UpdateBattleEquipmentMemberList_ov000_0217d674(struct Struct_ov000_0217c908* battleUI, int panelCount, int enemyTargetCount);
extern "C" void UpdateBattleWeaponTypeMenu_ov000_0217d87c(struct Struct_ov000_0217c908* battleUI, int panelCount, int enemyTargetCount);
extern "C" void UpdateBattleEquipItemMenu_ov000_0217db4c(struct Struct_ov000_0217c908* battleUI, int panelCount, int enemyTargetCount);
extern "C" void func_ov000_0217dcf0(struct Struct_ov000_0217c908* arg0, int arg1, int arg2);
extern "C" void func_ov000_0217de64(struct Struct_ov000_0217c908* arg0, int arg1, int arg2);
extern "C" void func_ov000_0217df08(struct Struct_ov000_0217c908* arg0, int arg1, int arg2);
extern "C" void func_ov000_0217e46c(struct Struct_ov000_0217c908* arg0, int arg1, int arg2);
extern "C" void func_ov000_0217e558(struct Struct_ov000_0217c908* arg0, int arg1, int arg2);
extern "C" void UpdateCoOpDeGraceTargetMenu_ov000_0217e870(struct Struct_ov000_0217c908* battleUI, int panelCount, int enemyTargetCount);
extern "C" void UpdateBattleMenuMessage_ov000_0217eb28(struct Struct_ov000_0217c908* battleUI, int panelCount, int enemyTargetCount);
extern "C" void UpdateBattleMenuWindowText_ov000_02177038(struct Struct_ov000_0217c908* battleUI, int panel, int windowId, int panelCount, int enemyTargetCount);

struct Struct_ov000_0217c908 {
    char unknown_0_[0x118];
    int cursorChange_118_;
    char unknown_11c_[0x188 - 0x11c];
    char windowManager_188_[KINDS_OFFSET - 0x188];
    signed char windowStack_1d60_[8];
    signed char windowStackTop_1d68_;
#if defined(jpn)
    char unknown_1fa1_[0x1faa - 0x1fa1];
    unsigned short flags_1faa_;
#endif
};

// USA: UpdateBattleMenu_ov000_0217c908
extern "C" ARM void UpdateBattleMenu_ov000_0217c908(struct Struct_ov000_0217c908* battleUI, int panelCount, int enemyTargetCount) {
    if (func_ov000_0217f910(battleUI) == 0) {
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)battleUI->windowManager_188_, 1);
        return;
    }
    switch (battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]) {
    case 1:
        UpdatePartyCommandMenu_ov000_0217cb5c(battleUI, panelCount, enemyTargetCount);
        break;
    case 2:
        UpdateBattleMiscMenu_ov000_0217ce24(battleUI, panelCount, enemyTargetCount);
        break;
    case 3:
        UpdateBattleTacticsMemberList_ov000_0217d324(battleUI, panelCount, enemyTargetCount);
        break;
    case 4:
        func_ov000_0217d438(battleUI, panelCount, enemyTargetCount);
        break;
    case 5:
        UpdateBattleEquipmentMemberList_ov000_0217d674(battleUI, panelCount, enemyTargetCount);
        break;
    case 6:
        UpdateBattleWeaponTypeMenu_ov000_0217d87c(battleUI, panelCount, enemyTargetCount);
        break;
    case 7:
        UpdateBattleEquipItemMenu_ov000_0217db4c(battleUI, panelCount, enemyTargetCount);
        break;
    case 8:
        func_ov000_0217dcf0(battleUI, panelCount, enemyTargetCount);
        break;
    case 9:
        func_ov000_0217de64(battleUI, panelCount, enemyTargetCount);
        break;
    case 10:
        func_ov000_0217df08(battleUI, panelCount, enemyTargetCount);
        break;
    case 11:
        func_ov000_0217e46c(battleUI, panelCount, enemyTargetCount);
        break;
    case 23:
        func_ov000_0217e558(battleUI, panelCount, enemyTargetCount);
        break;
    case 25:
        UpdateCoOpDeGraceTargetMenu_ov000_0217e870(battleUI, panelCount, enemyTargetCount);
        break;
    case 12:
    case 32:
#if defined(jpn)
    case 31:
#endif
    case 41:
    case 42:
    case 43:
        UpdateBattleMenuMessage_ov000_0217eb28(battleUI, panelCount, enemyTargetCount);
        break;
    }
    if (func_ov000_0217f3e4(battleUI) != 0) {
        battleUI->cursorChange_118_ = 1;
    }
    UpdateBattleMenuWindowText_ov000_02177038(battleUI, 0, battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_], panelCount, enemyTargetCount);
#if defined(jpn)
    if (g_keyManager.TestKeysPressed(0x2000) && battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] != 1) {
        memset(battleUI->windowStack_1d60_, 0, 8);
        battleUI->windowStackTop_1d68_ = 0;
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_] = 1;
        ClearTextWindowManagerBGScreenData_0205d1e0(battleUI->windowManager_188_);
        FlushTextWindowManagerBGScreenData_0205d274(battleUI->windowManager_188_);
        CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(battleUI->windowManager_188_);
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)battleUI->windowManager_188_, 1);
        battleUI->flags_1faa_ |= 2;
    }
#endif
}

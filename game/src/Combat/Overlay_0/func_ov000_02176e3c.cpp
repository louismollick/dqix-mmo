#include <globaldefs.h>

struct TextWindowManager_0205d81c;

struct TextWindow_0205d0e0 {
    char unknown_0_[0xc5];
    unsigned char unknown_c5_;
};

struct Struct_ov000_02176e3c {
    char unknown_0_[0x118];
    int cursorChange_118_;
    char unknown_11c_[0x188 - 0x11c];
    char unknown_188_[1];
};

extern "C" TextWindow_0205d0e0* FindTextWindow_0205d81c(TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void RefreshBattlePartyCommandMenuText_ov000_02177330(void*);
extern "C" void RefreshBattleMiscMenuText_ov000_02177558(void*);
extern "C" void RefreshBattleTacticsMemberMenuText_ov000_02177798(void*);
extern "C" void RefreshBattleTacticsMenuText_ov000_02177a7c(void*);
extern "C" void func_ov000_02177cb8(void*);
extern "C" void func_ov000_02177f28(void*);
extern "C" void func_ov000_0217819c(void*);
extern "C" void RefreshBattleLineUpMenuText_ov000_021785fc(void*);
extern "C" int HasCursorFrame_ov000_0217542c(void*);
extern "C" void RefreshPanelCommandMenuText_ov000_02176498(void* panel, int hasFrame);
extern "C" void func_ov000_021788d8(void*, int, int);
extern "C" void RefreshSpellListText_ov000_02178cbc(void* battleUI, int arg1, int arg2);
extern "C" void func_ov000_02179128(void* arg0, int arg1, int arg2);
extern "C" void func_ov000_021795e0(void* arg0, int arg1, int arg2);
extern "C" void func_ov000_02179a14(void*, int, int);
extern "C" void func_ov000_02179c6c(void*, int);
extern "C" void func_ov000_0217a0a4(Struct_ov000_02176e3c* arg0, int arg1);
extern "C" void func_ov000_0217a628(void*, int, int);

// USA: RebuildBattleMenuWindowText_ov000_02176e3c
extern "C" ARM void RebuildBattleMenuWindowText_ov000_02176e3c(Struct_ov000_02176e3c* battleUI, int panel, int windowId, int panelCount, int enemyTargetCount, unsigned char hasCursorMark) {
    TextWindow_0205d0e0* window = FindTextWindow_0205d81c(
        (TextWindowManager_0205d81c*)battleUI->unknown_188_, (unsigned char)windowId);
    if (window == 0) {
        return;
    }
    int savedCursorChange = battleUI->cursorChange_118_;
    int hasFrame = (window->unknown_c5_ & 2) ? 1 : 0;
    battleUI->cursorChange_118_ = 1;
    if (hasFrame) {
        battleUI->cursorChange_118_ = 2;
    }
    if (hasCursorMark) {
        window->unknown_c5_ |= 0x40;
    } else {
        window->unknown_c5_ &= ~0x40;
    }
    switch (windowId) {
    case 1:
        RefreshBattlePartyCommandMenuText_ov000_02177330(battleUI);
        break;
    case 2:
        RefreshBattleMiscMenuText_ov000_02177558(battleUI);
        break;
    case 3:
        RefreshBattleTacticsMemberMenuText_ov000_02177798(battleUI);
        break;
    case 4:
        RefreshBattleTacticsMenuText_ov000_02177a7c(battleUI);
        break;
    case 5:
        func_ov000_02177cb8(battleUI);
        break;
    case 6:
        func_ov000_02177f28(battleUI);
        break;
    case 7:
        func_ov000_0217819c(battleUI);
        break;
    case 8:
        RefreshBattleLineUpMenuText_ov000_021785fc(battleUI);
        break;
    case 13:
        if (panel != 0) {
            RefreshPanelCommandMenuText_ov000_02176498((void*)panel, HasCursorFrame_ov000_0217542c(battleUI));
        }
        break;
    case 14:
        func_ov000_021788d8(battleUI, panel, enemyTargetCount);
        break;
    case 15:
        RefreshSpellListText_ov000_02178cbc(battleUI, panelCount, enemyTargetCount);
        break;
    case 16:
        func_ov000_02179128(battleUI, panelCount, enemyTargetCount);
        break;
    case 17:
        func_ov000_021795e0(battleUI, panelCount, enemyTargetCount);
        break;
    case 18:
    case 19:
    case 20:
        func_ov000_02179a14(battleUI, panel, panelCount);
        break;
    case 21:
        func_ov000_02179c6c(battleUI, panel);
        break;
    case 23:
        func_ov000_0217a0a4(battleUI, panel);
        break;
    case 25:
        func_ov000_0217a628(battleUI, panel, enemyTargetCount);
        break;
    }
    battleUI->cursorChange_118_ = savedCursorChange;
}

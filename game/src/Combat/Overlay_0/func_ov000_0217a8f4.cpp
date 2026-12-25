#include <globaldefs.h>

struct TextWindow_ov000_0217a8f4_2 {
    char unknown_0_[0xac];
    short tileX_ac_;
    short tileY_ae_;
    char unknown_b0_[0xc4 - 0xb0];
    unsigned char id_c4_;
    char unknown_c5_[0xe0 - 0xc5];
};

struct TextWindowManager_0205d81c {
    char unknown_0_[0xfc];
    TextWindow_ov000_0217a8f4_2 textWindows_fc_[7];
};

struct PartyMemberPanel_ov000_0217a8f4 {
    char unknown_0_[0x44];
    int x_44_;
    int y_48_;
};

struct BattleUI_ov000_0217a8f4_3 {
    char unknown_0_[0x17c];
    int selectedMemberIndex_17c_;
    char unknown_180_[0x188 - 0x180];
    TextWindowManager_0205d81c windowManager_188_;
};

struct Struct_ov000_02183548 {
    short windowId_0_;
    short tileXOffset_2_;
    short tileYOffset_4_;
};

struct Struct_ov000_021834d4 {
    unsigned char windowId_0_;
    unsigned char attachedWindowId_1_;
};

extern Struct_ov000_02183548 gPanelWindowTileOffsetTable_ov000_02183548[];
extern Struct_ov000_021834d4 gPanelMenuAttachedWindowPairs_ov000_021834d4[];

extern "C" PartyMemberPanel_ov000_0217a8f4* FindPartyMemberPanel_ov000_02161318(BattleUI_ov000_0217a8f4_3* battleUI, int memberIndex);
extern "C" void PositionAttachedWindowPair_ov000_02176210(TextWindowManager_0205d81c* windowManager, int windowId, int attachedWindowId);
extern "C" void SetTouchMenuCursorEntryRects_0205d904(unsigned char* windowManager);

// USA: PositionPanelMenuWindows_ov000_0217a8f4
extern "C" ARM void PositionPanelMenuWindows_ov000_0217a8f4(BattleUI_ov000_0217a8f4_3* battleUI) {
    PartyMemberPanel_ov000_0217a8f4* panel = FindPartyMemberPanel_ov000_02161318(battleUI, battleUI->selectedMemberIndex_17c_);
    if (panel == 0) {
        return;
    }
    int panelX = panel->x_44_;
    int panelY = panel->y_48_;
    TextWindow_ov000_0217a8f4_2* window;
    int i;
    for (i = 0; i < 7; i++) {
        window = &battleUI->windowManager_188_.textWindows_fc_[i];
        int windowId = window->id_c4_;
        int j;
        for (j = 0; gPanelWindowTileOffsetTable_ov000_02183548[j].windowId_0_ > 0; j++) {
            if (windowId == gPanelWindowTileOffsetTable_ov000_02183548[j].windowId_0_) {
                window->tileX_ac_ = gPanelWindowTileOffsetTable_ov000_02183548[j].tileXOffset_2_ + (panelX >> 3);
                window->tileY_ae_ = gPanelWindowTileOffsetTable_ov000_02183548[j].tileYOffset_4_ + (panelY >> 3);
                break;
            }
        }
    }
#if defined(jpn)
    PositionAttachedWindowPair_ov000_02176210(&battleUI->windowManager_188_, 7, 33);
    PositionAttachedWindowPair_ov000_02176210(&battleUI->windowManager_188_, 15, 34);
    PositionAttachedWindowPair_ov000_02176210(&battleUI->windowManager_188_, 16, 35);
    PositionAttachedWindowPair_ov000_02176210(&battleUI->windowManager_188_, 17, 36);
    PositionAttachedWindowPair_ov000_02176210(&battleUI->windowManager_188_, 21, 22);

#else
    Struct_ov000_021834d4* windowPair = gPanelMenuAttachedWindowPairs_ov000_021834d4;
    while (true) {
        if (windowPair->windowId_0_ == 0xff) {
            break;
        }
        PositionAttachedWindowPair_ov000_02176210(&battleUI->windowManager_188_, windowPair->windowId_0_, windowPair->attachedWindowId_1_);
        windowPair++;
    }

#endif
    SetTouchMenuCursorEntryRects_0205d904((unsigned char*)&battleUI->windowManager_188_);
}

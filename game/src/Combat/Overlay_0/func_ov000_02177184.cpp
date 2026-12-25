#include <globaldefs.h>
#include "std_library_functions.h"

struct Struct_0204c87c;
struct TextWindowManager_0205d6a0;
extern "C" int IsTextWindowOpen_0204c7e0(unsigned char* textWindow);
extern "C" void UpdateTextWindowAndScreenData_0204c964(struct Struct_0204c87c* textWindow);
extern "C" void* CopyPartyCommandMenuOrder_ov000_02174da4(int battleUI, void* commandOrder);
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void EnableKeyMenuCursor_0205cf04(void* windowManager);
extern "C" void EnableTouchMenuCursor_0205cef8(void* windowManager);
extern "C" void SetMenuCursorsGrid_0205cf28(unsigned char* cursors, int columnCount, int rowCount, int isRowMajor);
extern "C" void SetMenuCursorIndex_0205bb04(void* cursor, int index);
extern "C" void SetCursorIndex_0205d7a0(unsigned char* windowManager, int index);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void func_ov000_0217737c(void* arg0, void* arg1);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif
extern "C" void PositionPanelMenuWindows_ov000_0217a8f4(void* battleUI);

struct Struct_ov000_02177184 {
    char unknown_0_[0x54];
    char keyCursor_54_[4];
    int pageCount_58_;
    char unknown_5c_[0x9c - 0x5c];
    unsigned char* pTextWindows_9c_;
    short nextWidth_a0_;
    short nextHeight_a2_;
    short nextX_a4_;
    short nextY_a6_;
    short nextTextX_a8_;
    short nextTextY_aa_;
    short nextCharacterAdvance_ac_;
    short nextLineHeight_ae_;
    char unknown_b0_;
    unsigned char nextWindowId_b1_;
};

struct Struct_ov000_02177184_2 {
    char unknown_0_[0x188];
    struct Struct_ov000_02177184 windowManager_188_;
#if defined(jpn)
    char unknown_23c_[0x1fa1 - 0x188 - sizeof(struct Struct_ov000_02177184)];
#else
    char unknown1_23c_[0x1d69 - 0x188 - sizeof(struct Struct_ov000_02177184)];
#endif
    signed char partyCommandRow_1d69_;
    char unknown_1d6a_[0x1d72 - 0x1d6a];
    unsigned short flags_1d72_;
};

// USA: OpenPartyCommandMenu_ov000_02177184
extern "C" ARM void OpenPartyCommandMenu_ov000_02177184(struct Struct_ov000_02177184_2* battleUI, int panel) {
    if (!panel) {
        return;
    }
    struct Struct_ov000_02177184* windowManager = &battleUI->windowManager_188_;
    unsigned char* textWindows = windowManager->pTextWindows_9c_;
    if (IsTextWindowOpen_0204c7e0(textWindows)) {
        UpdateTextWindowAndScreenData_0204c964((struct Struct_0204c87c*)textWindows);
        battleUI->flags_1d72_ &= ~2;
        return;
    }
    int commandOrder[4];
    CopyPartyCommandMenuOrder_ov000_02174da4((int)battleUI, commandOrder);
    int commandCount = 0;
    for (int i = 0; i < 4; i++) {
        if (commandOrder[i] >= 0) {
            commandCount++;
        }
    }
    battleUI->partyCommandRow_1d69_ = 0;
    CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)windowManager, 1);
    EnableKeyMenuCursor_0205cf04(windowManager);
    EnableTouchMenuCursor_0205cef8(windowManager);
    SetMenuCursorsGrid_0205cf28((unsigned char*)windowManager, 1, commandCount, 0);
    windowManager->pageCount_58_ = 1;
    SetMenuCursorIndex_0205bb04(windowManager->keyCursor_54_, 0);
    if (commandCount == 3) {
        windowManager->nextWidth_a0_ = 8;
        windowManager->nextHeight_a2_ = 6;
    }
    if (commandCount == 4) {
        windowManager->nextWidth_a0_ = 8;
        windowManager->nextHeight_a2_ = 1;
    }
    windowManager->nextX_a4_ = 9;
    windowManager->nextY_a6_ = 1;
    if (commandCount == 3) {
        windowManager->nextTextX_a8_ = 0xc;
        windowManager->nextTextY_aa_ = 8;
    }
    if (commandCount == 4) {
        windowManager->nextTextX_a8_ = 0xc;
        windowManager->nextTextY_aa_ = 4;
    }
    windowManager->nextCharacterAdvance_ac_ = 0xa;
    windowManager->nextLineHeight_ae_ = 0xb;
    windowManager->nextWindowId_b1_ = 1;
    SetCursorIndex_0205d7a0((unsigned char*)windowManager, battleUI->partyCommandRow_1d69_);
#if defined(jpn)
    void* textBuffer = *(void**)(GetMessageWindow_020421a0() + 0x28);
    memset(textBuffer, 0, 0x800);
#else
    void* textBuffer = *(void**)(GetMessageWindow_020421a0() + 0x5c);
    memset(textBuffer, 0, 0x960);
#endif
    func_ov000_0217737c(battleUI, textBuffer);
#if defined(jpn)
    OpenTextWindow_0205d304(windowManager, textBuffer, 0, 1, 0, 1, 0);
#else
    OpenTextWindow_0205d304(windowManager, textBuffer, 0, 1, 0, 1, 0, 0);
#endif
    PositionPanelMenuWindows_ov000_0217a8f4(battleUI);
}

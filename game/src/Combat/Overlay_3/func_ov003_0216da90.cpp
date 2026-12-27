#include <globaldefs.h>
#include "std_library_functions.h"

#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
struct TextWindowManager_0205d81c;
struct MenuCursor_0205ba68;
struct MenuCursor_0205bacc;
struct Struct_0201099c_3;
struct Struct_02000c9c_8;

struct Struct_ov003_0216da90_2
{
    int unknown_0_;
    int pageCount_4_;
    char unknown_8_[0x40 - 0x8];
};

struct Struct_ov003_0216da90_3
{
    short unknown_0_;
    short unknown_2_;
    short unknown_4_;
    short unknown_6_;

    void inline_ov003_0216da90(short arg0, short arg1)
    {
        unknown_0_ = arg0;
        unknown_2_ = arg1;
    }

    void inline_ov003_0216da90_2(short arg0, short arg1)
    {
        unknown_4_ = arg0;
        unknown_6_ = arg1;
    }
};

struct Struct_ov003_0216da90_4
{
    int unknown_0_;
    Struct_ov003_0216da90_2 touchCursor_4_;
    char unknown_44_[0x54 - 0x44];
    Struct_ov003_0216da90_2 keyCursor_54_;
    unsigned char isTouchMenuCursorEnabled_94_;
    unsigned char isKeyMenuCursorEnabled_95_;
    char unknown_96_[0xa0 - 0x96];
    Struct_ov003_0216da90_3 nextLayout_a0_;
    Struct_ov003_0216da90_3 layout_a8_;
    char unknown_b0_;
    unsigned char nextWindowId_b1_;
    char unknown_b2_[3];
    unsigned char isNextWindowTransparent_b5_;
};

struct Struct_ov003_0216da90
{
    char unknown_0_[0x10];
    int cursorChange_10_;
    char unknown1_14_[0x12c0 - 0x14];
    Struct_ov003_0216da90_4* pWindowManager_12c0_;
    char unknown_12c4_[0x1324 - 0x12c4];
    char stringList_1324_[4];
};

extern "C" void __clear(void* arg0, int arg1);
extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void EnableTouchMenuCursor_0205cef8(void* windowManager);
extern "C" unsigned char func_0200fb08(Struct_02000c9c_8* arg0);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570* windowManager);
extern "C" void AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
extern "C" Struct_ov003_0216da90_4* FindTextWindow_0205d81c(TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void SetMenuCursorGrid_0205ba68(MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
extern "C" void SetMenuCursorItemCount_0205bacc(MenuCursor_0205bacc* cursor, int itemCount);

extern short data_ov003_0217f560[];

// Both the initial window and cursor redraw use this localized four-row
// string. Drop the second row (tag mode) and renumber the touch targets.
void AppendInnChoices(char* buffer, const StringList* strings) {
    AppendText_02042058(buffer, strings->GetString(0x5c));
    char* canvass = strstr(buffer, "<N=1>");
    char* book = strstr(buffer, "<N=2>");
    char* leave = strstr(buffer, "<N=3>");
    if (canvass && book && leave) {
        book[3] = '1';
        leave[3] = '2';
        memmove(canvass, book, strlen(book) + 1);
    }
}

// USA: OpenInnReceptionMenuWindow_ov003_0216da90
extern "C" ARM void OpenInnReceptionMenuWindow_ov003_0216da90(Struct_ov003_0216da90* reception)
{
    SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)reception->pWindowManager_12c0_, 0, 1);
    reception->pWindowManager_12c0_->nextWindowId_b1_ = 0;
    reception->pWindowManager_12c0_->layout_a8_.inline_ov003_0216da90(0xd, 5);
    reception->pWindowManager_12c0_->layout_a8_.inline_ov003_0216da90_2(0xa, 0xc);
    reception->pWindowManager_12c0_->isNextWindowTransparent_b5_ = 1;
    EnableTouchMenuCursor_0205cef8(reception->pWindowManager_12c0_);

    short windowWidth = data_ov003_0217f560[func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance())];
    reception->pWindowManager_12c0_->nextLayout_a0_.inline_ov003_0216da90(windowWidth, 6);
    reception->pWindowManager_12c0_->nextLayout_a0_.inline_ov003_0216da90_2(0x1f - windowWidth, 1);

    char menuText[0x100];
    char var2[0x40];
    __clear(menuText, 0x100);
    __clear(var2, 0x40);
    if (reception->cursorChange_10_ == 2)
        AppendFrameTag_02041c08(menuText, GetCursorIndex_0205d794((Struct_0205c570*)reception->pWindowManager_12c0_), 8, 5, 5, 5);
    AppendInnChoices(menuText, (StringList*)reception->stringList_1324_);
    OpenTextWindow_0205d304(reception->pWindowManager_12c0_, menuText, 0, 0, 0, 1, 0, 0);

    Struct_ov003_0216da90_4* textWindow = FindTextWindow_0205d81c((TextWindowManager_0205d81c*)reception->pWindowManager_12c0_, 0);
    if (textWindow)
        textWindow->layout_a8_.inline_ov003_0216da90_2(0x1f - textWindow->layout_a8_.unknown_0_, textWindow->layout_a8_.unknown_6_);

    Struct_ov003_0216da90_4* windowManager = reception->pWindowManager_12c0_;
    windowManager->touchCursor_4_.pageCount_4_ = 1;
    windowManager->keyCursor_54_.pageCount_4_ = 1;
    SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)&windowManager->touchCursor_4_, 1, 3, 0);
    SetMenuCursorGrid_0205ba68((MenuCursor_0205ba68*)&windowManager->keyCursor_54_, 1, 3, 0);
    SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)&windowManager->touchCursor_4_, 3);
    SetMenuCursorItemCount_0205bacc((MenuCursor_0205bacc*)&windowManager->keyCursor_54_, 3);
    windowManager->isTouchMenuCursorEnabled_94_ = 1;
    windowManager->isKeyMenuCursorEnabled_95_ = 1;
}

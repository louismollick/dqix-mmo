#include <globaldefs.h>
#include "Resource/StringList.h"

struct TextWindowManager_0205de24_2;
struct MenuCursor_0205ba68;
struct MenuCursor_0205bacc;
struct TextWindowManager_0205d81c;
struct TextWindow_0204c610;
struct Struct_0201099c_3;

struct Struct_ov003_0216fc58 {
    char unknown_0_[0xac];
    short tileX_ac_;
    short tileY_ae_;
};

extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void EnableTouchMenuCursor_0205cef8(void* windowManager);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" short func_ov003_0216df38(char* arg0, struct Struct_0201099c_3* arg1, int arg2);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern char data_ov003_0217ea90[];
extern char data_ov003_0217eaac[];
extern char data_ov003_0217eabf[];
extern char data_ov003_0217ea6f[];
#else
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif
extern "C" void SetMenuCursorGrid_0205ba68(struct MenuCursor_0205ba68* cursor, int columnCount, int rowCount, int isRowMajor);
extern "C" void SetMenuCursorItemCount_0205bacc(struct MenuCursor_0205bacc* cursor, int itemCount);
extern "C" struct Struct_ov003_0216fc58* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);
extern "C" void GetTextWindowEntryRect_0204c610(struct TextWindow_0204c610* textWindow, int entryIndex, short* outX, short* outY, short* outWidth, short* outHeight);
extern "C" void* func_ov023_021e2ca8(void* arg0, void* arg1, int arg2, int arg3);
extern "C" void* func_ov023_021e2cc8(void* arg0, void* arg1, int arg2, int arg3);

#if defined(jpn)
// USA: OpenGuestMenu_ov003_0216fc58
extern "C" ARM void OpenGuestMenu_ov003_0216fc58(char* guestList, int isInRoyalSuite, int entryIndex) {
    char* windowManager = *(char**)(guestList + 0x3c);
    if (windowManager == 0) {
        return;
    }
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)windowManager, 0, 1);

    (*(char**)(guestList + 0x3c))[0xb1] = 0;

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xa0) = 0x11;
    *(short*)(windowManager + 0xa2) = 9;

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xa4) = 6;
    *(short*)(windowManager + 0xa6) = 6;

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xa8) = 0;
    *(short*)(windowManager + 0xaa) = 0xe;

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xac) = 0xa;
    *(short*)(windowManager + 0xae) = 0x10;

    (*(char**)(guestList + 0x3c))[0xb5] = 1;

    EnableTouchMenuCursor_0205cef8(*(char**)(guestList + 0x3c));

    char menuText[0x200];
    char entryText[0x80];
    __clear(menuText, 0x200);
    __clear(entryText, 0x80);
    AppendFrameTag_02041c08(menuText, entryIndex, 8, 5, 5, 5);

    if (isInRoyalSuite) {
        sprintf(entryText, data_ov003_0217ea90, ((StringList*)((struct Struct_0201099c_3*)(guestList + 0xdc)))->GetString(6));
    } else {
        sprintf(entryText, data_ov003_0217ea90, ((StringList*)((struct Struct_0201099c_3*)(guestList + 0xdc)))->GetString(5));
    }
    AppendText_02042058(menuText, entryText);
    sprintf(entryText, data_ov003_0217eaac, ((StringList*)((struct Struct_0201099c_3*)(guestList + 0xdc)))->GetString(7));
    AppendText_02042058(menuText, entryText);
    sprintf(entryText, data_ov003_0217eabf, data_ov003_0217ea6f);
    AppendText_02042058(menuText, entryText);

    OpenTextWindow_0205d304(*(char**)(guestList + 0x3c), menuText, 0, 0, 0, 1, 0);

    windowManager = *(char**)(guestList + 0x3c);
    *(int*)(windowManager + 0x8) = 1;
    *(int*)(windowManager + 0x58) = 1;
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(windowManager + 0x4), 1, 3, 0);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(windowManager + 0x54), 1, 3, 0);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(windowManager + 0x4), 3);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(windowManager + 0x54), 3);
}
#else
// USA: OpenGuestMenu_ov003_0216fc58
extern "C" ARM void OpenGuestMenu_ov003_0216fc58(char* guestList, int isInRoyalSuite, int entryIndex) {
    char* windowManager = *(char**)(guestList + 0x3c);
    if (windowManager == 0) {
        return;
    }
    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)windowManager, 0, 1);

    (*(char**)(guestList + 0x3c))[0xb1] = 0;

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xa0) = 0x11;
    *(short*)(windowManager + 0xa2) = 9;

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xa4) = 6;
    *(short*)(windowManager + 0xa6) = 6;

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xa8) = 0xc;
    *(short*)(windowManager + 0xaa) = 0xe;

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xac) = 0xa;
    *(short*)(windowManager + 0xae) = 0x10;

    (*(char**)(guestList + 0x3c))[0xb5] = 1;

    EnableTouchMenuCursor_0205cef8(*(char**)(guestList + 0x3c));

    char menuText[0x200];
    __clear(menuText, 0x200);
    AppendFrameTag_02041c08(menuText, entryIndex, 8, 5, 5, 5);

    short tileWidth = func_ov003_0216df38(menuText, (struct Struct_0201099c_3*)(guestList + 0xdc), isInRoyalSuite);

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xa4) = (short)((0x20 - tileWidth) >> 1);
    *(short*)(windowManager + 0xa6) = 6;

    windowManager = *(char**)(guestList + 0x3c);
    *(short*)(windowManager + 0xa0) = tileWidth;
    *(short*)(windowManager + 0xa2) = 9;

    OpenTextWindow_0205d304(*(char**)(guestList + 0x3c), menuText, 0, 0, 0, 1, 0, 0);

    windowManager = *(char**)(guestList + 0x3c);
    *(int*)(windowManager + 0x8) = 1;
    *(int*)(windowManager + 0x58) = 1;
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(windowManager + 0x4), 1, 3, 0);
    SetMenuCursorGrid_0205ba68((struct MenuCursor_0205ba68*)(windowManager + 0x54), 1, 3, 0);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(windowManager + 0x4), 3);
    SetMenuCursorItemCount_0205bacc((struct MenuCursor_0205bacc*)(windowManager + 0x54), 3);

    struct Struct_ov003_0216fc58* textWindow = FindTextWindow_0205d81c(*(struct TextWindowManager_0205d81c**)(guestList + 0x3c), 0);
    if (textWindow == 0) {
        return;
    }

    short windowX = textWindow->tileX_ac_ * 8;
    short windowY = textWindow->tileY_ae_ * 8;
    short groupId = 0x16;
    for (int i = 0; i < 3; i++, groupId++) {
        short entryX, entryY, entryWidth, entryHeight;
        GetTextWindowEntryRect_0204c610((struct TextWindow_0204c610*)textWindow, (short)i, &entryX, &entryY, &entryWidth, &entryHeight);
        func_ov023_021e2ca8(*(void**)(guestList + 0xd4), (void*)groupId, (short)(entryX + windowX), (short)(entryY + windowY));
        func_ov023_021e2cc8(*(void**)(guestList + 0xd4), (void*)groupId, entryWidth, entryHeight);
    }
}
#endif

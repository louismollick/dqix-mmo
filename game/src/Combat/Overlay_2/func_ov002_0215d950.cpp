#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

struct MenuCursor_0205c508;
struct MessageWindow_020465c0;
struct ItemTable_0201099c_10;
struct ItemBag_0207cf30_3;

extern "C" void *GetMessageWindow_020421a0();
extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" void GetMenuCursorPageRange_0205c508(struct MenuCursor_0205c508 *cursor, int *outPageStartIndex, int *outPageEndIndex);
extern "C" void ClearMessageParams_02046380(void *window);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0 *window, int index, int number);
extern "C" char *FindItemData_020dedd0(ItemTable_0201099c_10 *itemTable, int itemId);
extern "C" void CopyCapitalizedText_0206819c(const char *text, char *outText, int font);
extern "C" int GetBagItemCount_020a0b3c(ItemBag_0207cf30_3 *bag, int itemId);
extern "C" void SetMenuWindowPageNumber_ov002_0215b918(unsigned char *menu, int windowId, int page, int pageCount);
extern "C" void __clear(void *arg0, int arg1);
extern "C" int sprintf(char *arg0, const char *arg1, ...);
extern char gRightAlignedItemCountFormat_ov002_0216d270[];
#if defined(jpn)
struct Struct_02046574_2;
struct Struct_0201099c_3;
extern "C" int func_020d2ff0(const char *arg0);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2 *window, int index, char *text);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char *window, int index, unsigned char width);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char *window, int index, unsigned char alignment);
extern "C" void func_020474a8(void *arg0, int arg1, const char *arg2, char *arg3);
extern "C" void AppendFontSizeTag_02041d9c(char *buffer, int fontSize);
extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
#endif

// USA: BuildImportantItemsWindowText_ov002_0215d950
extern "C" ARM void BuildImportantItemsWindowText_ov002_0215d950(char *menu, char *buffer, int hasFrame) {
#if defined(jpn)
    char countText[0x40];
    int pageStartIndex, pageEndIndex;
    char *bag;
    void *messageWindow;
    int entryIndex;
    int i;
    int pageCount;
    if (buffer == 0) return;
    int cursorRow = *(short *) (menu + 0x1a00 + 0xb0) & 7;
    if (hasFrame) AppendFrameTag_02041c08(buffer, cursorRow, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(buffer, cursorRow);
    bag       = (char *) GetParty_02010828(GameState::GetInstance()) + 0xe04;
    messageWindow       = GetMessageWindow_020421a0();
    char *windowManager = menu + 0xe20;
    int page   = *(int *) (windowManager + 0x68);
    pageCount     = *(int *) (windowManager + 0x58);
    GetMenuCursorPageRange_0205c508((struct MenuCursor_0205c508 *) (windowManager + 0x54), &pageStartIndex, &pageEndIndex);
    entryIndex = 0;
    for (i = pageStartIndex; i < pageEndIndex; i++) {
        ClearMessageParams_02046380(messageWindow);
        SetMessageNumber_020465c0((MessageWindow_020465c0 *) messageWindow, 0, entryIndex);
        char *itemData = FindItemData_020dedd0((ItemTable_0201099c_10 *) (menu + 0x750), *(short *) (bag + i * 2 + 0xc));
        if (itemData != 0) {
            int textLength = func_020d2ff0(buffer);
            SetMessageString_02046574((struct Struct_02046574_2 *) messageWindow, 0, *(char **) (itemData + 4));
            func_020474a8(messageWindow, 0xa, (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 8)))->GetString(0x480)),
                          buffer + textLength);
            memset(countText, 0, sizeof(countText));
            sprintf(countText, (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 8)))->GetString(0x481)),
                    GetBagItemCount_020a0b3c((ItemBag_0207cf30_3 *) bag, *(short *) (itemData + 0x18)));
            AppendText_02042058(buffer, countText);
            if (i != pageEndIndex - 1) AppendText_02042058(buffer, *(char **) (menu + 0x1000 + 0xaa4));
        }
        entryIndex++;
    }
    if (pageCount > 1) {
        SetMessageNumber_020465c0((MessageWindow_020465c0 *) messageWindow, 0, page + 1);
        SetMessageNumber_020465c0((MessageWindow_020465c0 *) messageWindow, 1, pageCount);
        SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, 0, 2);
        SetMessageNumberWidth_020465f0((unsigned char *) messageWindow, 1, 2);
        SetMessageNumberAlignment_020465d8((unsigned char *) messageWindow, 0, 1);
        SetMessageNumberAlignment_020465d8((unsigned char *) messageWindow, 1, 0);
        AppendFontSizeTag_02041d9c(buffer, 8);
        AppendText_02042058(buffer, (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 8)))->GetString(0x47f)));
    }
#else
    char itemName[0x100];
    char countText[0x40];
    int pageStartIndex, pageEndIndex;
    char *bag;
    int entryIndex;
    int i;
    int pageCount;
    if (buffer == 0) return;
    int cursorRow = *(short *) (menu + 0x1be8) & 7;
    if (hasFrame) AppendFrameTag_02041c08(buffer, cursorRow, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(buffer, cursorRow);
    bag       = (char *) GetParty_02010828(GameState::GetInstance()) + 0xe04;
    void *messageWindow = GetMessageWindow_020421a0();
    char *windowManager = menu + 0x2c8 + 0xc00;
    int page   = *(int *) (windowManager + 0x68);
    pageCount     = *(int *) (windowManager + 0x58);
    GetMenuCursorPageRange_0205c508((struct MenuCursor_0205c508 *) (windowManager + 0x54), &pageStartIndex, &pageEndIndex);
    entryIndex = 0;
    for (i = pageStartIndex; i < pageEndIndex; i++) {
        ClearMessageParams_02046380(messageWindow);
        SetMessageNumber_020465c0((MessageWindow_020465c0 *) messageWindow, 0, entryIndex);
        char *itemData = FindItemData_020dedd0((ItemTable_0201099c_10 *) (menu + 0x3ec + 0x400),
                                                                    *(short *) (bag + i * 2 + 0xc));
        if (itemData != 0) {
            __clear(itemName, sizeof(itemName));
            CopyCapitalizedText_0206819c(*(const char **) (itemData + 4), itemName, 0);
            AppendMenuEntry_02041b70(buffer, entryIndex, itemName);
            __clear(countText, sizeof(countText));
            sprintf(countText, gRightAlignedItemCountFormat_ov002_0216d270,
                    GetBagItemCount_020a0b3c((ItemBag_0207cf30_3 *) bag, *(short *) (itemData + 0x18)));
            AppendText_02042058(buffer, countText);
            if (i != pageEndIndex - 1) AppendText_02042058(buffer, *(char **) (menu + 0x1000 + 0xbdc));
        }
        entryIndex++;
    }
    if (pageCount > 1) SetMenuWindowPageNumber_ov002_0215b918((unsigned char *) menu, 10, page, pageCount);
#endif
}

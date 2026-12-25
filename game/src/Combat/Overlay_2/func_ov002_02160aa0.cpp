#include <globaldefs.h>
#include "Resource/StringList.h"



struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" int AppendTextColorTag_02041e70(char *buffer, int colorIndex);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" int GetPartyTrickListId_ov002_0215a9b4(void *menu, short listIndex);
extern "C" int GetPartyTrickByListId_0206e3d4(int flagManager, int listId);
extern "C" void SetMenuWindowPageNumber_ov002_0215b918(unsigned char *menu, int windowId, int page, int pageCount);
extern "C" char *func_0205ec34(void);
extern "C" char gPartyTrickColumnTag_ov002_0216d2b4[];

// USA: BuildPartyTrickListWindowText_ov002_02160aa0
extern "C" ARM void BuildPartyTrickListWindowText_ov002_02160aa0(unsigned char *menu, char *buffer, int hasFrame) {
    if (buffer == NULL) return;

    short cursorIndex                                    = *(short *) (menu + 0x1c00 + 0xc);
    int index                                 = cursorIndex % 16;
    *(unsigned char *) (menu + 0x2000 + 0x484) = cursorIndex / 16;
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, index, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, index);

    short entryIndex = 0;
    unsigned char pageEndIndex;
    unsigned char i = *(unsigned char *) (menu + 0x2000 + 0x484) << 4;
    pageEndIndex             = i + 0x10;
    char *flagManager      = func_0205ec34();
    for (; i < pageEndIndex; i++) {
        index = GetPartyTrickByListId_0206e3d4((int) flagManager, GetPartyTrickListId_ov002_0215a9b4(menu, i));
        if (index == 0) {
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendMenuEntry_02041b70(buffer, entryIndex,
                          (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x119c + 1)));
        } else if (*(unsigned int *) (menu + 0x2000 + 0x480) & (1 << (index - 1))) {
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendMenuEntry_02041b70(buffer, entryIndex,
                          (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString((short) (index + 0x119d))));
        } else {
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendMenuEntry_02041b70(buffer, entryIndex,
                          (const char *) ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x119c)));
        }
        entryIndex++;
        if (i & 1) {
            AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + 0xbdc));
        } else {
            AppendText_02042058(buffer, gPartyTrickColumnTag_ov002_0216d2b4);
        }
    }
    AppendTextColorTag_02041e70(buffer, 0xf);
    SetMenuWindowPageNumber_ov002_0215b918(menu, 0x22, *(unsigned char *) (menu + 0x2000 + 0x484), 2);
}

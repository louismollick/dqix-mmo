#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);

// USA: BuildYesNoWindowText_ov002_021610c4
extern "C" ARM void BuildYesNoWindowText_ov002_021610c4(unsigned char* menu, char* buffer, int hasFrame) {
#if defined(jpn)
    enum { Enum_ov002_021610c4_7186 = 0x1ada, Enum_ov002_021610c4_32 = 0x8, Enum_ov002_021610c4_7132 = 0x1aa4 };
#else
    enum { Enum_ov002_021610c4_7186 = 0x1c12, Enum_ov002_021610c4_32 = 0x20, Enum_ov002_021610c4_7132 = 0x1bdc };
#endif
    if (buffer == NULL) return;

    int cursorIndex = *(short*)(menu + Enum_ov002_021610c4_7186);
    short stringId = 0x26ad;

    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

    for (int i = 0; i < 2; i++) {
        int entryText = ((int)((StringList*)((Struct_0201099c_3*)(menu + Enum_ov002_021610c4_32)))->GetString(stringId++));
        AppendMenuEntry_02041b70(buffer, i, (const char*)entryText);
        if (i != 1) {
            AppendText_02042058(buffer, *(char**)(menu + Enum_ov002_021610c4_7132));
        }
    }
}

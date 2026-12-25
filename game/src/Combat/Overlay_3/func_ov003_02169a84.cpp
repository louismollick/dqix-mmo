#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov003_02169a84_1261 = 0x4e9 };
#else
enum { Enum_ov003_02169a84_1261 = 0x4ed };
#endif

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);

// USA: BuildBankMenuText_ov003_02169a84
extern "C" ARM void BuildBankMenuText_ov003_02169a84(char* bank, char* buffer, int hasFrame) {
    if (buffer == NULL) return;

    signed char menuCursorIndex = *(signed char*)(bank + Enum_ov003_02169a84_1261);
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, menuCursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, menuCursorIndex);

    struct Struct_0201099c_3* stringList = (struct Struct_0201099c_3*)(bank + 0x64);
    int i = 0;
    while (i < 3) {
        int entryText = ((int)((StringList*)(stringList))->GetString((short)i));
        AppendMenuEntry_02041b70(buffer, i, (const char*)entryText);
        if (i != 2) {
            int lineBreakText = ((int)((StringList*)(stringList))->GetString(0x64));
            AppendText_02042058(buffer, (const char*)lineBreakText);
        }
        i++;
    }
}

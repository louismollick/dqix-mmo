#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov003_0215e13c_961 = 0x3d9 };
enum { Enum_ov003_0215e13c_100 = 0x7c };
enum { Enum_ov003_0215e13c_960 = 0x3d8 };
enum { Enum_ov003_0215e13c_957 = 0x3d5 };
#else
enum { Enum_ov003_0215e13c_961 = 0x3c1 };
enum { Enum_ov003_0215e13c_100 = 0x64 };
enum { Enum_ov003_0215e13c_960 = 0x3c0 };
enum { Enum_ov003_0215e13c_957 = 0x3bd };
#endif

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);

extern char gMenuEntrySeparatorText_ov003_0217ff3e;

// USA: BuildInnMenuText_ov003_0215e13c
extern "C" ARM void BuildInnMenuText_ov003_0215e13c(char* inn, char* buffer, int hasFrame) {
    if (buffer == NULL) return;

    signed char cursorIndex = *(signed char*)(inn + Enum_ov003_0215e13c_961);
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

    struct Struct_0201099c_3* stringList = (struct Struct_0201099c_3*)(inn + Enum_ov003_0215e13c_100);
    int i = 0;
    while (i < *(unsigned char*)(inn + Enum_ov003_0215e13c_960)) {
        unsigned char option = *(unsigned char*)(inn + i + Enum_ov003_0215e13c_957);
        int optionName = ((int)((StringList*)(stringList))->GetString(option));
        AppendMenuEntry_02041b70(buffer, i, (const char*)optionName);
        if (i != *(unsigned char*)(inn + Enum_ov003_0215e13c_960) - 1) {
            AppendText_02042058(buffer, &gMenuEntrySeparatorText_ov003_0217ff3e);
        }
        i++;
    }
}

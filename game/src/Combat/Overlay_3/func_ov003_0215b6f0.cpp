#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);

extern char gMenuEntrySeparatorText_ov003_0217fe7f;

// USA: BuildChurchServiceMenuText_ov003_0215b6f0
extern "C" ARM void BuildChurchServiceMenuText_ov003_0215b6f0(char* church, char* buffer, int hasFrame) {
    if (buffer == NULL) return;

    signed char cursorIndex = *(signed char*)(church + 0x584);
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

    struct Struct_0201099c_3* stringList = (struct Struct_0201099c_3*)(church + 0x64);
    int i = 0;
    while (i < *(unsigned char*)(church + 0x589)) {
        signed char option = *(signed char*)(church + i + 0x58a);
        int optionName = ((int)((StringList*)(stringList))->GetString(option));
        AppendMenuEntry_02041b70(buffer, i, (const char*)optionName);
        if (i != *(unsigned char*)(church + 0x589) - 1) {
            AppendText_02042058(buffer, &gMenuEntrySeparatorText_ov003_0217fe7f);
        }
        i++;
    }
}

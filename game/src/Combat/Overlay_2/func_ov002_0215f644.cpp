#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
enum { Enum_ov002_0215f644_7166 = 0x1ac6, Enum_ov002_0215f644_32 = 0x8 };
#else
enum { Enum_ov002_0215f644_7166 = 0x1bfe, Enum_ov002_0215f644_32 = 0x20 };
#endif

struct Struct_0201099c_3;
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" void GetMiscMenuEntries_ov002_02156080(void* menu, short* outEntryIds, short* outCount);

struct MiscMenuEntryList_ov002_0215f644 {
    short entryCount_0_;
    short entryIds_2_[9];
};

// USA: BuildMiscDescriptionWindowText_ov002_0215f644
extern "C" ARM void BuildMiscDescriptionWindowText_ov002_0215f644(void* menu, char* buffer, int) {
    if (buffer == NULL) {
        return;
    }
    struct MiscMenuEntryList_ov002_0215f644 entryList;
    GetMiscMenuEntries_ov002_02156080(menu, entryList.entryIds_2_, &entryList.entryCount_0_);
    int cursorIndex = *(short*)((char*)menu + Enum_ov002_0215f644_7166);
    short entryId = entryList.entryIds_2_[cursorIndex];
    int stringId = (short)(entryId + 0xfb4);
    int description = ((int)((StringList*)((struct Struct_0201099c_3*)((char*)menu + Enum_ov002_0215f644_32)))->GetString(stringId));
    AppendText_02042058(buffer, (const char*)description);
}

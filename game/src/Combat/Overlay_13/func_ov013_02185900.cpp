#include <globaldefs.h>
#include "Resource/StringList.h"


struct Struct_ov013_021846a0_2 {
#if defined(jpn)
    char unknown_0_[0x5ac];
#else
    char unknown1_0_[0x620];
#endif
    char stringList_620_[0x18];
    unsigned char unknown_638_[4];
    unsigned char state_63c_;
};

#if defined(jpn)
enum { Enum_ov013_02185900_1000 = 2000, Enum_ov013_02185900_1001 = 2001, Enum_ov013_02185900_1002 = 2002 };
#else
enum { Enum_ov013_02185900_1000 = 1000, Enum_ov013_02185900_1001 = 1001, Enum_ov013_02185900_1002 = 1002 };
#endif
extern "C" int AppendFontSizeTag_02041d9c(char* buffer, int fontSize);
struct Struct_0201099c_3;
extern "C" int AppendText_02042058(char* buffer, const char* text);

// USA: BuildSkillPointAllocationMessageWindowText_ov013_02185900
extern "C" ARM void BuildSkillPointAllocationMessageWindowText_ov013_02185900(Struct_ov013_021846a0_2* allocationWindows, char* buffer) {
    AppendFontSizeTag_02041d9c(buffer, 12);

    unsigned char state = allocationWindows->state_63c_;
    if (state == 4) {
        AppendText_02042058(buffer, (const char*)((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(Enum_ov013_02185900_1000)));
    } else if (state == 3) {
        AppendText_02042058(buffer, (const char*)((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(Enum_ov013_02185900_1001)));
    } else if (state == 2) {
        AppendText_02042058(buffer, (const char*)((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(Enum_ov013_02185900_1002)));
    }
}

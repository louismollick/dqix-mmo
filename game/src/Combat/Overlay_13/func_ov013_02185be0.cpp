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
    unsigned char unknown_63d_;
    unsigned char unknown_63e_;
    bool unknown_63f_;
    bool unknown_640_;
    unsigned int unknown_644_;
    int cursorChange_648_;
#if !defined(jpn)
    int unknown_64c_;
#endif
    int unknown_650_;
    void* unknown_654_;
    char* unknown_658_;
    int unknown_65c_;
    int yesNoCursorIndex_660_;
    unsigned char unknown_664_[4];
    int unknown_668_;
    int unknown_66c_;
    int unknown_670_;
    int unknown_674_[5];
    int unknown_688_[5];
    unsigned char unknown_69c_[5];
    char unknown_6a1_[8];
    unsigned char skills_6a9_[5];
};

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" int AppendFontSizeTag_02041d9c(char* buffer, int fontSize);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);

// USA: BuildSkillPointAllocationYesNoWindowText_ov013_02185be0
extern "C" ARM void BuildSkillPointAllocationYesNoWindowText_ov013_02185be0(Struct_ov013_021846a0_2* allocationWindows, char* buffer) {
    char entryText[0x20];
    int i;

    if (allocationWindows->cursorChange_648_ == 2) {
        AppendFrameTag_02041c08(buffer, allocationWindows->yesNoCursorIndex_660_, 9, 3, 6, 2);
    }
    AppendCursorTag_02041ea4(buffer, allocationWindows->yesNoCursorIndex_660_);

    for (i = 0; i < 2; i++) {
        __clear(entryText, 0x20);
        AppendFontSizeTag_02041d9c(entryText, 0xc);
        AppendText_02042058(entryText, (const char*)((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString((short)(i + 0xa))));
        AppendMenuEntry_02041b70(buffer, i, entryText);
        if (i < 1) {
            AppendText_02042058(buffer, (const char*)((int)((StringList*)((Struct_0201099c_3*)allocationWindows->stringList_620_))->GetString(0)));
        }
    }
}

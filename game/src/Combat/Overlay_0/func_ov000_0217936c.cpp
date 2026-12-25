#include <globaldefs.h>
#include "Resource/StringList.h"

struct MenuCursor_0205c508;
struct Struct_0201099c_3;

struct Struct_ov000_0217936c_2 {
    char unknown_0_[0x1e];
    short abilityIndex_1e_;
};

struct Struct_ov000_0217936c {
    char unknown_0_[0xb8];
    char stringList_b8_[0x1dc - 0xb8];
    char keyCursor_1dc_[4];
};

extern "C" void GetMenuCursorPageRange_0205c508(struct MenuCursor_0205c508* cursor, int* outPageStartIndex, int* outPageEndIndex);
extern "C" int HasCursorFrame_ov000_0217542c(void* battleUI);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int* GetPanelAbility_ov000_0217199c(void* panel, int index);
extern "C" int func_ov000_0217c4e8(void* arg0, int arg1);
extern "C" int AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void ExpandInflectionTags_020e4864(int text, char* buffer, int isIndefinite, int arg3, int arg4, int grammaticalCase);
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendText_02042058(char* buffer, const char* text);

// USA: BuildPanelAbilityListText_ov000_0217936c
extern "C" ARM void BuildPanelAbilityListText_ov000_0217936c(struct Struct_ov000_0217936c* battleUI, struct Struct_ov000_0217936c_2* panel, char* buffer) {
#if !defined(jpn)
    char expandedName[0x80];
    char capitalizedName[0x80];
#endif
    int pageStartIndex;
    int pageEndIndex;
    if (panel == NULL || buffer == NULL) {
        return;
    }
    GetMenuCursorPageRange_0205c508((struct MenuCursor_0205c508*)battleUI->keyCursor_1dc_, &pageStartIndex, &pageEndIndex);
    short startIndex = pageStartIndex;
    short endIndex = pageEndIndex;
    short abilityIndex = panel->abilityIndex_1e_;
    if (HasCursorFrame_ov000_0217542c(battleUI)) {
        AppendFrameTag_02041c08(buffer, abilityIndex - startIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, abilityIndex - startIndex);
    for (short i = startIndex; i < endIndex; i++) {
        int* ability = GetPanelAbility_ov000_0217199c(panel, i);
        if (ability == NULL) {
            continue;
        }
#if defined(jpn)
        if (func_ov000_0217c4e8(panel, i)) {
            AppendTextColorTag_02041e70(buffer, 0xf);
        } else {
            AppendTextColorTag_02041e70(buffer, 3);
        }
        AppendMenuEntry_02041b70(buffer, i - startIndex, (const char*)*ability);
#else
        int colorIndex = 3;
        if (func_ov000_0217c4e8(panel, i)) {
            colorIndex = 0xf;
        }
        AppendTextColorTag_02041e70(buffer, colorIndex);
        __clear(expandedName, sizeof(expandedName));
        __clear(capitalizedName, sizeof(capitalizedName));
        ExpandInflectionTags_020e4864(*ability, expandedName, 1, 0, 0, 0);
        CopyCapitalizedText_0206819c(expandedName, capitalizedName, 0);
        AppendMenuEntry_02041b70(buffer, i - startIndex, expandedName);
#endif
        if (i != endIndex - 1) {
            AppendText_02042058(buffer, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)battleUI->stringList_b8_))->GetString(0)));
        }
    }
}

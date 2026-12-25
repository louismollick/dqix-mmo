#include <globaldefs.h>
#include "Resource/StringList.h"

struct MenuCursor_0205c508;
extern "C" void GetMenuCursorPageRange_0205c508(struct MenuCursor_0205c508* cursor, int* outPageStartIndex, int* outPageEndIndex);

extern "C" int HasCursorFrame_ov000_0217542c(void* battleUI);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int GetPanelSpell_ov000_02171674(void* panel, int index);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
struct Struct_0201099c_3;
extern "C" int AppendText_02042058(char* buffer, const char* text);

struct Struct_ov000_02178f28 {
    char unknown_0_[0x20];
    signed char spellIndex_20_;
};

// USA: BuildSpellListText_ov000_02178f28
extern "C" ARM void BuildSpellListText_ov000_02178f28(char* battleUI, struct Struct_ov000_02178f28* panel, char* buffer) {
    if (panel != NULL && buffer != NULL) {
        int pageStartIndex, pageEndIndex;
        GetMenuCursorPageRange_0205c508((struct MenuCursor_0205c508*)(battleUI + 0x1dc), &pageStartIndex, &pageEndIndex);
        signed char pageStart = pageStartIndex;
        signed char pageEnd = pageEndIndex;
        signed char spellIndex = panel->spellIndex_20_;
        if (HasCursorFrame_ov000_0217542c(battleUI)) {
            AppendFrameTag_02041c08(buffer, spellIndex - pageStart, 8, 5, 5, 5);
        }
        AppendCursorTag_02041ea4(buffer, spellIndex - pageStart);
        for (signed char i = pageStart; i < pageEnd; i++) {
            const char** spell = (const char**)GetPanelSpell_ov000_02171674(panel, i);
            if (spell == NULL) continue;
            AppendMenuEntry_02041b70(buffer, i - pageStart, *spell);
            if (i == pageEnd - 1) continue;
            AppendText_02042058(buffer, (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(battleUI + 0xb8)))->GetString(0)));
        }
    }
}

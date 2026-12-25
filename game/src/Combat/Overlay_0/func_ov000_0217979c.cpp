#include <globaldefs.h>
#include "Resource/StringList.h"

struct MenuCursor_0205c508;
extern "C" void GetMenuCursorPageRange_0205c508(struct MenuCursor_0205c508* cursor, int* outPageStartIndex, int* outPageEndIndex);
struct Struct_0201099c_3;
extern "C" int HasCursorFrame_ov000_0217542c(void* battleUI);
extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" void* GetPanelItem_ov000_02171b9c(void* panel, int itemIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" void __clear(void* arg0, int arg1);
extern "C" int AppendText_02042058(char* buffer, const char* text);
#if defined(jpn)
extern "C" int AppendXOffsetTag_02041acc(char* arg0, int arg1);
#else
extern "C" int AppendXOffsetTag_02041acc(char* buffer, int xOffset);
#endif
extern "C" void CopyCapitalizedText_0206819c(const char* text, char* outText, int font);

extern char gEmptyEntryTag_ov000_02184069[];

struct Struct_ov000_0217979c {
    int unknown_0_;
    const char* pName_4_;
    unsigned int category_8_0_ : 4;
};

struct Struct_ov000_0217979c_2 {
    char unknown_0_[0x22];
    signed char itemIndex_22_;
};

// USA: BuildPanelItemListText_ov000_0217979c
extern "C" ARM void BuildPanelItemListText_ov000_0217979c(char* battleUI, struct Struct_ov000_0217979c_2* panel, char* buffer) {
    if (panel == NULL || buffer == NULL) {
        return;
    }
    int pageStartIndex;
    int pageEndIndex;
    GetMenuCursorPageRange_0205c508((struct MenuCursor_0205c508*)(battleUI + 0x1dc), &pageStartIndex, &pageEndIndex);
    signed char pageStart = pageStartIndex;
    signed char pageEnd = pageEndIndex;
    signed char itemIndex = panel->itemIndex_22_;
#if !defined(jpn)
    char* equipmentMark = ((char*)((StringList*)((struct Struct_0201099c_3*)(battleUI + 0xb8)))->GetString(0x13));
    char* separatorText = ((char*)((StringList*)((struct Struct_0201099c_3*)(battleUI + 0xb8)))->GetString(0));
#endif
    if (HasCursorFrame_ov000_0217542c(battleUI)) {
        AppendFrameTag_02041c08(buffer, itemIndex - pageStart, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, itemIndex - pageStart);
    for (signed char i = pageStart; i < pageEnd; i++) {
        struct Struct_ov000_0217979c* item = (struct Struct_ov000_0217979c*)GetPanelItem_ov000_02171b9c(panel, i);
        if (item == NULL) {
            AppendMenuEntry_02041b70(buffer, i - pageStart, gEmptyEntryTag_ov000_02184069);
            continue;
        }
        char entryText[0x80];
        __clear(entryText, 0x80);
        int isEquipment = item->category_8_0_ <= 7;
        if (isEquipment) {
#if defined(jpn)
            AppendText_02042058(entryText, ((char*)((StringList*)((struct Struct_0201099c_3*)(battleUI + 0xb8)))->GetString(0x13)));
#else
            AppendText_02042058(entryText, equipmentMark);
            AppendXOffsetTag_02041acc(entryText, 3);
#endif
        } else {
            AppendXOffsetTag_02041acc(entryText, 8);
        }
#if defined(jpn)
        AppendText_02042058(entryText, item->pName_4_);
#else
        char capitalizedName[0x100];
        __clear(capitalizedName, 0x100);
        CopyCapitalizedText_0206819c(item->pName_4_, capitalizedName, 0);
        AppendText_02042058(entryText, capitalizedName);
#endif
        AppendMenuEntry_02041b70(buffer, i - pageStart, entryText);
        if (i != pageEnd - 1) {
#if defined(jpn)
            AppendText_02042058(buffer, ((char*)((StringList*)((struct Struct_0201099c_3*)(battleUI + 0xb8)))->GetString(0)));
#else
            AppendText_02042058(buffer, separatorText);
#endif
        }
    }
}

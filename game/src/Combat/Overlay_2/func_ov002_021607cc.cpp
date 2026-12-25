#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;

struct Struct_ov002_0216caa4 {
    int unknown_0_[8];
};
struct Struct_ov002_0216ca88 {
    int unknown_0_[7];
};

extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" int AppendEntryOutlineTag_02041c64(char *buffer, int entryWidth, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int func_020420e8(const char *arg0, int arg1);
extern "C" int AppendXPositionTag_02041a28(char *buffer, int x);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" int AppendHorizontalLineTag_02041cc0(char *buffer, int y);
extern "C" void *__clear(void *arg0, int arg1);
extern "C" void AppendPositionTag_02041a90(char *buffer, int x, int y);
extern "C" int AppendTextCenteredInWidth_02042084(char *buffer, char *text, int availableWidth, int arg3);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);

extern Struct_ov002_0216caa4 gPartyTrickEntryYPositions_ov002_0216caa4;
extern Struct_ov002_0216ca88 gPartyTrickEntrySlots_ov002_0216ca88;

// USA: BuildPartyTricksWindowText_ov002_021607cc
#if defined(jpn)
extern "C" int AppendHorizontalLineTag_02041cc0(char *arg0, int arg1);
extern Struct_ov002_0216caa4 gPartyTrickEntryYPositions_ov002_0216caa4;
extern Struct_ov002_0216ca88 gPartyTrickEntrySlots_ov002_0216ca88;
extern "C" ARM void BuildPartyTricksWindowText_ov002_021607cc(unsigned char *menu, char *buffer, int hasFrame) {
    if (buffer == NULL) return;
    GameState::GetInstance();
    int cursorIndex        = *(short *) (menu + 0x1ad2);
    Struct_ov002_0216caa4 rowY = gPartyTrickEntryYPositions_ov002_0216caa4;
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);
    AppendEntryOutlineTag_02041c64(buffer, 0x64, 2, 2, 2, 2);
    char *title = ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 8)))->GetString(0x1194));
    AppendText_02042058(buffer, title);
    AppendHorizontalLineTag_02041cc0(buffer, 0x11);
    Struct_ov002_0216ca88 slotOffsets = gPartyTrickEntrySlots_ov002_0216ca88;
    char entryText[0x40];
    int i;
    for (i = 0; i < 7; i++) {
        signed char trick = *(signed char *) (menu + slotOffsets.unknown_0_[i] + 0x1b40);
        int stringId;
        if (trick < 0) {
            stringId = 0x119d;
        } else {
            stringId = trick;
            stringId += 0x119d;
        }
        __clear(entryText, 0x40);
        AppendPositionTag_02041a90(buffer, 0x2b, rowY.unknown_0_[i]);
        if (stringId != 0x119d) {
            AppendText_02042058(
                entryText, ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 8)))->GetString((short) stringId)));
        } else {
            AppendTextCenteredInWidth_02042084(
                entryText, ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 8)))->GetString((short) stringId)),
                0x64, 0xa);
        }
        AppendMenuEntry_02041b70(buffer, i, entryText);
    }
    AppendEntryOutlineTag_02041c64(buffer, 0, 2, 2, 2, 2);
    AppendHorizontalLineTag_02041cc0(buffer, 0xa2);
    AppendPositionTag_02041a90(buffer, 0x2b, rowY.unknown_0_[i]);
    AppendMenuEntry_02041b70(buffer, i, ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 8)))->GetString(0x11fa)));
}
#else
extern "C" ARM void BuildPartyTricksWindowText_ov002_021607cc(unsigned char *menu, char *buffer, int hasFrame) {
    if (buffer == NULL) return;
    GameState::GetInstance();
    int cursorIndex        = *(short *) (menu + 0x1c0a);
    Struct_ov002_0216caa4 rowY = gPartyTrickEntryYPositions_ov002_0216caa4;
    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);
    AppendEntryOutlineTag_02041c64(buffer, 0x64, 2, 2, 2, 2);
    char *title = ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x1194));
    AppendXPositionTag_02041a28(buffer, (0x98 - func_020420e8(title, 0)) >> 1);
    AppendText_02042058(buffer, title);
    AppendHorizontalLineTag_02041cc0(buffer, 0x11);
    Struct_ov002_0216ca88 slotOffsets = gPartyTrickEntrySlots_ov002_0216ca88;
    char entryText[0x40];
    int i;
    for (i = 0; i < 7; i++) {
        signed char trick = *(signed char *) (menu + slotOffsets.unknown_0_[i] + 0x1c7c);
        int stringId;
        if (trick < 0) {
            stringId = 0x119d;
        } else {
            stringId = trick;
            stringId += 0x119d;
        }
        __clear(entryText, 0x40);
        AppendPositionTag_02041a90(buffer, 0x2b, rowY.unknown_0_[i]);
        if (stringId != 0x119d) {
            AppendText_02042058(
                entryText, ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString((short) stringId)));
        } else {
            AppendTextCenteredInWidth_02042084(
                entryText, ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString((short) stringId)),
                0x64, 0);
        }
        AppendMenuEntry_02041b70(buffer, i, entryText);
    }
    AppendEntryOutlineTag_02041c64(buffer, 0, 2, 2, 2, 2);
    AppendHorizontalLineTag_02041cc0(buffer, 0xa2);
    AppendPositionTag_02041a90(buffer, 0x2b, rowY.unknown_0_[i]);
    AppendMenuEntry_02041b70(buffer, i, ((char*)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x11fa)));
}
#endif

#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
#define RG(u, j) (j)
extern "C" int func_02042638(char *arg0, int arg1, int arg2);
#define func_02041fac func_02042638
extern "C" char data_ov002_0216d92c[];
#else
#define RG(u, j) (u)
#endif

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" int func_02041fac(char *arg0, int arg1, int arg2);
extern "C" int AppendTextColorTag_02041e70(char *buffer, int colorIndex);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" int GetPartyMemberTextColor_ov002_02159774(void *menu, int memberIndex, int isTargetWindow, int isWirelessStatusChecked, int isPairedZoneAllowed);

// USA: BuildEquipMemberListWindowText_ov002_0215c348
extern "C" ARM void BuildEquipMemberListWindowText_ov002_0215c348(unsigned char *menu, char *buffer, int hasFrame) {
    GameState *gameState = GameState::GetInstance();
    int cursorIndex    = *(short *) (menu + RG(0x1be2, 0x1aaa));
    int entryIndex         = 0;

    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

#if defined(jpn)
    int title = (int) data_ov002_0216d92c;
#else
    int title = ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x5dc));
#endif
    func_02041fac(buffer, title, 0x16);

    unsigned char memberCount = *(menu + RG(0x1c73, 0x1b37));
    unsigned char *memberList  = menu + RG(0x1c6e, 0x1b32);
    for (unsigned char i = 0; i < memberCount; i++) {
        int memberIndex        = memberList[i];
        GameObject *member = gameState->GetPartyMemberByIndex(memberIndex);
        if (member != NULL) {
            int color = GetPartyMemberTextColor_ov002_02159774(menu, memberIndex, 0, 1, 1);
            AppendTextColorTag_02041e70(buffer, color);
            AppendMenuEntry_02041b70(buffer, entryIndex, *(const char **) ((char *) member + 0x134));
            AppendTextColorTag_02041e70(buffer, 0xf);
            entryIndex++;
            if (i != memberCount - 1) {
                AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + RG(0xbdc, 0xaa4)));
            }
        }
    }
}

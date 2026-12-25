#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;
extern "C" int AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" int func_02041fac(char *arg0, int arg1, int arg2);
extern "C" int AppendTextColorTag_02041e70(char *buffer, int colorIndex);
extern "C" int AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" int AppendText_02042058(char *buffer, const char *text);
extern "C" GameObject *GetPartyMemberBaseByIndex_0200ff1c(GameState *gameState, int index);
extern "C" int GetPartyMemberTextColor_ov002_02159774(void *menu, int memberIndex, int isTargetWindow, int isWirelessStatusChecked, int isPairedZoneAllowed);
extern "C" void GetMemberList_ov002_02157480(void *menu, int *memberList);

#if defined(jpn)
#define RG(u, j) (j)
extern "C" int func_02042638(char *arg0, const char *arg1, int arg2);
extern "C" char data_ov002_0216da1d[];
#else
#define RG(u, j) (u)
#endif

static inline int inline_ov002_0216049c(int arg0) {
    return (arg0 >= 0 && arg0 <= 3) ? 1 : 0;
}

// USA: BuildSkillPointsMemberListWindowText_ov002_0216049c
extern "C" ARM void BuildSkillPointsMemberListWindowText_ov002_0216049c(unsigned char *menu, char *buffer, int hasFrame) {
    if (buffer == NULL) return;

    GameState *gameState = GameState::GetInstance();
    GameObject *member;
    int memberIndex;
    int cursorIndex = *(short *) (menu + RG(0x1c08, 0x1ad0));
    int memberList[4];
    GetMemberList_ov002_02157480(menu, memberList);

    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

#if defined(jpn)
    func_02042638(buffer, data_ov002_0216da1d, 0x10);
#else
    int title = ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + 0x20)))->GetString(0x1004));
    func_02041fac(buffer, title, 0x10);
#endif

    for (int i = 0; i < 4; i++) {
        memberIndex = memberList[i];
        if (!inline_ov002_0216049c(memberIndex)) continue;
        member = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
        if (member == NULL) return;
        if (i != 0) {
            AppendText_02042058(buffer, *(const char **) (menu + 0x1000 + RG(0xbdc, 0xaa4)));
        }
        int color = GetPartyMemberTextColor_ov002_02159774(menu, memberIndex, 0, 1, 1);
        AppendTextColorTag_02041e70(buffer, color);
        AppendMenuEntry_02041b70(buffer, i, *(const char **) ((char *) member + 0x134));
        AppendTextColorTag_02041e70(buffer, 0xf);
    }
}

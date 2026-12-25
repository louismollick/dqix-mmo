#include "GameState/GameState.h"
#include <globaldefs.h>
#include "Resource/StringList.h"

#if defined(jpn)
#define RG(u, j) (j)
extern "C" int func_02042638(char *arg0, int arg1, int arg2);
#define func_02041fac func_02042638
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

// USA: BuildPartyListWindowText_ov002_0215e9c4
extern "C" ARM void BuildPartyListWindowText_ov002_0215e9c4(unsigned char *menu, char *buffer, int hasFrame) {
    if (buffer == NULL) return;

    GameState *gameState = GameState::GetInstance();
    int cursorIndex    = *(short *) (menu + RG(0x1bf8, 0x1ac0));

    if (hasFrame) {
        AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(buffer, cursorIndex);

    int title = ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + RG(0x20, 0x8))))->GetString(3));
    func_02041fac(buffer, title, 0x16);

    for (int i = 0; i < *(signed char *) (menu + RG(0x1c73, 0x1b37)); i++) {
        GameObject *member = gameState->GetPartyMemberByIndex(((signed char *) (menu + RG(0x1c6e, 0x1b32)))[i]);
        if (member != NULL) {
            int color = GetPartyMemberTextColor_ov002_02159774(menu, ((signed char *) (menu + RG(0x1c6e, 0x1b32)))[i], 0, 1, 1);
            AppendTextColorTag_02041e70(buffer, color);
            AppendMenuEntry_02041b70(buffer, i, *(const char **) ((char *) member + 0x134));
            AppendTextColorTag_02041e70(buffer, 0xf);
            if (i != *(signed char *) (menu + RG(0x1c73, 0x1b37)) - 1) {
                AppendText_02042058(buffer, *(const char **) (menu + RG(0x1000 + 0xbdc, 0x1000 + 0xaa4)));
            }
        }
    }
}

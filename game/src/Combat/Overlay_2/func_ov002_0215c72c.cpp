#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define RG(u, j) (j)
extern "C" void func_02042638(char *arg0, int arg1, int arg2);
#define func_02041fac func_02042638
#else
#define RG(u, j) (u)
#endif

struct Struct_0201099c_3;

extern "C" void *func_0202ae18(void);
extern "C" int GetPartyMemberTextColor_ov002_02159774(void *menu, int memberIndex, int isTargetWindow, int isWirelessStatusChecked, int isPairedZoneAllowed);
extern "C" void AppendFrameTag_02041c08(char *buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" void AppendCursorTag_02041ea4(char *buffer, int entryIndex);
extern "C" void func_02041fac(char *arg0, int arg1, int arg2);
extern "C" void AppendTextColorTag_02041e70(char *buffer, int colorIndex);
extern "C" void AppendMenuEntry_02041b70(char *buffer, int entryIndex, const char *text);
extern "C" void AppendText_02042058(char *buffer, const char *text);

// USA: BuildEverydayItemsWindowText_ov002_0215c72c
extern "C" ARM void BuildEverydayItemsWindowText_ov002_0215c72c(char *menu, char *buffer, int hasFrame) {
    if (buffer == 0) return;
    func_0202ae18();
    void *gameState = GameState::GetInstance();
    short cursorIndex  = *(short *) (menu + RG(0x1be6, 0x1aae));
    int entryIndex    = 0;
    if (hasFrame) AppendFrameTag_02041c08(buffer, cursorIndex, 8, 5, 5, 5);
    AppendCursorTag_02041ea4(buffer, cursorIndex);
    func_02041fac(
        buffer, (int) ((StringList*)((Struct_0201099c_3 *) (menu + RG(0x20, 0x8))))->GetString(0x44c), 0x18);
    for (int i = 0; i < *(signed char *) (menu + RG(0x1c73, 0x1b37)); i++) {
        unsigned char *member = (unsigned char *)((GameState*)gameState)->GetPartyMemberByIndex(((signed char *) (menu + RG(0x1c6e, 0x1b32)))[i]);
        if (member != 0) {
            AppendTextColorTag_02041e70(buffer, GetPartyMemberTextColor_ov002_02159774(menu, ((signed char *) (menu + RG(0x1c6e, 0x1b32)))[i], 0, 1, 1));
            AppendMenuEntry_02041b70(buffer, entryIndex, *(const char **) (member + 0x134));
            AppendTextColorTag_02041e70(buffer, 0xf);
            AppendText_02042058(buffer, *(const char **) (menu + RG(0x1bdc, 0x1aa4)));
            entryIndex++;
        }
    }
    AppendMenuEntry_02041b70(buffer, entryIndex, ((StringList*)((Struct_0201099c_3 *) (menu + RG(0x20, 0x8))))->GetString(0x44d));
    if (*(unsigned char *) (menu + RG(0x2485, 0x22b5)) == 0) {
        AppendText_02042058(buffer, *(const char **) (menu + RG(0x1bdc, 0x1aa4)));
        AppendMenuEntry_02041b70(buffer, entryIndex + 1, ((StringList*)((Struct_0201099c_3 *) (menu + RG(0x20, 0x8))))->GetString(0x44e));
    }
}
